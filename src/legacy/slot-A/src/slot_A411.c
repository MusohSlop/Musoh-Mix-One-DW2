#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
typedef unsigned char u8;
typedef struct Def { u8 pad[15]; u8 commander; } Def;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Info { u8 pad[58]; u8 army; u8 pad2[17]; DW2_REL32(Def) def; } Info; extern u8 group_info[];
#else
typedef struct Info { u8 pad[58]; u8 army; u8 pad2[17]; Def *def; } Info; extern u8 group_info[];
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
int get_army_id(int side,int id){Info*p=(Info*)(group_info+(id*80+side*20400));int r;if(DW2_REL(p->def)->commander==id)r=p->army;else r=get_army_id(side,DW2_REL(p->def)->commander);return r;}
#else
int get_army_id(int side,int id){Info*p=(Info*)(group_info+(id*80+side*20400));int r;if(p->def->commander==id)r=p->army;else r=get_army_id(side,p->def->commander);return r;}
#endif
