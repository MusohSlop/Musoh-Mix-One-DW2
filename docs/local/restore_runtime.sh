#!/usr/bin/env bash
# Restore pinned private inputs into this checkout without overwriting local files.
set -euo pipefail

usage() {
    printf 'Usage: %s ARCHIVE_DIRECTORY [--bundled DIRECTORY] [--full]\n' "$0" >&2
    exit 2
}

(( $# >= 1 )) || usage
repo=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../.." && pwd -P)
archives=$(cd -- "$1" && pwd -P)
bundled=$archives
full=false
shift
while (( $# )); do
    case $1 in
        --bundled)
            (( $# >= 2 )) || usage
            bundled=$(cd -- "$2" && pwd -P)
            shift 2
            ;;
        --full)
            full=true
            shift
            ;;
        *) usage ;;
    esac
done
if [[ ! -f $repo/tools/cc.py || ! -f $repo/tools/check.py ]]; then
    printf 'Run this script from a restored DW2 checkout.\n' >&2
    exit 2
fi

archive_path() {
    local name=$1 extra_extension=${2-}
    if [[ -f $archives/$name ]]; then
        printf '%s\n' "$archives/$name"
    elif [[ -n $extra_extension && -f $archives/$name$extra_extension ]]; then
        printf '%s\n' "$archives/$name$extra_extension"
    else
        printf 'Missing archive: %s\n' "$name" >&2
        return 1
    fi
}

verify_file() {
    local hash=$1 path=$2
    printf '%s  %s\n' "$hash" "$path" | sha256sum -c - >&2
}

base=$(archive_path ee-gcc-2.9-991111-linux-x86_64.tar.gz .tar)
reloc=$(archive_path toolchain-relocation-addon-v2.tar.gz .tar)
variants=$(archive_path toolchain-compiler-variants-addon-v3.tar.gz .tar)
v4=$(archive_path toolchain-compiler-991111-01-addon-v4.tar.gz)
ref=$(archive_path dw2-japan-reference.zip)
verify_file c748a6de8b05a1f91257ba5881ea0c44a48c4092dd94f5946dfb05a54811680f "$base"
verify_file 29c3b3548ae439c9a331ad21348e197b85cb42c2ac8dfc0034bc78ad80fc5545 "$reloc"
verify_file ec91d8b7796c81daff61a1afc6b9c72b6488ec91a3e17abd84d539b290d1e79d "$variants"
verify_file 718ead451e68677fe5ca85e8c1b2f65f706a90d69936adf4a3069969f03becea "$v4"
verify_file 33c5d3207b4901560660106c25279d3d5ab7b6368ce08fe99fd634b2892c34cd "$ref"

sdk=''
if $full; then
    sdk_sources=dw2-sdk-assisted-008-sources.zip
    if [[ -f $bundled/$sdk_sources ]]; then
        sdk=$bundled/$sdk_sources
        verify_file 5265ac3950a7ae933201579c0b47fd01d70d33a70cf4f6c36ca2084222187df5 "$sdk"
    elif [[ -f $archives/$sdk_sources ]]; then
        sdk=$archives/$sdk_sources
        verify_file 5265ac3950a7ae933201579c0b47fd01d70d33a70cf4f6c36ca2084222187df5 "$sdk"
    else
        sdk=$(archive_path dw2-sdk-assisted-008.zip)
        verify_file 7db2021a0f4e5388c2c0bf20c60ec7a715d0fb8d09256fb3cd687e464be6fa95 "$sdk"
    fi
fi

stage=$(mktemp -d "${TMPDIR:-/tmp}/dw2-runtime.XXXXXX")
trap 'rm -rf -- "$stage"' EXIT
rebuilt_name=dw2-rebuilt-toolchain-v2.tar.gz
if [[ -f $bundled/$rebuilt_name ]]; then
    rebuilt=$bundled/$rebuilt_name
elif [[ -f $archives/$rebuilt_name ]]; then
    rebuilt=$archives/$rebuilt_name
else
    first=$(archive_path "$rebuilt_name.part00" .gz)
    second=$(archive_path "$rebuilt_name.part01" .bin)
    third=$(archive_path "$rebuilt_name.part02" .bin)
    rebuilt=$stage/$rebuilt_name
    cat -- "$first" "$second" "$third" > "$rebuilt"
fi
verify_file cb5108fee5b1a20ef1ba21783cd83042533c728a0c160dcac529893849702a47 "$rebuilt"

recount_name=dw2-rebuilt-toolchain-recount.tar.gz
recount=$bundled/$recount_name
if [[ ! -f $recount ]]; then
    recount=$(archive_path "$recount_name")
fi
verify_file 5232ae189e1c831679410d76248f73adbda9d299896bd50ea872c9e8815326a9 "$recount"

olddor_name=dw2-rebuilt-toolchain-olddor-14.tar.gz
olddor=$bundled/$olddor_name
if [[ ! -f $olddor ]]; then
    olddor=$(archive_path "$olddor_name")
fi
verify_file 9e7c20d9efec6520b95993bcce75dadcf643ecf7913184f2620a47a01a6266e2 "$olddor"

divolddor_name=dw2-rebuilt-toolchain-divnop-olddor-14.tar.gz
divolddor=$bundled/$divolddor_name
if [[ ! -f $divolddor ]]; then
    divolddor=$(archive_path "$divolddor_name")
fi
verify_file 548b5eaae5b54833eee400f099f788eeae5fae8f64607dd8bd6630e425638a19 "$divolddor"

div1104_name=dw2-rebuilt-toolchain-divnop-1104.tar.gz
div1104=$bundled/$div1104_name
if [[ ! -f $div1104 ]]; then
    div1104=$(archive_path "$div1104_name")
fi
verify_file aae5e6a6f9dd9244386f56ca63b73a9a55b5310951429c1cb081ec4ea0681522 "$div1104"

easm_name=dw2-rebuilt-toolchain-divnop-1104-easm.tar.gz
easm=$bundled/$easm_name
if [[ ! -f $easm ]]; then
    easm=$(archive_path "$easm_name")
fi
verify_file 5b327743a946bcef29a976689a8a0c4dd1908bbded9b895c55fa1e771641b00d "$easm"

easmdel_name=dw2-rebuilt-toolchain-divnop-1104-easmdel.tar.gz
easmdel=$bundled/$easmdel_name
if [[ ! -f $easmdel ]]; then
    easmdel=$(archive_path "$easmdel_name")
fi
verify_file 43f61a2d573c66d18d4bb36fd390f7ba8d4108fa35efc2d8af4a022b9c6a852a "$easmdel"

eglue_name=dw2-rebuilt-toolchain-divnop-1104-eglue-17b.tar.gz
eglue=$bundled/$eglue_name
if [[ ! -f $eglue ]]; then
    eglue=$(archive_path "$eglue_name")
fi
verify_file c89bd309e57032455acf092f7592c47dbe383d1a41685e626a9a361f53629481 "$eglue"

eglue_easm_name=dw2-rebuilt-toolchain-divnop-1104-eglue-easm-17b.tar.gz
eglue_easm=$bundled/$eglue_easm_name
if [[ ! -f $eglue_easm ]]; then
    eglue_easm=$(archive_path "$eglue_easm_name")
fi
verify_file 3bcaef6aa42c2695017cc0e28288f847a5951d240be35dca5856df37e145ce4a "$eglue_easm"

edetach_name=dw2-rebuilt-toolchain-divnop-1104-edetach-17d.tar.gz
edetach=$bundled/$edetach_name
if [[ ! -f $edetach ]]; then
    edetach=$(archive_path "$edetach_name")
fi
verify_file 4aa9d61c045176d26dfae5c24b8e2c712b838ef845df8f9567f20c996a121624 "$edetach"

edetach_easm_name=dw2-rebuilt-toolchain-divnop-1104-edetach-easm-17d.tar.gz
edetach_easm=$bundled/$edetach_easm_name
if [[ ! -f $edetach_easm ]]; then
    edetach_easm=$(archive_path "$edetach_easm_name")
fi
verify_file 81cd75852056893fcdf4ebfa8f2bdaee7c14af196a288179f9f01d7db0db3ca8 "$edetach_easm"

edetach_easmdel_name=dw2-rebuilt-toolchain-divnop-1104-edetach-easmdel.tar.gz
edetach_easmdel=$bundled/$edetach_easmdel_name
if [[ ! -f $edetach_easmdel ]]; then
    edetach_easmdel=$(archive_path "$edetach_easmdel_name")
fi
verify_file 283a64af45e55adaaaa0665026a14bc76ae9aa13dd6bff47d5ba3aa7cf180646 "$edetach_easmdel"

for package in "$base" "$reloc" "$variants" "$v4"; do
    tar -xf "$package" -C "$stage"
done
runtime=$stage/tools
tar -xf "$rebuilt" -C "$runtime/ee-gcc-variants"
tar -xf "$recount" -C "$runtime/ee-gcc-variants"
tar -xf "$olddor" -C "$runtime/ee-gcc-variants"
tar -xf "$divolddor" -C "$runtime/ee-gcc-variants"
tar -xf "$div1104" -C "$runtime/ee-gcc-variants"
tar -xf "$easm" -C "$runtime/ee-gcc-variants"
tar -xf "$easmdel" -C "$runtime/ee-gcc-variants"
tar -xf "$eglue" -C "$runtime/ee-gcc-variants"
tar -xf "$eglue_easm" -C "$runtime/ee-gcc-variants"
tar -xf "$edetach" -C "$runtime/ee-gcc-variants"
tar -xf "$edetach_easm" -C "$runtime/ee-gcc-variants"
tar -xf "$edetach_easmdel" -C "$runtime/ee-gcc-variants"
cp -an "$runtime/ee-gcc/"{ee,lib,runtime,qemu-i386} "$repo/tools/ee-gcc/"
cp -an "$runtime/ee-gcc-variants/"ee-gcc2.* "$repo/tools/ee-gcc-variants/"
cp -an "$runtime/mips-binutils/runtime" "$repo/tools/mips-binutils/"
mkdir -p "$repo/inputs/extracted"
unzip -nq "$ref" inputs/extracted/SLPM_620.05 -d "$repo"
if [[ -n $sdk ]]; then
    mkdir -p "$repo/artifacts/sdk_assisted"
    unzip -nq "$sdk" -d "$repo/artifacts/sdk_assisted"
    python3 "$repo/docs/local/local_doctor.py" --full
else
    python3 "$repo/docs/local/local_doctor.py"
fi
