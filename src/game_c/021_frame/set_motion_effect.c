/* frame.c: set_motion_effect. Arrow release, sparks, hoof smoke/splash and motion sounds. */
#include "021_frame.h"

#define BUF (*(int *)0x70003ffc)
#define FRAMES(f) ((float)(f)->motion_set->frames)

/* Bones of the mounted horse's model (0x90 bytes, double-buffered matrices). */
typedef struct SmeBone {
    unsigned char pad0[0x80];
    float *matrix[2];
    unsigned char pad88[8];
} SmeBone;

extern float gShootPosition[];
extern void use_player_bow(void);
extern void sceVu0ApplyMatrix(float *out, float (*m)[4], float *in);
extern void SetArrow2(float *pos, void *rot, FrameUnit *unit, int type);
extern void effect_hajiki(float *pos, float *dir);
extern void effect_hajiki_light(float *pos, float *dir);
extern void effect_smoke(float *, unsigned short, unsigned short, unsigned short, unsigned short, float);
extern void effect_sibuki(float *, unsigned short, unsigned short, unsigned short, unsigned short, float);
extern int fptosi(float);
extern int rand(void);
extern void msSeOn3D(int, int, unsigned char, float *);
extern void SetCharaVoice(FrameUnit *unit, int voice);

typedef float SmeVector[4] __attribute__((aligned(16)));

void set_motion_effect(FrameUnit *u)
{
    float pos[2][4] __attribute__((aligned(16)));
    SmeVector d, arrow;
    float m[4][4] __attribute__((aligned(16)));
    Frame *f = &u->frame;
    RideInfo *ride;
    unsigned int ground;
    unsigned short size;
    float *p;
    int se, t, bone;

    if (u->bytes[40] == 26)
        return;
    if (f->current == f->speed
        && (f->motion == 100 || f->motion == 74 || f->motion == 75 || f->motion == 76)) {
        float *rot;

        ee_unit_matrix(m);
        rot = (float *)&f->view_count;
        ee_vu0_rotzyx_trans(m, rot, &f->x);
        if (!u->bytes[23]) {
            use_player_bow();
            sceVu0ApplyMatrix(arrow, m, gShootPosition);
            p = arrow;
        } else if (f->active) {
            sceVu0ApplyMatrix(arrow, m, &gShootPosition[4]);
            p = arrow;
        } else {
            p = arrow;
            ee_copy16(p, &f->pivot_x);
        }
        SetArrow2(p, rot, u, f->motion == 100 ? 0 : f->motion - 74);
    }
    if (!f->active)
        return;
    ride = f->ride;
    ground = (ride->flags & 0x60) >> 5;
    if ((f->motion == 110 && f->current == f->speed)
        || (f->motion == 103 && f->current == FRAMES(f) - f->speed)
        || (f->motion == 105 && f->current == FRAMES(f) - f->speed)
        || (f->motion == 107 && f->current == 27.0f)) {
        pos[0][0] = 0.0f;
        pos[0][1] = -50.0f;
        pos[0][2] = -100.0f;
        pos[0][3] = 1.0f;
        sceVu0ApplyMatrix(pos[0], f->matrix[BUF], pos[0]);
        ee_vsub_xyzw(d, &f->pivot_x, pos[0]);
        if (!u->bytes[23])
            effect_hajiki(pos[0], d);
        else
            effect_hajiki_light(pos[0], d);
    }
    if (((unsigned short)(f->motion - 14) < 2 && f->current == f->speed)
        || (f->motion == 137 && (t = fptosi(f->current)) >= f->entry->se_frame
            && t < f->entry->se_frame + 20 && !(rand() & 7))) {
        SmeBone *bones;

        size = 96;
        if (ride->depth < 128.0f)
            size = 48;
        bones = (SmeBone *)ride->horse;
        p = bones[9].matrix[BUF ^ 1] + 12;
        pos[0][0] = p[0];
        pos[0][1] = p[1];
        pos[0][2] = p[2];
        pos[0][3] = 1.0f;
        p = bones[8].matrix[BUF ^ 1] + 12;
        pos[1][0] = p[0];
        pos[1][1] = p[1];
        pos[1][2] = p[2];
        pos[1][3] = 1.0f;
        switch (ground) {
        case 0:
            effect_smoke(pos[0], 166, 153, 134, size, 60.0f);
            effect_smoke(pos[1], 166, 153, 134, size, 60.0f);
            break;
        case 3:
            effect_sibuki(pos[0], 150, 160, 180, size, 60.0f);
            effect_sibuki(pos[1], 150, 160, 180, size, 60.0f);
            break;
        }
    }
    if (f->motion >= 128) {
        if (fptosi(f->current) == f->animation->voice_frame) {
            int voice = f->animation->voice;

            switch (voice) {
            case 0:
                voice = rand() % 4 % 3;
                if (voice == 2)
                    voice = -1;
                break;
            case 1:
                voice = (rand() % 4 + 1) % 3;
                if (voice == 2)
                    voice = -1;
                break;
            }
            if (voice >= 0)
                SetCharaVoice(u, voice);
            f->voice = voice;
        }
        if ((f->animation->flags & 1) && fptosi(f->current) == 1)
            msSeOn3D(u->bytes[23] != 0, 22, 60, &f->pivot_x);
    }
    {
        int npc = u->bytes[23] != 0;

        if (fptosi(f->current) == f->entry->se_frame) {
            se = f->entry->se;
            if (se == 21)
                msSeOn3D(npc, 21, 60, &f->pivot_x);
            else
                msSeOn3D(npc, se, rand() % 4 + 58, &f->pivot_x);
        }
    }
    if ((unsigned short)(f->motion - 14) < 2 && f->current == f->speed)
        se = 1;
    else if (f->motion == 5 || (unsigned short)(f->motion - 7) < 4) {
        t = fptosi(f->current);
        if (t == 1)
            se = 0;
        else
            se = t == 21 ? 1 : -1;
    } else
        se = -1;
    if (se != -1) {
        if (ground)
            se = se + 2 + ground * 2;
        msSeOn3D(u->bytes[23] ? 3 : 2, se, 60, &f->x);
    }
    if (f->motion == 5) {
        t = fptosi(f->current);
        if (t == 1)
            bone = ride->side ? 9 : 8;
        else if (t == 21)
            bone = ride->side ? 8 : 9;
        else
            bone = -1;
        if (bone != -1) {
            size = 96;
            if (ride->depth < 128.0f)
                size = 48;
            p = ((SmeBone *)ride->horse)[bone].matrix[BUF ^ 1] + 12;
            pos[0][0] = p[0];
            pos[0][1] = p[1];
            pos[0][2] = p[2];
            pos[0][3] = 1.0f;
            switch (ground) {
            case 0:
                effect_smoke(pos[0], 166, 153, 134, size, 60.0f);
                break;
            case 3:
                effect_sibuki(pos[0], 150, 160, 180, size, 60.0f);
                break;
            }
        }
    }
}
