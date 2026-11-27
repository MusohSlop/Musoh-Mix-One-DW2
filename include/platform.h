/* platform.h: which machine a unit is built for (PC port, docs/pc_port/BUILD_PLAN.md phase 2).

   The PS2 build is the default: with no define every unit builds exactly as before. The PC build
   passes -D DW2_PLATFORM=1. Game code tests only these names, never _WIN32 or a compiler macro:

       #include "platform.h"
       #if DW2_PLATFORM == DW2_PLATFORM_PC
           ... PC only ...
       #else
           ... exactly the PS2 source ...
       #endif

   A guard holds the PS2 text unchanged in its PS2 branch, so the PS2 bytes cannot move. */
#ifndef DW2_PLATFORM_H
#define DW2_PLATFORM_H
#define DW2_PLATFORM_PS2 0
#define DW2_PLATFORM_PC 1

#ifndef DW2_PLATFORM
#define DW2_PLATFORM DW2_PLATFORM_PS2
#endif
#if DW2_PLATFORM != DW2_PLATFORM_PS2 && DW2_PLATFORM != DW2_PLATFORM_PC
#error "unknown DW2_PLATFORM"
#endif
#endif
