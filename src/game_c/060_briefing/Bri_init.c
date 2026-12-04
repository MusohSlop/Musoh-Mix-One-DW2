#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_fileptr.h"   /* DW2_REL32: a saved record's pointer word on x86-64 */
#endif
/* briefing.c: allocate the briefing scene and initialize both GS packet pages.
 * Matrix and packet helpers are recovered from their out-of-line siblings. */
#include "ee_macros.h"
#include "060_briefing.h"
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#if __SIZEOF_POINTER__ == 8
/* (64-bit) the event markers' records (read as text by set_jr_moji): their pointers do not fit the buffer's 4-byte
   words, so they are kept here */
void *dw2_bri_event_data[4];
#define BRI_EVENT_DATA(j) (dw2_bri_event_data[j])
#else
#define BRI_EVENT_DATA(j) (brbuf->event_data[j])
#endif
#endif
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;

typedef struct BriSprt {            /* 0x40: GIF tag, RGBAQ, UV/XYZ2 x2 */
    u64 tag[2];
    u64 rgba;                       /* 0x10 */
    u16 u0, v0;                     /* 0x18 */
    int pad1c;
    u16 x0, y0;                     /* 0x20 */
    int z0;
    u16 u1, v1;                     /* 0x28 */
    int pad2c;
    u16 x1, y1;                     /* 0x30 */
    int z1;
    u64 pad38;
} __attribute__((aligned(16))) BriSprt;

typedef struct BriGVtx {
    u64 rgba;
    u16 x, y;
    int z;
} BriGVtx;

typedef struct BriGour {            /* 0x50: 4-vertex gouraud strip */
    u64 tag;
    BriGVtx v[4];                   /* 0x08 */
    u64 pad48;
} BriGour;

typedef struct BriLine {            /* 0x80: closed 5-vertex line strip */
    unsigned int vif[4];
    u64 gif[3];
    BriGVtx v[5];                   /* 0x28 */
    u64 pad78;
} BriLine;

typedef struct BriPacket {          /* 0xd10 bytes per frame at brbuf+0x21c0 */
    unsigned int vif[4]; u64 gif[2];
    BriSprt spr[14];                /* 0x020 */
    u64 tag3a0[2];
    BriSprt bar[18];                /* 0x3b0 */
    u64 tag830[2];
    BriGour gour[9];                /* 0x840 */
    u64 tagb10[2];
    BriGour sel[2];                 /* 0xb20 */
    u64 tagbc0[2];
    BriGour jr[BRI_EVENTS];         /* 0xbd0 */
} BriPacket;

