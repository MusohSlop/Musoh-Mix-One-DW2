typedef struct Range{unsigned char data[64];}Range;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a model is 0x30 bytes on x86-64 (024_ddinit.h's Model) */
typedef struct Model{unsigned char data[__SIZEOF_POINTER__ == 8 ? 48 : 32];}Model;
#else
typedef struct Model{unsigned char data[32];}Model;
#endif
typedef struct Weapon{void*range;Model*model;int bank,id;}Weapon;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Display{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char pad[8]; void *dw2_p8[6]; unsigned char dw2_pad_20[16]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad_30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad_3b0[3760];Weapon first;char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char pad2[0xeb0];Weapon second;}Display;
#else
typedef struct Display{unsigned char pad[0x1260];Weapon first;unsigned char pad2[0xeb0];Weapon second;}Display;
#endif
typedef struct Unit{unsigned char pad[0x26];unsigned char kind,pad2,weapon,color;}Unit;
extern Range gWeaponRange[25];extern Model gModelWeapon[25];extern Display*set_disp_model(Unit*);extern void InitTraceData(void*,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the two weapon loci (TraceData) sit 16-aligned at 0x3d0 and 0x12a0 (slot_B_initbuffer.c's view) */
Display*SetDispModel(Unit*u){Display*d=set_disp_model(u);int n;if(!d)return 0;n=u->weapon;switch(n){case 0:case 1:case 2:case 12:case 20:case 21:case 22:case 23:if(u->kind==22)n=1;d->first.model=&gModelWeapon[n];d->first.range=&gWeaponRange[n];d->first.bank=32;d->first.id=n;d->second.range=gWeaponRange[n].data+32;d->second.model=0;d->second.bank=32;d->second.id=31;break;case 3:case 5:case 14:case 15:d->first.model=0;d->first.id=31;d->first.range=0;d->second.model=&gModelWeapon[n];d->second.range=&gWeaponRange[n];d->second.bank=33;d->second.id=n;break;case 7:case 8:case 9:case 13:d->first.model=&gModelWeapon[n];d->first.range=&gWeaponRange[n];d->first.bank=32;d->first.id=n;d->second.model=&gModelWeapon[n];d->second.range=&gWeaponRange[n];d->second.bank=33;d->second.id=n;break;case 24:break;default:if(n<24){d->first.model=&gModelWeapon[n];d->first.range=&gWeaponRange[n];d->first.bank=32;d->first.id=n;}else{d->first.model=0;d->first.id=31;d->first.range=0;}d->second.model=0;d->second.id=31;d->second.range=0;break;}InitTraceData((unsigned char*)d+(__SIZEOF_POINTER__ == 8 ? 0x3d0 : 0x3b0),u->color);InitTraceData((unsigned char*)d+(__SIZEOF_POINTER__ == 8 ? 0x12a0 : 0x1270),u->color);return d;}
#else
Display*SetDispModel(Unit*u){Display*d=set_disp_model(u);int n;if(!d)return 0;n=u->weapon;switch(n){case 0:case 1:case 2:case 12:case 20:case 21:case 22:case 23:if(u->kind==22)n=1;d->first.model=&gModelWeapon[n];d->first.range=&gWeaponRange[n];d->first.bank=32;d->first.id=n;d->second.range=gWeaponRange[n].data+32;d->second.model=0;d->second.bank=32;d->second.id=31;break;case 3:case 5:case 14:case 15:d->first.model=0;d->first.id=31;d->first.range=0;d->second.model=&gModelWeapon[n];d->second.range=&gWeaponRange[n];d->second.bank=33;d->second.id=n;break;case 7:case 8:case 9:case 13:d->first.model=&gModelWeapon[n];d->first.range=&gWeaponRange[n];d->first.bank=32;d->first.id=n;d->second.model=&gModelWeapon[n];d->second.range=&gWeaponRange[n];d->second.bank=33;d->second.id=n;break;case 24:break;default:if(n<24){d->first.model=&gModelWeapon[n];d->first.range=&gWeaponRange[n];d->first.bank=32;d->first.id=n;}else{d->first.model=0;d->first.id=31;d->first.range=0;}d->second.model=0;d->second.id=31;d->second.range=0;break;}InitTraceData((unsigned char*)d+0x3b0,u->color);InitTraceData((unsigned char*)d+0x1270,u->color);return d;}
#endif
