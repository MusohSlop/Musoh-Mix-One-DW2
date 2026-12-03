#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
#define BRI_LAYOUT_ONLY
#include "060_briefing.h"
/* briefing.c: subordinate unit labels of the selected corps. */
typedef struct {int handles[50],used[50];} FontSlots;
typedef struct {
    short x, y, width, height;
    short main_color, frame_color;
#if DW2_REGION >= DW2_REGION_US
    short size, pitch;          /* US: KWindowMojiSize arguments */
#endif
} FontRect;

extern void KWindowSetCentering(int);
extern void KWindowPos(int,int);
extern void KWindowSize(int,int);
#if DW2_REGION >= DW2_REGION_US
extern void KWindowMojiSize(int size, int pitch);
#else
extern void KWindowMojiSize(int);
#endif
extern int KPuts(const char *);
static inline int reserve_font(FontSlots *slots) {
    int i,result=-1;
    for(i=0;i<50;++i)if(!slots->used[i]) {result=i;slots->used[i]=1;break;}
    return result;
}

#if DW2_REGION >= DW2_REGION_US
static inline int set_font(FontSlots *slots,const char *text,int x,int y,int width,int height,int size,int pitch,int center)
#else
static inline int set_font(FontSlots *slots,const char *text,int x,int y,int width,int height,int center)
#endif
 {
    int index;
    int *handle;
    if(!*text)return -1;
    index=reserve_font(slots);
    if(index<0)return -1;
    KWindowSetCentering(center);
    KWindowPos(x,y);
    KWindowSize(width,height);
#if DW2_REGION >= DW2_REGION_US
    KWindowMojiSize(size,pitch);
#else
    KWindowMojiSize(height);
#endif
    handle=&slots->handles[index];
    *handle=KPuts(text);
    return index;
}

extern void g_kWindowCol(int,int);
static __inline__ int set_font_col(FontSlots *slots,const char *text,const FontRect *rect,int center) {
    g_kWindowCol(rect->main_color,rect->frame_color);
#if DW2_REGION >= DW2_REGION_US
    return set_font(slots,text,rect->x,rect->y,rect->width,rect->height,rect->size,rect->pitch,center);
#else
    return set_font(slots,text,rect->x,rect->y,rect->width,rect->height,center);
#endif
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(GroupDefinition) definition;
#else
    GroupDefinition *definition;
#endif
} GroupInfo;

typedef struct {
    char pad0[0x3ec0 - BRI_SHIFT + BRI_BASE];
    FontSlots fonts;
    char pad4050[0x6618 + BRI_MID - (0x4050 - BRI_SHIFT)];
    int mode;
    char pad661c[0x66a8 - 0x661c - BRI_MID + BRI_TAIL];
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
static inline int selected_group(int side, int index)
{
    int side_offset = side * (int)sizeof(maindata.army[0]);
    int army_offset = index * (int)sizeof(Army);
    const Army *army = (const Army *)((const char *)&maindata + (army_offset + side_offset));

    return army->leader_group;
}
static inline int troop_count(int side, int general, int mode)
{
    int group = (&maindata.army[0][0] + general + side * 12)->leader_group;
    int total, leader, i;
    GroupInfo *info;

#if DW2_REGION >= DW2_REGION_US
    /* US: current soldiers only, as g_get_heiryoku */
    total = (&group_info[0][0] + group + side * 255)->soldiers;
#else
    if (mode == 0)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        total = DW2_REL((&group_info[0][0] + group + side * 255)->definition)->soldiers;
#else
        total = (&group_info[0][0] + group + side * 255)->definition->soldiers;
#endif
    else
        total = (&group_info[0][0] + group + side * 255)->soldiers;
#endif
    leader = 12;
    for (i = 0; i < 12; i++) {
        if (check_on_game(side, i) > 0 && maindata.army[side][i].leader_group == group) {
            leader = i;
            break;
        }
    }
    for (i = 0; i < 255; i++) {
        info = &group_info[side][i];
        if (i == group)
            continue;
#if DW2_REGION >= DW2_REGION_US
        if (info->army_index == leader)
            total += info->soldiers;
#else
        if (mode == 0) {
            if (info->army_index == leader)
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                total += DW2_REL(info->definition)->soldiers;
#else
                total += info->definition->soldiers;
#endif
        } else if (info->army_index == leader) {
            total += info->soldiers;
        }
#endif
    }
    return total;
}
int set_j_bu(int side) {
 int i,count;
 int army_index,unit=selected_group(side,brbuf->selected_army[side]);
 army_index=12;
 for (i = 0; i < 12; i++) {
  if (check_on_game(side, i) > 0 &&
      ((const Army *)((const char *)&maindata + i * (int)sizeof(Army)
                                              + side * (int)sizeof(maindata.army[0])))->leader_group == unit) {
   army_index = i;
   break;
  }
 }
 BRI_PUT_TYPE(2);count=0;
 for(i=0;i<255;i++) {
  GroupInfo *entry;
  if(i==unit)continue;
  {
   const char *row_entry = (const char *)&group_info + i * (int)sizeof(GroupInfo);
   unsigned int row_offset = side * sizeof(group_info[0]);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   entry = (GroupInfo *)(row_offset + (__UINTPTR_TYPE__)row_entry);
#else
   entry = (GroupInfo *)(row_offset + (unsigned int)row_entry);
#endif
  }
#if DW2_REGION >= DW2_REGION_US
  if(!entry->soldiers)continue;
#else
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  if(!brbuf->mode){if(!DW2_REL(entry->definition)->soldiers)continue;}
#else
  if(!brbuf->mode){if(!entry->definition->soldiers)continue;}
#endif
  else if(!entry->soldiers)continue;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
  if(DW2_REL(entry->definition)->category>4)continue;
#else
  if(entry->definition->category>4)continue;
#endif
  if(entry->army_index==army_index) {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
   set_font_col(&brbuf->fonts,chara_name[DW2_REL(entry->definition)->character],&bf_j_xy[7+count],1);
#else
   set_font_col(&brbuf->fonts,chara_name[entry->definition->character],&bf_j_xy[7+count],1);
#endif
   count++;
  }
 }
 BRI_PUT_TYPE(0);
 {
  Briefing *buf = brbuf;
  buf->lines[side] = count;
  return troop_count(side, buf->selected_army[side], buf->mode);
 }
}
