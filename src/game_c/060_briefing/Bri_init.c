/* briefing.c: allocate the briefing scene and initialize both GS packet pages.
 * Matrix and packet helpers are recovered from their out-of-line siblings. */
#include "ee_macros.h"
#include "060_briefing.h"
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
    BriGour jr[4];                  /* 0xbd0 */
} BriPacket;


typedef float BriMatrix[4][4] __attribute__((aligned(16)));
typedef struct BriModels {
    unsigned char prefix[0x4050];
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
    BriLeader *leader;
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


typedef struct BriEvents { unsigned char prefix[0x6370]; BfVec4 event_position[4]; } BriEvents;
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
    ee_unit_matrix(unit);
    sceVu0RotMatrix(work,unit,rot);
    sceVu0NormalLightMatrix(normal,bf_light0,bf_light1,bf_light2);
    sceVu0MulMatrix(light,normal,work);
    sceVu0LightColorMatrix(color,bf_color0,bf_color1,bf_color2,bf_ambient);
    FlushCache(0);
}
static __inline__ void set_object(float m[4][4],float *rot,float *trans,float light[4][4],float scale)
{
    BriMatrix work, unit, normal;
    bri_set_matrix(m,rot,trans,scale);
    ee_unit_matrix(unit);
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
static __inline__ int clip(int value,int lo,int hi)
{
    if(value>hi)value=hi;
    if(value<lo)value=lo;
    return value;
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

static __inline__ void init_vif(unsigned int *p, unsigned int count)
{
    p[3] = count | 0x50000000;
    p[0] = 0x11000000;
    p[2] = 0;
    p[1] = 0;
}

static __inline__ void set_sptex_tag(u64 *tag, int n)
{
    tag[0] = SPTEX_TAG[0] + n;
    tag[1] = (SPTEX_TAG[1] & ~15ULL) | 7;
}

static __inline__ void set_gr_tag(u64 *tag, int n)
{
    tag[0] = GR_TAG[0] + n;
    tag[1] = GR_TAG[1];
}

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
    int *flags=(int *)((char *)brbuf+0x3f88);
    KPutsStandard();
    for(i=49;i>=0;i--)flags[i]=0;
}
void Bri_init(int mode)
{
    int i,j,k,n;
    BriLeader *leader;
    BriGroup *g;
    SetClearColor(0,0,0);
    brbuf=memalign(16,sizeof(BriefingBuf));
    FlushCache(0);
    brbuf->menu_count=6;
    brbuf->mode6618=mode;
    brbuf->player=-1;
    brbuf->game=(MD_INT(0x3e98)==1);
    brbuf->time=0;
    brbuf->selection_anim=0;
    brbuf->stage6628=0;
    brbuf->enemy_player=-1;
    {int k=0;for(j=0;j<6;){brbuf->menu[k]=0;brbuf->old_menu[k]=0;j++;k=j;}}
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
    {int k=0;for(j=0;j<54;){
        brbuf->state[k]=0;
        brbuf->object_kind[k]=0;
        g_init_MatRotPos(models()->model[j],models()->rot[j],models()->pos[j]);
        j++;k=j;
    }}
    for(i=0;i<2;i++){
        get_jh_id(i,0);n=i*12;
        for(j=0,k=0;j<12;j++,k=j){
            int active=check_on_game(i,k);
            if(active>=4){
                int group_id=((BriGeneral (*)[12])maindata)[i][j].group;
                g=&group_info[i][group_id];
                if(g->leader->player==0){brbuf->player=j;brbuf->enemy_player=group_id;}

                if(active<5)continue;
                brbuf->group_id[n]=group_id;
                if(mode==0){
                    leader=g->leader;
                    if(leader->active==0)continue;
                    models()->rot[n][0]=0.0f;models()->rot[n][1]=bf_obj_dir[leader->direction];
                    models()->rot[n][2]=0.0f;models()->rot[n][3]=1.0f;
                    models()->pos[n][0]=leader->x-400.0f;models()->pos[n][2]=leader->z-400.0f;
                }else{
                    if(g->count==0)continue;
                    leader=g->leader;
                    models()->rot[n][0]=0.0f;models()->rot[n][1]=g->angle;
                    models()->rot[n][2]=0.0f;models()->rot[n][3]=1.0f;
                    models()->pos[n][0]=g->x/100.0f-400.0f;
                    models()->pos[n][2]=g->z/100.0f-400.0f;
                }
                if(leader->player==0){brbuf->object_kind[n]=4;brbuf->object_scale[n]=1.0f;}
                else{float scale=0.7f;brbuf->object_kind[n]=bf_team[i];if(g->type==0)scale=1.0f;brbuf->object_scale[n]=scale;}
                {float h=object_height(brbuf->object_kind[n]);
                models()->pos[n][1]=h;}
                set_object(models()->model[n],models()->rot[n],models()->pos[n],models()->light[n],brbuf->object_scale[n]);
                n++;if(n>=(i+1)*12)break;
            }
        }
    }
    if(brbuf->player<0){
        float player_height = -12.0f;
        for(j=0,k=0;j<255;j++,k=j){
            g=&group_info[0][k];


            if(g->leader->player==0){
                brbuf->player=11;
                brbuf->enemy_player=j;
                n=general_marker(0,11);
                brbuf->group_id[n]=j;
                if(mode==0){
                    BriLeader *leader=g->leader;
                    models()->rot[n][0]=0.0f;models()->rot[n][1]=bf_obj_dir[leader->direction];
                    models()->rot[n][2]=0.0f;models()->rot[n][3]=1.0f;
                    models()->pos[n][0]=leader->x-400.0f;models()->pos[n][2]=leader->z-400.0f;
                }else{
                    models()->rot[n][0]=0.0f;models()->rot[n][1]=g->angle;
                    models()->rot[n][2]=0.0f;models()->rot[n][3]=1.0f;
                    models()->pos[n][0]=g->x/100.0f-400.0f;models()->pos[n][2]=g->z/100.0f-400.0f;
                }
                brbuf->object_scale[n]=1.0f;
                models()->pos[n][1]=player_height;
                brbuf->object_kind[n]=4;
                set_object(models()->model[n],models()->rot[n],models()->pos[n],models()->light[n],brbuf->object_scale[n]);
                break;
            }
        }
    }
    g_set_smallmap_kyoten(models()->model,models()->rot,models()->pos,brbuf->object_scale,brbuf->object_kind,brbuf->state,brbuf->bases,models()->light);
    set_objalpha(0);set_briefing_model(0);brbuf->frame_count=0;
    if(mode==1){
        for(j=0,k=0;j<4;j++,k=j){

            unsigned char *event=situ_save_data+k*0x110;
            brbuf->event_data[k]=0;
            if(*(signed char *)event){
                ((BriEvents *)brbuf)->event_position[brbuf->frame_count][0]=*(float *)(event+0x100)/100.0f-400.0f;
                ((BriEvents *)brbuf)->event_position[brbuf->frame_count][1]=0.0f;
                ((BriEvents *)brbuf)->event_position[brbuf->frame_count][2]=*(float *)(event+0x104)/100.0f-400.0f;
                ((BriEvents *)brbuf)->event_position[brbuf->frame_count][3]=1.0f;
                brbuf->event_data[brbuf->frame_count]=event;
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
        unsigned char *status=gstatus+brbuf->general*0x30;
        brbuf->hp=*(short *)(status+0x17b0);
        brbuf->attack=status[0x17b2];
        brbuf->defense=status[0x17b3];
    }
    else{brbuf->hp=MD_INT(0x3ddc);brbuf->attack=MD_INT(0x3dd4);brbuf->defense=MD_INT(0x3dd8);}
    mem_lev_up(MD_INT(0x3de8)+MD_INT(0x3de4));
    brbuf->memory_count=MD_INT(0x3e10);
    clip_ptr(&brbuf->memory_count,0,3);
    if(brbuf->mode6618==0){j=brbuf->memory_count*2+2;clip_ptr(&j,2,9);}
    else{j=group_info[0][maindata[0x3e38]].count-1;clip_ptr(&j,0,9);}

    brbuf->level=j;
    brbuf->next_level=j;

    {int lv=MD_INT(0x3e14);
    brbuf->memory_level=lv;
    j=mem_lev_to[lv][0];
    brbuf->rank=(mem_lev_to[1][0]<j)+(mem_lev_to[2][0]<j)+(mem_lev_to[3][0]<j);
    brbuf->memory_value=MD_INT(0x3e18);
    brbuf->next_hp=MD_INT(0x3e1c)*30+(lv*10+150);}

    brbuf->next_attack=MD_INT(0x3e20)*30+80;
    brbuf->next_defense=MD_INT(0x3e24)*30+80;
    clip_ptr(&brbuf->next_hp,0,400);clip_ptr(&brbuf->next_attack,0,255);clip_ptr(&brbuf->next_defense,0,255);
    for(j=0;j<2;j++){
        BriPacket *p;
        int rect[4];
        BriGour *g;
        short *xy;
        g_set_DefMenuEnv((char *)brbuf+0x20a0+j*0x90);
        SetAlphaEnv((u64 *)((char *)brbuf+0x20a0+j*0x90)+8,2,128,128,1);
        g_make_mode_moji_vifgt((char *)brbuf+j*0x5a0);
        p=(BriPacket *)((char *)brbuf+0x21c0+j*0xd10);
        FlushCache(0);
        init_vif(p->vif,0xd0);
        set_sptex_tag(p->gif,14);
        for(i=0;i<14;i++){
            BriSprt *s=&p->spr[i];
            g_init_SpriTex(s,*(bf_sp_data[i]+8)+80);
            set_init_data(rect,bf_sp_data[i],gResV_div);add_gscreen(rect);sll_4(rect);set_sprt_xyz(s,rect,0xfff8);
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
        set_gr_tag(p->tag830,9);
        g=&p->gour[0];
        init_gour(g,1);set_init_data(rect,bf_g_xy[0],gResV_div);
        add_gscreen(rect);sll_4(rect);set_gour_xyz(g,rect,0xfff8);set_gour_col(g,BLACK);
        xy=bf_g_xy[3];
        for(i=0;i<2;i++){
            BriLine *line;

            g=&p->gour[7+i];
            init_gour(g,1);set_init_data(rect,xy,gResV_div);add_gscreen(rect);sll_4(rect);set_gour_xyz(g,rect,0xfff0);set_gour_col(g,BLACK);
            line=&((BriLine (*)[2])((char *)brbuf+0x3cc0))[j][i];


            line->vif[0]=0x11000000;
            line->vif[1]=0;
            line->vif[2]=0;
            line->vif[3]=0x50000007;
            line->gif[0]=LS5_TAG[0];
            line->gif[1]=LS5_TAG[1];
            line->gif[2]=0x30a;
            {
            int x,y;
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
            xy+=4;
        }
        g_init_briefing_stagename_back(&p->gour[1]);
        g=&p->gour[3];
        init_gour(g,1);rect[0]=rect[1]=rect[2]=rect[3]=0;set_gour_xyz(g,rect,0xfff8);
        g->v[1].rgba=g->v[0].rgba=0x180606060ULL;
        g->v[3].rgba=g->v[2].rgba=0x180200000ULL;

        g=&p->gour[4];
        init_gour(g,1);set_gour_xyz(g,rect,0xfff8);
        g->v[3].rgba=g->v[2].rgba=(g-1)->v[0].rgba;
        g->v[1].rgba=g->v[0].rgba=(g-1)->v[2].rgba;

        g=&p->gour[5];
        init_gour(g,1);set_init_data(rect,bf_g_xy[1],gResV_div);add_gscreen(rect);sll_4(rect);set_gour_xyz(g,rect,0xfff8);set_gour_col(g,BLACK);
        g=&p->gour[6];
        init_gour(g,1);set_init_data(rect,bf_g_xy[2],gResV_div);add_gscreen(rect);sll_4(rect);set_gour_xyz(g,rect,0xfff8);set_gour_col(g,BLACK);

        p->tagbc0[0]=GR_TAG[0]+4;
        p->tagbc0[1]=GR_TAG[1];
        g=p->jr;
        for(i=0;i<4;i++,g++){
            init_gour(g,1);rect[0]=rect[1]=rect[2]=rect[3]=0;set_gour_xyz(g,rect,0xfff8);set_gour_col(g,BLACK);
        }

        selgifcnt=1;
        set_gr_tag(p->tagb10,2);
        {
            BriGour *g = p->sel;
            short (*style)[9] = bf_sp_data + 3;
            int m;

            for (m = 0; m < 2; m++, g++, style++) {
                int x, x0, x2, y0, y1, y3;

                init_gour(g, 1);
                x = (*style)[0];
                { int gx = gScreenX; if (m >= selgifcnt) { int t = x + 16; x = gx + t; } else x = gx + x; }

                x0 = (m < selgifcnt ? x + 16 : x) << 4;
                x2 = (m >= selgifcnt ? x + 16 : x) << 4;
                y0 = (*style)[1] / gResV_div;
                g->v[0].x = x0;
                g->v[0].y = (y0 + gScreenY) << 4;
                g->v[0].z = 0xffff;
                y1 = (((*style)[1] + 16) / gResV_div + gScreenY) << 4;
                y3 = (((*style)[1] + 32) / gResV_div + gScreenY) << 4;
                g->v[2].x = x2;
                { int xx = g->v[0].x; g->v[1].x = xx; g->v[3].x = xx; }
                g->v[1].z = 0xffff; g->v[2].z = 0xffff; g->v[3].z = 0xffff;
                set_gour_col(g, BLACK);
                g->v[1].y = y1;
                g->v[2].y = y1;
                g->v[3].y = y3;
            }
        }
        g_init_briefing_back((char *)brbuf+0x3be0+j*0x70);
    }
}
