#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the weather sheet, a sheet-list object (include/dw2_listobj.h): the list node's pointers named, its data 16-aligned at 0x20 on x86-64 */
typedef struct{char pad[8];void *dw2_p8[2];char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char dw2_pad10[0x1e6];unsigned short alpha;char pad2[92];float near_range,far_range;} Environment;
#else
typedef struct{char pad[502];unsigned short alpha;char pad2[92];float near_range,far_range;} Environment;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct{char pad[16017];unsigned char stage;} MainData;typedef struct{char pad[8]; void *dw2_p8[2]; char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad_10[494];unsigned short intensity;} Sheet;
#else
typedef struct{char pad[16017];unsigned char stage;} MainData;typedef struct{char pad[510];unsigned short intensity;} Sheet;
#endif
struct Thunder{char pad[24];float flash,volume;int duration,delay,unknown,type,frame;char pad2[12];};struct ThunderInfo{struct Thunder list[8];int idle,sound,thunder_sound;float timer;};
extern MainData maindata;extern Sheet*_psSheetObj;extern unsigned char _byStgEfctSEID;extern struct ThunderInfo _sThunderInfo;extern char gPlayerData[];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void*memset(void*,int,__SIZE_TYPE__);extern void set_sight_stage_range(float,float),incdec_light_cof(int,float*),msSeOnIdEnv(int,int,int,int,int),msSeModifyIdEnv(int,unsigned char,int,int),msSeOffIdEnv(int,int),_InitThunder(Environment*,struct Thunder*,int);extern int rand(void),g_GetWeatherType(void*);
#else
extern void*memset(void*,int,unsigned);extern void set_sight_stage_range(float,float),incdec_light_cof(int,float*),msSeOnIdEnv(int,int,int,int,int),msSeModifyIdEnv(int,unsigned char,int,int),msSeOffIdEnv(int,int),_InitThunder(Environment*,struct Thunder*,int);extern int rand(void),g_GetWeatherType(void*);
#endif
void _UpDateScuallEnv(Environment*env,float amount){float color[4];int volumes[8],i,max;struct Thunder*t;
memset(color,0,sizeof(color));env->alpha=(unsigned char)(amount*32.0f);set_sight_stage_range(env->near_range-(env->near_range-1500.0f)*amount,env->far_range-(env->far_range-2500.0f)*amount);color[0]=color[1]=color[2]=amount*-0.125f;incdec_light_cof(6,color);color[0]=color[1]=color[2]=amount*-0.75f;incdec_light_cof(8,color);
if(_byStgEfctSEID==255){if(maindata.stage==6){_byStgEfctSEID=6;msSeOnIdEnv(0,6,127,64,6);}}else if(maindata.stage==6)msSeModifyIdEnv(0,(unsigned char)(_psSheetObj->intensity*127/300),64,_byStgEfctSEID);
_sThunderInfo.idle=1;_sThunderInfo.timer+=2.0f;for(i=0,t=_sThunderInfo.list;i<8;i++,t++){volumes[i]=0;if(t->type!=255){if(t->frame>=t->delay+150){volumes[i]=(int)(t->volume*127.0f);t->volume-=0.0033333334140479565f;}if(volumes[i]<0)t->type=255;else{if(t->frame<24)_sThunderInfo.idle=0;if(t->frame==t->delay){if(_sThunderInfo.thunder_sound){msSeOffIdEnv(0,9);msSeOnIdEnv(0,9,127,64,9);}else{msSeOnIdEnv(0,9,127,64,9);_sThunderInfo.thunder_sound=1;}}if(t->duration>t->frame&&t->frame>=6){t->flash-=0.1111111119389534f;t->flash=t->flash>0.0f?t->flash:0.0f;}if(t->frame==9&&t->type==4&&(rand()&3)==0)_InitThunder(env,t,1);t->frame++;}}}
max=0;for(i=0;i<8;i++)if(max<volumes[i])max=volumes[i];if(max==0){if(_sThunderInfo.sound){msSeOffIdEnv(0,8);_sThunderInfo.sound=0;}}else if(_sThunderInfo.sound)msSeModifyIdEnv(0,(unsigned char)max,64,8);else{msSeOnIdEnv(0,8,127,64,8);_sThunderInfo.sound=1;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
if(_sThunderInfo.idle&&g_GetWeatherType(*(char**)(gPlayerData+(__SIZEOF_POINTER__ == 8 ? 40 : 36))+(__SIZEOF_POINTER__ == 8 ? 0x180 : 336))==3&&_sThunderInfo.timer>100.0f){float chance=800.0f;chance-=_sThunderInfo.timer;chance*=rand();chance*=0.0000000004656612873077392578125f;if(chance<2.0f)for(i=0,t=_sThunderInfo.list;i<8;i++,t++){if(t->type==255){_InitThunder(env,t,(rand()%9)==0);break;}}}
#else
if(_sThunderInfo.idle&&g_GetWeatherType(*(char**)(gPlayerData+36)+336)==3&&_sThunderInfo.timer>100.0f){float chance=800.0f;chance-=_sThunderInfo.timer;chance*=rand();chance*=0.0000000004656612873077392578125f;if(chance<2.0f)for(i=0,t=_sThunderInfo.list;i<8;i++,t++){if(t->type==255){_InitThunder(env,t,(rand()%9)==0);break;}}}
#endif
for(i=0,t=_sThunderInfo.list;i<8;i++,t++){if(t->type!=255&&t->duration>t->frame&&(t->type==1||t->type==3||t->type==4)&&t->flash>0.0f){int mask=15;if(t->type==4)mask=8;color[0]=color[1]=color[2]=t->flash*1.125f-0.125f;incdec_light_cof(mask,color);}}}
