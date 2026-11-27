/* region.h: which release a unit is built for.

   Japan (SLPM_620.05) is the default: with no define every unit builds exactly as before.
   tools/verify_all.py --region us passes -D DW2_REGION=1, --region eu -D DW2_REGION=2 (config/regions/<r>/region.json "define")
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
   a European change nests inside it as #if DW2_REGION >= DW2_REGION_EU ... #else (the US code) ... #endif. */
#ifndef DW2_REGION_H
#define DW2_REGION_H
#define DW2_REGION_JP 0
#define DW2_REGION_US 1
#define DW2_REGION_EU 2

#ifndef DW2_REGION
#define DW2_REGION DW2_REGION_JP
#endif
#if DW2_REGION != DW2_REGION_JP && DW2_REGION != DW2_REGION_US && DW2_REGION != DW2_REGION_EU
#error "unknown DW2_REGION (config/regions/<region>/region.json)"
#endif

#endif
