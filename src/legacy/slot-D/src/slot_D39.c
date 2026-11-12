struct Fog38 {unsigned char pad[0x5c];void *children[2];void(*func)(void*);};
extern struct Fog38 *g_pFogStage;
extern void ExecFogStageParam(void*),UnlinkList(void*),init_sight_stage_range(void);
void UnlinkFogStage(void){struct Fog38 *p=g_pFogStage;if(p){if(p->func==ExecFogStageParam){int i=1;void **child=p->children+1;for(;i>=0;i--,child--){if(*child)UnlinkList(*child);}UnlinkList(p);}g_pFogStage=0;}init_sight_stage_range();}
