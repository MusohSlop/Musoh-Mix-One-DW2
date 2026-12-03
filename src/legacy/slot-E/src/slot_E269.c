typedef struct {int minX,minZ,maxX,maxZ,height,x,y,z,angle;} Region;
typedef struct {int first[8];int count;Region regions[1];} RegionTable;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): 059_evefunc.h's MotEveData: its work pointer (common_work, 0x7d0) at 0x9c0 on x86-64, after the
   ship, catapult, cursor and event file pointers */
extern struct {char pad[320];float x,y,z;char gap[(__SIZEOF_POINTER__ == 8 ? 0x9c0 : 0x7d0) - 332];RegionTable *table;} _sMotEveData;
#else
extern struct {char pad[320];float x,y,z;char gap[1668];RegionTable *table;} _sMotEveData;
#endif
static inline float wrap(float v){if(v>3.14159265f)v-=6.2831853f;else if(v<=-3.14159265f)v+=6.2831853f;return v;}
void g_WinCamSetBaseDynamic(int id,const float *input,float *position,float *angle){
 int *table=(int *)_sMotEveData.table;int count,i;float v;
 id=table[id];table+=8;count=*table++;table+=id*9;
 for(i=id;i<count;i++,table+=9){
  if(input[0]<(float)table[0])continue;
  if((float)table[2]<input[0])continue;
  if(-(float)table[1]<input[2])continue;
  if(input[2]<-(float)table[3])continue;
  if(-((float)table[4])<input[1])continue;break;
 }
 position[0]=(float)table[5];position[1]=-(float)table[6];position[2]=-(float)table[7];
 v=-((float)table[8]*3.14159265f/180.0f);*angle=v;if(v>3.14159265f)v-=6.2831853f;else if(v<=-3.14159265f)v+=6.2831853f;*angle=v;
}
