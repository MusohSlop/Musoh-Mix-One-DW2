#define OC_REGION_ONLY
#include "047_option.h"
#if DW2_REGION >= DW2_REGION_EU
#define OC_ROW_PITCH 32   /* menu row pitch (PAL screen) */
#else
#define OC_ROW_PITCH 28
#endif
typedef unsigned int u32;
typedef struct {int unused,id,x,y,width,height;unsigned short type,special;} Command;
typedef struct {Command main,sub[7];} Row;
typedef struct {Command title;Row rows[8];} Menu;
extern Menu ost[8];
typedef struct {char prefix[OC_OFS(0x38d74)];int frame,previous,menu,next;u32 row;int history[15];u32 state;int timer;} Option;
extern Option *ocp;
extern void OptionSetAnimeCommandFade(int,int,int,int),OCommandMsgSetAnime(int,int,int,int,int,int,int),OCommandMsgOnOff(int,int,int,int,int);
static inline int OldId(int menu,u32 row){int id;if(menu>=8||row>=8)return 97;if(menu==0)id=ost[0].rows[row].main.id;else id=ost[menu].title.id;return id+97;}
static inline int NewId(int menu,int oldmenu,u32 row){int id;if(menu>=8||row>=8)return 97;if(menu==0)id=ost[oldmenu].title.id;else id=ost[menu].title.id;return id+97;}
static inline Command *GetCommand(Menu *menu,int row){int offset=row*sizeof(Row)+sizeof(Command);return (Command *)((char *)menu+offset);}
static inline void MoveOld(int frame,int menu,u32 row){Menu *data;if(menu>=8||row>=8)return;data=&ost[menu];if(menu){int id=data->title.id;OCommandMsgSetAnime(frame,id+97,3,16,20,48,(id-1)*OC_ROW_PITCH+80);}else{Command *command=GetCommand(data,row);int id=command->id;if(id!=76)OCommandMsgSetAnime(frame,id+97,4,48,row*OC_ROW_PITCH+80,16,20);}}
int OptionCommandChenger(int frame){
 int changed=0,id;
 switch(ocp->state){
 case 0:
  if(ocp->previous==ocp->next)break;
  id=OldId(ocp->menu,ocp->row);
  OptionSetAnimeCommandFade(frame,1,ocp->menu,id);
  MoveOld(frame,ocp->menu,ocp->row);
  ocp->history[ocp->menu]=ocp->row;ocp->timer=OC_FR(16);ocp->state++;changed=1;break;
 case 1:
  if(!ocp->timer){
   OCommandMsgOnOff(frame,ocp->menu,ocp->row,0,1);
   id=NewId(ocp->next,ocp->menu,ocp->row);
   OCommandMsgOnOff(frame,ocp->next,ocp->history[ocp->next],1,0);
   OptionSetAnimeCommandFade(frame,2,ocp->next,id);
   ocp->menu=ocp->next;ocp->row=ocp->history[ocp->menu];ocp->timer=OC_FR(16);ocp->state++;
  }else ocp->timer--;
  changed=1;break;
 case 2:
  if(!ocp->timer){ocp->state=0;ocp->previous=ocp->menu;}else ocp->timer--;
  changed=1;break;
 }
 return changed;
}
