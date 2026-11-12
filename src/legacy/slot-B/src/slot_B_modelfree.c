extern void free(void *);
extern void *pGobjHeapHead,*pFragBoxHead,*pFragPotHead,*pFragRockHead;
void FreeAllGobject(void){if(pGobjHeapHead)free(pGobjHeapHead);if(pFragBoxHead)free(pFragBoxHead);if(pFragPotHead)free(pFragPotHead);if(pFragRockHead)free(pFragRockHead);}
typedef struct ModelData {void *unknown[2];void *model;void *unknown1;void *texture;unsigned char unknown_tail[12];} ModelData;
void FreeModelData(ModelData *p){if(p->model)free(p->model);if(p->texture)free(p->texture);}
