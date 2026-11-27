#include "region.h"
extern void* sec_read(int,int);
extern unsigned long long load_tim(void*,int,int,int,int,int);
extern void free(void*);
extern unsigned long long sprt_tex0;
#if DW2_REGION == DW2_REGION_FR
#define MAINSPRT_SECTOR 0xeeaa          /* FR: li a0,0xeeaa */
#elif DW2_REGION == DW2_REGION_DE
#define MAINSPRT_SECTOR 0xedc2          /* DE: li a0,0xedc2 */
#elif DW2_REGION >= DW2_REGION_EU
#define MAINSPRT_SECTOR 0xdf7e          /* EU: li a0,0xdf7e */
#elif DW2_REGION >= DW2_REGION_US
#define MAINSPRT_SECTOR 0xe715          /* US: dli a0,0xe715 */
#else
#define MAINSPRT_SECTOR 0xe801
#endif
unsigned long long read_mainsprt(void){void* data=sec_read(MAINSPRT_SECTOR,50);sprt_tex0=load_tim(data,0,0,0,80,0);free(data);return sprt_tex0;}
