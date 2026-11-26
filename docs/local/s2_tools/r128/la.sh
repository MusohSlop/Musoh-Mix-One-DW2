#!/bin/sh
# la.sh FILE [lo hi]: diag compile; uv-block qtys (birth >= 200) and the listing of lo..hi (default 24c 2d8)
cd /home/dw2/wt/s2; rm -f /tmp/la_$$.txt
DIAG_LA=/tmp/la_$$.txt python3 /home/dw2/dw2-cache/s2/r127/one.py "$1" 2.9-ee-990721-divnop-1104-edetach ${2:-24c} ${3:-2d8} > /tmp/one_$$.txt 2>&1 || true
awk '/block 5/{f=1;next} /block 6/{f=0} f' /tmp/la_$$.txt | awk '$9>=200' | sed 's/birth/b/;s/death/d/;s/refs/n/;s/sugg/s/' | sort -n -k2
cat /tmp/one_$$.txt
