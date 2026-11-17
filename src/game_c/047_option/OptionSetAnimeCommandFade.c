typedef struct Command98 {int unused,id,x,y,width,height;unsigned short type,special;} Command98;
typedef struct Row98 {Command98 command;Command98 items[7];} Row98;
typedef struct Menu98 {Command98 title;Row98 rows[8];} Menu98;
extern Menu98 ost[8];
extern int gstatus[253][8];
typedef struct Message98 {int active,style,packet;int animation[20];struct Message98 *next;} Message98;
typedef struct List98 {int flags;Message98 *head;} List98;
typedef struct Option98 {char pad[0x38db4];unsigned int text;char gap[0x134];List98 list[173];Message98 pool[754];} Option98;
extern Option98 *ocp;
extern void OCommandMsgSetAnime(int,int,int,int,int,int,int),KPutsFade(unsigned int,int,int);
static __inline__ int Selected(int menu,unsigned int row,Command98 *command)
{
 int eligible;unsigned int type;
 if(menu>=8||row>=8)return 0;
 eligible=0;
 type=command->type;
 switch(type){case 2:case 3:case 4:eligible=1;break;}
 if(eligible)return gstatus[menu][row];
 return 0;
}
static __inline__ void ClearMessages(void)
{
 Message98 *message=&ocp->pool[96];List98 *list=&ocp->list[96];int i;
 list->flags=0;list->head=0;
 for(i=17;i>=0;i--,message++){message->active=0;message->style=0;message->next=0;}
}
void OptionSetAnimeCommandFade(int frame,int type,int menu,int selected)
{
 Menu98 *data;Command98 *command;Row98 *rowdata;unsigned int row,item;int selection;
 if(menu>=8)return;
 data=&ost[menu];
 OCommandMsgSetAnime(frame,data->title.id+97,type,selected,0,0,0);
 for(row=0;row<8&&(command=&data->rows[row].command)->id!=76;row++) {
  OCommandMsgSetAnime(frame,command->id+97,type,selected,0,0,0);
  selection=Selected(menu,row,command);
  rowdata=&data->rows[row];
  for(item=0;item<7;item++) {
   command=&rowdata->items[item];
   switch((unsigned int)command->type) {
   case 1:if(selection==item)OCommandMsgSetAnime(frame,command->id+97,type,selected,0,0,0);break;
   case 2:case 3:case 4:case 5:case 6:case 7:case 8:case 9:
    OCommandMsgSetAnime(frame,command->type+4,type,0,0,0,0);break;
   case 10:
    if(ocp->text<256)KPutsFade(ocp->text,type==1,16);
    OCommandMsgSetAnime(frame,command->type+4,type,0,0,0,0);break;
   }
  }
 }
 ClearMessages();
}
