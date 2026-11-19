# s4 note: set_minimap_unit_map MATCH candidate (needs a shared-header decision)

Row: set_minimap_unit_map 0x223428 (3,156 B), score 12 on main. Found by s4's helper (11-19, ~16:10Z),
re-verified by s4: guest trial s4_mm_verify, check.py MATCH, 3156/3156 B, 61 relocations, .lit4 owned data MATCH.

Cause of the last 12 points: in the strip-UV loop the original keeps &v[0] in v1 after the ee_copy16 reload and passes
it as `daddu a2,v1,zero`. That copy comes from postreload reload_cse_regs. Each `"memory"` clobber in ee_copy16 /
ee_vu0_sincos emits (clobber (mem:BLK (scratch))), and reload_cse_mem_conflict_p treats any BLKmode MEM as a
conflict, so v1 = mem(sp+184) is forgotten and ours reloads `lw a2,184(sp)`. Not reload inheritance (the move's
operand class is NO_REGS, so no optional reload). Removing the clobber from all three asms in that loop gives
score 4; also moving `v[1].v[3] = 1.0f;` up to right after `v[1].v[2] = 0;` gives MATCH. Every named-pointer or
helper-returning-pointer shape stays at 12.

What it needs: memory-clobber-free variants of the two shared helpers (same asm text, clobbers only "$8" / "$9").
That's an ee_macros.h change, so it's main's call. The candidate below defines them locally (inline asm in a unit is
banned, so this cannot be installed as is):

```diff
@@ -65,6 +65,24 @@
 #define MM_RGBAQ(c, q) \
     ((u64)(c)[0] | ((u64)(c)[1] << 8) | ((u64)(c)[2] << 16) | ((u64)(c)[3] << 24) | ((u64)*(unsigned int *)&(q) << 32))
 
+static __inline__ void cpnm(void *destination, const void *source)
+{
+    __asm__ volatile (
+        "lq $8, 0(%1)\n\t"
+        "sq $8, 0(%0)"
+        : : "r" (destination), "r" (source) : "$8");
+}
+static __inline__ void scnm(float angle, float *sine, float *cosine)
+{
+    float s, c;
+    __asm__ volatile(
+        "mfc1 $9, %2\n\tqmtc2 $9, vf1\n\t"
+        "vcallms 0x20\n\tqmfc2.i $9, vf1\n\tmtc1 $9, %0\n\t"
+        "qmfc2 $9, vf2\n\tmtc1 $9, %1"
+        : "=f"(s), "=f"(c) : "f"(angle) : "$9");
+    *sine = s; *cosine = c;
+}
+
 void set_minimap_unit_map(float *pos, float angle)
 {
     unsigned short c[4];
@@ -190,17 +208,17 @@
     v[3].v[1] = -co * 10.0f;
     v[3].v[2] = 0.0f;
     for (i = 0; i < 32; i++) {
-        ee_copy16(&v[0], &v[1]);
-        ee_copy16(&v[2], &v[3]);
-        ee_vu0_sincos((i + 1) * 6.2831855f / 32.0f, &s, &co);
+        cpnm(&v[0], &v[1]);
+        cpnm(&v[2], &v[3]);
+        scnm((i + 1) * 6.2831855f / 32.0f, &s, &co);
         v[1].v[2] = 0;
+        v[1].v[3] = 1.0f;
         v[3].v[2] = 0;
         v[3].v[3] = 1.0f;
         v[1].v[1] = -co * 10.0f * 0.9f;
         v[3].v[1] = -co * 10.0f;
         v[3].v[0] = s * 10.0f;
         v[1].v[0] = s * 10.0f * 0.9f;
-        v[1].v[3] = 1.0f;
         MM_UV(0, &v[0], position[0])
         MM_UV(1, &v[1], position[0])
         MM_UV(2, &v[2], position[0])
```
