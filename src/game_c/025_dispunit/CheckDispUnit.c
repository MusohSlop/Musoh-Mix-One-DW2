#include "frame_parity.h"
#include "034_horse.h"
#include "009_gsfunc.h"
#include "020_stage.h"
#include "247_libvu0.h"

typedef unsigned int U;
typedef unsigned long long u64;
typedef struct Packet { char pad[0x30]; u64 tex; char pad1[0xa4]; int alpha; } Packet;
typedef struct Owner { char pad[0x15]; unsigned char kind; char pad1[1]; unsigned char check; char pad2[4]; unsigned char fading; unsigned char alive; } Owner;
typedef struct Disp Disp;
typedef struct DisplayFrame {
    char pad[0x34];
    Disp *display;
    HorseInfo *horse;
    unsigned short action;
    char gap3e[0x150 - 0x3e];
    sceVu0FVECTOR pos;
    char gap160[0x30];
    unsigned char visible;
} DisplayFrame;
struct Disp {
    char pad0[8];
    Owner *owner;
    GsCoord *coord;
    Packet *packet[2];
    union {
        DisplayFrame *frame;
        HorseInfo *horse;
    } actor;
    char pad1c[8];
    unsigned short fade;
    signed char visible;
    char pad27[5];
    short moving;
    short level;
    sceVu0FVECTOR screen;
    char tail[0x21e0 - 0x40];
};
typedef struct PlayerData { char pad[0x20]; Owner *unit; DisplayFrame *body; char pad1[4]; Disp *disp; } PlayerData;
extern PlayerData gPlayerData;
extern Disp *gDData;
extern sceVu0FMATRIX GsVCMATRIX;
extern float PROJECTION;
extern Disp *SetDispModel(Owner *);
struct HorseDisplay;
extern struct HorseDisplay *SetDispHorse(HorseInfo *);
extern int bInViewVolumeHorse(float *);
extern void revise_motion_pos(Disp *);
extern void AppearUnitItem(Owner *);
extern void SortDispList(void);

static __inline__ void release_disp(Disp *disp)
{
    if (disp) {
        DisplayFrame *unit;

        if (disp->moving > 0)
            revise_motion_pos(disp);
        unit = disp->actor.frame;
        disp->coord->parent = 0;
        disp->visible = 0;
        disp->owner = 0;
        disp->fade = 0;
        disp->moving = 0;
        if (unit) {
            DisplayFrame *detached;

            unit->visible = 0;
            detached = disp->actor.frame;
            disp->actor.frame = 0;
            detached->display = 0;
        }
    }
}

static __inline__ int check_view(const sceVu0FVECTOR pos, sceVu0FVECTOR screen)
{
    float limit, w, ylim, xlim, z;
    sceVu0FVECTOR in;
    limit = 196.0f;
    if ((gGameMode & 0x12) == 2)
        limit = 96.0f;
    in[0] = pos[0];
    in[1] = pos[1];
    in[2] = pos[2];
    in[3] = 1.0f;
    sceVu0ApplyMatrix(screen, GsVCMATRIX, in);
    z = screen[2];
    w = screen[3];
    ylim = w + PROJECTION * 0.6875f;
    xlim = w + PROJECTION * 0.4375f;
    if (limit < z && z < Fog_inf.ffar && screen[0] < xlim && -xlim < screen[0] &&
        screen[1] < ylim && -ylim < screen[1])
        return ((int)(z - limit) >> 6) + 1;
    return 0;
}

void CheckDispUnit(void)
{
    Disp *disp;
    int i;

    if ((gGameMode & 0x12) != 2 && !gPlayerData.body->visible)
        gPlayerData.disp = SetDispModel(gPlayerData.unit);
    {
        unsigned int last_slot_offset = 55 * sizeof(*disp);
        char *first_slot = (char *)gDData;

        disp = (Disp *)(first_slot + last_slot_offset);
    }
    for (i = 55; i >= 0; i--, disp--) {
        if (!disp->visible)
            continue;
        if (i < 28) {
            int level;
            Packet *packet;

            if (!disp->owner->check) {
                if (disp->actor.frame->horse)
                    SetDispHorse(disp->actor.frame->horse);
                continue;
            }
            level = check_view(disp->actor.frame->pos, disp->screen);
            disp->level = level;
            if ((short)level) {
                packet = disp->packet[DW2_FRAME_PARITY];
                if (disp->actor.frame->horse)
                    SetDispHorse(disp->actor.frame->horse);
                if (disp->owner->fading && (U)(disp->actor.frame->action - 47) < 2) {
                    if ((short)++disp->fade > 60) {
                        disp->owner->alive = 0;
                        if (disp->owner->kind == 1)
                            AppearUnitItem(disp->owner);
                    } else {
                        packet->tex = 0x44;
                        packet->alpha = ((60 - (short)disp->fade) << 7) / 60;
                    }
                }
                if (disp->owner->alive)
                    continue;
            }
        } else {
            disp->level = bInViewVolumeHorse(disp->actor.horse->previous);
            if (disp->level)
                continue;
        }
        release_disp(disp);
    }
    if (!(gGameMode & 6) || (gGameMode & 0x10))
        SortDispList();
}
