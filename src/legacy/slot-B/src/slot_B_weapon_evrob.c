typedef struct { unsigned char pad[16]; unsigned char second, first; } WeaponFields;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the event robot's parameters at 0x260, 0x2b0 on x86-64 (include/dw2_listobj.h) */
typedef struct { unsigned char pad[__SIZEOF_POINTER__ == 8 ? 0x2b0 : 0x260]; WeaponFields weapon; } WeaponObject;
#else
typedef struct { unsigned char pad[0x260]; WeaponFields weapon; } WeaponObject;
#endif
extern WeaponObject *EvrobLiveID[50];

static __inline__ unsigned int clamp_weapon_id(unsigned int value,unsigned int count){return value<count?value:count-1;}
void set_weapon_evrob(unsigned char index,unsigned char first,unsigned char second){WeaponObject*object=EvrobLiveID[index];if(object){int x=clamp_weapon_id(first,32);int y=clamp_weapon_id(second,32);WeaponFields*weapon=&object->weapon;weapon->first=x;weapon->second=y;}}