typedef float BriMatrix[4][4] __attribute__((aligned(16)));
typedef struct BriModels {
    unsigned char prefix[0x4050 - BRI_SHIFT + BRI_BASE];
    BriMatrix stage, stage_light, stage_color;
    BfVec4 stage_rot, stage_pos;
    BriMatrix model[54];
    BfVec4 rot[54], pos[54];
    BriMatrix light[54];
} BriModels;
typedef struct BriLeader {
    unsigned short x, z;
    unsigned char direction, pad05[9], active, pad0f, player;
} BriLeader;
typedef struct BriGroup {
    float x, z;
    unsigned char pad08[0x18-8];
    float angle;
    unsigned char pad1c[0x26-0x1c], count, pad27[0x34-0x27], type;
    unsigned char pad35[0x4c-0x35];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    DW2_REL32(BriLeader) leader;
#else
    BriLeader *leader;
#endif
} BriGroup;
typedef struct BriGeneral { unsigned char prefix[0x258]; int group; unsigned char tail[0x290-0x25c]; } __attribute__((aligned(16))) BriGeneral;
extern BriGroup group_info[2][255];
extern unsigned char maindata[], gstatus[], situ_save_data[];
extern unsigned char mem_lev_to[][3];
extern int bf_team[2], bf_data_max, selgifcnt;
extern short bf_sp_data[][9], bf_s_xy[][9], bf_g_xy[][4];
extern volatile int gScreenX, gScreenY, gResV_div;
extern u64 SPTEX_TAG[2], GR_TAG[2], LS5_TAG[2];
extern BfVec4 bf_color0, bf_color1, bf_color2, bf_ambient;
extern void SetClearColor(int,int,int), KPutsStandard(void), setup_View(void), init_fog_fab(void);
extern void *memalign(int,int);
extern int FlushCache(int);
extern void g_set_Matrix(float m[4][4],float*,float*,float);
extern void sceVu0LightColorMatrix(float m[4][4],float*,float*,float*,float*);
extern void set_army_data(void), g_init_MatRotPos(float m[4][4],float*,float*), get_jh_id(int,int);
extern void g_set_smallmap_kyoten(BriMatrix*,BfVec4*,BfVec4*,float*,int*,int*,void*,BriMatrix*);
extern void set_objalpha(int), set_briefing_model(int), set_general_name_id(int), mem_lev_up(int);
extern void g_set_DefMenuEnv(void*), g_make_mode_moji_vifgt(void*);
extern int SetAlphaEnv(u64 *packet, int mode, unsigned char ta1, unsigned char ta0, int context);
extern void g_init_SpriTex(BriSprt*,int), init_gour(BriGour*,int);
extern void g_init_briefing_stagename_back(BriGour*), g_init_briefing_back(void*);
#define BLACK 0x100000000ULL
typedef struct BriMainView { int w[0x1000]; } BriMainView;
#define MD_INT(off) (((BriMainView *)maindata)->w[(off)/4])

typedef struct BriSitu { signed char active; unsigned char prefix[0xff]; float x, z; unsigned char rest[8]; } BriSitu;
typedef struct BriStatus { unsigned char prefix[0x17b0]; short hp; unsigned char attack,defense,rest[0x2c]; } BriStatus;
typedef struct BriEvents { unsigned char prefix[0x6370 - BRI_SHIFT + BRI_BASE]; BfVec4 event_position[BRI_EVENTS]; } BriEvents;
static __inline__ BriModels *models(void) { return (BriModels *)brbuf; }
static __inline__ void init_stage(float m[4][4],float *rot,float *trans,float light[4][4],float color[4][4])
{
    BriMatrix work, unit, normal;
    rot[0]=0.0f;
    rot[1]=0.0f;
    rot[2]=0.0f;
    rot[3]=1.0f;
    trans[0]=-400.0f;
    trans[2]=-400.0f;
    trans[1]=0.0f;
    trans[3]=1.0f;
    g_set_Matrix(m,rot,trans,1.0f);
    ee_unit_matrix_nomem(unit);
    sceVu0RotMatrix(work,unit,rot);
    sceVu0NormalLightMatrix(normal,bf_light0,bf_light1,bf_light2);
    sceVu0MulMatrix(light,normal,work);
    sceVu0LightColorMatrix(color,bf_color0,bf_color1,bf_color2,bf_ambient);
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
    FlushCache(0);
#endif
}
static __inline__ void set_object(float m[4][4],float *rot,float *trans,float light[4][4],float scale)
{
    BriMatrix work, unit, normal;
    bri_set_matrix(m,rot,trans,scale);
    ee_unit_matrix_nomem(unit);
    sceVu0RotMatrix(work,unit,rot);
    sceVu0NormalLightMatrix(normal,bf_light0,bf_light1,bf_light2);
    sceVu0MulMatrix(light,normal,work);
}
static __inline__ void init_camera(float *camera,float *target)
{
    camera[0]=910.0f;
    camera[1]=810.0f;
    camera[2]=0.0f;
    camera[3]=0.0f;
    target[0]=0.0f;
    target[2]=0.0f;
    target[1]=-20.0f;
    target[3]=1.0f;
}
static __inline__ void rotate_camera(float *camera,float *target)
{
    float position[4];
    if(camera[2]<-3.1415927f) camera[2]+=6.2831855f;
    else if(camera[2]>=3.1415927f) camera[2]-=6.2831855f;
    position[0]=ee_vu0_sin(camera[2])*camera[0]+target[0];
    position[1]=-camera[1]+target[1];
    position[2]=ee_vu0_cos(camera[2])*-camera[0]+target[2];
    position[3]=1.0f;
    SetCameraPos(position); SetCameraInt(target); SetView(); make_stage_clip_matrix();
}
static __inline__ int general_marker(int side,int general)
{
    int index,count=side==0?0:12;
    for(index=0;index<12;index++) {
        if(check_on_game(side,index)>=5) {
            if(index==general) break;
            count++;
        }
    }
    return count;
}
static __inline__ void clip_ptr(int *value,int lo,int hi)
{
    if(*value>hi)*value=hi;
    if(*value<lo)*value=lo;
}
static __inline__ float object_height(int kind)
{
    float h=0.0f;
    switch(kind) { case 4:h=-12.0f;break;case 1:h=-10.0f;break;case 0:h=-8.0f;break;default:h-=6.0f;break; }
    return h;
}
static __inline__ void set_init_data(int *out, short *in, int type)
{
    out[0] = in[0];
    out[2] = in[2];
    if (type < 1)
        type = 1;
    if (type == 1) {
        out[1] = in[1];
        out[3] = in[3];
    } else {
        out[1] = in[1] >> 1;
        out[3] = in[3] >> 1;
    }
}

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the briefing packet's VIF quadwords and GIF tags are not written (its recorders read the sprites', bars' and
   quads' words by field and say the tags as calls) */
