typedef unsigned char u8;
typedef struct Def { u8 pad[15]; u8 commander; } Def;
typedef struct Info { u8 pad[58]; u8 army; u8 pad2[17]; Def *def; } Info; extern u8 group_info[];
int get_army_id(int side,int id){Info*p=(Info*)(group_info+(id*80+side*20400));int r;if(p->def->commander==id)r=p->army;else r=get_army_id(side,p->def->commander);return r;}
