typedef struct Player{short id;unsigned char a,b;int exp,value,pad;unsigned long long data[4];}Player;
typedef struct Status{unsigned char pad[0x17b0];Player player[42];}Status;
typedef struct Main{unsigned char pad[0x3dd4];int a,b,id,score,unused,exp;unsigned char pad2[20];int field0,value,field1,pad3;unsigned long long data[4];unsigned char pad4[4];unsigned char flags[4];unsigned char pad5[0x5b];unsigned char byte;}Main;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern Main maindata;extern Status gstatus;extern void*memcpy(void*,const void*,__SIZE_TYPE__);extern void mem_lev_up(int),set_general_name_id(int);
#else
extern Main maindata;extern Status gstatus;extern void*memcpy(void*,const void*,unsigned int);extern void mem_lev_up(int),set_general_name_id(int);
#endif
void init_start_player_data(int id){int i,a,b,pid,exp,value;unsigned char*flags;maindata.score=0;pid=gstatus.player[id].id;a=gstatus.player[id].a;b=gstatus.player[id].b;exp=gstatus.player[id].exp;value=gstatus.player[id].value;maindata.id=pid;maindata.a=a;maindata.b=b;maindata.value=value;memcpy(maindata.data,gstatus.player[id].data,32);maindata.exp=exp;maindata.unused=0;maindata.field0=0;maindata.field1=0;mem_lev_up(exp);set_general_name_id(maindata.exp);maindata.byte=0;flags=maindata.flags+3;for(i=3;i>=0;i--,flags--)*flags=0;}
