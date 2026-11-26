set -e
cd /home/dw2/dw2-cache/s2/p14
mkdir -p pt/a/gcc pt/b/gcc; cp ../bld/od5d/src/gcc/reload1.c pt/a/gcc/; cp reload1_B.c pt/b/gcc/reload1.c
(cd pt; TZ=UTC0 diff -u a/gcc/reload1.c b/gcc/reload1.c | sed '1s/\t.*//;2s/\t.*//' > ../14-reload-equiv-dead.patch) || true
cat 14-reload-equiv-dead.patch
cat 14-reload-equiv-dead.patch | (cd pt && cp -r a c && cd c && patch -p1 && cmp gcc/reload1.c ../b/gcc/reload1.c && echo patch ok)
for p in "od5 olddor" "od5d divnop-olddor"; do set -- $p; N=ee-gcc2.9-990721-$2; D=pkg/$N/lib/gcc-lib/ee/2.9-ee-990721
 mkdir -p $D; cp B$1/cc1 B$1/cc1plus $D/; tar --sort=name --owner=0 --group=0 --numeric-owner --mtime=@0 -C pkg -czf dw2-rebuilt-toolchain-$2-14.tar.gz $N; done
sha256sum 14*.patch *.tar.gz B*/cc1*
