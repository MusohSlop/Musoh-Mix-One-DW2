int CheckSum(int mode,void *begin,void *end,unsigned short *sum_out,unsigned short *complement_out)
{
 unsigned short sum;int complement;
 unsigned short *limit=end;
 unsigned short *cursor=begin;
 if(begin>=end)return 0;
 sum=0;
 do{sum+=*cursor++;}while(cursor<limit);
 complement=(unsigned short)~sum;
 switch(mode){
 default:return 0;
 case 0:if(*sum_out==sum&&*complement_out==complement)return 1;return 0;
 case 1:*sum_out=sum;*complement_out=complement;return 1;
 }
}
