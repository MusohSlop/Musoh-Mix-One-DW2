extern void free(void *);
extern void *pGobjHeapHead,*pFragBoxHead,*pFragPotHead,*pFragRockHead;
void FreeAllGobject(void){if(pGobjHeapHead)free(pGobjHeapHead);if(pFragBoxHead)free(pFragBoxHead);if(pFragPotHead)free(pFragPotHead);if(pFragRockHead)free(pFragRockHead);}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct ModelData {unsigned int unknown[2];void *model;int unknown1;void *texture;unsigned char unknown_tail[12];} ModelData;   /* (the texture word pair, then the model and parts pointers at 0x08 and 0x18 on x86-64: init_motion_data2's Model) */
#else
typedef struct ModelData {void *unknown[2];void *model;void *unknown1;void *texture;unsigned char unknown_tail[12];} ModelData;
#endif
void FreeModelData(ModelData *p){if(p->model)free(p->model);if(p->texture)free(p->texture);}
