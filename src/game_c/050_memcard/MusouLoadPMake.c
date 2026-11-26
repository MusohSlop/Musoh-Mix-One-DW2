/* Migrated from legacy slot_E300 (docs/wf/migrate.py) for the US guards. SLUS_200.79 rewrites the
   function: mode 3/5 clear the first stage save's flag and mode 4 the second's, a new mode 6 keeps the
   card's flags when the game mode (maindata+0x3e94) is 7, and the stage saves (US 0x380270, two 0x12c10-byte
   halves, 046_situmes init_situation) get their own checksum. */
#include "region.h"
typedef struct Save106 {char prefix[0x1e94];int flags;char gap[0x100];unsigned short sum,complement;int tail;} Save106;
extern Save106 gstatus;
extern void *musou_loadp;
extern int get_flag_num(void);
#if DW2_REGION >= DW2_REGION_US
typedef struct PMakeStage {unsigned char pad[0x12c01];unsigned char saved;unsigned char tail[0xe];} PMakeStage;
typedef struct PMakeStages {PMakeStage stage[2];unsigned short sum,complement;} PMakeStages;
extern PMakeStages situ_stage_save;
/* maindata (021_frame.h FrameMainData) viewed with its int game mode at 0x3e94 (US 0x36cc84). */
typedef struct PMakeMainView {unsigned char pad[0x3e94];int mode;} PMakeMainView;
extern PMakeMainView maindata;
/* The stage-save checksum: WriteSum with a while loop (its entry test repeats the begin<end check). */
static __inline__ int WriteSumStages(int mode,void *begin,void *end,unsigned short *sum_out,unsigned short *complement_out)
{
 unsigned short sum,complement;
 unsigned short *limit=end;
 if(begin<end){
  unsigned short *cursor=begin;
  sum=0;
  while(cursor<limit)sum+=*cursor++;
  complement=~sum;
  switch(mode){case 0:if(*sum_out==sum&&*complement_out==complement)return 1;break;
  case 1:*sum_out=sum;*complement_out=complement;return 1;}
 }
 return 0;
}
#endif
static __inline__ int WriteSum(int mode,void *begin,void *end,unsigned short *sum_out,unsigned short *complement_out)
{
 unsigned short sum,complement;
 unsigned short *limit=end;
 if(begin<end){
  unsigned short *cursor=begin;
  sum=0;
  do{sum+=*cursor++;}while(cursor<limit);
  complement=~sum;
  switch(mode){case 0:if(*sum_out==sum&&*complement_out==complement)return 1;break;
  case 1:*sum_out=sum;*complement_out=complement;return 1;}
 }
 return 0;
}
#if DW2_REGION >= DW2_REGION_US
void MusouLoadPMake(unsigned int mode)
{
 Save106 *save=musou_loadp;
 PMakeStages *stages;
 unsigned short *sum,*complement;
 switch(mode) {
  case 2:gstatus.flags=get_flag_num()%4;__builtin_memcpy(musou_loadp,&gstatus,sizeof(gstatus));break;
  case 3:situ_stage_save.stage[0].saved=0;gstatus.flags=get_flag_num()%4;__builtin_memcpy(musou_loadp,&gstatus,sizeof(gstatus));break;
  case 5:situ_stage_save.stage[0].saved=0;gstatus.flags=get_flag_num()%4;__builtin_memcpy(musou_loadp,&gstatus,sizeof(gstatus));break;
  case 4:situ_stage_save.stage[1].saved=0;gstatus.flags=save->flags&3;__builtin_memcpy(musou_loadp,&gstatus,sizeof(gstatus));break;
  case 6:
   if(maindata.mode==7)gstatus.flags=save->flags&3;
   else gstatus.flags=get_flag_num()%4;
   __builtin_memcpy(musou_loadp,&gstatus,sizeof(gstatus));break;
 }
 sum=&save->sum;complement=&save->complement;
 WriteSum(1,(unsigned short*)save,sum,sum,complement);
 stages=&situ_stage_save;
 WriteSumStages(1,stages,&stages->sum,&stages->sum,&stages->complement);
}
#else
void MusouLoadPMake(unsigned int mode)
{
 Save106 *save=musou_loadp;
 unsigned short *sum,*complement;
 switch(mode) {
  case 2:case 3:case 5:gstatus.flags=get_flag_num()%4;__builtin_memcpy(musou_loadp,&gstatus,sizeof(gstatus));break;
  case 4:gstatus.flags=save->flags&3;__builtin_memcpy(save,&gstatus,sizeof(gstatus));break;
 }
 sum=&save->sum;complement=&save->complement;
 WriteSum(1,(unsigned short*)save,sum,sum,complement);
}
#endif
