/* briefing.c: subordinate unit labels of the selected corps. */
typedef struct {int handles[50],used[50];} FontSlots;
typedef struct {
    short x, y, width, height;
    short main_color, frame_color;
} FontRect;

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
static inline int set_font(FontSlots *slots,const char *text,int x,int y,int width,int height,int center) {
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
static __inline__ int set_font_col(FontSlots *slots,const char *text,const FontRect *rect,int center) {
    g_kWindowCol(rect->main_color,rect->frame_color);
    return set_font(slots,text,rect->x,rect->y,rect->width,rect->height,center);
}

typedef struct {
    char prefix[0x258];
    int group;
    char tail[0x290 - 0x25c];
} General;

typedef struct { General general[2][12]; } MainData;

typedef struct {
    char prefix[0x0a];
    unsigned char character;
    char pad0b[0x0e - 0x0b];
    unsigned char soldiers, leader, category;
} GroupDefinition;

typedef struct {
    char prefix[0x26];
    unsigned char soldiers;
    char pad27[0x3a - 0x27];
    unsigned char leader;
    char pad3b[0x4c - 0x3b];
    GroupDefinition *definition;
} GroupInfo;

typedef struct {char pad[16064];FontSlots fonts;char pad2[9672];int active;char pad3[140];int selected[2];char pad4[8];int name_count[2];} Briefing;
extern Briefing *brbuf;
extern MainData maindata;
extern GroupInfo group_info[2][255];
extern const char *chara_name[];
extern FontRect bf_j_xy[15];
extern void KWindowPutType(int);
extern int check_on_game(int,int);
static inline GroupInfo *get_group(int side,int index){char *entry=(char*)group_info+index*(int)sizeof(GroupInfo); return (GroupInfo*)(entry+side*(int)sizeof(group_info[0]));}
static inline int find_leader(int side,int unit) {
 int i,leader=12;
 for(i=0;i<12;i++)if(check_on_game(side,i)>0 && maindata.general[side][i].group==unit){leader=i;break;}
 return leader;
}
static inline int troop_count(int side,int index,int active) {
 int unit=maindata.general[side][index].group,result,i,leader;
 if(!active)result=get_group(side,unit)->definition->soldiers;else result=get_group(side,unit)->soldiers;
 leader=12;
 for(i=0;i<12;i++)if(check_on_game(side,i)>0 && maindata.general[side][i].group==unit){leader=i;break;}
 for(i=0;i<255;i++) {
  if(i==unit)continue;
  if(!active){if(get_group(side,i)->leader==leader)result+=get_group(side,i)->definition->soldiers;}
  else {if(get_group(side,i)->leader==leader)result+=get_group(side,i)->soldiers;}
 }
 return result;
}
int set_j_bu(int side) {
 int leader,unit=maindata.general[side][brbuf->selected[side]].group;
 int i,count;
 leader=12;
 for(i=0;i<12;i++)if(check_on_game(side,i)>0 && maindata.general[side][i].group==unit){leader=i;break;}
 KWindowPutType(2);count=0;
 for(i=0;i<255;i++) {
  GroupInfo *entry;
  if(i==unit)continue;
  entry=get_group(side,i);
  if(!brbuf->active){if(!entry->definition->soldiers)continue;}
  else if(!entry->soldiers)continue;
  if(entry->definition->category>4)continue;
  if(entry->leader==leader) {
   int next_count=count+1;
   set_font_col(&brbuf->fonts,chara_name[entry->definition->character],&bf_j_xy[7+count],1);
   count=next_count;
  }
 }
 KWindowPutType(0);
 brbuf->name_count[side]=count;
 return troop_count(side,brbuf->selected[side],brbuf->active);
}
