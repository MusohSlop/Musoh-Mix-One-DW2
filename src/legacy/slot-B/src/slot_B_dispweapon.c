#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a model is 0x30 bytes on x86-64 (024_ddinit.h's Model) */
typedef struct WeaponModel {unsigned char data[__SIZEOF_POINTER__ == 8 ? 48 : 32];} WeaponModel;
#else
typedef struct WeaponModel {unsigned char data[32];} WeaponModel;
#endif
typedef struct WeaponRange {unsigned char data[64];} WeaponRange;
typedef struct WeaponSlot {WeaponRange*range;WeaponModel*model;int slot,id;} WeaponSlot;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct DisplayWeapons { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char pad[8]; void *dw2_p8[6]; unsigned char dw2_pad_20[16]; char dw2_a30[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad_30[896]; char dw2_a3b0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char dw2_pad_3b0[3760];WeaponSlot first;char dw2_a1270[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); unsigned char pad2[0xeb0];WeaponSlot second;} DisplayWeapons;
#else
typedef struct DisplayWeapons {unsigned char pad[0x1260];WeaponSlot first;unsigned char pad2[0xeb0];WeaponSlot second;} DisplayWeapons;
#endif
typedef struct WeaponUnit {unsigned char pad[0x29],type;} WeaponUnit;
extern WeaponModel gModelWeapon[25];
extern WeaponRange gWeaponRange[25];
extern DisplayWeapons*set_disp_model(WeaponUnit*);
extern void InitTraceData(void*,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the two weapon loci (TraceData) sit 16-aligned at 0x3d0 and 0x12a0 (slot_B_initbuffer.c's view) */
DisplayWeapons*SetDispModelWeapon(WeaponUnit*unit,int first,int second){DisplayWeapons*p=set_disp_model(unit);if(!p)return 0;p->first.slot=32;if(first<25){p->first.model=&gModelWeapon[first];p->first.range=&gWeaponRange[first];p->first.id=first;}else{p->first.id=first<32?first:31;p->first.model=0;p->first.range=0;}p->second.slot=33;if(second<25){p->second.model=&gModelWeapon[second];p->second.range=&gWeaponRange[second];p->second.id=second;}else{p->second.id=second<32?second:31;p->second.model=0;p->second.range=0;}InitTraceData((unsigned char*)p+(__SIZEOF_POINTER__ == 8 ? 0x3d0 : 0x3b0),unit->type);InitTraceData((unsigned char*)p+(__SIZEOF_POINTER__ == 8 ? 0x12a0 : 0x1270),unit->type);return p;}
#else
DisplayWeapons*SetDispModelWeapon(WeaponUnit*unit,int first,int second){DisplayWeapons*p=set_disp_model(unit);if(!p)return 0;p->first.slot=32;if(first<25){p->first.model=&gModelWeapon[first];p->first.range=&gWeaponRange[first];p->first.id=first;}else{p->first.id=first<32?first:31;p->first.model=0;p->first.range=0;}p->second.slot=33;if(second<25){p->second.model=&gModelWeapon[second];p->second.range=&gWeaponRange[second];p->second.id=second;}else{p->second.id=second<32?second:31;p->second.model=0;p->second.range=0;}InitTraceData((unsigned char*)p+0x3b0,unit->type);InitTraceData((unsigned char*)p+0x1270,unit->type);return p;}
#endif
