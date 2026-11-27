"""put.py LOCAL [REMOTE]: copy a file into the guest scratch ~/dw2-cache/f1/ (LF line ends)."""
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'wf'))
import vm, tempfile, os
for arg in sys.argv[1:]:
    loc, _, rem = arg.partition('=')
    p = Path(loc)
    data = p.read_bytes().replace(b'\r\n', b'\n')
    with tempfile.NamedTemporaryFile(delete=False) as t:
        t.write(data)
    vm.put(t.name, '/home/dw2/dw2-cache/f1/' + (rem or p.name))
    os.unlink(t.name)
