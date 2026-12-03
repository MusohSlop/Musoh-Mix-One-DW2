#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* PC: the cloth record's pointer words stay 4 bytes on x86-64 (offsets: slot_D298, 141_ClothObj.h) */
typedef unsigned int u32;typedef unsigned char u8;struct Record {DW2_REL32_IN(u8,0) dw2_p0;u8 pad[10];unsigned short id;};
class CClothData{u8 prefix[0x18];u32 first,second;u8 mid[0xc];DW2_REL32_IN(u8,0x2c) dw2_p2c;DW2_REL32_IN(u8,0x30) dw2_p30;DW2_REL32_IN(u8,0x34) dw2_p34;DW2_REL32_IN(u8,0x38) dw2_p38;DW2_REL32_IN(u8,0x3c) dw2_p3c;DW2_REL32_IN(Record,0x40) data;public:void SetTextureID(u32);};void CClothData::SetTextureID(u32 id){u32 i,n=first+second;for(i=0;i<n;++i)data[i].id=id;}
#else
typedef unsigned int u32;typedef unsigned char u8;struct Record {u8 pad[14];unsigned short id;};
class CClothData{u8 prefix[0x18];u32 first,second;u8 mid[0x20];Record*data;public:void SetTextureID(u32);};void CClothData::SetTextureID(u32 id){u32 i,n=first+second;for(i=0;i<n;++i)data[i].id=id;}
#endif
