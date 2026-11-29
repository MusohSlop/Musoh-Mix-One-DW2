/* Data of 057_movie.c (all five regions), drafted by tools/data_regions.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region R. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


#if DW2_REGION >= DW2_REGION_EU
extern u_int sMovieInfo[36];
#else
extern u_int sMovieInfo[34];
#endif
static u_int movie_abortfunc[1];
static u_int movie_appfunc[1];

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
/* .sdata 4 B */
static u_int movie_abortfunc[1] = {
    0
};
/* .sdata 4 B */
static u_int movie_appfunc[1] = {
    0
};
