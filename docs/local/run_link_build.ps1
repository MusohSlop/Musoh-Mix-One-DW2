param(
    [string[]] $BuildArguments = @(),
    [switch] $PrepareOnly,
    [string] $RuntimeDirectory,
    [string] $GuestSource = 'decomp',
    [string] $GuestCache = 'dw2-cache',
    [string] $GuestOutput = 'build/link'
)

# Snapshot working-tree bytes, including dirty sources, into a NEW guest folder.
# Existing PC/guest checkouts and original game inputs are never overwritten.
$ErrorActionPreference = 'Stop'
$projectRoot = (Resolve-Path -LiteralPath (Join-Path $PSScriptRoot '..\..')).Path
if (-not $RuntimeDirectory) {
    $RuntimeDirectory = Join-Path (Split-Path -Parent $projectRoot) 'local-runtime'
}
$runtimeRoot = (Resolve-Path -LiteralPath $RuntimeDirectory).Path
foreach ($relative in @($GuestSource, $GuestCache, $GuestOutput)) {
    if ($relative -notmatch '^[A-Za-z0-9][A-Za-z0-9._/-]*$' -or '..' -in $relative.Split('/')) {
        throw "Expected a safe home-relative guest path: $relative"
    }
}
$key = Join-Path $runtimeRoot 'dw2-vm-ssh'
$knownHosts = Join-Path $runtimeRoot 'known_hosts'
foreach ($path in @($key, $knownHosts)) {
    if (-not (Test-Path -LiteralPath $path -PathType Leaf)) { throw "Missing runtime input: $path" }
}
$runId = 'link-' + [DateTime]::UtcNow.ToString('yyyyMMdd-HHmmss') + '-' + [guid]::NewGuid().ToString('N').Substring(0, 8)
$runRoot = Join-Path $projectRoot ('artifacts\link-runs\' + $runId)
New-Item -ItemType Directory -Path $runRoot -ErrorAction Stop | Out-Null
$archive = Join-Path $runRoot 'source.tar.gz'
$guestRun = "$GuestCache/$runId"

function Invoke-LinkGuest([string] $Command) {
    $encoded = [Convert]::ToBase64String([Text.Encoding]::UTF8.GetBytes($Command))
    Push-Location -LiteralPath $runtimeRoot
    try {
        & ssh -F NUL -i dw2-vm-ssh -o BatchMode=yes -o ConnectTimeout=10 -o UserKnownHostsFile=known_hosts `
            -o StrictHostKeyChecking=yes -p 22647 dw2@127.0.0.1 "printf %s $encoded | base64 -d | bash"
        if ($LASTEXITCODE -ne 0) { throw "Guest command failed with exit $LASTEXITCODE" }
    } finally { Pop-Location }
}

function Copy-LinkGuestFile([string] $Source, [string] $Destination) {
    Push-Location -LiteralPath $runtimeRoot
    try {
        & scp -F NUL -i dw2-vm-ssh -o BatchMode=yes -o ConnectTimeout=10 -o UserKnownHostsFile=known_hosts `
            -o StrictHostKeyChecking=yes -P 22647 $Source $Destination
        if ($LASTEXITCODE -ne 0) { throw "Transfer failed with exit $LASTEXITCODE" }
    } finally { Pop-Location }
}

$snapshotCode = @'
import hashlib, io, json, pathlib, subprocess, sys, tarfile
root = pathlib.Path(sys.argv[1]).resolve()
archive = pathlib.Path(sys.argv[2]).resolve()
names = subprocess.check_output(['git', 'ls-files', '--cached', '--others', '--exclude-standard', '-z'], cwd=root)
paths = sorted(set(name.decode('utf-8') for name in names.split(b'\0') if name))
modes = {}
for row in subprocess.check_output(['git', 'ls-files', '-s', '-z'], cwd=root).split(b'\0'):
    if row:
        info, path = row.split(b'\t', 1)
        modes[path.decode('utf-8')] = info.split()[0]
records = []
with tarfile.open(archive, 'w:gz') as out:
    for name in paths:
        path = root / name
        if not path.exists():
            continue  # Respect locally deleted tracked files.
        if path.is_symlink() or not path.is_file():
            raise ValueError('Snapshot requires a regular file: ' + name)
        if pathlib.PurePosixPath(name).is_absolute() or '..' in pathlib.PurePosixPath(name).parts:
            raise ValueError('Unsafe snapshot path: ' + name)
        before = path.stat()
        data = path.read_bytes()
        after = path.stat()
        if (before.st_size, before.st_mtime_ns) != (after.st_size, after.st_mtime_ns) or len(data) != after.st_size:
            raise RuntimeError('File changed while snapshotting: ' + name)
        entry = tarfile.TarInfo(name)
        entry.size = len(data)
        entry.mode = 0o755 if modes.get(name) == b'100755' else 0o644
        entry.mtime = int(after.st_mtime)
        out.addfile(entry, io.BytesIO(data))
        records.append({'path': name, 'sha256': hashlib.sha256(data).hexdigest()})
summary = {'source_commit': subprocess.check_output(['git','rev-parse','HEAD'],cwd=root,text=True).strip(),
           'includes_working_tree_edits': True, 'files': records,
           'archive_sha256': hashlib.sha256(archive.read_bytes()).hexdigest()}
archive.with_name('snapshot.json').write_text(json.dumps(summary, indent=2) + '\n', encoding='utf-8')
print('Snapshotted %d current source files; SHA256 %s' % (len(records), summary['archive_sha256']))
'@
& python -B -I -c $snapshotCode $projectRoot $archive
if ($LASTEXITCODE -ne 0) { throw 'Source snapshot failed' }

Invoke-LinkGuest "mkdir -p -- '$guestRun'"
Copy-LinkGuestFile $archive "dw2@127.0.0.1:$guestRun/source.tar.gz"

$snapshot = Get-Content -LiteralPath (Join-Path $runRoot 'snapshot.json') -Raw | ConvertFrom-Json
if (-not ($BuildArguments | Where-Object { $_ -eq '--out' -or $_.StartsWith('--out=') })) {
    $BuildArguments = @('--out', $GuestOutput) + @($BuildArguments)
}
$config = @{
    run = $guestRun; source = $GuestSource; prepare_only = [bool]$PrepareOnly
    arguments = @($BuildArguments); output = $GuestOutput; archive_sha256 = $snapshot.archive_sha256
}
$config64 = [Convert]::ToBase64String([Text.Encoding]::UTF8.GetBytes(($config | ConvertTo-Json -Compress -Depth 5)))
$guestCode = @'
import base64, hashlib, json, pathlib, subprocess, tarfile
cfg = json.loads(base64.b64decode('CONFIG64'))
home = pathlib.Path.home()
run = home / cfg['run']
source = home / cfg['source']
archive = run / 'source.tar.gz'
if hashlib.sha256(archive.read_bytes()).hexdigest() != cfg['archive_sha256']:
    raise RuntimeError('Transferred source archive hash mismatch')
checkout = run / 'checkout'
checkout.mkdir(exist_ok=False)
with tarfile.open(archive, 'r:gz') as incoming:
    incoming.extractall(checkout, filter='data')
def share(relative, origin=None):
    src, dst = origin if origin is not None else source / relative, checkout / relative
    if not src.exists():
        raise RuntimeError('Missing existing runtime/reference: ' + str(src))
    if dst.exists() or dst.is_symlink():
        raise RuntimeError('Runtime link would overwrite snapshot content: ' + str(dst))
    dst.parent.mkdir(parents=True, exist_ok=True)
    dst.symlink_to(src, target_is_directory=src.is_dir())
for relative in ('tools/ee-gcc/qemu-i386','tools/ee-gcc/ee','tools/ee-gcc/lib','tools/ee-gcc/runtime',
                 'tools/mips-binutils/runtime','inputs/extracted/SLPM_620.05','artifacts/sdk_assisted'):
    share(relative)
for relative in ('inputs/extracted/SLUS_200.79','inputs/extracted/SLES_500.57','inputs/extracted/SLES_500.58','inputs/extracted/SLES_500.59'):   # region executables (link_build.py --region) when present
    if (source / relative).is_file():
        share(relative)
sdk = source / 'build/sdk_rebuild'
if not (sdk / 'results.json').is_file():
    status = json.loads((checkout / 'status/progress.json').read_text())
    checkpoint = int(status['last_full_verification']['checkpoint'])
    sdk = home / pathlib.PurePosixPath(cfg['run']).parent / ('full%d' % checkpoint) / 'checkout/build/sdk_rebuild'
if not (sdk / 'results.json').is_file():
    raise RuntimeError('Missing existing SDK build metadata; rebuild SDK in an isolated checkout first')
share('build/sdk_rebuild', sdk)
for variant in sorted((source / 'tools/ee-gcc-variants').iterdir()):
    if variant.is_dir() and variant.name.startswith('ee-gcc'):
        share('tools/ee-gcc-variants/' + variant.name)
reference = checkout / 'inputs/extracted/SLPM_620.05'
if hashlib.sha256(reference.read_bytes()).hexdigest() != 'e78b7c84f80a598af2366556139f2e0460dba63b6aed224aa785e91ec46a025e':
    raise RuntimeError('Original Japanese executable hash mismatch')
print('ISOLATED_CHECKOUT=' + str(checkout), flush=True)
result = {'checkout': str(checkout), 'reference_sha256_verified': True,
          'source_archive_sha256': cfg['archive_sha256'], 'prepared_only': cfg['prepare_only'],
          'sdk_metadata_source': str(sdk)}
if not cfg['prepare_only']:
    script = checkout / 'tools/link_build.py'
    if not script.is_file():
        raise RuntimeError('Snapshot does not contain tools/link_build.py')
    tests = ['python3', '-m', 'unittest', 'discover', '-s', 'tests', '-p', 'test_link_build*.py', '-v']
    result['test_command'] = tests
    result['test_returncode'] = subprocess.run(tests, cwd=checkout).returncode
    if result['test_returncode'] == 0:
        command = ['python3', str(script), *cfg['arguments']]
        result['command'] = command
        result['returncode'] = subprocess.run(command, cwd=checkout).returncode
        output = checkout / cfg['output']
        if output.is_dir():
            with tarfile.open(run / 'output.tar.gz', 'w:gz') as outgoing:
                outgoing.add(output, arcname='output', recursive=True)
            result['output_archive'] = True
            result['output_archive_sha256'] = hashlib.sha256((run / 'output.tar.gz').read_bytes()).hexdigest()
        else:
            result['output_archive'] = False
    else:
        result['returncode'] = result['test_returncode']
        result['build_skipped'] = 'linker preflight tests failed'
        result['output_archive'] = False
(run / 'run.json').write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')
print('LINK_RUN_RESULT=' + json.dumps(result), flush=True)
'@
$guestCode = $guestCode.Replace('CONFIG64', $config64)
$guestCommand = "python3 - <<'DW2_LINK_SNAPSHOT'`n$guestCode`nDW2_LINK_SNAPSHOT"
Invoke-LinkGuest $guestCommand | Tee-Object -FilePath (Join-Path $runRoot 'console.log')
Copy-LinkGuestFile "dw2@127.0.0.1:$guestRun/run.json" (Join-Path $runRoot 'run.json')
$runResult = Get-Content -LiteralPath (Join-Path $runRoot 'run.json') -Raw | ConvertFrom-Json
if ($runResult.output_archive) {
    $outputArchive = Join-Path $runRoot 'output.tar.gz'
    Copy-LinkGuestFile "dw2@127.0.0.1:$guestRun/output.tar.gz" $outputArchive
    if ((Get-FileHash -LiteralPath $outputArchive -Algorithm SHA256).Hash.ToLowerInvariant() -ne $runResult.output_archive_sha256) {
        throw 'Transferred build output archive hash mismatch'
    }
    & python -B -I -c "import sys,tarfile; tarfile.open(sys.argv[1],'r:gz').extractall(sys.argv[2],filter='data')" $outputArchive $runRoot
    if ($LASTEXITCODE -ne 0) { throw 'Build output extraction failed' }
}
Write-Output "Local link run: $runRoot"
if (-not $PrepareOnly -and $runResult.returncode -ne 0) {
    throw "Link build failed with exit $($runResult.returncode); see $runRoot"
}
