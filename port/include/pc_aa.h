/* Shared by both hosts, the launcher, the graphics menu and the renderer.
   Resolution is independent of the coverage or edge filter chosen here. */
#ifndef PC_AA_H
#define PC_AA_H

enum { DW2_AA_OFF, DW2_AA_FXAA, DW2_AA_MSAA2, DW2_AA_MSAA4, DW2_AA_COUNT };

static inline int dw2_aa_mode(int v)
{
    return (unsigned)v < DW2_AA_COUNT ? v : DW2_AA_OFF;
}

static inline const char *dw2_aa_name(int mode)
{
    static const char *const names[] = { "off", "fxaa", "msaa2x", "msaa4x" };
    return names[dw2_aa_mode(mode)];
}

static inline int dw2_aa_equal(const char *s, const char *lower)
{
    while (*s && *lower) {
        char c = *s++;
        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
        if (c != *lower++) return 0;
    }
    return !*s && !*lower;
}

static inline int dw2_aa_parse(const char *s)
{
    int mode;
    /* The old resolution multipliers migrate to hardware coverage samples. */
    if (dw2_aa_equal(s, "2x") || dw2_aa_equal(s, "2")) return DW2_AA_MSAA2;
    if (dw2_aa_equal(s, "4x") || dw2_aa_equal(s, "4")) return DW2_AA_MSAA4;
    for (mode = 1; mode < DW2_AA_COUNT; ++mode)
        if (dw2_aa_equal(s, dw2_aa_name(mode))) return mode;
    return DW2_AA_OFF;
}

/* The device may expose 4x without 2x. Never silently choose a higher cost. */
static inline int dw2_aa_supported(int mode, unsigned int have)
{
    mode = dw2_aa_mode(mode);
    while (mode > 0 && !(have & (1u << mode))) --mode;
    return mode;
}
#endif
