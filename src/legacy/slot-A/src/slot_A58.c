typedef unsigned char u8;
typedef unsigned int u128 __attribute__((mode(TI)));
extern unsigned long long pad_data;
extern unsigned int gGameMode;
extern int Wides[3],Now_x,Now_y;
extern u8 Brief_stgenv[96];
extern void AngMovOfView(float),MoveOfView(float),SetView(void);
extern void msSeOn(int,int,int,int,int);
extern u128*sceVif1PkReserve(void*,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the same reference, through sceVif1PkRef, so the renderer can take it (port/src/render_pk.c) */
extern void sceVif1PkRef(void*,void*,unsigned int,unsigned int,unsigned int,unsigned int);
void renew_zbuffer_mini(void*packet){sceVif1PkRef(packet,Brief_stgenv,6,0,0,0);}
#else
void renew_zbuffer_mini(void*packet){union Packet{u128 whole;unsigned int words[4];};union Packet*p=(union Packet*)sceVif1PkReserve(packet,4);p->whole=(u128){0};p->words[0]=0x30000006;p->words[1]=(unsigned int)Brief_stgenv;}
#endif
void inc_character(int n){int width=Wides[n];Now_x+=width;if(Now_x>640-Wides[0]){Now_x=0;Now_y+=width/2;}}
void IncreaseSpecialPower(u8*p,int increment){int value=*(short*)(p+18),maximum=*(short*)(p+16);if(value<maximum){value=value+increment<maximum?value+increment:maximum;*(short*)(p+18)=value;if(!(gGameMode&0xe0)&&p[23]==0&&*(short*)(p+18)==maximum)msSeOn(0,31,127,64,60);}}
void ChangeHP(u8*p,int increment){int maximum=*(short*)(p+16);*(unsigned short*)(p+14)=*(unsigned short*)(p+12);increment+=*(short*)(p+12);if(increment<maximum)maximum=increment;*(short*)(p+12)=maximum;if(p[23]==0&&(gGameMode&8)){*(short*)(p+12)=*(short*)(p+12)>0?*(short*)(p+12):1;}else *(short*)(p+12)=*(short*)(p+12)>=0?*(short*)(p+12):0;}
