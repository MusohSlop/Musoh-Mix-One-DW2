/* Event command dispatch and camera playback. Layouts and VU operations follow the Japanese ELF. */
#include "region.h"
#include "004_view.h"
typedef signed char s8; typedef unsigned char u8;
typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
#define NULL ((void *)0)
#define FIELD(p,t,off) (*(t)((char *)(p)+(off)))
typedef struct EventBaseParameters {
    s32 x, y, z, angle;
} EventBaseParameters;

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the list objects' x86-64 layout (include/dw2_listobj.h): the scheduler a cont-list object (command
   and camera at 0x70/0x78, the run callback at 0x80), the actor an event robot (the battle unit at 0x20, its
   frame's pointers named: unit_algo_one.c's Unit, 048_event.h's EvMotion; parameters at 0x2b0, callbacks 0x2d0) */
typedef struct EventScript {
    u16 reserved00, id;
    char reserved04[4];
    void *dw2_next, *dw2_prev;
    char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    u16 frame, next_frame;
    char reserved14[0x48];
    s16 *command;
    void *camera;
} EventScript;

typedef struct EventMotionState { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    float frame;
    char reserved04[8];
    float move_angle;
    float move_speed;
    float vertical_speed;
    char reserved18[8];
    void *dw2_p20[6];
    struct EventMotionState *horse;
    char reserved3c[4];
    char dw2_a40[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    char dw2_reserved40[4];
    float heading;
    char reserved48[8];
    float position[4];
} EventMotionState;
#else
typedef struct EventScript {
    u16 reserved00, id;
    char reserved04[12];
    u16 frame, next_frame;
    char reserved14[0x48];
    s16 *command;
    void *camera;
} EventScript;

typedef struct EventMotionState {
    float frame;
    char reserved04[8];
    float move_angle;
    float move_speed;
    float vertical_speed;
    char reserved18[0x20];
    struct EventMotionState *horse;
    char reserved3c[8];
    float heading;
    char reserved48[8];
    float position[4];
} EventMotionState;
#endif

typedef struct EventMotionModel {
    char reserved00[0x14];
    u8 id;
    u8 reserved15;
    u8 visible, kind;
    char reserved18[2];
    u8 state;
    u8 reserved1b;
    u8 setup_flags, enabled;
    char reserved1e[7];
    u8 model_id, property2, property3, motion_type, motion_flags, property5;
    char reserved2b[0x25];
    EventMotionState motion;
} EventMotionModel;

typedef struct EventActorParameters {
    char reserved00[0x10];
    u8 first_mask, second_mask;
    char reserved12[0xe];
} EventActorParameters;

typedef void (*EventCallback)(void *);

#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct EventMotionActor { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
    char reserved00[0x8];
    void *dw2_next, *dw2_prev;
    EventMotionModel model;
    char reservedc0[96]; void *dw2_p120[3]; char dw2_reservedc0_12c[4]; char dw2_a130[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_reservedc0_130[220];
    void *dw2_p1fc;
    char dw2_reserved200[0x1c];
    void *dw2_p21c;
    char dw2_reserved220[0x30];
    EventActorParameters parameters;
    EventCallback update, draw;
} EventMotionActor;
#else
typedef struct EventMotionActor {
    char reserved00[0x10];
    EventMotionModel model;
    char reservedc0[0x1a0];
    EventActorParameters parameters;
    EventCallback update, draw;
} EventMotionActor;
#endif

typedef struct EventManager {
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
    /* PC (64-bit): 059_evefunc.h MotEveData: bgm_fade at 0x7b8, the text cursor pointer at 0x7c8 */
    char reserved000[__SIZEOF_POINTER__ == 8 ? 0x7b8 : 0x6a4];
    int bgm_fade, bgm_count, bgm_target, bgm_start;
    void *dw2_p6b4; char reserved6b8[16];
#else
    char reserved000[0x6a4];
    int bgm_fade, bgm_count, bgm_target, bgm_start;
    char reserved6b4[20];
#endif
    int stack_count;
    float angle;
    int kind, name_stage, mode;
    char reserved6dc[16];
    int camera_running;
    float camera_frame;
    int wide;
} EventManager;

extern u8 EndEventDeadFlag_evcont[], EndEventDeadFlag_rob;
extern VuMatrix EvBaseMATRIX;
extern float EvBaseYANG;
extern void *EvrobLiveID[];
extern int _nGeneHorseMot[], _nGeneMot[];
extern int gGameModeSet;
extern u8 maindata[];
extern u8 unit_data_table[256][7];
extern void set_evrob(void *), draw_evrob(void *);
extern EventManager *g_EventGetManagerPtr(void);
extern void *getList(unsigned short);
extern int g_EventGetEndFlag(void), g_EventGetFadeFlag(void), g_EventCheckStack(void), g_EventGetFadeType(void);
extern void InitUnitEvent(void), g_InitEventData(void), g_ClearEventData(void *), UnlinkList(void *), PopOfViewData(void), RecoverUnitEvent(void), KPutsStandard(void), kanji_fade(int), fade_start(int,int,int);
extern void g_SetEventStgEfctStat(int), g_EventSetBaseDynamic(int,float *,float *);
extern void sceVu0TransMatrix(VuMatrix,VuMatrix,VuVector);
extern void dismount_horse(void *), init_motion_table(void *,int), change_motion_type(void *,int);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void set_motion(float,int,void *), set_next_motion(int,void *,float);   /* as defined: set_next_motion takes the float last */
#define set_next_motion(f, m, w) (set_next_motion)(m, w, f)
#else
extern void set_motion(float,int,void *), set_next_motion(float,int,void *);
#endif
extern int RideHorse(void *,void *);
extern void GetOriginalWeaponID(int,int *,int *), g_EventRunArc(void *), g_EventRotateUnit(unsigned int,float), g_EventArrowAim(unsigned short,float,float);
extern void g_SetEventSpecial(void *,void *,float), g_SetEventSuper(int,int,int,int,int,int,int);
extern void g_EventSaveFadeType(int), g_EventSetFadeFlag(int), g_EventSetEndFlag(int), g_EventSetCancelFlag(int), g_EventSetFinishFlag(int);
extern void msVoiceOn(unsigned int,unsigned int,int,unsigned char,unsigned char), msSeOnIdEvent(int,int,unsigned char,unsigned char,unsigned char,unsigned char), g_EventSoundSeData(void *);
extern void g_EventSoundStopID(void *), msSeOff(int), g_EventSoundFadeSet(void *), msSetBgmFading(int,int), kSndWrapBGMstop(void);
extern void set_sight_stage_range(float,float), g_EventShootArrowTarget(int,int,int,int,int,int), g_EventShowShip(int,int,int), g_EventMoveShip(int,float), g_EventShootCatapult(void *), SetMobjEventFlag(int), g_EventShowObject(int,int,int);
extern int fptosi(float);
extern s16 *g_EventSetIf(s16 *), *g_EventSetElse(s16 *);
extern void g_EventSetEndIf(s16 *), SetVibration(int,int,int), event_flag_on(int), event_flag_off(void), g_EventFlagSwing(void *), g_EventSetMakeMouth(unsigned char,int,int,int), set_face_anim(unsigned char,unsigned char,unsigned char), SetMobjEventMobj(void *,float *);
extern void g_SetEventName(int,int), g_SetEventNameDynamic(int,int,int), g_ClearEventName(int), g_EventChangeLight(float,float);
extern void playback_camera(void *,View *,float), SetCameraPos(float *), SetCameraInt(float *), SetCameraVsAng(float), SetCameraZAng(float), g_EventExecuteData(void);

static __inline__ float normalize_heading(float angle)
{
    float result;
    if (angle > 3.1415927f) {
        result = angle - 6.2831855f;
    } else {
        result = angle;
        if (result <= -3.1415927f)
            result += 6.2831855f;
    }
    return result;
}

static __inline__ float event_actor_heading(s16 degrees, float *angle)
{
    float radians = (float)degrees * 3.1415927f / 180.0f;
    float sine = ee_vu0_sin(radians);
    float cosine = -ee_vu0_cos(radians);
    float heading = ee_vu0_atan2(sine, cosine) + EvBaseYANG;
    *angle = heading;
    return normalize_heading(*angle);
}

static __inline__ void publish_event_actor(EventMotionActor *actor)
{
    EventActorParameters *parameters = &actor->parameters;
    parameters->second_mask = parameters->first_mask = 31;
    actor->update = set_evrob;
    actor->draw = draw_evrob;
}

static __inline__ unsigned int event_weapon_id(unsigned int value, unsigned int count)
{
    return value < count ? value : count - 1;
}

typedef struct EventSoundCommand {
    s16 opcode, type, id, offset;
    u8 pan, reserved09, volume, reserved0b, channel, reserved0d;
} EventSoundCommand;

void _SetEvScheduler(EventScript *arg0) {
    View camera;
    VuVector basepos, normal;
    float angle;
    int *ground0, *ground1;
    s32 weapon0;
    s32 weapon1;
    EventScript *event;
    s32 horse;
    s32 motion;
    s32 loop;
    s32 horse_motion;
    s32 parent_horse;
    s32 parent_motion;
    s32 parent_loop;
    s32 parent_horse_motion;
    f32 *camera_pos;
    f32 *camera_at;
    EventMotionState *temp_s1;
    EventMotionState *temp_s1_2;
    EventMotionState *temp_s1_3;
    EventMotionState *temp_s1_4;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f24;
    f32 temp_f2;
    f32 var_f12;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f20;
    f32 var_f21;
    f32 var_f2_2;
    f32 var_f3;
    int temp_s1_9;
    int temp_s2_5;
    s16 temp_s3_6;
    s32 temp_a0_4;
    EventMotionActor *bounds_actor;
    s32 temp_s1_10;
    s32 temp_s3_7;
    s32 temp_s4_6;
    s32 temp_s5_4;
    s32 temp_v0_6;
    s8 temp_s5;
    s8 temp_s5_2;
    s8 temp_s7;
    s8 temp_s7_2;
    int temp_v0;
    u16 temp_s3_2;
    u16 temp_s4_2;
    u8 temp_a1;
    u8 temp_a2_2;
    u8 first_mask;
    u8 second_mask;
    void **temp_s0_2;
    void *temp_a0_7;
    void *temp_a1_3;
    EventManager *manager;
    EventBaseParameters *base;
    EventMotionModel *model;
    void *actor;
    s16 *command;
    u8 repeats;
    u8 motion_id;
    EventMotionActor *c4_actor;
    EventMotionState *c4_work;
    s8 c4_type, c4_horse_type;
    u8 c4_horse_motion_id;

    event = arg0;
    if (gGameMode & 2) {
        manager = g_EventGetManagerPtr();
        if (event->frame == 1) {
            unsigned int id = event->id;
            EndEventDeadFlag_evcont[id] = 0;
            EndEventDeadFlag_rob = 0;
            ee_unit_matrix(EvBaseMATRIX);
            PushOfViewData();
            InitUnitEvent();
            g_InitEventData();
        }
        if (EndEventDeadFlag_evcont[event->id] != 0) {
            g_ClearEventData(event);
            UnlinkList(event);
            PopOfViewData();
            RecoverUnitEvent();
            SetCameraZAng(0.0f);
            if (g_EventCheckStack() == 0) {
                manager->wide = 0;
                KPutsStandard();
                kanji_fade(0);
                gGameModeSet |= 0x10;
                fade_start(0x28, g_EventGetFadeType(), 0);
            }
        } else {
            command = event->command;
            temp_v0 = g_EventGetEndFlag();
            if ((temp_v0 == 1) && (g_EventGetFadeFlag() == 0)) {
                EndEventDeadFlag_rob = temp_v0;
                EndEventDeadFlag_evcont[event->id] = temp_v0;
            } else {
#if DW2_PAL
                while (event->frame > event->next_frame * 50 / 60) {   /* PAL: 60 Hz script frames */
#else
                while (event->frame > event->next_frame) {
#endif
                    switch (command[0]) {
                        case 0x0:
                            basepos[3] = 1.0f;
                            base = (EventBaseParameters *) (command + 2);
                            angle = -(((f32) base->angle * 3.1415927f) / 180.0f);
                            basepos[2] = -(f32) base->z;
                            basepos[0] = (f32) base->x;
                            basepos[1] = -(f32) base->y;
                            {
                                float source = angle;
                                if (source > 3.1415927f) {
                                    var_f3 = source - 6.2831855f;
                                } else {
                                    var_f3 = source;
                                    if (var_f3 <= -3.1415927f)
                                        var_f3 += 6.2831855f;
                                }
                            }
                            angle = var_f3;
                            ee_unit_matrix(EvBaseMATRIX);
                            ee_vu0_rot_matrix_y(EvBaseMATRIX, EvBaseMATRIX, var_f3);
                            sceVu0TransMatrix(EvBaseMATRIX, EvBaseMATRIX, basepos);
                            EvBaseYANG = angle;
                            basepos[0] = EvBaseMATRIX[3][0];
                            basepos[1] = EvBaseMATRIX[3][1];
                            basepos[2] = EvBaseMATRIX[3][2];
                            basepos[3] = 1.0f;
                            g_SetEventStgEfctStat(0);
                            break;
                        case 0x1: {
                            float dynamic_angle;
                            g_EventSetBaseDynamic(FIELD(maindata, u8 *, 0x3E91), &basepos[0], &angle);
                            dynamic_angle = angle;
                            ee_unit_matrix(EvBaseMATRIX);
                            ee_vu0_rot_matrix_y(EvBaseMATRIX, EvBaseMATRIX, dynamic_angle);
                            sceVu0TransMatrix(EvBaseMATRIX, EvBaseMATRIX, &basepos[0]);
                            EvBaseYANG = dynamic_angle;
                            g_SetEventStgEfctStat(1);
                            break;
                        }
                        case 0x2: {
                            u16 actor_id, unit_id;
                            void **actor_slot;
                            EventMotionActor *existing_actor;
                            float actor_x, actor_y, actor_z, actor_angle;
                            basepos[0] = (f32) FIELD(command, s16 *, 6);
                            basepos[1] = -(f32) FIELD(command, s16 *, 8);
                            basepos[2] = -(f32) FIELD(command, s16 *, 0xA);
                            basepos[3] = 1.0f;
                            angle = event_actor_heading(FIELD(command, s16 *, 0xC), &angle);
                            sceVu0ApplyMatrix(basepos, EvBaseMATRIX, basepos);
                            actor_id = FIELD(command, u16 *, 2);
                            unit_id = FIELD(command, u16 *, 4);
                            actor_slot = &EvrobLiveID[actor_id];
                            actor_x = basepos[0];
                            actor_y = basepos[1];
                            actor_z = basepos[2];
                            actor_angle = angle;
                            horse = (s32) FIELD(command, u8 *, 0xE);
                            temp_s5 = FIELD(command, s8 *, 0x10);
                            motion = (s32) FIELD(command, u8 *, 0x12);
                            loop = (s32) FIELD(command, u8 *, 0x14);
                            temp_a1 = FIELD(command, u8 *, 0x1A);
                            temp_s7 = FIELD(command, s8 *, 0x18);
                            horse_motion = (s32) temp_a1;
                            existing_actor = *actor_slot;
                            var_f20 = (f32) FIELD(command, s16 *, 0x16);
                            var_f21 = (f32) FIELD(command, s16 *, 0x1C);

                            if (existing_actor == NULL) {
                                actor = getList(5);
                                if (actor == NULL)
                                    break;
                                *actor_slot = actor;
                            } else {
                                actor = existing_actor;
                            }
                            model = &((EventMotionActor *)actor)->model;
                            temp_s1 = &model->motion;
                            if (model->motion.horse != NULL) {
                                dismount_horse(model);
                            }
                            model->id = (s8) actor_id;
                            model->motion.position[0] = actor_x;
                            model->kind = 6;
                            model->visible = 1;
                            model->setup_flags = 0;
                            model->motion.position[3] = 1.0f;
                            model->enabled = 1;
                            model->motion.position[1] = actor_y;
                            model->motion.position[2] = actor_z;
                            model->motion.position[1] = get_height2(model->motion.position, normal, &ground0, 1);
                            model->motion.heading = actor_angle;
                            model->model_id = unit_data_table[unit_id][0];
                            model->property2 = unit_data_table[unit_id][2];
                            model->property3 = unit_data_table[unit_id][3];
                            model->property5 = unit_data_table[unit_id][5];
                            model->motion_type = unit_data_table[unit_id][4];
                            if (temp_s5 > 0) {
                                model->motion_type = (u8) temp_s5;
                                init_motion_table(temp_s1, model->motion_type);
                            }
                            if (var_f20 < 1.0f) {
                                var_f20 = 1.0f;
                            }
                            set_motion(var_f20, motion, temp_s1);
                            if (horse != 0) {
                                if (RideHorse(model, 0) != 0) {
                                    temp_s1_2 = temp_s1->horse;
                                    if (temp_s7 > 0) {
                                        if (temp_s7 == 0x1A) {
                                            change_motion_type(temp_s1_2, 0x1A);
                                        } else {
                                            change_motion_type(temp_s1_2, -1);
                                        }
                                        if (var_f21 < 1.0f) {
                                            var_f21 = 1.0f;
                                        }
                                        set_motion(var_f21, horse_motion, temp_s1_2);
                                    }
                                }
                            } else {
                                temp_s1->horse = NULL;
                            }
                            if (!loop)
                                goto set_initial_actor_state;
                            model->state = 3;
                            goto publish_actor;
                            break;
                        }
                        case 0x3:
                            temp_f2 = EvBaseYANG + 3.1415927f;
                            angle = temp_f2;
                            angle = normalize_heading(angle);
                            temp_s3_2 = FIELD(command, u16 *, 2);
                            temp_s0_2 = &EvrobLiveID[temp_s3_2];
                            var_f1 = angle;
                            temp_s4_2 = (u16)manager->name_stage;
                            temp_a2_2 = (u8)manager->mode;
                            parent_horse = (s32) temp_a2_2;
                            temp_s5_2 = (s8) FIELD(command, s32 *, 4);
                            parent_motion = (s32) (u8) FIELD(command, s16 *, 6);
                            parent_loop = (s32) (u8) FIELD(command, s16 *, 8);
                            temp_s7_2 = (s8) FIELD(command, s16 *, 0xC);
                            parent_horse_motion = (s32) FIELD(command, u8 *, 0xE);
                            temp_a1_3 = *temp_s0_2;
                            var_f20 = (f32) FIELD(command, s16 *, 0xA);
                            var_f21 = (f32) FIELD(command, s16 *, 0x10);
                            temp_f22 = EvBaseMATRIX[3][0];
                            temp_f23 = EvBaseMATRIX[3][1];
                            temp_f24 = EvBaseMATRIX[3][2];
                            if (temp_a1_3 == NULL) {
                                actor = getList(5);
                                if (actor != NULL) {
                                    *temp_s0_2 = actor;
                                    goto block_57;
                                }
                            } else {
                                actor = temp_a1_3;
block_57:
                                model = &((EventMotionActor *)actor)->model;
                                temp_s1_3 = &model->motion;
                                if (model->motion.horse != NULL) {
                                    dismount_horse(model);
                                }
                                /* FAKEMATCH: parent_horse is a byte, so this never runs. The second sets keep
                                   sched1 from raising the three position loads above the conversions. */
                                if (parent_horse & 0x100) {
                                    temp_f22 = var_f20 + var_f21;
                                    temp_f23 = var_f21;
                                    temp_f24 = var_f21;
                                }
                                model->visible = 1;
                                model->kind = 6;
                                model->enabled = 1;
                                model->setup_flags = 0;
                                model->motion.position[3] = 1.0f;
                                model->id = (s8) temp_s3_2;
                                model->motion.position[0] = temp_f22;
                                model->motion.position[1] = temp_f23;
                                model->motion.position[2] = temp_f24;
                                model->motion.position[1] = get_height2(model->motion.position, normal, &ground1, 1);
                                model->motion.heading = var_f1;
                                model->model_id = unit_data_table[temp_s4_2][0];
                                model->property2 = unit_data_table[temp_s4_2][2];
                                model->property3 = unit_data_table[temp_s4_2][3];
                                model->property5 = unit_data_table[temp_s4_2][5];
                                model->motion_type = unit_data_table[temp_s4_2][4];
                                if (temp_s5_2 > 0) {
                                    model->motion_type = (u8) temp_s5_2;
                                    init_motion_table(temp_s1_3, model->motion_type);
                                }
                                if (var_f20 < 1.0f) {
                                    var_f20 = 1.0f;
                                }
                                set_motion(var_f20, parent_motion, temp_s1_3);
                                if (parent_horse != 0) {
                                    if (RideHorse(model, 0) != 0) {
                                        temp_s1_4 = temp_s1_3->horse;
                                        if (temp_s7_2 > 0) {
                                            if (temp_s7_2 == 0x1A) {
                                                change_motion_type(temp_s1_4, 0x1A);
                                            } else {
                                                change_motion_type(temp_s1_4, -1);
                                            }
                                            if (var_f21 < 1.0f) {
                                                var_f21 = 1.0f;
                                            }
                                            set_motion(var_f21, parent_horse_motion, temp_s1_4);
                                        }
                                    }
                                } else {
                                    temp_s1_3->horse = NULL;
                                }
                                if (parent_loop) {
                                    model->state = 3;
                                } else {
set_initial_actor_state:
                                    model->state = 2;
                                }
publish_actor:
                                model->motion_flags = 0;
                                publish_event_actor(actor);
                            }
                            break;
#if DW2_REGION >= DW2_REGION_EU
                        case 0x4:
                        do { /* FAKEMATCH: as below, opened after the case label so no label follows LOOP_BEG (no loop alignment) */
#else
                        do { /* FAKEMATCH: loop notes weight the actor lookup and fence the motion-type store */
                        case 0x4:
#endif
                            c4_actor = EvrobLiveID[FIELD(command, u8 *, 2)];
                            c4_type = FIELD(command, s8 *, 4);
                            motion_id = FIELD(command, u8 *, 6);
                            repeats = FIELD(command, u8 *, 8);
                            c4_horse_type = FIELD(command, s8 *, 0xC);
                            c4_horse_motion_id = FIELD(command, u8 *, 0xE);
                            if (!c4_actor)
                                goto c4_end;
                            model = &c4_actor->model;
                            c4_work = &model->motion;
                            if (c4_type <= 0)
                                goto c4_horse;
                            if (model->motion_type == c4_type)
                                goto c4_motion;
                            model->motion_type = c4_type;
                        } while (0);
                            change_motion_type(c4_work, (u8) c4_type);
c4_motion:
                            set_next_motion(c4_work->frame, motion_id, c4_work);
                            model->state = repeats ? 3 : 2;
c4_horse:
                            if (c4_horse_type > 0 && c4_work->horse) {
                                EventMotionState *horse_work = c4_work->horse;

                                if (c4_horse_type == 26) {
                                    change_motion_type(horse_work, 26);
                                } else {
                                    change_motion_type(horse_work, -1);
                                }
                                set_next_motion(horse_work->frame, c4_horse_motion_id, horse_work);
                            }
c4_end:
                            break;
                        case 0x5: {
                            int stage = manager->name_stage;
                            EventMotionActor *actor = EvrobLiveID[FIELD(command, u8 *, 2)];
                            s8 type = (s8) unit_data_table[stage][4];
                            motion_id = FIELD(command, u8 *, 4);
                            repeats = FIELD(command, u8 *, 6);

                            if (actor) {
                                EventMotionModel *model = &actor->model;
                                EventMotionState *work = &model->motion;

                                if (type > 0) {
                                    if (model->motion_type != type) {
                                        model->motion_type = type;
                                        change_motion_type(work, model->motion_type);
                                    }
                                    set_next_motion(actor->model.motion.frame, motion_id, work);
                                    if (repeats) {
                                        model->state = 3;
                                    } else {
                                        model->state = 2;
                                    }
                                }
                            }
                            break;
                        }
                        case 0x6: {
                            int motion_index;
                            EventMotionActor *actor;
                            s8 type;

                            if (manager->mode) {
                                motion_index = _nGeneHorseMot[manager->name_stage];
                            } else {
                                motion_index = _nGeneMot[manager->name_stage] * 3
                                          + FIELD(command, s16 *, 4) + 0x32;
                            }
                            motion_id = motion_index;
                            actor = EvrobLiveID[FIELD(command, u8 *, 2)];
                            repeats = FIELD(command, u8 *, 6);
                            type = 26;
                            if (actor) {
                                EventMotionModel *model = &actor->model;
                                EventMotionState *work = &model->motion;

                                if (model->motion_type != type) {
                                    model->motion_type = type;
                                    change_motion_type(work, 26);
                                }
                                set_next_motion(actor->model.motion.frame, motion_id, work);
                                if (repeats) {
                                    model->state = 3;
                                } else {
                                    model->state = 2;
                                }
                            }
                            break;
                        }
                        case 0x7:
                            event->next_frame = (u16) (FIELD(command, u16 *, 2) - 2);
                            break;
                        case 0x8:
                            second_mask = FIELD(command, u8 *, 4);
                            bounds_actor = EvrobLiveID[FIELD(command, u8 *, 2)];
                            first_mask = FIELD(command, u8 *, 6);
                            goto apply_actor_bounds;
                        case 0x1C:
                            temp_a0_4 = (s32) manager->name_stage;
                            if (temp_a0_4 < 0x1C) {
                                GetOriginalWeaponID(temp_a0_4, &weapon0, &weapon1);
                            } else {
                                weapon0 = 0x12;
                                weapon1 = 0x1F;
                            }
                            second_mask = (u8) weapon1;
                            bounds_actor = EvrobLiveID[FIELD(command, u8 *, 2)];
                            first_mask = (u8) weapon0;
apply_actor_bounds:
                            if (bounds_actor != NULL) {
                                int second = event_weapon_id(second_mask, 32);
                                int first = event_weapon_id(first_mask, 32);
                                EventActorParameters *parameters = &bounds_actor->parameters;
                                parameters->second_mask = second;
                                parameters->first_mask = first;
                            }
                            break;
                        case 0xA:
                            g_EventRunArc(command + 1);
                            break;
                        case 0xB:
                            temp_f12 = -(((f32) (s16) FIELD(command, s32 *, 4) * 3.1415927f) / 180.0f);
                            angle = temp_f12;
                            var_f1_2 = normalize_heading(angle);
                            angle = var_f1_2;
                            g_EventRotateUnit(FIELD(command, u16 *, 2), var_f1_2);
                            break;
                        case 0xC: {
                            float x = FIELD(command, s16 *, 8);
                            float y = FIELD(command, s16 *, 0xA);
                            EventMotionActor *actor = EvrobLiveID[FIELD(command, u8 *, 2)];
                            s8 type = FIELD(command, s8 *, 4);
                            float z = FIELD(command, s16 *, 0xC);
                            u8 motion_id = FIELD(command, u8 *, 6);

                            if (actor) {
                                EventMotionModel *model = &actor->model;
                                EventMotionState *work = &model->motion;

                                if (type > 0) {
                                    if (model->motion_type != type) {
                                        model->motion_type = type;
                                        change_motion_type(work, model->motion_type);
                                    }
                                    set_next_motion(actor->model.motion.frame, motion_id, work);
                                    model->state = 2;
                                    work->move_angle = ee_vu0_atan2(x, -z);
                                    work->move_speed = ee_vu0_sqrt(x*x + z*z);
                                    work->vertical_speed = ee_fabs_mask(y);
                                }
                            }
                            break;
                        }
                        case 0x23: {
                            f32 y = (f32) command[3];
                            f32 x = (f32) command[2];
                            temp_f0 = -y;
                            angle = temp_f0;
                            g_EventArrowAim((u16) command[1], -x, temp_f0);
                            break;
                        }
                        case 0xE:
                            g_SetEventSpecial(EvBaseMATRIX, command + 1, EvBaseYANG);
                            break;
                        case 0xF:
                            g_SetEventSuper((s16) FIELD(command, u16 *, 2), 1, (s32) manager->name_stage, 1, -1, (s16) FIELD(command, s32 *, 4), 0);
                            break;
                        case 0x10:
                            g_SetEventSuper((s16) FIELD(command, u16 *, 2), 0, (s32) manager->name_stage, (s16) FIELD(command, s32 *, 4), FIELD(command, s16 *, 6), 0, FIELD(command, s16 *, 8));
                            break;
                        case 0x11:
                            if (g_EventGetEndFlag() == 0) {
                                fade_start(FIELD(command, s16 *, 6), (s16) FIELD(command, u16 *, 2) != 0, (s16) FIELD(command, s32 *, 4) != 0);
                                g_EventSaveFadeType((s16) FIELD(command, u16 *, 2) != 0);
                                g_EventSetFadeFlag(1);
                                if (FIELD(command, s16 *, 8) == 0) {
                                    g_EventSetEndFlag(1);
                                    g_EventSetCancelFlag(0);
                                } else {
                                    g_EventSetCancelFlag(1);
                                }
                            }
                            break;
                        case 0x12: {
                            const EventSoundCommand *sound = (const EventSoundCommand *)command;
                            int offset = sound->offset;
                            if (offset >= 0) {
                                int type = sound->type;
                                if (type == 4)
                                    msVoiceOn(4, sound->id, offset * 5, sound->volume, sound->pan);
                                else
                                    msVoiceOn(type, sound->id, offset, sound->volume, sound->pan);
                            } else {
                                int type = sound->type;
                                if (type == 5) {
                                    msSeOnIdEvent(5, sound->id, 127, sound->pan, 60, sound->channel);
                                    g_EventSoundSeData(command);
                                } else {
                                    msSeOnIdEvent(type, sound->id, sound->volume, sound->pan, 60, sound->channel);
                                }
                            }
                            break;
                        }
                        case 0x24:
                            if ((s16) FIELD(command, s32 *, 4) >= 0) {
                                g_EventSoundStopID(command);
                            } else {
                                msSeOff((s16) FIELD(command, u16 *, 2));
                            }
                            break;
                        case 0x28:
                            g_EventSoundFadeSet(command);
                            break;
                        case 0x13:
                            msSetBgmFading((s16) FIELD(command, u16 *, 2), -1);
                            break;
                        case 0x14:
                            kSndWrapBGMstop();
                            break;
                        case 0x15:
                            manager->bgm_fade = 1;
                            manager->bgm_count = 0x1E;
                            manager->bgm_target = (s32) (s16) FIELD(command, u16 *, 2);
                            break;
                        case 0x16:
                            set_sight_stage_range((f32) (s16) FIELD(command, u16 *, 2), (f32) (s16) FIELD(command, s32 *, 4));
                            break;
                        case 0x17:
                            temp_s3_6 = (s16) FIELD(command, u16 *, 2);
                            temp_s5_4 = fptosi(EvBaseMATRIX[3][0]);
                            temp_s3_7 = temp_s3_6 + temp_s5_4;
                            temp_s1_9 = -(s16) FIELD(command, s32 *, 4);
                            temp_s4_6 = fptosi(EvBaseMATRIX[3][1]);
                            temp_s1_10 = temp_s1_9 + temp_s4_6;
                            temp_s2_5 = -FIELD(command, s16 *, 6);
                            temp_v0_6 = fptosi(EvBaseMATRIX[3][2]);
                            g_EventShootArrowTarget(temp_s3_7, temp_s1_10, temp_s2_5 + temp_v0_6, FIELD(command, s16 *, 8) + temp_s5_4, temp_s4_6 - FIELD(command, s16 *, 0xA), temp_v0_6 - FIELD(command, s16 *, 0xC));
                            break;
                        case 0x18:
                            g_EventShowShip((s16) FIELD(command, u16 *, 2), (s16) FIELD(command, s32 *, 4), FIELD(command, s16 *, 6));
                            break;
                        case 0x19:
                            g_EventMoveShip((s16) FIELD(command, u16 *, 2), (f32) (s16) FIELD(command, s32 *, 4));
                            break;
                        case 0x1A:
                            g_EventShootCatapult(command);
                            break;
                        case 0x1B:
                            SetMobjEventFlag(FIELD(command, u8 *, 2));
                            break;
                        case 0x1D:
                            manager->camera_running = 1;
                            break;
                        case 0x1E:
                            manager->camera_running = 0;
                            break;
                        case 0x1F:
                            g_EventShowObject((s16) FIELD(command, u16 *, 2), (s16) FIELD(command, s32 *, 4), FIELD(command, s16 *, 6));
                            break;
                        case 0x20:
                            command = g_EventSetIf(command);
                            break;
                        case 0x21:
                            command = g_EventSetElse(command);
                            break;
                        case 0x22:
                            g_EventSetEndIf(command);
                            break;
                        case 0x25:
                            SetVibration(1, FIELD(command, s16 *, 6), (s16) FIELD(command, u16 *, 2));
                            SetVibration(0, FIELD(command, s16 *, 6), (s16) FIELD(command, s32 *, 4));
                            break;
                        case 0x26:
                            if ((s16) FIELD(command, s32 *, 4) != 0) {
                                event_flag_on((s16) FIELD(command, u16 *, 2));
                            } else {
                                event_flag_off();
                            }
                            break;
                        case 0x27:
                            g_EventFlagSwing(command);
                            break;
                        case 0x29:
                            g_EventSetMakeMouth((u8) FIELD(command, u16 *, 2), (s16) FIELD(command, s32 *, 4), -1, FIELD(command, s16 *, 6));
                            break;
                        case 0x2A:
                            set_face_anim(FIELD(command, u8 *, 2), 0, FIELD(command, u8 *, 4));
                            set_face_anim(FIELD(command, u8 *, 2), 3, FIELD(command, u8 *, 6));
                            set_face_anim(FIELD(command, u8 *, 2), 2, FIELD(command, u8 *, 8));
                            break;
                        case 0x2C: {
                            const VuMatrix *matrix = &EvBaseMATRIX;
                            basepos[0] = (*matrix)[3][0];
                            basepos[1] = (*matrix)[3][1];
                            basepos[2] = (*matrix)[3][2];
                            basepos[3] = 1.0f;
                            SetMobjEventMobj(command, basepos);
                            break;
                        }
                        case 0x30:
                            g_SetEventName((s16) FIELD(command, u16 *, 2), (s16) FIELD(command, s32 *, 4));
                            break;
                        case 0x2D:
                            g_SetEventNameDynamic((s16) FIELD(command, u16 *, 2), (s32) manager->name_stage, FIELD(maindata, u8 *, 0x3E91));
                            break;
                        case 0x2E:
                            g_ClearEventName((s16) FIELD(command, u16 *, 2));
                            break;
                        case 0x2B:
                            g_EventChangeLight((f32) (s16) FIELD(command, u16 *, 2), (f32) (s16) FIELD(command, s32 *, 4));
                            break;
                        case 0xFF:
                            EndEventDeadFlag_rob = 1;
                            EndEventDeadFlag_evcont[event->id] = 1;
                            g_EventSetEndFlag(1);
                            g_EventSetFinishFlag(1);
                            break;
                    }
                    if (EndEventDeadFlag_evcont[event->id])
                        break;
                    command += 16;
                    event->command = command;
                }
            }
            temp_a0_7 = event->camera;
#if DW2_REGION >= DW2_REGION_EU
            var_f2_2 = (float)FIELD(temp_a0_7, u32 *, 8) * 60.0f / 50.0f;   /* PAL: camera keys in 50 Hz frames */
            if (manager->camera_running != 0) {
#if DW2_PAL
                manager->camera_frame = (f32) (manager->camera_frame + 1.2f);
#else           /* (the keys are the release's file and stay in 50ths; the step is the tick's) */
                manager->camera_frame = (f32) (manager->camera_frame + 1.0f);
#endif
            }
#else
            var_f2_2 = (float)FIELD(temp_a0_7, u32 *, 8);
            if (manager->camera_running != 0) {
                manager->camera_frame = (f32) (manager->camera_frame + 1.0f);
            }
#endif
            var_f12 = manager->camera_frame;
            if (var_f2_2 <= var_f12) {
                var_f12 = var_f2_2 - 1.0f;
            }
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && DW2_REGION >= DW2_REGION_EU && !DW2_PAL
            /* PC (a European disc at 60 ticks): the frame steps by 1 and so meets the camera's length (its keys are
               in 50ths; the PS2's 1.2 steps pass over it). playback_camera then looks for a key past the last and
               reads what lies after the camera (a garbage view for that tick). The frame before it, as
               playback_camera does past the length. */
            if (var_f12 >= (float)FIELD(temp_a0_7, u32 *, 8))
                var_f12 = (float)FIELD(temp_a0_7, u32 *, 8) - 1.0f;
#endif
            playback_camera(temp_a0_7, &camera, var_f12);
            camera.pos.v.w = 1.0f;
            camera.at.v.w = 1.0f;
            sceVu0ApplyMatrix(camera.pos.f, EvBaseMATRIX, camera.pos.f);
            sceVu0ApplyMatrix(camera.at.f, EvBaseMATRIX, camera.at.f);
            SetCameraPos(camera.pos.f);
            SetCameraInt(camera.at.f);
            SetCameraVsAng(camera.fov);
            SetCameraZAng(camera.rot.v.z);
            event->frame = (u16) (event->frame + 1);
            g_EventExecuteData();
        }
    }
}
