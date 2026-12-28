#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "mods.h"

extern "C" {
#include "dw2_disp_list.h"

extern int gMaxDispCnt;
extern DisplayModel *gDData;
extern void ClearDispModel(DisplayModel *);
extern DisplayModel *SetDispModel(DisplayActor *);

/* The exchange order matters. With equal scores, swapping a farther
   candidate into the front can reverse the order of two nearer actors. */
static void rank_farthest_first(DisplayEntry *list, int count)
{
    for (int i = 0; i < count - 1; ++i) {
        for (int j = i + 1; j < count; ++j) {
            if (list[i].distance < list[j].distance) {
                DisplayEntry swap = list[i];
                list[i] = list[j];
                list[j] = swap;
            }
        }
    }
}

/* When everyone fits, only the arrivals need slots. Distinct scores give
   them the same order with or without the residents. Use the full sort for
   ties, large arrivals and the original or replay-digest scratch lists. */
static int ranking_count(const DisplayEntry *list, int arrivals, int count, int keep)
{
    if (keep < count || DISP_UNITS != DISP_UNITS_MAX || arrivals > count / 2)
        return count;
    for (int i = arrivals; i < count; ++i)
        if (!list[i].actor->active)
            return count;
    for (int i = 0; i < arrivals; ++i)
        for (int j = i + 1; j < arrivals; ++j)
            if (list[i].distance == list[j].distance)
                return count;
    return arrivals;
}

/* Residents retained outside the budget still occupy real slots. */
static int release_distant(DisplayEntry *list, int cut, int count, int keep)
{
    int room = keep;
    for (int i = 0; i < cut; ++i) {
        DisplayActor *actor = list[i].actor;
        if (!actor->active)
            continue;
        if (MOD_ON(NO_MODEL_CULL))
            --room;
        else
            ClearDispModel(actor->model);
        actor->overflow = 1;
    }
    if (room < keep) {
        for (int i = cut; i < count; ++i)
            if (list[i].actor->active)
                --room;
    }
    return room;
}

void SortDispList(void)
{
    DisplayEntry *list = dw2_display_list();
    int arrivals = gDispListCnt;

    /* A smaller budget can leave nearby residents in high-numbered slots. */
    for (int i = 0; i < gMaxDispCnt; ++i) {
        DisplayModel *model = &gDData[i];
        if (model->active)
            dw2_display_append(list, model->actor, model->distance);
    }

    int count = gDispListCnt;
    int keep = dw2_disp_budget(count, gMaxDispCnt);
    int cut = count - keep;
    int ranked = ranking_count(list, arrivals, count, keep);
    rank_farthest_first(list, ranked);

    int room = release_distant(list, cut, count, keep);
    for (int i = ranked - 1; i >= cut && room > 0; --i) {
        DisplayActor *actor = list[i].actor;
        if (actor->active)
            continue;
        DisplayModel *model = SetDispModel(actor);
        if (model) {
            model->distance = list[i].distance;
            --room;
        }
    }
    gDispListCnt = 0;
}
}
#else
extern "C" {
typedef struct Model Model;
typedef struct Actor {char p[23];unsigned char kind;char p2[108];Model *model;void *extra;char p3[340];unsigned char active,hidden;} Actor;
struct Model {char pad[8];Actor *actor;char pad2[26];signed char active;char pad3[7];short distance;char pad4[8624];};
struct __attribute__((aligned(16))) Entry {Actor *actor;int distance;Entry(const Entry &o):actor(o.actor),distance(o.distance){} Entry &operator=(const Entry &o){actor=o.actor;distance=o.distance;return *this;}};
#define DISP_LIST 64
extern int gMaxDispCnt,gDispListCnt;extern Model *gDData;extern Entry gDispList[64];
extern void ClearDispModel(Model*);extern Model *SetDispModel(Actor*);
void SortDispList(void){int i,j;Model*m=gDData;Entry *p;for(i=0;i<gMaxDispCnt;i++,m++){if(m->active){int distance=m->distance;Actor*a=m->actor;if(gDispListCnt<DISP_LIST){Entry *e=&gDispList[gDispListCnt];e->actor=a;e->distance=distance;if(a->kind&&!a->extra)e->distance=distance+5000;gDispListCnt++;}else a->hidden=1;}}p=gDispList;for(i=0;i<gDispListCnt-1;i++,p++){{int k=i+1;Entry*q=&gDispList[k];for(;k<gDispListCnt;k++,q++){if(p->distance<q->distance){Entry tmp=*q;*q=*p;*p=tmp;}}}}
if(gMaxDispCnt<gDispListCnt){j=gDispListCnt-gMaxDispCnt;p=gDispList;for(i=0;i<j;i++,p++){if(p->actor->active){
ClearDispModel(p->actor->model);p->actor->hidden=1;}}}{j=gDispListCnt<gMaxDispCnt?gDispListCnt:gMaxDispCnt;p=&gDispList[gDispListCnt-1];for(i=0;i<j;i++,p--){if(!p->actor->active){m=SetDispModel(p->actor);if(m)m->distance=p->distance;}}}
gDispListCnt=0;}
}
#endif
