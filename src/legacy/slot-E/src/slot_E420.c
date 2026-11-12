typedef struct MouthArchive {int header;int offsets[0];} MouthArchive;
struct EventData37 {unsigned char pad0[0x6b4];unsigned char *mouth;int pos,active,id,speed;unsigned char pad1[0x104];MouthArchive *data;unsigned char tail[48];};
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
