extern volatile struct {
 int state,pending,retries,command,result,port,slot,type,free,formatted,handle;
 unsigned char gap[0x30];void *work;unsigned char tail[0x38];
} Mc2Data;
extern int Mc2GetMcType(void);
int Mc2GetMcResult(void)
{
 switch(Mc2GetMcType()){
 case 1:case 3:return -11;
 case 0:case 2:return Mc2Data.result;
 }
 return Mc2Data.result;
}
