typedef unsigned int u32;typedef unsigned char u8;struct Record {u8 pad[14];unsigned short id;};
class CClothData{u8 prefix[0x18];u32 first,second;u8 mid[0x20];Record*data;public:void SetTextureID(u32);};void CClothData::SetTextureID(u32 id){u32 i,n=first+second;for(i=0;i<n;++i)data[i].id=id;}
