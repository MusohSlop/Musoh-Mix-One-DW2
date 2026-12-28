/* dw2_regions.h: the five releases of the game the port runs, for the host (which disc is this?) and the game
   image (which release am I, and where are another release's sound-bank tables?).

   The boot filename in the disc root identifies the release. Windows x64
   selects a row at startup. Single-release builds use the same indices as
   include/region.h. The sound tables themselves come from the user's disc. */
#ifndef DW2_REGIONS_H
#define DW2_REGIONS_H

#define DW2_REGIONS 5
#define DW2_SND_TABLES 12

typedef struct {
    const char *key;                     /* game= setting and legacy image name */
    const char *exe;                     /* the boot executable on the disc */
    const char *title;                   /* what the box says */
    /* the twelve sound-bank tables of 045_msnd in that executable (Common, Menu, Briefing, Env, Fa, Pl: each the HD
       table, then the BD table) and the briefing tables' size: the others are 64, 96, 128, 128 and 448 bytes */
    unsigned int snd[DW2_SND_TABLES], briefing;
} dw2_region_info;

/* indexed by DW2_REGION (include/region.h): Japan, US, Europe, France, Germany */
static const dw2_region_info dw2_regions[DW2_REGIONS] = {
    { "jp", "SLPM_620.05", "Shin Sangoku Musou (Japan)",
      { 0x36dde0, 0x36de20, 0x36de60, 0x36dec0, 0x36df20, 0x36dfe0, 0x36e0a0, 0x36e120, 0x36e1a0, 0x36e220, 0x36e2a0,
        0x36e460 }, 192 },
    { "us", "SLUS_200.79", "Dynasty Warriors 2 (USA)",
      { 0x36d550, 0x36d590, 0x36d5d0, 0x36d630, 0x36d690, 0x36d810, 0x36d990, 0x36da10, 0x36da90, 0x36db10, 0x36db90,
        0x36dd50 }, 384 },
    { "eu", "SLES_500.57", "Dynasty Warriors 2 (Europe)",
      { 0x370f28, 0x370f68, 0x370fa8, 0x371008, 0x371068, 0x3711e8, 0x371368, 0x3713e8, 0x371468, 0x3714e8, 0x371568,
        0x371728 }, 384 },
    { "fr", "SLES_500.58", "Dynasty Warriors 2 (France)",
      { 0x3711a8, 0x3711e8, 0x371228, 0x371288, 0x3712e8, 0x371468, 0x3715e8, 0x371668, 0x3716e8, 0x371768, 0x3717e8,
        0x3719a8 }, 384 },
    { "de", "SLES_500.59", "Dynasty Warriors 2 (Germany)",
      { 0x3710a8, 0x3710e8, 0x371128, 0x371188, 0x3711e8, 0x371368, 0x3714e8, 0x371568, 0x3715e8, 0x371668, 0x3716e8,
        0x3718a8 }, 384 },
};

/* One field of the picture in microseconds, which is one tick of the game: 59.94 ticks a second, or 50 in a build
   that keeps a European release's PAL timing (DW2_PAL, include/region.h: its timers, speeds and steps rescaled). */
#define DW2_FIELD_US_OF(pal) ((pal) ? 20000 : 16683)
/* a release's lines per picture (two fields): 448 or 512, both shown as 4:3 */
#define DW2_LINES_OF(r) ((r) >= 2 ? 512 : 448)

/* The US and UK releases use the same English voice language. */
static inline int dw2_voice_language(int region)
{
    return region == 2 ? 1 : region;
}

/* the size in bytes of sound-bank table k in release r */
static inline unsigned int dw2_snd_bytes(int r, int k)
{
    static const unsigned short n[DW2_SND_TABLES] = { 64, 64, 96, 96, 0, 0, 128, 128, 128, 128, 448, 448 };
    return n[k] ? n[k] : dw2_regions[r].briefing;
}

#endif
