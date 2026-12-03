typedef struct WaterEnvironment{float u,v,rate;}WaterEnvironment;
typedef struct WaterChannel{unsigned reserved[3];float u,v,currentU,currentV,rate;}WaterChannel;
typedef struct WaterRecord{unsigned reserved[2];unsigned short vertices,reserved2;float frame,phase;unsigned pointers;unsigned objects;unsigned objectCount;}WaterRecord;
typedef struct WaterData{int count;WaterChannel channel[3];WaterRecord records[1];}WaterData;
extern WaterData*Stg_wtrp;extern WaterEnvironment water_env[8][3];extern void init_object_packet(void*,int,void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"
/* PC (native plan Step 9, 64-bit): the stage's water keeps the file's offsets, all from Stg_wtrp: a record's
   pointers (its {uv, count} pairs) and objects, and each pair's uv; their readers add the base
   (renew_water_anim, draw_water_object_one; include/dw2_fileptr.h) */
typedef char dw2_size_WaterRecord[sizeof(WaterRecord) == 32 ? 1 : -1];
typedef char dw2_size_WaterChannel[sizeof(WaterChannel) == 32 ? 1 : -1];
void init_water_object(int stage,void*context){WaterData*water=Stg_wtrp;WaterChannel*channel;WaterEnvironment*env;WaterRecord*record;int i,count;if(!water)return;count=water->count;channel=water->channel;env=water_env[stage];for(i=2;i>=0;i--,channel++,env++){
channel->u=env->u;
channel->v=env->v;
channel->rate=env->rate;
channel->currentU=0;
channel->currentV=0;
}record=(WaterRecord*)channel;for(i=0;i<count*3;i++,record++){if(record->objectCount){record->frame=0;record->phase=0;init_object_packet(DW2_FILE_PTR(void,Stg_wtrp,record->objects),(unsigned char)record->objectCount,context);}}}
#else
void init_water_object(int stage,void*context){WaterData*water=Stg_wtrp;WaterChannel*channel;WaterEnvironment*env;WaterRecord*record;int i,count;if(!water)return;count=water->count;channel=water->channel;env=water_env[stage];for(i=2;i>=0;i--,channel++,env++){
channel->u=env->u;
channel->v=env->v;
channel->rate=env->rate;
channel->currentU=0;
channel->currentV=0;
}record=(WaterRecord*)channel;for(i=0;i<count*3;i++,record++){if(record->objectCount){unsigned*p=(unsigned*)(record->pointers+(unsigned)Stg_wtrp);int k=record->vertices;while(k){*p+=(unsigned)Stg_wtrp;p+=2;k--;}record->pointers+=(unsigned)Stg_wtrp;record->objects+=(unsigned)Stg_wtrp;record->frame=0;record->phase=0;init_object_packet((void*)record->objects,(unsigned char)record->objectCount,context);}}}
#endif
