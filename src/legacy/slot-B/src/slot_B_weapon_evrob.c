typedef struct { unsigned char pad[16]; unsigned char second, first; } WeaponFields;
typedef struct { unsigned char pad[0x260]; WeaponFields weapon; } WeaponObject;
extern WeaponObject *EvrobLiveID[50];

static __inline__ unsigned int clamp_weapon_id(unsigned int value,unsigned int count){return value<count?value:count-1;}
void set_weapon_evrob(unsigned char index,unsigned char first,unsigned char second){WeaponObject*object=EvrobLiveID[index];if(object){int x=clamp_weapon_id(first,32);int y=clamp_weapon_id(second,32);WeaponFields*weapon=&object->weapon;weapon->first=x;weapon->second=y;}}
