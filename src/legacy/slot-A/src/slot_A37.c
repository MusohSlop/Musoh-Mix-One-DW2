typedef unsigned char u8;
typedef struct {int moving,time,stamp,unused;u8 *pattern;} Motor;
typedef struct {int head[4];unsigned int count;u8 reserved[10];u8 speed[2];int extra;Motor motor[2];} Pad;
extern Pad g_aPadInfo[];
extern void scePadSetActDirect(unsigned int,int,u8 *);
extern u8 maindata[],group_info[],group_def_data[];
extern u8 *unit_group;
void player_guard_change_hp(int delta){u8*p=unit_group+0xbc050;int i;for(i=7;i>=0;i--,p+=592){if(!p[28]){int hp=*(unsigned short*)(p+12)+delta;*(unsigned short*)(p+12)=hp;*(unsigned short*)(p+14)=hp;if((short)hp>*(short*)(p+16))*(unsigned short*)(p+12)=*(unsigned short*)(p+16);}}}
