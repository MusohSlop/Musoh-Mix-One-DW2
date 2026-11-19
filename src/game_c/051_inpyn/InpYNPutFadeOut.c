/* Draft imported from legacy dw2-worktrees/slot-C/src/slot_C43_nearmiss.c (wave 2, n5c). */
typedef struct { int enabled; int rest[9]; } Animation;
typedef struct {
    unsigned char prefix[0x1100];
    int active;
    unsigned char gap1104[12];
    int wait;
    unsigned char gap1114[0x10c];
    int time;
    unsigned char gap1224[8];
    Animation animation[14][2];
    int visible[14];
    unsigned char tail[12];
} Dialog;
typedef struct {
    unsigned long long header[2];
    struct { unsigned long long color,x,y; } vertex[4];
    unsigned char tail[32];
} Quad;
extern Dialog *iyncp;
extern int Kajyuu(int,int,int,int);
void InpYNPutFadeOut(int frame)
{
    unsigned int i,j;
    int alpha, frame_offset;
    Quad *quad;
    int *vis;
    Animation *an0;
    if (iyncp->time==16) {
        an0=iyncp->animation[0];
        i=0;
        vis=iyncp->visible;
        clear_all:
        vis[i]=0;
        for (j=0;j<2;j++) an0[i*2+j].enabled=0;
        i++;
        if (i<14) goto clear_all;
        iyncp->active=iyncp->wait?4:0;
    } else {
        if (!iyncp->time) {
            i=9;
            vis=iyncp->visible;
            an0=iyncp->animation[0];
            clear_some:
            vis[i]=0;
            for (j=0;j<2;j++) an0[i*2+j].enabled=0;
            i++;
            if (i<14) goto clear_some;
        }
        alpha=Kajyuu(128,15-iyncp->time,0,iyncp->time);
        frame_offset = frame * sizeof(Quad[14]);
        frame_offset += 0x160;
        quad = (Quad *)((unsigned char *)iyncp + frame_offset);
        for (i=0;i<9;i++) {
            iyncp->visible[i]=1;
            quad->vertex[0].color=(quad->vertex[0].color&0xffffffff00ffffffULL)|(unsigned long long)(alpha<<24);
            quad->vertex[1].color=(quad->vertex[1].color&0xffffffff00ffffffULL)|(unsigned long long)(alpha<<24);
            quad->vertex[2].color=(quad->vertex[2].color&0xffffffff00ffffffULL)|(unsigned long long)(alpha<<24);
            quad->vertex[3].color=(quad->vertex[3].color&0xffffffff00ffffffULL)|(unsigned long long)(alpha<<24);
            quad++;
        }
    }
}
