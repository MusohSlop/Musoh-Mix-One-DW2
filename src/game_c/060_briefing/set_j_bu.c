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
    int leader_group;
    char tail[0x290 - 0x25c];
} Army;

typedef struct { Army army[2][12]; } MainData;

typedef struct {
    char prefix[0x0a];
    unsigned char character;
    char pad0b[0x0e - 0x0b];
    unsigned char soldiers;
    char pad0f;
    unsigned char category;
} GroupDefinition;

typedef struct {
    char prefix[0x26];
    unsigned char soldiers;
    char pad27[0x3a - 0x27];
    unsigned char army_index;
    char pad3b[0x4c - 0x3b];
    GroupDefinition *definition;
} GroupInfo;

typedef struct {
    char pad0[0x3ec0];
    FontSlots fonts;
    char pad4050[0x6618 - 0x4050];
    int mode;
    char pad661c[0x66a8 - 0x661c];
    int selected_army[2];
    char pad66b0[0x66b8 - 0x66b0];
    int lines[2];
} Briefing;
extern Briefing *brbuf;
extern MainData maindata;
extern GroupInfo group_info[2][255];
extern const char *chara_name[256];
extern FontRect bf_j_xy[15];
extern void KWindowPutType(int);
extern int check_on_game(int,int);
static inline GroupInfo *get_group(int side, int index)
{
    char *entry = (char *)group_info + index * (int)sizeof(GroupInfo);

    return (GroupInfo *)(entry + side * (int)sizeof(group_info[0]));
}
static inline int selected_group(int side, int index)
{
    int side_offset = side * (int)sizeof(maindata.army[0]);
    int army_offset = index * (int)sizeof(Army);
    const Army *army = (const Army *)((const char *)&maindata + (army_offset + side_offset));

    return army->leader_group;
}
static inline int troop_count(int side,int index,int mode) {
 int unit = ((const Army *)((const char *)&maindata
                           + index * (int)sizeof(Army)
                           + side * (int)sizeof(maindata.army[0])))->leader_group;
 int result, i, army_index;
 if (!mode)
  result = ((GroupInfo *)((char *)&group_info + unit * (int)sizeof(GroupInfo)
                                             + side * (int)sizeof(group_info[0])))->definition->soldiers;
 else
  result = ((GroupInfo *)((char *)&group_info + unit * (int)sizeof(GroupInfo)
                                             + side * (int)sizeof(group_info[0])))->soldiers;
 army_index=12;
 for(i=0;i<12;i++)if(check_on_game(side,i)>0 && maindata.army[side][i].leader_group==unit){army_index=i;break;}
 for(i=0;i<255;i++) {
  if(i==unit)continue;
  if(!mode){if(get_group(side,i)->army_index==army_index)result+=get_group(side,i)->definition->soldiers;}
  else {if(get_group(side,i)->army_index==army_index)result+=get_group(side,i)->soldiers;}
 }
 return result;
}
int set_j_bu(int side) {
 int army_index,unit=selected_group(side,brbuf->selected_army[side]);
 int i,count;
 army_index=12;
 for (i = 0; i < 12; i++) {
  if (check_on_game(side, i) > 0 &&
      ((const Army *)((const char *)&maindata + i * (int)sizeof(Army)
                                              + side * (int)sizeof(maindata.army[0])))->leader_group == unit) {
   army_index = i;
   break;
  }
 }
 KWindowPutType(2);count=0;
 for(i=0;i<255;i++) {
  GroupInfo *entry;
  if(i==unit)continue;
  {
   const char *row_entry = (const char *)&group_info + i * (int)sizeof(GroupInfo);
   unsigned int row_offset = side * sizeof(group_info[0]);
   entry = (GroupInfo *)(row_offset + (unsigned int)row_entry);
  }
  if(!brbuf->mode){if(!entry->definition->soldiers)continue;}
  else if(!entry->soldiers)continue;
  if(entry->definition->category>4)continue;
  if(entry->army_index==army_index) {
   int next_count=count+1;
   set_font_col(&brbuf->fonts,chara_name[entry->definition->character],&bf_j_xy[7+count],1);
   count=next_count;
  }
 }
 KWindowPutType(0);
 {
  Briefing *buf = brbuf;
  buf->lines[side] = count;
  return troop_count(side, buf->selected_army[side], buf->mode);
 }
}
