#include "region.h"
#if DW2_REGION >= DW2_REGION_US
#if DW2_REGION >= DW2_REGION_EU
#define KC_WIN 0x48de0
#else
#define KC_WIN 0x271e0
#endif
typedef struct WindowPrint {unsigned char unknown[KC_WIN];int put_mode;} WindowPrint;
extern WindowPrint kc;
extern void KWindowCentering(char *),KPutsVIFGTCopy(int,int,void *);
extern int KPutsMain(char *,int,int,int);
int KPuts3(void *dest,char *text){int result;KWindowCentering(text);kc.put_mode=2;result=KPutsMain(text,0,128,0);kc.put_mode=1;KPutsVIFGTCopy(result,0,dest);return result;}
#else
typedef struct WindowPrint {unsigned char unknown[0x12de0];int put_type,put_mode,centering,cursor_x,cursor_y;unsigned char unknown1[0x10];int offset_x,offset_y;unsigned char unknown2[0x20];int x,y;} WindowPrint;
extern WindowPrint kc;
extern volatile int gResV_div;
extern void KWindowCentering(char *),KPutsVIFGTCopy(int,int,void *);
extern int KPutsMain(char *,int,int);
static inline void move_window(int x,int y){kc.x=x;kc.y=y/gResV_div;kc.cursor_x=0;kc.cursor_y=0;kc.offset_x=0;kc.offset_y=0;}
/* FAKEMATCH: volatile gResV_div is inferred from two loads, without independent volatile-semantics evidence. */
int KPuts2(char *text,int limit){move_window(kc.x,kc.y*gResV_div);KWindowCentering(text);return KPutsMain(text,0,limit);}
int KPuts3(void *dest,char *text){int result;KWindowCentering(text);kc.put_type=2;kc.put_mode=2;result=KPutsMain(text,0,256);kc.put_type=0;kc.put_mode=1;KPutsVIFGTCopy(result,0,dest);return result;}
#endif
