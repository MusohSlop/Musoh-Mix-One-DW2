typedef struct {int minX,minZ,maxX,maxZ,height,x,y,z,angle;} Region;
typedef struct {int first[8];int count;Region regions[1];} RegionTable;
extern struct {char pad[320];float x,y,z;char gap[1668];RegionTable *table;} _sMotEveData;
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
