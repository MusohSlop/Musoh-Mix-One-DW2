#ifndef DW2_062_EVEFCTT_H
#define DW2_062_EVEFCTT_H
/* evefctt.c (062_evefctt.c): event fire effects. Layouts from _ControlSheetFire (slot-E E409 draft). */
typedef unsigned int u128 __attribute__((mode(TI)));
typedef unsigned long long u64;
typedef unsigned short u16;
typedef union {u128 value;float element[4];} Vector;
typedef struct Sheet {
 char prefix[0x160];Vector position;
 char gap[0x70];float scaleX,scaleY;char gap2[0x14];
 u16 life,age,unknown200,unknown202,frame,first,frames,delay,tick;
} Sheet;
typedef struct Effect {
 char body[0x990];float texcoords[4][4];char pad[288];
 u16 alpha,timer,count,pad1;float scale;char pad2[68];
 int fade_time;char pad3[20];void (*exec)(),(*draw)();
} Effect;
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
