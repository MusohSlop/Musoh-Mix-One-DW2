extern void *Stg_brief_objp;
extern void *Briefing_objp;
extern void free(void *);
extern unsigned char _byStgEfctWindMode;
extern unsigned char *pAreaSeHead;
struct EventData13 {
 unsigned char reserved0[0x6c8]; int field06c8;
 unsigned char reserved1[0x10]; int field06dc;
 unsigned char reserved2[0x14]; int field06f4;
 unsigned char reserved3[0xec]; int field07e4;
 unsigned char reserved4[8]; unsigned char field07f0[16];
};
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
