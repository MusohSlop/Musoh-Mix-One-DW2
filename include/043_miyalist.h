#ifndef DW2_043_MIYALIST_H
#define DW2_043_MIYALIST_H
/* Shared types for /home/asuzuki/act3/sc/miyalist.c (object list management / draw dispatch) */
#include "ee_macros.h"
typedef unsigned long long u64;
typedef struct ListVector {float v[4];} ListVector __attribute__((aligned(16)));
typedef struct ListMatrix {float m[4][4];} ListMatrix __attribute__((aligned(16)));
/* sheet / effect / light objects: 0x260+ bytes, draw callback at 0x264 */
typedef struct Effect {
 unsigned short active;unsigned char pad2[6];struct Effect *next;
 unsigned char pad0c[0x154];ListVector position;
 unsigned char pad170[0xec];float depth;unsigned char pad260[4];
 void (*draw)(struct Effect*,int);
} Effect;
typedef struct EvrobObj {
 unsigned short active;unsigned char pad2[6];struct EvrobObj *next;
 unsigned char pad0c[0x278];void (*draw)(struct EvrobObj*);
} EvrobObj;
typedef struct Vu1PartObj {
 unsigned short active;unsigned char pad2[6];struct Vu1PartObj *next;
 unsigned char pad0c[0xb50];void (*draw)(struct Vu1PartObj*,int);
} Vu1PartObj;
typedef struct ListPacket {unsigned char data[32];} ListPacket;
extern Effect *TopOfSheetObj,*TopOfEffectObj,*TopOfEffLightObj;
extern Vu1PartObj *TopOfVu1PartObj;
extern EvrobObj *TopOfEvrobObj;
extern Effect *ZsortEffectObj[800];
extern ListPacket gVif1Packet[2];
extern u64 gDither[2];
extern unsigned char WaitVU[],DtheRegOFF[];
extern u64 EndOfPacket[];
extern ListVector ViewRotForEffect;
extern ListMatrix ViewRotMatForEffLight;
extern ListMatrix GsWSMATRIX;
extern void sceVif1PkRef(ListPacket*,void*,int,int,int,int);
extern void GetViewRot(ListVector*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern float sheetRotTransPers(int*,ListMatrix*,ListVector*);   /* as defined: it returns a float the callers ignore */
#else
extern void sheetRotTransPers(int*,ListMatrix*,ListVector*);
#endif

extern inline void Zsort(Effect **list,int first,int last)
{
 int i,j;Effect *x,*t;
 x=list[(first+last)/2];i=first;j=last;
 for(;;){
  while(list[i]->depth<x->depth)i++;
  while(x->depth<list[j]->depth)j--;
  if(i>=j)break;
  t=list[i];list[i]=list[j];list[j]=t;i++;j--;
 }
 if(first<i-1)Zsort(list,first,i-1);
 if(j+1<last)Zsort(list,j+1,last);
}
#endif
