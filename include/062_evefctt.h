#ifndef DW2_062_EVEFCTT_H
#define DW2_062_EVEFCTT_H
/* evefctt.c (062_evefctt.c): event fire effects. Layouts from _ControlSheetFire (slot-E E409 draft). */
typedef unsigned int u128 __attribute__((mode(TI)));
typedef unsigned long long u64;
typedef unsigned short u16;
typedef union {u128 value;float element[4];} Vector;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Sheet {
 char prefix[8]; void *dw2_p8[2]; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_prefix_10[336];Vector position;
 char gap[0x70];float scaleX,scaleY;char gap2[0x14];
 u16 life,age,unknown200,unknown202,frame,first,frames,delay,tick;
} Sheet;
#else
typedef struct Sheet {
 char prefix[0x160];Vector position;
 char gap[0x70];float scaleX,scaleY;char gap2[0x14];
 u16 life,age,unknown200,unknown202,frame,first,frames,delay,tick;
} Sheet;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a vu1-part-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned
   at 0x20, the callbacks at 0xb68/0xb70 on x86-64 */
typedef struct Effect {
 char body[0x8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
 char dw2_body10[0x980];float texcoords[4][4];char pad[288];
 u16 alpha,timer,count,pad1;float scale;char pad2[68];
 int fade_time;char pad3[20];void (*exec)(),(*draw)();
} Effect;
#else
typedef struct Effect {
 char body[0x990];float texcoords[4][4];char pad[288];
 u16 alpha,timer,count,pad1;float scale;char pad2[68];
 int fade_time;char pad3[20];void (*exec)(),(*draw)();
} Effect;
#endif
extern int g_bEventNow;
extern Vector *_pfPos[2];
extern u64 PART_YEL;
extern void UnlinkList(Sheet*),Setsheet_objST(Sheet*);
extern int rand(void);
extern Effect *getList(int);
extern void set_vu1_part_obj(Effect*,Vector*,u64,int,int);
extern void SetBlurLen(Effect*,float),set_vu1_part_data(Effect*,Vector*,float,float);
extern void _ControlPtclFireChipDown(),draw_vu1_part();

#endif