static __inline__ void init_vif(unsigned int *p, unsigned int count)
{
    (void)p, (void)count;
}

static __inline__ void set_sptex_tag(u64 *tag, int n)
{
    (void)tag, (void)n;
}
#else
static __inline__ void init_vif(unsigned int *p, unsigned int count)
{
    p[0] = 0x11000000;
    p[3] = count | 0x50000000;
    p[2] = 0;
    p[1] = 0;
}

static __inline__ void set_sptex_tag(u64 *tag, int n)
{
    tag[0] = SPTEX_TAG[0] + n;
    tag[1] = (SPTEX_TAG[1] & ~15ULL) | 7;
}
#endif

static __inline__ void add_gscreen(int *v)
{
    v[0] += gScreenX;
    v[1] += gScreenY;
    v[2] += gScreenX;
    v[3] += gScreenY;
}

static __inline__ void sll_4(int *v)
{
    v[0] <<= 4;
    v[1] <<= 4;
    v[2] <<= 4;
    v[3] <<= 4;
}

static __inline__ void set_sprt_xyz(BriSprt *p, int *v, int z)
{
    p->x0 = v[0];
    p->y0 = v[1];
    p->z0 = z;
    p->x1 = v[2];
    p->y1 = v[3];
    p->z1 = z;
}

static __inline__ void set_gour_xyz(BriGour *p, int *v, int z)
{
    p->v[0].x = v[0];
    p->v[0].y = v[1];
    p->v[0].z = z;
    p->v[1].x = v[2];
    p->v[1].y = v[1];
    p->v[1].z = z;
    p->v[2].x = v[0];
    p->v[2].y = v[3];
    p->v[2].z = z;
    p->v[3].x = v[2];
    p->v[3].y = v[3];
    p->v[3].z = z;
}

static __inline__ void set_gour_col(BriGour *p, u64 c)
{
    p->v[3].rgba = c;
    p->v[2].rgba = c;
    p->v[1].rgba = c;
    p->v[0].rgba = c;
}

