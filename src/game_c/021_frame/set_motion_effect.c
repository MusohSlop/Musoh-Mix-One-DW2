#include "frame_parity.h"
/* frame.c: set_motion_effect. Arrow release, sparks, hoof smoke/splash and motion sounds. */
#include "021_frame.h"
#include "region.h"

#define BUF (DW2_FRAME_PARITY)
#define FRAMES(f) ((float)(f)->motion_set->frames)

typedef float SmeVector[4] __attribute__((aligned(16)));

/* Bones of the mounted horse's model (0x90 bytes, double-buffered matrices). */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct SmeBone { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    unsigned char pad0[0x80];
    SmeVector *matrix[2];
    unsigned char pad88[0]; void *dw2_p88; unsigned char dw2_pad88_8c[4];
} SmeBone;
#else
typedef struct SmeBone {
    unsigned char pad0[0x80];
    SmeVector *matrix[2];
    unsigned char pad88[8];
} SmeBone;
#endif

extern SmeVector gShootPosition[2];
extern int use_player_bow(void);
extern void sceVu0ApplyMatrix(float *out, float (*m)[4], float *in);
struct Vector;
struct ArrowOwner;
extern int SetArrow2(struct Vector *position, struct Vector *angles,
                     struct ArrowOwner *owner, int mode);
extern void effect_hajiki(float *pos, float *dir);
extern void effect_hajiki_light(float *pos, float *dir);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void effect_smoke(float *, unsigned short, unsigned short, unsigned short, unsigned short, float);
#define effect_smoke(p, a, b, s, c, d) (effect_smoke)(p, a, b, c, d, s)   /* (the definition takes the scale last) */
#else
extern void effect_smoke(float *, unsigned short, unsigned short, float, unsigned short, unsigned short);
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void effect_sibuki(float *, unsigned short, unsigned short, unsigned short, unsigned short, float);
#define effect_sibuki(p, a, b, s, c, d) (effect_sibuki)(p, a, b, c, d, s)   /* (the definition takes the scale last) */
#else
extern void effect_sibuki(float *, unsigned short, unsigned short, float, unsigned short, unsigned short);
#endif
#if DW2_PAL
/* fptosi is a pure conversion: Europe keeps f->motion in saved registers across the frame tests */
extern int fptosi(float) __attribute__((const));
/* Europe (50 Hz): the motion frame counter advances 1.2 a frame, so the sound and effect frames are tested on
   the 50 Hz frame number fptosi(current / 1.2f), against the 60 Hz frame rescaled (DW2_FRAMES, at least 1). */
#define SME_NOW(f) fptosi((f)->current / 1.2f)
#else
extern int fptosi(float);
#define SME_NOW(f) fptosi((f)->current)
#endif
extern int rand(void);
extern void msSeOn3D(unsigned int channel, unsigned int id, unsigned char pitch, float *position);
extern void SetCharaVoice(unsigned char *unit, int voice);

