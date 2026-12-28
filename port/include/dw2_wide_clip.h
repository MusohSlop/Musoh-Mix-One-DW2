/* PC only: the on-screen test of what the game draws at a place in the battle (names and life bars, item messages,
   marks, dust, lights, fires). The game tests its 640 columns. In a wide picture the columns beside them are on the
   screen too. For units that only draw what passes: nothing the game decides may hang on it. Include it after the
   declaration of sceVu0ClipAll. */
#ifndef DW2_WIDE_CLIP_H
#define DW2_WIDE_CLIP_H
int dw2_clip_all_wide(const float *lo, const float *hi, const float *m, const float *v, int n);    /* services.c */
#define sceVu0ClipAll(lo, hi, m, v, n) \
    dw2_clip_all_wide((const float *)(lo), (const float *)(hi), (const float *)(m), (const float *)(v), n)
#endif