static __inline__ void set_sprt_uv(BriSprt *p,int *v)
{ p->u0=v[0];p->v0=v[1];p->u1=v[2];p->v1=v[3]; }
static __inline__ void clear_font(void)
{
    int i;
    int *flags=(int *)((char *)brbuf+0x3f88-BRI_SHIFT+BRI_BASE);
    KPutsStandard();
    for(i=49;i>=0;i--)flags[i]=0;
}
typedef struct SelStyle {
    short x, y, right, bottom;
    short uv[4];
    short texture;
} SelStyle;
static __inline__ void sel_lr_init(u64 *tag, BriGour *gour, SelStyle *pos, int count, int z)
{
    int i;
    int x, x0, x2, y0, y1, y3;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    selgifcnt = count >> 1;     /* PC: no GIF tag (the arrows' recorder reads the quads) */
#else
    tag[0] = GR_TAG[0] + count;
    selgifcnt = count >> 1;
    tag[1] = GR_TAG[1];
#endif
    for (i = 0; i < count; i++) {
        init_gour(gour, 1);
        {
            int gx = gScreenX;
            int style_x = pos->x;
            if (i >= selgifcnt) {
                int t = style_x + 16;
                x = gx + t;
            } else
                x = gx + style_x;
        }
        if (i < selgifcnt) {
            x0 = (x + 16) * 16;
        } else {
            x0 = x * 16;
        }
        if (i < selgifcnt) {
            x2 = x * 16;
        } else {
            x2 = (x + 16) * 16;
        }
        y0 = pos->y / gResV_div + gScreenY;
        gour->v[0].x = x0;
        x = y0 << 4;
        gour->v[0].y = x;
        gour->v[0].z = z;
        x = pos->y + 16;
        x0 = (x / gResV_div + gScreenY) << 4;
        y3 = ((pos->y + 32) / gResV_div + gScreenY) << 4;
        gour->v[2].x = x2;
        {
            BriGVtx *first = &gour->v[0];
            gour->v[3].x = gour->v[1].x = first->x;
        }
        gour->v[1].z = z;
        gour->v[2].z = z;
        gour->v[3].z = z;
        gour->v[3].rgba = BLACK;
        gour->v[2].rgba = BLACK;
        gour->v[1].rgba = BLACK;
        gour->v[0].rgba = BLACK;
        gour->v[1].y = x0;
        gour->v[2].y = x0;
        gour->v[3].y = y3;
        pos++;
        gour++;
    }
}
static __inline__ int level_hp(int level) { return level*10+150; }
void Bri_init(int mode)
{
    int i,j,n;
    BriGroup *g;
    SetClearColor(0,0,0);
    brbuf=memalign(16,sizeof(BriefingBuf));
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
    FlushCache(0);
#endif
    brbuf->menu_count=6;
    brbuf->mode6618=mode;
    brbuf->game=(MD_INT(0x3e98)==1);
    brbuf->time=0;
    brbuf->selection_anim=0;
    brbuf->stage6628=0;
    brbuf->player=brbuf->enemy_player=-1;
    for(j=0;j<6;j++)brbuf->menu[j]=brbuf->old_menu[j]=0;
    clear_font();
    {int i;for(i=0;i<12;i++)brbuf->general_name[i]=-1;
    for(i=0;i<8;i++)brbuf->text_handle[i]=-1;
    for(i=0;i<2;i++)(&brbuf->item_id)[i]=-1;}
    brbuf->text_id=-1;
    brbuf->scroll=brbuf->stage6628<<5;
    brbuf->menu_fade=0;
    setup_View();SetView();make_stage_clip_matrix();init_fog_fab();
    init_stage(models()->stage,models()->stage_rot,models()->stage_pos,models()->stage_light,models()->stage_color);
    init_camera(brbuf->camera,brbuf->target);
    rotate_camera(brbuf->camera,brbuf->target);
    if(mode==0)set_army_data();
    brbuf->general=maindata[0x3e90];
    for(j=0;j<54;j++){
        brbuf->state[j]=0;brbuf->object_kind[j]=0;
        g_init_MatRotPos(models()->model[j],models()->rot[j],models()->pos[j]);
    }
    for(i=0;i<2;i++){
        get_jh_id(i,0);n=i*12;
        for(j=0;j<12;j++){
            int active=check_on_game(i,j);
            if(active>=4){
                int group_id=((BriGeneral (*)[12])maindata)[i][j].group;
                g=&group_info[i][group_id];
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                if(DW2_REL(g->leader)->player==0){brbuf->player=j;brbuf->enemy_player=group_id;}
#else
                if(g->leader->player==0){brbuf->player=j;brbuf->enemy_player=group_id;}
#endif

                if(active<5)continue;
                brbuf->group_id[n]=group_id;
#if DW2_REGION >= DW2_REGION_US
                /* US: always placed from the group (the leader-based mode 0 branch is gone) */
                if(g->count==0)continue;
                models()->rot[n][0]=0.0f;models()->rot[n][1]=g->angle;
                models()->rot[n][2]=0.0f;models()->rot[n][3]=1.0f;
                models()->pos[n][0]=g->x/100.0f-400.0f;
                models()->pos[n][2]=g->z/100.0f-400.0f;
#else
                if(mode==0){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    if(DW2_REL(g->leader)->active==0)continue;
#else
                    if(g->leader->active==0)continue;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    models()->rot[n][0]=0.0f;models()->rot[n][1]=bf_obj_dir[DW2_REL(g->leader)->direction];
#else
                    models()->rot[n][0]=0.0f;models()->rot[n][1]=bf_obj_dir[g->leader->direction];
#endif
                    models()->rot[n][2]=0.0f;models()->rot[n][3]=1.0f;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    models()->pos[n][0]=DW2_REL(g->leader)->x-400.0f;models()->pos[n][2]=DW2_REL(g->leader)->z-400.0f;
#else
                    models()->pos[n][0]=g->leader->x-400.0f;models()->pos[n][2]=g->leader->z-400.0f;
#endif
                }else{
                    if(g->count==0)continue;
                    models()->rot[n][0]=0.0f;models()->rot[n][1]=g->angle;
                    models()->rot[n][2]=0.0f;models()->rot[n][3]=1.0f;
                    models()->pos[n][0]=g->x/100.0f-400.0f;
                    models()->pos[n][2]=g->z/100.0f-400.0f;
                }
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                if(DW2_REL(g->leader)->player==0){brbuf->object_kind[n]=4;brbuf->object_scale[n]=1.0f;}
#else
                if(g->leader->player==0){brbuf->object_kind[n]=4;brbuf->object_scale[n]=1.0f;}
#endif
                else{brbuf->object_kind[n]=bf_team[i];brbuf->object_scale[n]=g->type==0?1.0f:0.7f;}
                {float h=object_height(brbuf->object_kind[n]);
                models()->pos[n][1]=h;}
                set_object(models()->model[n],models()->rot[n],models()->pos[n],models()->light[n],brbuf->object_scale[n]);
                n++;if(n>=(i+1)*12)break;
            }
        }
    }
    if(brbuf->player<0){
        for(j=0;j<255;j++){
            g=&group_info[0][j];

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            if(DW2_REL(g->leader)->player==0){
#else
            if(g->leader->player==0){
#endif
                brbuf->player=11;
                brbuf->enemy_player=j;
                n=general_marker(0,brbuf->player);
                brbuf->group_id[n]=j;
#if DW2_REGION >= DW2_REGION_US
                models()->rot[n][0]=0.0f;models()->rot[n][1]=g->angle;
                models()->rot[n][2]=0.0f;models()->rot[n][3]=1.0f;
                models()->pos[n][0]=g->x/100.0f-400.0f;models()->pos[n][2]=g->z/100.0f-400.0f;
#else
                if(mode==0){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    models()->rot[n][0]=0.0f;models()->rot[n][1]=bf_obj_dir[DW2_REL(g->leader)->direction];
#else
                    models()->rot[n][0]=0.0f;models()->rot[n][1]=bf_obj_dir[g->leader->direction];
#endif
                    models()->rot[n][2]=0.0f;models()->rot[n][3]=1.0f;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                    models()->pos[n][0]=DW2_REL(g->leader)->x-400.0f;models()->pos[n][2]=DW2_REL(g->leader)->z-400.0f;
#else
                    models()->pos[n][0]=g->leader->x-400.0f;models()->pos[n][2]=g->leader->z-400.0f;
#endif
                }else{
                    models()->rot[n][0]=0.0f;models()->rot[n][1]=g->angle;
                    models()->rot[n][2]=0.0f;models()->rot[n][3]=1.0f;
                    models()->pos[n][0]=g->x/100.0f-400.0f;models()->pos[n][2]=g->z/100.0f-400.0f;
                }
#endif
                {float player_height=-12.0f;brbuf->object_scale[n]=1.0f;
                models()->pos[n][1]=player_height;}
                brbuf->object_kind[n]=4;
                set_object(models()->model[n],models()->rot[n],models()->pos[n],models()->light[n],brbuf->object_scale[n]);
                break;
            }
        }
    }
    g_set_smallmap_kyoten(models()->model,models()->rot,models()->pos,brbuf->object_scale,brbuf->object_kind,brbuf->state,brbuf->bases,models()->light);
    set_objalpha(0);set_briefing_model(0);brbuf->frame_count=0;
    if(mode==1){
        for(j=0;j<BRI_EVENTS;j++){
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            BRI_EVENT_DATA(j)=0;
#else
            brbuf->event_data[j]=0;
#endif
            if(((BriSitu *)situ_save_data)[j].active){
                ((BriEvents *)brbuf)->event_position[brbuf->frame_count][0]=((BriSitu *)situ_save_data)[j].x/100.0f-400.0f;
                ((BriEvents *)brbuf)->event_position[brbuf->frame_count][1]=0.0f;
                ((BriEvents *)brbuf)->event_position[brbuf->frame_count][2]=((BriSitu *)situ_save_data)[j].z/100.0f-400.0f;
                ((BriEvents *)brbuf)->event_position[brbuf->frame_count][3]=1.0f;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
                BRI_EVENT_DATA(brbuf->frame_count)=&((BriSitu *)situ_save_data)[j];
#else
                brbuf->event_data[brbuf->frame_count]=&((BriSitu *)situ_save_data)[j];
#endif
                brbuf->frame_count++;
            }
        }
    }
    j=MD_INT(0x3de8)+MD_INT(0x3de4);
    clip_ptr(&j,-bf_data_max,bf_data_max);
    brbuf->experience=j;
    set_general_name_id(j);
    j+=MD_INT(0x3de0);
    clip_ptr(&j,-bf_data_max,bf_data_max);
    brbuf->next_experience=j;
    brbuf->soldier=MD_INT(0x3e04);
    if(mode==0){
        brbuf->hp=((BriStatus *)(gstatus+brbuf->general*0x30))->hp;
        brbuf->attack=((BriStatus *)(gstatus+brbuf->general*0x30))->attack;
        brbuf->defense=((BriStatus *)(gstatus+brbuf->general*0x30))->defense;
    }
    else{brbuf->hp=MD_INT(0x3ddc);brbuf->attack=MD_INT(0x3dd4);brbuf->defense=MD_INT(0x3dd8);}
    mem_lev_up(MD_INT(0x3de8)+MD_INT(0x3de4));
    brbuf->memory_count=MD_INT(0x3e10);
    clip_ptr(&brbuf->memory_count,0,3);
#if DW2_REGION >= DW2_REGION_US
    /* FAKEMATCH: (route B) US: the mode-0 level formula is gone; the leftover first store is dead (flow deletes it) but its insns
       are still counted when gcse sizes its hash table, which orders the spill slots */
    j=group_info[0][maindata[0x3e38]].count-1;
    j=group_info[0][maindata[0x3e38]].count-1;clip_ptr(&j,0,9);
#else
    if(brbuf->mode6618==0){j=brbuf->memory_count*2+2;clip_ptr(&j,2,9);}
    else{j=group_info[0][maindata[0x3e38]].count-1;clip_ptr(&j,0,9);}
#endif

    brbuf->level=j;
    brbuf->next_level=brbuf->level;

    {brbuf->memory_level=MD_INT(0x3e14);
    j=mem_lev_to[brbuf->memory_level][0];
    brbuf->rank=(mem_lev_to[1][0]<j)+(mem_lev_to[2][0]<j)+(mem_lev_to[3][0]<j);
    brbuf->memory_value=MD_INT(0x3e18);
    brbuf->next_hp=MD_INT(0x3e1c)*30+level_hp(brbuf->memory_level);}

    brbuf->next_attack=MD_INT(0x3e20)*30+80;
    brbuf->next_defense=MD_INT(0x3e24)*30+80;
    clip_ptr(&brbuf->next_hp,0,400);clip_ptr(&brbuf->next_attack,0,255);clip_ptr(&brbuf->next_defense,0,255);
    for(j=0;j<2;j++){
        BriPacket *p;
        int rect[4];
        BriGour *g;
        g_set_DefMenuEnv((char *)brbuf+0x20a0+BRI_BASE+j*0x90);
        SetAlphaEnv((u64 *)((char *)brbuf+0x20a0+BRI_BASE+j*0x90)+8,2,128,128,1);
        g_make_mode_moji_vifgt((char *)brbuf+j*BRI_MODE_SIZE);
        p=(BriPacket *)((char *)brbuf+0x21c0+BRI_BASE+j*sizeof(BriPacket));
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
        FlushCache(0);
#endif
        init_vif(p->vif,BRI_PACKET_QWC-1);
        set_sptex_tag(p->gif,14);
        for(i=0;i<14;i++){
            BriSprt *s=&p->spr[i];
            g_init_SpriTex(s,bf_sp_data[i][8]+80);
            {short (*sp)[9]=bf_sp_data;sp+=i;set_init_data(rect,*sp,gResV_div);}
            add_gscreen(rect);sll_4(rect);set_sprt_xyz(s,rect,0xfff8);
            set_init_data(rect,bf_sp_data[i]+4,1);sll_4(rect);set_sprt_uv(s,rect);
            if((unsigned)i<3)s->rgba=0x180606060ULL;
        }
        set_sptex_tag(p->tag3a0,18);
        for(i=0;i<18;i++){
            BriSprt *s=&p->bar[i];
            g_init_SpriTex(s,bf_s_xy[i][8]+80);
            set_init_data(rect,bf_s_xy[i],gResV_div);
            switch(i){
            case 6:rect[2]=rect[0]+brbuf->hp*21/400*6;
            break;
            case 7:rect[2]=rect[0]+brbuf->attack*21/255*6;
            break;
            case 8:rect[2]=rect[0]+brbuf->defense*21/255*6;
            break;
            case 9:rect[2]=rect[0]+brbuf->next_hp*21/400*6;
            break;
            case 10:rect[2]=rect[0]+brbuf->next_attack*21/255*6;
            break;
            case 11:rect[2]=rect[0]+brbuf->next_defense*21/255*6;
            break;
            }
            add_gscreen(rect);sll_4(rect);set_sprt_xyz(s,rect,0xfff8);
            set_init_data(rect,bf_s_xy[i]+4,1);sll_4(rect);set_sprt_uv(s,rect);s->rgba=BLACK;
        }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: no GIF tag */
#else
        p->tag830[0]=GR_TAG[0]+9;p->tag830[1]=GR_TAG[1];
#endif
        g=&p->gour[0];
        init_gour(g,1);set_init_data(rect,bf_g_xy[0],gResV_div);
        add_gscreen(rect);sll_4(rect);set_gour_xyz(g,rect,0xfff8);set_gour_col(g,BLACK);
        for(i=0;i<2;i++){
            BriLine *line;

            g=&p->gour[7+i];
            init_gour(g,1);set_init_data(rect,bf_g_xy[3+i],gResV_div);add_gscreen(rect);sll_4(rect);set_gour_xyz(g,rect,0xfff0);set_gour_col(g,BLACK);
            line=&((BriLine (*)[2])((char *)brbuf+0x3cc0-BRI_SHIFT+BRI_BASE))[j][i];

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            line->gif[2]=0x30a;     /* PC: the PRIM only (no VIF quadword or GIF tag) */
#else
            line->vif[0]=0x11000000;
            line->vif[1]=0;
            line->vif[2]=0;
            line->vif[3]=0x50000007;
            line->gif[0]=LS5_TAG[0];
            line->gif[1]=LS5_TAG[1];
            line->gif[2]=0x30a;
#endif
            {
            int x,y;short *xy=bf_g_xy[3+i];
            x=gScreenX+xy[0];
            y=gScreenY+xy[1]/gResV_div;
            line->v[0].x=x<<4; line->v[0].y=y<<4; line->v[0].z=0xfff8;
            line->v[4].x=x<<4; line->v[4].y=y<<4; line->v[4].z=0xfff8;
            x=gScreenX+xy[2];
            line->v[1].x=x<<4; line->v[1].y=y<<4; line->v[1].z=0xfff8;
            y=gScreenY+xy[3]/gResV_div;
            line->v[2].x=x<<4; line->v[2].y=y<<4; line->v[2].z=0xfff8;
            x=gScreenX+xy[0];
            line->v[3].x=x<<4; line->v[3].y=y<<4; line->v[3].z=0xfff8;
            line->v[0].rgba=BLACK;
            line->v[1].rgba=BLACK;
            line->v[2].rgba=BLACK;
            line->v[3].rgba=BLACK;
            line->v[4].rgba=BLACK;
            }
        }
        g_init_briefing_stagename_back(&p->gour[1]);
        g=&p->gour[3];
        init_gour(g,1);rect[0]=rect[1]=rect[2]=rect[3]=0;set_gour_xyz(g,rect,0xfff8);
        g->v[1].rgba=g->v[0].rgba=0x180606060ULL;
        g->v[3].rgba=g->v[2].rgba=0x180200000ULL;

        g=&p->gour[4];
        init_gour(g,1);set_gour_xyz(g,rect,0xfff8);
        g->v[1].rgba=g->v[0].rgba=(g-1)->v[2].rgba;
        g->v[3].rgba=g->v[2].rgba=(g-1)->v[0].rgba;

        g=&p->gour[5];
        init_gour(g,1);set_init_data(rect,bf_g_xy[1],gResV_div);add_gscreen(rect);sll_4(rect);set_gour_xyz(g,rect,0xfff8);set_gour_col(g,BLACK);
        g=&p->gour[6];
        init_gour(g,1);set_init_data(rect,bf_g_xy[2],gResV_div);add_gscreen(rect);sll_4(rect);set_gour_xyz(g,rect,0xfff8);set_gour_col(g,BLACK);

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
        /* PC: no GIF tag */
#else
        p->tagbc0[0]=GR_TAG[0]+BRI_EVENTS;
        p->tagbc0[1]=GR_TAG[1];
#endif
        g=p->jr;
        for(i=0;i<BRI_EVENTS;i++,g++){
            init_gour(g,1);rect[0]=rect[1]=rect[2]=rect[3]=0;set_gour_xyz(g,rect,0xfff8);set_gour_col(g,BLACK);
        }

        sel_lr_init(p->tagb10,p->sel,(SelStyle *)bf_sp_data[3],2,0xffff);
        g_init_briefing_back((char *)brbuf+0x3be0-BRI_SHIFT+BRI_BASE+j*0x70);
    }
}
