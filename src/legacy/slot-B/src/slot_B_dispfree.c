extern void free(void *);
typedef struct DispData {void *unknown[3];void *data;void *texture[2];} DispData;
void FreeDispData(DispData *p){int i;void **texture;if(p->data)free(p->data);texture=p->texture;for(i=1;i>=0;i--,texture++)if(*texture)free(*texture);}
