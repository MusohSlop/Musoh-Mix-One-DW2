extern unsigned char part_convP[];
int check_conv_id(int id){return ((void **)part_convP)[id]!=0;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): an effect-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned
   at 0x20 on x86-64 */
typedef struct EffectList {unsigned char unknown[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char dw2_unknown10[0x1ec];unsigned short age;} EffectList;
#else
typedef struct EffectList {unsigned char unknown[0x1fc];unsigned short age;} EffectList;
#endif
extern void UnlinkList(void *);
void set_LensFlare(EffectList *p){if(p->age<2)p->age++;else UnlinkList(p);}
void set_markpoint(EffectList *p){if(p->age<2)p->age++;else UnlinkList(p);}
typedef struct HorseRider {unsigned char unknown[0x16];unsigned char dismounted;unsigned char unknown1[0x39];unsigned char horse_info[1];} HorseRider;
extern void GetOffHorse(void *);
void dismount_horse(HorseRider *p){p->dismounted=1;GetOffHorse(p->horse_info);}
