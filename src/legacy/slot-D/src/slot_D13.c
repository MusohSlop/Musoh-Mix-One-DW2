extern void *Stg_brief_objp;
extern void *Briefing_objp;
extern void free(void *);
extern unsigned char _byStgEfctWindMode;
extern unsigned char *pAreaSeHead;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct EventData13 {
 unsigned char reserved0[928]; void *dw2_p3a0[20]; unsigned char dw2_reserved0_3f0[12]; void *dw2_p3fc[2]; unsigned char dw2_reserved0_404[4]; void *dw2_p408; unsigned char dw2_reserved0_40c[4]; void *dw2_p410; unsigned char dw2_reserved0_414[52]; void *dw2_p448[2]; unsigned char dw2_reserved0_450[4]; void *dw2_p454; unsigned char dw2_reserved0_458[4]; void *dw2_p45c; unsigned char dw2_reserved0_460[52]; void *dw2_p494[2]; unsigned char dw2_reserved0_49c[4]; void *dw2_p4a0; unsigned char dw2_reserved0_4a4[4]; void *dw2_p4a8; unsigned char dw2_reserved0_4ac[52]; void *dw2_p4e0[2]; unsigned char dw2_reserved0_4e8[4]; void *dw2_p4ec; unsigned char dw2_reserved0_4f0[4]; void *dw2_p4f4; unsigned char dw2_reserved0_4f8[52]; void *dw2_p52c[2]; unsigned char dw2_reserved0_534[4]; void *dw2_p538; unsigned char dw2_reserved0_53c[4]; void *dw2_p540; unsigned char dw2_reserved0_544[52]; void *dw2_p578[2]; unsigned char dw2_reserved0_580[4]; void *dw2_p584; unsigned char dw2_reserved0_588[4]; void *dw2_p58c; unsigned char dw2_reserved0_590[52]; void *dw2_p5c4[2]; unsigned char dw2_reserved0_5cc[4]; void *dw2_p5d0; unsigned char dw2_reserved0_5d4[4]; void *dw2_p5d8; unsigned char dw2_reserved0_5dc[216]; void *dw2_p6b4; unsigned char dw2_reserved0_6b8[16]; int field06c8;
 unsigned char reserved1[0x10]; int field06dc;
 unsigned char reserved2[0x14]; int field06f4;
 unsigned char reserved3[0]; void *dw2_p6f8[54]; void *dw2_p7d0; unsigned char dw2_reserved3_7d4[16]; int field07e4;
 unsigned char reserved4[8]; unsigned char field07f0[16];
};
#else
struct EventData13 {
 unsigned char reserved0[0x6c8]; int field06c8;
 unsigned char reserved1[0x10]; int field06dc;
 unsigned char reserved2[0x14]; int field06f4;
 unsigned char reserved3[0xec]; int field07e4;
 unsigned char reserved4[8]; unsigned char field07f0[16];
};
#endif
extern struct EventData13 _sMotEveData;
extern int _sCineMger[4];
struct FadeType { short id,flag; unsigned char reserved[28]; };
void release_briefing_stage(void){if(Stg_brief_objp)free(Stg_brief_objp);Stg_brief_objp=0;}
void release_briefing_object(void){if(Briefing_objp)free(Briefing_objp);Briefing_objp=0;}
void g_StopStgEfctWind(void){
 int i;_byStgEfctWindMode=0;
 if(pAreaSeHead)for(i=0;i<6400;i++)pAreaSeHead[i]&=127;
}
void g_ClearEventStack(void){_sMotEveData.field06c8=0;_sMotEveData.field06f4=0;}
void g_EventSetEndIf(void){_sMotEveData.field07e4--;_sMotEveData.field07f0[_sMotEveData.field07e4]=0;}
void g_EventStartCinemaScope(int size,int type){
 _sMotEveData.field06f4=1;_sCineMger[0]=type;_sCineMger[1]=1;_sCineMger[2]=size;_sCineMger[3]=size;
}
void g_EventSearchTypeFade(int id,struct FadeType *table){
 while(table->id!=id)table++;
 _sMotEveData.field06dc=table->flag!=0;
}
