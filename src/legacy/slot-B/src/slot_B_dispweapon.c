typedef struct WeaponModel {unsigned char data[32];} WeaponModel;
typedef struct WeaponRange {unsigned char data[64];} WeaponRange;
typedef struct WeaponSlot {WeaponRange*range;WeaponModel*model;int slot,id;} WeaponSlot;
typedef struct DisplayWeapons {unsigned char pad[0x1260];WeaponSlot first;unsigned char pad2[0xeb0];WeaponSlot second;} DisplayWeapons;
typedef struct WeaponUnit {unsigned char pad[0x29],type;} WeaponUnit;
extern WeaponModel gModelWeapon[25];
extern WeaponRange gWeaponRange[25];
extern DisplayWeapons*set_disp_model(WeaponUnit*);
extern void InitTraceData(void*,int);
DisplayWeapons*SetDispModelWeapon(WeaponUnit*unit,int first,int second){DisplayWeapons*p=set_disp_model(unit);if(!p)return 0;p->first.slot=32;if(first<25){p->first.model=&gModelWeapon[first];p->first.range=&gWeaponRange[first];p->first.id=first;}else{p->first.id=first<32?first:31;p->first.model=0;p->first.range=0;}p->second.slot=33;if(second<25){p->second.model=&gModelWeapon[second];p->second.range=&gWeaponRange[second];p->second.id=second;}else{p->second.id=second<32?second:31;p->second.model=0;p->second.range=0;}InitTraceData((unsigned char*)p+0x3b0,unit->type);InitTraceData((unsigned char*)p+0x1270,unit->type);return p;}
