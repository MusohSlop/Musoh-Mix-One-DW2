extern volatile struct {
 int state,pending,retries,command,result,port,slot,type,free,formatted,handle;
 unsigned char gap[0x30];void *work;unsigned char tail[0x38];
} Mc2Data;
extern int sceMcSync(int,int*,int*);
int Mc2Sync(void)
{
 int result=sceMcSync(1,(int*)&Mc2Data.command,(int*)&Mc2Data.result);
 if(!Mc2Data.pending){if(result==1)Mc2Data.pending=result;}
 return result;
}
