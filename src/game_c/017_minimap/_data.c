/* Data of 017_minimap.c (Japan and US), drafted by tools/data_units.py: raw byte-exact definitions.
 * Pointer words are symbol references; replace the raw arrays with typed definitions
 * (BUILD_PLAN.md phase 1 step 3) and prove each change with tools/data_check.py --region jp|us. */
#include "region.h"
typedef unsigned int u_int;
typedef unsigned char u_char;


static u_int mini_map_data[8];
static u_int map_file_sec[36];
static u_char map_buff[57408];
static u_char group_buff[106080];
static u_char pgroup_buff[400];
static u_char player_buff[400];
static u_char player_buff_child[1664];
static u_char map_u_buff[6208];
static u_char map_u_buff4[7232];
static u_char unit_buff[67392];
static u_char compass[288];
static u_char m_a_env_on[320];
static u_char focus_buff[9984];
static u_char mm_data[80];

/* .data 32 B */
static u_int mini_map_data[8] = {
    0x43200000, 0x42a00000, 0x43ea0000, 0x41d80000,
    0x43c80000, 0x43480000, 0x42f00000, 0x41600000
};
/* .data 144 B */
static u_int map_file_sec[36] = {
#if DW2_REGION >= DW2_REGION_US
    0x0000e4cd, 0x00000007, 0x00000000, 0x00000000,
    0x0000e4d4, 0x00000007, 0x00000000, 0x00000000,
    0x0000e4db, 0x00000007, 0x00000000, 0x00000000,
    0x0000e4e2, 0x00000007, 0x00000000, 0x00000000,
    0x0000e4e9, 0x00000007, 0x00000000, 0x00000000,
    0x0000e4f0, 0x00000007, 0x00000000, 0x00000000,
    0x0000e4f7, 0x00000007, 0x00000000, 0x00000000,
    0x0000e4fe, 0x00000007, 0x00000000, 0x00000000,
    0x0000e505, 0x00000007
#else
    0x0000e5ca, 0x00000007, 0x00000000, 0x00000000,
    0x0000e5d1, 0x00000007, 0x00000000, 0x00000000,
    0x0000e5d8, 0x00000007, 0x00000000, 0x00000000,
    0x0000e5df, 0x00000007, 0x00000000, 0x00000000,
    0x0000e5e6, 0x00000007, 0x00000000, 0x00000000,
    0x0000e5ed, 0x00000007, 0x00000000, 0x00000000,
    0x0000e5f4, 0x00000007, 0x00000000, 0x00000000,
    0x0000e5fb, 0x00000007, 0x00000000, 0x00000000,
    0x0000e602, 0x00000007
#endif
};
/* .bss 57408 B, size from next symbol */
static u_char map_buff[57408];
/* .bss 106080 B, size from next symbol */
static u_char group_buff[106080];
/* .bss 400 B, size from next symbol */
static u_char pgroup_buff[400];
/* .bss 400 B, size from next symbol */
static u_char player_buff[400];
/* .bss 1664 B, size from next symbol */
static u_char player_buff_child[1664];
/* .bss 6208 B, size from next symbol */
static u_char map_u_buff[6208];
/* .bss 7232 B, size from next symbol */
static u_char map_u_buff4[7232];
/* .bss 67392 B, size from next symbol */
static u_char unit_buff[67392];
/* .bss 288 B, size from next symbol */
static u_char compass[288];
/* .bss 320 B, size from next symbol */
static u_char m_a_env_on[320];
/* .bss 9984 B, size from next symbol */
static u_char focus_buff[9984];
/* .bss 80 B, size from next symbol */
static u_char mm_data[80];
