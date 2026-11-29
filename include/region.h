/* region.h: which release a unit is built for.

   Japan (SLPM_620.05) is the default: with no define every unit builds exactly as before.
   tools/verify_all.py --region us passes -D DW2_REGION=1, --region eu -D DW2_REGION=2, fr 3, de 4 (config/regions/<r>/region.json "define")
   to every preprocessed unit. The releases form a chain (Japan, then the US, then Europe, which was
   made from the US build), so a source that changed in a later release guards it as a chain:

       #include "region.h"
       #if DW2_REGION >= DW2_REGION_US
           ... as in SLUS_200.79 ...
       #else
           ... as in SLPM_620.05 ...
       #endif

   A guard holds only what the region executable itself shows (its code and data); the Japanese
   side stays byte for byte the source that matches Japan. Europe (SLES_500.57) takes the US side of every US guard;
   a European change nests inside it as #if DW2_REGION >= DW2_REGION_EU ... #else (the US code) ... #endif.
   France (SLES_500.58, DW2_REGION=3) and Germany (SLES_500.59, DW2_REGION=4) were both made from the European
   build, so they take the EU side of every guard. A French or German change nests inside the EU side; the two
   are siblings, so test them with == and keep the European code as the last branch:
       #if DW2_REGION == DW2_REGION_FR ... #elif DW2_REGION == DW2_REGION_DE ... #elif DW2_REGION >= DW2_REGION_EU
       ... (Europe) #elif DW2_REGION >= DW2_REGION_US ... (US) #else ... (Japan) #endif
   A change both made the same way may use >= DW2_REGION_FR. */
#ifndef DW2_REGION_H
#define DW2_REGION_H
#define DW2_REGION_JP 0
#define DW2_REGION_US 1
#define DW2_REGION_EU 2
#define DW2_REGION_FR 3
#define DW2_REGION_DE 4

#ifndef DW2_REGION
#define DW2_REGION DW2_REGION_JP
#endif
#if DW2_REGION < DW2_REGION_JP || DW2_REGION > DW2_REGION_DE
#error "unknown DW2_REGION (config/regions/<region>/region.json)"
#endif

/* DW2_PAL: this build runs 50 ticks a second, with its timers, speeds and steps rescaled from the US game's 60.
   On the PS2 that is Europe, France and Germany, so there `#if DW2_PAL` is `#if DW2_REGION >= DW2_REGION_EU`.
   A conditional that only rescales time tests DW2_PAL; one about the release's content (text, disc sectors, the
   512-line screen, file formats) tests DW2_REGION.

   The PC port runs every release on the US game's 60 ticks (docs/pc_port/BUILD_PLAN.md, "Every release"): the
   release supplies its text, sound, pictures and screen layout, the times are the US game's. So a PC build has
   DW2_PAL 0 whatever its release (the PC build passes -D DW2_PLATFORM=1; pc_link.py --pal gives -D DW2_PAL=1, the
   release as it ran on the PS2, to compare). tools/pc_port/pal_guards.py and pal_residue.py list what separates
   the releases and what a 60-tick European build still has of its own; config/pal_data.json names the data
   tables that are the US tables rescaled. */
#ifndef DW2_PAL
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#define DW2_PAL 0
#elif DW2_REGION >= DW2_REGION_EU
#define DW2_PAL 1
#else
#define DW2_PAL 0
#endif
#endif

/* Europe runs at 50 Hz on the PAL screen. For a European value that is the US value rescaled:
     DW2_FRAMES(n)  a 60 Hz frame count n as Europe stores it, n * 5 / 6 in integer arithmetic (constant n
                    folds; a variable n compiles to a multiply by 5 and a divide by 6);
     PAL_SCALE(x)   a per-frame speed or step x as Europe stores it, x * 1.2f folded in single precision
                    (14.0f * 1.2f is 16.8f's 0x41866667).
   Both are plain n and x in Japan and the US, so one expression serves every region. Use them only where the
   European executable shows the rescaled value: not every timer or step changed (some keep the US count, some
   were rounded by hand). A unit's own #ifndef PAL_SCALE copy is the same definition. */
#if DW2_PAL
#define DW2_FRAMES(n) ((n) * 5 / 6)
#define PAL_SCALE(x) ((x) * 1.2f)
#else
#define DW2_FRAMES(n) (n)
#define PAL_SCALE(x) (x)
#endif

/* A CD sector number as the European build stores it, n, for France and Germany: their discs hold the same files
   further on, at Europe's sector + 0xf2c (SLES_500.58) and + 0xe44 (SLES_500.59). Plain n everywhere else, so it
   only belongs inside the EU side of a guard, around a value the French and German executables show shifted. */
#if DW2_REGION == DW2_REGION_FR
#define DW2_SECTOR(n) ((n) + 0xf2c)
#elif DW2_REGION == DW2_REGION_DE
#define DW2_SECTOR(n) ((n) + 0xe44)
#else
#define DW2_SECTOR(n) (n)
#endif

#endif
