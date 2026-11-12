typedef struct Save106 {char prefix[0x1e94];int flags;char gap[0x100];unsigned short sum,complement;int tail;} Save106;
extern Save106 gstatus;
extern void *musou_loadp;
extern int get_flag_num(void);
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
