typedef struct MouthArchive {int header;int offsets[0];} MouthArchive;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct EventData37 {unsigned char pad0[928]; void *dw2_p3a0[20]; unsigned char dw2_pad0_3f0[12]; void *dw2_p3fc[2]; unsigned char dw2_pad0_404[4]; void *dw2_p408; unsigned char dw2_pad0_40c[4]; void *dw2_p410; unsigned char dw2_pad0_414[52]; void *dw2_p448[2]; unsigned char dw2_pad0_450[4]; void *dw2_p454; unsigned char dw2_pad0_458[4]; void *dw2_p45c; unsigned char dw2_pad0_460[52]; void *dw2_p494[2]; unsigned char dw2_pad0_49c[4]; void *dw2_p4a0; unsigned char dw2_pad0_4a4[4]; void *dw2_p4a8; unsigned char dw2_pad0_4ac[52]; void *dw2_p4e0[2]; unsigned char dw2_pad0_4e8[4]; void *dw2_p4ec; unsigned char dw2_pad0_4f0[4]; void *dw2_p4f4; unsigned char dw2_pad0_4f8[52]; void *dw2_p52c[2]; unsigned char dw2_pad0_534[4]; void *dw2_p538; unsigned char dw2_pad0_53c[4]; void *dw2_p540; unsigned char dw2_pad0_544[52]; void *dw2_p578[2]; unsigned char dw2_pad0_580[4]; void *dw2_p584; unsigned char dw2_pad0_588[4]; void *dw2_p58c; unsigned char dw2_pad0_590[52]; void *dw2_p5c4[2]; unsigned char dw2_pad0_5cc[4]; void *dw2_p5d0; unsigned char dw2_pad0_5d4[4]; void *dw2_p5d8; unsigned char dw2_pad0_5dc[216];unsigned char *mouth;int pos,active,id,speed;unsigned char pad1[48]; void *dw2_p6f8[53];MouthArchive *data;unsigned char tail[0]; void *dw2_p7d0; unsigned char dw2_tail_7d4[44];};
#else
struct EventData37 {unsigned char pad0[0x6b4];unsigned char *mouth;int pos,active,id,speed;unsigned char pad1[0x104];MouthArchive *data;unsigned char tail[48];};
#endif
extern struct EventData37 _sMotEveData;
void g_EventSetMakeMouth(unsigned char id,int baseindex,int index,int speed)
{
 unsigned char *archive=(unsigned char*)_sMotEveData.data;
 int *offsets=((MouthArchive*)archive)->offsets;
 int offset;
 offsets+=index<0?baseindex+196:index;
 offset=*offsets;
 archive+=offset;
 _sMotEveData.speed=speed>0?speed:6;
 _sMotEveData.active=1;
 _sMotEveData.mouth=archive;
 _sMotEveData.id=id;
 _sMotEveData.pos=0;
}
