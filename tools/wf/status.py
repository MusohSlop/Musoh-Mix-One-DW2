"""status.py: the totals line every report carries (functions, bytes and % of 1,183,728).

  python tools/wf/status.py           totals of this checkout (ledger + newer exact sidecars)
  python tools/wf/status.py --json    the same as JSON
"""
import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import common as C  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--json', action='store_true')
    a = ap.parse_args()
    t = C.totals()
    print(json.dumps(t, indent=1) if a.json else C.status_line(t))


if __name__ == '__main__':
    main()
