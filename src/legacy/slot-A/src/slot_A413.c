#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
typedef unsigned char u8;
typedef struct Def { u8 pad[15]; u8 commander; u8 kind; } Def;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Info { u8 pad[64]; int bonus; u8 pad2[8]; DW2_REL32(Def) def; } Info;
#else
typedef struct Info { u8 pad[64]; int bonus; u8 pad2[8]; Def *def; } Info;
#endif
extern Info group_info[2][255];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
void close_io_bonus(int side,int id){Info*q=&group_info[side][id];Info*p;int v;if(DW2_REL(q->def)->kind>=5)p=&group_info[side][DW2_REL(q->def)->commander];else p=q;v=p->bonus+100;p->bonus=v<99999?v:99999;}
#else
void close_io_bonus(int side,int id){Info*q=&group_info[side][id];Info*p;int v;if(q->def->kind>=5)p=&group_info[side][q->def->commander];else p=q;v=p->bonus+100;p->bonus=v<99999?v:99999;}
#endif
