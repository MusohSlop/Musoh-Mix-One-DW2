#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a cont-list object (include/dw2_listobj.h): its list node's pointers named, its data 16-aligned at
   0x20, children and callback at 0x70/0x80 on x86-64 */
struct Fog38 {unsigned char pad[8];void *dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char dw2_pad10[0x4c];void *children[2];void(*func)(void*);};
#else
struct Fog38 {unsigned char pad[0x5c];void *children[2];void(*func)(void*);};
#endif
extern struct Fog38 *g_pFogStage;
extern void ExecFogStageParam(void*),UnlinkList(void*),init_sight_stage_range(void);
void UnlinkFogStage(void){struct Fog38 *p=g_pFogStage;if(p){if(p->func==ExecFogStageParam){int i=1;void **child=p->children+1;for(;i>=0;i--,child--){if(*child)UnlinkList(*child);}UnlinkList(p);}g_pFogStage=0;}init_sight_stage_range();}
