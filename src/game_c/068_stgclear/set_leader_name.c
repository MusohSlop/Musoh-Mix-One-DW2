typedef struct {char pad[30752];char font[400];char pad2[9132];int count[2],corps[2][12],handles[2][12],slots[2][12],types[2][12];} StageClear;
typedef struct {char pad[600];int leader;char tail[52];} Corps;
typedef struct {Corps corps[2][12];} MainData;
typedef struct {char pad[10];unsigned char name;} Character;
typedef struct {char pad[76];Character *character;} GroupInfo;
extern StageClear *cl0buf;
extern MainData maindata;
extern GroupInfo group_info[2][255];
extern char *chara_name[];
extern short cl0_leader_xy[2][2];
extern void g_clear_font_moji(void*,int),KWindowPutType(int),g_kWindowCol(int,int);
extern int g_set_font_moji(void*,char*,int,int,int,int,int);
void set_leader_name(int side) {
 int i,slot;
 if((unsigned)side>1)return;
 for(i=0;i<12;i++)if(cl0buf->handles[side][i]>=0){g_clear_font_moji(cl0buf->font,cl0buf->handles[side][i]);cl0buf->handles[side][i]=-1;}
 KWindowPutType(2);
 for(i=0;i<cl0buf->count[side];i++) {
  slot=cl0buf->slots[side][i];
  if(slot>=0) {
   switch(cl0buf->types[side][i]) {
   case 0:g_kWindowCol(7,7);goto draw_name;
   case 1:case 2:case 3:cl0buf->handles[side][slot]=-1;break;
   case 4:case 5:g_kWindowCol(15,15);
   draw_name:
    cl0buf->handles[side][slot]=g_set_font_moji(cl0buf->font,chara_name[group_info[side][maindata.corps[side][cl0buf->corps[side][i]].leader].character->name],cl0_leader_xy[side][0],cl0_leader_xy[side][1]+slot*24,66,22,1);
    break;
   }
  }
 }
 KWindowPutType(0);
}
