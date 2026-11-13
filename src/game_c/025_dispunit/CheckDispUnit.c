typedef unsigned int U;
typedef unsigned long long u64;
typedef struct Packet { char pad[0x30]; u64 tex; char pad1[0xa4]; int alpha; } Packet;
typedef struct Coord { char pad[0x88]; void *parent; } Coord;
typedef struct Owner { char pad[0x15]; unsigned char kind; char pad1[1]; unsigned char check; char pad2[4]; unsigned char fading; unsigned char alive; } Owner;
typedef struct Unit { char pad[0x34]; void *display; void *horse; unsigned short action; char pad1[0x112]; float pos[4]; char pad2[0x30]; unsigned char visible; } Unit;
typedef struct Disp {
    char pad0[8];
    Owner *owner;
    Coord *coord;
    Packet *packet[2];
    Unit *unit;
    char pad1c[8];
    unsigned short fade;
    signed char visible;
    char pad27[5];
    short moving;
    short level;
    float screen[4];
    char tail[0x21e0 - 0x40];
} Disp;
typedef struct PlayerData { char pad[0x20]; void *unit; Unit *body; char pad1[4]; Disp *disp; } PlayerData;
typedef struct FogInf { float pad[3]; float far; } FogInf;
extern PlayerData gPlayerData;
extern Disp *gDData;
extern U gGameMode;
extern FogInf Fog_inf;
extern float GsVCMATRIX[4][4];
extern float PROJECTION;
extern Disp *SetDispModel(void *);
extern void SetDispHorse(void *);
extern short bInViewVolumeHorse(float *);
extern void sceVu0ApplyMatrix(float *, float (*)[4], float *);
extern void revise_motion_pos(Disp *);
extern void AppearUnitItem(Owner *);
extern void SortDispList(void);

static __inline__ void release_disp(Disp *disp)
{
    if (disp) {
        Unit *unit;

        if (disp->moving > 0)
            revise_motion_pos(disp);
        unit = disp->unit;
        disp->coord->parent = 0;
        disp->visible = 0;
        disp->owner = 0;
        disp->fade = 0;
        disp->moving = 0;
        if (unit) {
            unit->visible = 0;
            unit = disp->unit;
            disp->unit = 0;
            unit->display = 0;
        }
    }
}

void CheckDispUnit(void)
{
    Disp *disp;
    int i;

    if ((gGameMode & 0x12) != 2 && !gPlayerData.body->visible)
        gPlayerData.disp = SetDispModel(gPlayerData.unit);
    disp = gDData + 55;
    for (i = 55; i >= 0; i--, disp--) {
        if (!disp->visible)
            continue;
        if (i < 28) {
            float limit, in[4], w, ylim, xlim, z;
            short level;
            Packet *packet;
            float *screen, *pos;

            if (!disp->owner->check) {
                if (disp->unit->horse)
                    SetDispHorse(disp->unit->horse);
                continue;
            }
            screen = disp->screen;
            limit = 196.0f;
            if ((gGameMode & 0x12) == 2)
                limit = 96.0f;
            pos = disp->unit->pos;
            in[0] = pos[0];
            in[1] = pos[1];
            in[2] = pos[2];
            in[3] = 1.0f;
            sceVu0ApplyMatrix(screen, GsVCMATRIX, in);
            z = screen[2];
            w = screen[3];
            ylim = w + PROJECTION * 0.6875f;
            xlim = w + PROJECTION * 0.4375f;
            level = 0;
            if (limit < z && z < Fog_inf.far && disp->screen[0] < xlim && -xlim < disp->screen[0] &&
                screen[1] < ylim && -ylim < screen[1])
                level = ((int)(z - limit) >> 6) + 1;
            disp->level = level;
            if (level) {
                packet = disp->packet[*(int *)0x70003ffc];
                if (disp->unit->horse)
                    SetDispHorse(disp->unit->horse);
                if (disp->owner->fading && (U)(disp->unit->action - 47) < 2) {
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
            disp->level = bInViewVolumeHorse(disp->unit->pos);
            if (disp->level)
                continue;
        }
        release_disp(disp);
    }
    if (!(gGameMode & 6) || (gGameMode & 0x10))
        SortDispList();
}
