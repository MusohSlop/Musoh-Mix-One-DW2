extern int msSeIdTable[3];
int msCheckSeIdOnEnv(int index,unsigned char channel)
{
 if(channel<32){
  if(msSeIdTable[index]&(1<<channel))return 1;
 }
 return 0;
}