void set_motion_effect(FrameUnit *u)
{
    float pos[2][4] __attribute__((aligned(16)));
#if DW2_PAL
    SmeVector d;                 /* Europe: the arrow position is built in pos[0] */
#define arrow pos[0]
#else
    SmeVector d, arrow;
#endif
    float m[4][4] __attribute__((aligned(16)));
    Frame *f;
    RideInfo *ride;
    unsigned int ground;
    unsigned short size;
    float *p;
    int se, t, bone, ch;
    float cur;
#if DW2_PAL
    float cur105;
    int frame;                   /* 50 Hz frame target of the voice and of the motion sound */
#endif

    if (u->bytes[40] == 26)
        return;
    f = &u->frame;
#if DW2_PAL
    if (fptosi(f->current / f->speed) == 1
#else
    if (f->current == f->speed
#endif
        && (f->motion == 100 || f->motion == 74 || f->motion == 75 || f->motion == 76)) {
        ee_unit_matrix(m);
        ee_vu0_rotzyx_trans(m, &f->view_count, &f->x);
        if (!u->bytes[23]) {
            use_player_bow();
            sceVu0ApplyMatrix(arrow, m, gShootPosition[0]);
        } else if (f->active) {
            sceVu0ApplyMatrix(arrow, m, gShootPosition[1]);
        } else {
            ee_copy16(arrow, &f->pivot_x);
        }
        SetArrow2((struct Vector *)arrow, (struct Vector *)&f->view_count,
                  (struct ArrowOwner *)u, f->motion == 100 ? 0 : f->motion - 74);
    }
    if (!f->active)
        return;
    ride = f->ride;
    ground = (ride->flags & 0x60) >> 5;
    cur = f->current;
#if DW2_PAL
    if ((f->motion == 110 && fptosi(cur / 1.2f) == 1)
        || (f->motion == 103 && fptosi(cur) >= fptosi(FRAMES(f) - f->speed))
        /* the 105 arm reads f->current into its own variable: gcse then inserts one load of f->current at
           the end of the first block (after its f->motion load) and cse2 folds the cur load into it */
        || (f->motion == 105 && fptosi(cur105 = f->current) >= fptosi(FRAMES(f) - f->speed))
        || (f->motion == 107 && SME_NOW(f) == DW2_FRAMES(27))) {
#else
    if ((f->motion == 110 && cur == f->speed)
        || (f->motion == 103 && f->current == FRAMES(f) - f->speed)
        || (f->motion == 105 && f->current == FRAMES(f) - f->speed)
        || (f->motion == 107 && *(p = &f->current) == 27.0f)) {
#endif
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
#if DW2_PAL
    if (((unsigned short)(f->motion - 14) < 2 && SME_NOW(f) == 1)
#else
    if (((unsigned short)(f->motion - 14) < 2 && f->current == f->speed)
#endif
        || (f->motion == 137 && (t = fptosi(f->current)) >= f->entry->se_frame
            && t < f->entry->se_frame + 20 && !(rand() & 7))) {
        SmeBone *bones;

        size = ride->depth < 128.0f ? 48 : 96;
        bones = (SmeBone *)ride->horse;
        p = bones[9].matrix[BUF ^ 1][3];
        pos[0][0] = p[0];
        pos[0][1] = p[1];
        pos[0][2] = p[2];
        pos[0][3] = 1.0f;
        p = bones[8].matrix[BUF ^ 1][3];
        pos[1][0] = p[0];
        pos[1][1] = p[1];
        pos[1][2] = p[2];
        pos[1][3] = 1.0f;
        switch (ground) {
        case 0:
            effect_smoke(pos[0], 166, 153, 40.0f, 134, size);
            effect_smoke(pos[1], 166, 153, 40.0f, 134, size);
            break;
        case 3:
            effect_sibuki(pos[0], 150, 160, 40.0f, 180, size);
            effect_sibuki(pos[1], 150, 160, 40.0f, 180, size);
            break;
        }
    }
    if (f->motion >= 128) {
        Animation *a;

#if DW2_PAL
        a = f->animation;
        /* the voice and sound frame targets share one function-scope variable */
        frame = DW2_FRAMES(a->voice_frame);
        if (frame <= 0)
            frame = 1;
        if (SME_NOW(f) == frame) {
#else
        if (fptosi(f->current) == (bone = (a = f->animation)->voice_frame)) {
#endif
            int voice = a->voice;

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
                SetCharaVoice(u->bytes, voice);
            f->voice = voice;
#if DW2_PAL
            /* FAKEMATCH: zero-byte use; frame stays live across voice, so voice keeps s0 and frame takes s1 */
            __asm__("" : : "r"(frame));
#endif
            a = f->animation;
        }
        if ((a->flags & 1) && SME_NOW(f) == 1)
            msSeOn3D(u->bytes[23] != 0, 22, 60, &f->pivot_x);
    }
    {
        ch = u->bytes[23] != 0;
#if DW2_PAL
        frame = DW2_FRAMES(f->entry->se_frame);
        if (frame <= 0)
            frame = 1;
        t = SME_NOW(f);
        if (t == frame) {
#else
        t = fptosi(f->current);
        if (t == f->entry->se_frame) {
#endif
            se = f->entry->se;
            if (se == 21)
                msSeOn3D(ch, 21, 60, &f->pivot_x);
            else
                msSeOn3D(ch, se, rand() % 4 + 58, &f->pivot_x);
        }
    }
#if DW2_PAL
    if ((unsigned short)(f->motion - 14) < 2 && SME_NOW(f) == 1)
#else
    if ((unsigned short)(f->motion - 14) < 2 && f->current == f->speed)
#endif
        se = 1;
    else if (f->motion == 5 || (unsigned short)(f->motion - 7) < 4) {
        int t = SME_NOW(f);
        if (t != 1) {
            if (t == DW2_FRAMES(21))
                se = 1;
            else
                se = -1;
        } else
            se = 0;
    } else
        se = -1;
    if (se != -1) {
        if (ground) {
            int ground_sound = se + 2;
            se = ground_sound + 2 * ground;
        }
        ch = !u->bytes[23] ? 2 : 3;
        msSeOn3D(ch, se, 60, &f->x);
    }
    if (f->motion == 5) {
        int t = SME_NOW(f);
        if (t == 1)
            bone = ride->side ? 9 : 8;
        else if (t == DW2_FRAMES(21))
            bone = ride->side ? 8 : 9;
        else
            bone = -1;
        if (bone != -1) {
            size = ride->depth < 128.0f ? 48 : 96;
            p = ((SmeBone *)ride->horse)[bone].matrix[BUF ^ 1][3];
            pos[0][0] = p[0];
            pos[0][1] = p[1];
            pos[0][2] = p[2];
            pos[0][3] = 1.0f;
            switch (ground) {
            case 0:
                effect_smoke(pos[0], 166, 153, 40.0f, 134, size);
                break;
            case 3:
                effect_sibuki(pos[0], 150, 160, 40.0f, 180, size);
                break;
            }
        }
    }
}
