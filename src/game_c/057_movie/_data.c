/* Data of 057_movie.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (x86-64): tables that hold pointers are typed (tools/pc_port/data64.py) */
struct dw2_row_sMovieInfo { char *w0; u_int w1; };
#endif


#if DW2_REGION >= DW2_REGION_EU
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern struct dw2_row_sMovieInfo sMovieInfo[18];
#else
extern u_int sMovieInfo[36];
#endif
#else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern struct dw2_row_sMovieInfo sMovieInfo[17];
#else
extern u_int sMovieInfo[34];
#endif
#endif
static u_int movie_abortfunc[1];
static u_int movie_appfunc[1];

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if DW2_REGION >= DW2_REGION_EU
/* .data 144 B */
struct dw2_row_sMovieInfo sMovieInfo[18] = {
    "\\MOVIE\\KOEILOGO.PSS;1", 0x00000000, "\\MOVIE\\PALLOGO.PSS;1", 0x00000000,
    "\\MOVIE\\OMEGA.PSS;1", 0x00000000, "\\MOVIE\\OPENING.PSS;1", 0x00000000,
    "\\MOVIE\\TITLE.PSS;1", 0x00000000, "\\MOVIE\\ENDING.PSS;1", 0x00000000,
    "\\MOVIE\\STAFF.PSS;1", 0x00000000, "\\MOVIE\\ADDMOV01.PSS;1", 0x00000000,
    "\\MOVIE\\ADDMOV02.PSS;1", 0x00000000, "\\MOVIE\\ADDMOV03.PSS;1", 0x00000000,
    "\\MOVIE\\ADDMOV04.PSS;1", 0x00000000, "\\MOVIE\\ADDMOV05.PSS;1", 0x00000000,
    "\\MOVIE\\ADDMOV06.PSS;1", 0x00000000, "\\MOVIE\\ADDMOV07.PSS;1", 0x00000000,
    "\\MOVIE\\ADDMOV08.PSS;1", 0x00000000, "\\MOVIE\\ADDMOV09.PSS;1", 0x00000000,
    "\\MOVIE\\ADDMOV10.PSS;1", 0x00000000, "\\MOVIE\\ADDMOV11.PSS;1"
#else
/* .data 136 B */
struct dw2_row_sMovieInfo sMovieInfo[17] = {
    "\\MOVIE\\KOEILOGO.PSS;1", 0x00000000, "\\MOVIE\\OMEGA.PSS;1", 0x00000000,
    "\\MOVIE\\OPENING.PSS;1", 0x00000000, "\\MOVIE\\TITLE.PSS;1", 0x00000000,
    "\\MOVIE\\ENDING.PSS;1", 0x00000000, "\\MOVIE\\STAFF.PSS;1", 0x00000000,
    "\\MOVIE\\ADDMOV01.PSS;1", 0x00000000, "\\MOVIE\\ADDMOV02.PSS;1", 0x00000000,
    "\\MOVIE\\ADDMOV03.PSS;1", 0x00000000, "\\MOVIE\\ADDMOV04.PSS;1", 0x00000000,
    "\\MOVIE\\ADDMOV05.PSS;1", 0x00000000, "\\MOVIE\\ADDMOV06.PSS;1", 0x00000000,
    "\\MOVIE\\ADDMOV07.PSS;1", 0x00000000, "\\MOVIE\\ADDMOV08.PSS;1", 0x00000000,
    "\\MOVIE\\ADDMOV09.PSS;1", 0x00000000, "\\MOVIE\\ADDMOV10.PSS;1", 0x00000000,
    "\\MOVIE\\ADDMOV11.PSS;1"
#endif
};
#else
#if DW2_REGION >= DW2_REGION_EU
/* .data 144 B */
u_int sMovieInfo[36] = {
    (u_int)"\\MOVIE\\KOEILOGO.PSS;1", 0x00000000, (u_int)"\\MOVIE\\PALLOGO.PSS;1", 0x00000000,
    (u_int)"\\MOVIE\\OMEGA.PSS;1", 0x00000000, (u_int)"\\MOVIE\\OPENING.PSS;1", 0x00000000,
    (u_int)"\\MOVIE\\TITLE.PSS;1", 0x00000000, (u_int)"\\MOVIE\\ENDING.PSS;1", 0x00000000,
    (u_int)"\\MOVIE\\STAFF.PSS;1", 0x00000000, (u_int)"\\MOVIE\\ADDMOV01.PSS;1", 0x00000000,
    (u_int)"\\MOVIE\\ADDMOV02.PSS;1", 0x00000000, (u_int)"\\MOVIE\\ADDMOV03.PSS;1", 0x00000000,
    (u_int)"\\MOVIE\\ADDMOV04.PSS;1", 0x00000000, (u_int)"\\MOVIE\\ADDMOV05.PSS;1", 0x00000000,
    (u_int)"\\MOVIE\\ADDMOV06.PSS;1", 0x00000000, (u_int)"\\MOVIE\\ADDMOV07.PSS;1", 0x00000000,
    (u_int)"\\MOVIE\\ADDMOV08.PSS;1", 0x00000000, (u_int)"\\MOVIE\\ADDMOV09.PSS;1", 0x00000000,
    (u_int)"\\MOVIE\\ADDMOV10.PSS;1", 0x00000000, (u_int)"\\MOVIE\\ADDMOV11.PSS;1"
#else
/* .data 136 B */
u_int sMovieInfo[34] = {
    (u_int)"\\MOVIE\\KOEILOGO.PSS;1", 0x00000000, (u_int)"\\MOVIE\\OMEGA.PSS;1", 0x00000000,
    (u_int)"\\MOVIE\\OPENING.PSS;1", 0x00000000, (u_int)"\\MOVIE\\TITLE.PSS;1", 0x00000000,
    (u_int)"\\MOVIE\\ENDING.PSS;1", 0x00000000, (u_int)"\\MOVIE\\STAFF.PSS;1", 0x00000000,
    (u_int)"\\MOVIE\\ADDMOV01.PSS;1", 0x00000000, (u_int)"\\MOVIE\\ADDMOV02.PSS;1", 0x00000000,
    (u_int)"\\MOVIE\\ADDMOV03.PSS;1", 0x00000000, (u_int)"\\MOVIE\\ADDMOV04.PSS;1", 0x00000000,
    (u_int)"\\MOVIE\\ADDMOV05.PSS;1", 0x00000000, (u_int)"\\MOVIE\\ADDMOV06.PSS;1", 0x00000000,
    (u_int)"\\MOVIE\\ADDMOV07.PSS;1", 0x00000000, (u_int)"\\MOVIE\\ADDMOV08.PSS;1", 0x00000000,
    (u_int)"\\MOVIE\\ADDMOV09.PSS;1", 0x00000000, (u_int)"\\MOVIE\\ADDMOV10.PSS;1", 0x00000000,
    (u_int)"\\MOVIE\\ADDMOV11.PSS;1"
#endif
};
#endif
/* .sdata 4 B */
static u_int movie_abortfunc[1] = {
    0
};
/* .sdata 4 B */
static u_int movie_appfunc[1] = {
    0
};
