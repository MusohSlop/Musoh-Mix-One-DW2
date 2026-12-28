#include "frame_parity.h"
#include "034_horse.h"
#include "009_gsfunc.h"
#include "020_stage.h"
#include "247_libvu0.h"
#include "disp_slots.h"   /* DISP_UNITS slots for units, then as many for horses (EVERY UNIT DRAWN on the PC) */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_unit_view.h"
#endif

typedef unsigned int U;
typedef unsigned long long u64;
typedef struct Packet { char pad[0x30]; u64 tex; char pad1[0xa4]; int alpha; } Packet;
typedef struct Owner { char pad[0x15]; unsigned char kind; char pad1[1]; unsigned char check; char pad2[4]; unsigned char fading; unsigned char alive; } Owner;
typedef struct Disp Disp;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): 021_frame.h Frame: display at 0x48, horse at 0x50, motion at 0x58, pivot at 0x180, active at 0x1c0 */
typedef struct DisplayFrame {
    char pad[0x20]; void *dw2_p20[5];
    Disp *display;
    HorseInfo *horse;
    unsigned short action;
    char gap3e[(__SIZEOF_POINTER__ == 8 ? 0x70 - 0x5a : 0x50 - 0x3e)];
    sceVu0FVECTOR root;       /* Frame.x, y, z, w (the point used to enter the list) */
    char gap60[(__SIZEOF_POINTER__ == 8 ? 0x180 - 0x80 : 0x150 - 0x60)];
    sceVu0FVECTOR pos;
    char gap160[0x30];
    unsigned char visible;
} DisplayFrame;
#else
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
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
#include "dw2_display_layout.h"
struct Disp {
    char pad0[8];
    Owner *owner;
    GsCoord *coord;
    Packet *packet[2];
    union {
        DisplayFrame *frame;
        HorseInfo *horse;
    } actor;
    void *model;
    char pad20[4];
    unsigned short fade;
    signed char visible;
    char pad27[5];
    short moving;
    short level;
    sceVu0FVECTOR screen;
    char pad40[0x3b0 - 0x40];
    Dw2DisplaySide side[2];
    Dw2DisplayState state;
};
DW2_DISPLAY_STRIDE(Disp, struct Disp);
DW2_DISPLAY_CHECK(DispScreen, DW2_DISPLAY_AT(struct Disp, screen, 0x30, 0x50));
DW2_DISPLAY_CHECK(DispSide, DW2_DISPLAY_AT(struct Disp, side, 0x3b0, 0x3d0));
#else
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
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct PlayerData { char pad[0x20]; Owner *unit; DisplayFrame *body; char pad1[0]; void *dw2_p28; Disp *disp; } PlayerData;
#else
typedef struct PlayerData { char pad[0x20]; Owner *unit; DisplayFrame *body; char pad1[4]; Disp *disp; } PlayerData;
#endif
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
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    ylim = dw2_unit_y(w, PROJECTION, 1);
    xlim = dw2_unit_x(w, PROJECTION, 1);
#else
    ylim = w + PROJECTION * 0.6875f;
    xlim = w + PROJECTION * 0.4375f;
#endif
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
        unsigned int last_slot_offset = (DISP_SLOTS - 1) * sizeof(*disp);
        char *first_slot = (char *)gDData;

        disp = (Disp *)(first_slot + last_slot_offset);
    }
    for (i = DISP_SLOTS - 1; i >= 0; i--, disp--) {
        if (!disp->visible)
            continue;
        if (i < DISP_UNITS) {
            int level;
            Packet *packet;

            if (!disp->owner->check) {
                if (disp->actor.frame->horse)
                    SetDispHorse(disp->actor.frame->horse);
                continue;
            }
            level = check_view(disp->actor.frame->pos, disp->screen);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
            /* Entries are grounded, but the animated pivot can bob outside
               the picture even at rest. Keep a visible root without moving
               the projected pivot used by the display and name plates. */
            if (!level && dw2_full_crowd()) {
                sceVu0FVECTOR root_screen;
                level = check_view(disp->actor.frame->root, root_screen);
            }
#endif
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
