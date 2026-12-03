#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct EventData27 {unsigned char pad[928]; void *dw2_p3a0[20]; unsigned char dw2_pad_3f0[12]; void *dw2_p3fc[2]; unsigned char dw2_pad_404[4]; void *dw2_p408; unsigned char dw2_pad_40c[4]; void *dw2_p410; unsigned char dw2_pad_414[52]; void *dw2_p448[2]; unsigned char dw2_pad_450[4]; void *dw2_p454; unsigned char dw2_pad_458[4]; void *dw2_p45c; unsigned char dw2_pad_460[52]; void *dw2_p494[2]; unsigned char dw2_pad_49c[4]; void *dw2_p4a0; unsigned char dw2_pad_4a4[4]; void *dw2_p4a8; unsigned char dw2_pad_4ac[52]; void *dw2_p4e0[2]; unsigned char dw2_pad_4e8[4]; void *dw2_p4ec; unsigned char dw2_pad_4f0[4]; void *dw2_p4f4; unsigned char dw2_pad_4f8[52]; void *dw2_p52c[2]; unsigned char dw2_pad_534[4]; void *dw2_p538; unsigned char dw2_pad_53c[4]; void *dw2_p540; unsigned char dw2_pad_544[52]; void *dw2_p578[2]; unsigned char dw2_pad_580[4]; void *dw2_p584; unsigned char dw2_pad_588[4]; void *dw2_p58c; unsigned char dw2_pad_590[52]; void *dw2_p5c4[2]; unsigned char dw2_pad_5cc[4]; void *dw2_p5d0; unsigned char dw2_pad_5d4[4]; void *dw2_p5d8; unsigned char dw2_pad_5dc[216]; void *dw2_p6b4; unsigned char dw2_pad_6b8[64]; void *dw2_p6f8[52];void *data[2];unsigned char tail[0]; void *dw2_p7d0; unsigned char dw2_tail_7d4[44];};
#else
struct EventData27 {unsigned char pad[0x7c8];void *data[2];unsigned char tail[48];};
#endif
extern struct EventData27 _sMotEveData;
extern void free(void *);
static __inline__ void CloseMessages(struct EventData27*e){int i;void **p=e->data;for(i=1;i>=0;i--,p++){if(*p){free(*p);*p=0;}}}
void g_CloseEventMessageData(void){CloseMessages(&_sMotEveData);}
