typedef unsigned char u8;
typedef struct Def { u8 pad[15]; u8 commander; u8 kind; } Def;
typedef struct Info { u8 pad[64]; int bonus; u8 pad2[8]; Def *def; } Info;
extern Info group_info[2][255];
void close_io_bonus(int side,int id){Info*q=&group_info[side][id];Info*p;int v;if(q->def->kind>=5)p=&group_info[side][q->def->commander];else p=q;v=p->bonus+100;p->bonus=v<99999?v:99999;}
