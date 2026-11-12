typedef struct {char pad[16];short active,unused[2],flags;char pad2[56];float fog,previous,step;void *object,*other;void (*exec)();} FogStage;
extern FogStage *g_pFogStage;
extern void UnlinkFogStage(void),init_sight_stage_range(void),set_sight_stage_range(float,float);
extern FogStage *getList(int);
extern void get_fog_param(float*,float*),ExecFogStageParam(void);
extern void *GetFogObject(int,int,int);
void InitFogStage(void) {
    float params[3];FogStage *fog=g_pFogStage;
    if(fog) {UnlinkFogStage();return;}
    fog=getList(4);
    if(fog) {
        fog->object=0;fog->other=0;fog->flags=0;g_pFogStage=fog;
        get_fog_param(&params[0],&params[1]);init_sight_stage_range();
        get_fog_param(&fog->fog,&params[2]);set_sight_stage_range(params[0],params[1]);
        fog->previous=fog->fog;fog->step=(fog->fog-1500.0f)/90.0f;
        {void *object=GetFogObject(-3200,21,768);fog->object=object;fog->exec=ExecFogStageParam;fog->active=1;}
    }
}
