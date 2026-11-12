extern unsigned char part_convP[];
int check_conv_id(int id){return ((void **)part_convP)[id]!=0;}
typedef struct EffectList {unsigned char unknown[0x1fc];unsigned short age;} EffectList;
extern void UnlinkList(void *);
void set_LensFlare(EffectList *p){if(p->age<2)p->age++;else UnlinkList(p);}
void set_markpoint(EffectList *p){if(p->age<2)p->age++;else UnlinkList(p);}
typedef struct HorseRider {unsigned char unknown[0x16];unsigned char dismounted;unsigned char unknown1[0x39];unsigned char horse_info[1];} HorseRider;
extern void GetOffHorse(void *);
void dismount_horse(HorseRider *p){p->dismounted=1;GetOffHorse(p->horse_info);}
