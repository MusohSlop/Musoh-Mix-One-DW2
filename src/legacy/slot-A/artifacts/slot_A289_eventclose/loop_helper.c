struct EventData27 {unsigned char pad[0x7c8];void *data[2];unsigned char tail[48];};
extern struct EventData27 _sMotEveData;
extern void free(void *);
static __inline__ void CloseMessages(struct EventData27*e){int i;void **p=e->data;for(i=1;i>=0;i--,p++){if(*p){free(*p);*p=0;}}}
void g_CloseEventMessageData(void){CloseMessages(&_sMotEveData);}
