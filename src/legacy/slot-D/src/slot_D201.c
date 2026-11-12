struct Algo197{unsigned char pad[14],envVolume,pad2[49];int bgmVolume;unsigned char tail[12];};
extern struct Algo197 algo_buff;
extern unsigned gGameMode;
extern int msCheckSeIdOnEnv(int,int);
extern void env_sound_set(int);
extern void msSeModifyIdEnv(int,int,int,int);
extern int NowBgmVolumGet(void),iGetBgmVolume(void),abs(int);
extern void kSndWrapBGMvolume(int);
void env_sound_for_unit_cnt(int count){
 int target,current;
 if(msCheckSeIdOnEnv(0,13)){
  if(gGameMode&0x3f2){
   target=algo_buff.envVolume-5;
   if(target<=0)env_sound_set(0);
   else{algo_buff.envVolume=target;msSeModifyIdEnv(0,algo_buff.envVolume,64,13);}
  }else{
   if(count<algo_buff.envVolume){target=algo_buff.envVolume-1;if(target<0)algo_buff.envVolume=0;algo_buff.envVolume=target;}
   else if(algo_buff.envVolume<count){if(++algo_buff.envVolume>127)algo_buff.envVolume=127;}
   msSeModifyIdEnv(0,algo_buff.envVolume,64,13);
  }
 }else{
  if(gGameMode&0x3f2)return;
  algo_buff.envVolume=0;env_sound_set(1);
 }
 if(gGameMode&0x3f2)return;
 {int base=NowBgmVolumGet()*5/4,minimum;
 if(base>32767)base=32767;
 target=base-base*count/100;minimum=base*3/5;if(target<=minimum)target=minimum;}
 current=iGetBgmVolume();
 if(abs(target-current)<=128)current=target;
 else if(current<target)current+=128;
 else if(target<current)current-=128;
 if(algo_buff.bgmVolume!=current){kSndWrapBGMvolume(current);algo_buff.bgmVolume=current;}
}
