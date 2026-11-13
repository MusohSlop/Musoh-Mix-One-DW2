/* briefing.c: set_j_bu (0x2a5af0): subordinate unit labels of the selected corps. From legacy slot_E247,
 * imported by wave6/big2 without changes (first unit). */
typedef struct {int handles[50],used[50];} FontSlots;
extern void KWindowSetCentering(int);
extern void KWindowPos(int,int);
extern void KWindowSize(int,int);
extern void KWindowMojiSize(int);
extern int KPuts(const char *);
static inline int reserve_font(FontSlots *slots) {
    int i,result=-1;
    for(i=0;i<50;++i)if(!slots->used[i]) {result=i;slots->used[i]=1;break;}
    return result;
}
static inline int set_font(FontSlots *slots,const char *text,const short *rect,int center) {
    int x=rect[0],y=rect[1],width=rect[2],height=rect[3];
    int index;
    int *handle;
    if(!*text)return -1;
    index=reserve_font(slots);
    if(index<0)return -1;
    KWindowSetCentering(center);
    KWindowPos(x,y);
    KWindowSize(width,height);
    KWindowMojiSize(height);
    handle=&slots->handles[index];
    *handle=KPuts(text);
    return index;
}

extern void g_kWindowCol(int,int);
static __inline__ int set_font_col(FontSlots *slots,const char *text,const short *rect,int center) {
    g_kWindowCol(rect[4],rect[5]);
    return set_font(slots,text,rect,center);
}

typedef struct {char pad[600];int unit;char tail[52];} Corps;
typedef struct {Corps corps[2][12];} MainData;
typedef struct {char pad[10];unsigned char name;char pad2[3];unsigned char troops,unused,type;} UnitData;
typedef struct {char pad[38];unsigned char troops;char pad2[19];unsigned char leader;char pad3[17];UnitData *data;} Unit;
typedef struct {char pad[16064];FontSlots fonts;char pad2[9672];int active;char pad3[140];int selected[2];char pad4[8];int name_count[2];} Briefing;
extern Briefing *brbuf;
extern MainData maindata;
extern Unit group_info[2][255];
extern const char *chara_name[];
extern short bf_j_xy[15][6];
extern void KWindowPutType(int);
extern int check_on_game(int,int);
static inline Unit *get_group(int side,int index){return (Unit*)((char*)group_info+(side*sizeof(group_info[0])+index*sizeof(Unit)));}
static inline int find_leader(int side,int unit) {
 int i,leader=12;
 for(i=0;i<12;i++)if(check_on_game(side,i)>0 && maindata.corps[side][i].unit==unit){leader=i;break;}
 return leader;
}
static inline int troop_count(int side,int index,int active) {
 int unit=maindata.corps[side][index].unit,result,i,leader;
 if(!active)result=get_group(side,unit)->data->troops;else result=get_group(side,unit)->troops;
 leader=12;
 for(i=0;i<12;i++)if(check_on_game(side,i)>0 && maindata.corps[side][i].unit==unit){leader=i;break;}
 for(i=0;i<255;i++) {
  if(i==unit)continue;
  if(!active){if(get_group(side,i)->leader==leader)result+=get_group(side,i)->data->troops;}
  else {if(get_group(side,i)->leader==leader)result+=get_group(side,i)->troops;}
 }
 return result;
}
int set_j_bu(int side) {
 int leader,unit=maindata.corps[side][brbuf->selected[side]].unit;
 int i,count;
 leader=12;
 for(i=0;i<12;i++)if(check_on_game(side,i)>0 && maindata.corps[side][i].unit==unit){leader=i;break;}
 KWindowPutType(2);count=0;
 for(i=0;i<255;i++) {
  Unit *entry;
  if(i==unit)continue;
  entry=get_group(side,i);
  if(!brbuf->active){if(!entry->data->troops)continue;}
  else if(!entry->troops)continue;
  if(entry->data->type>4)continue;
  if(entry->leader==leader) {
   set_font_col(&brbuf->fonts,chara_name[entry->data->name],bf_j_xy[7+count++],1);
  }
 }
 KWindowPutType(0);
 brbuf->name_count[side]=count;
 return troop_count(side,brbuf->selected[side],brbuf->active);
}
