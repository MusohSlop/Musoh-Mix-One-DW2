/* Event command dispatch and camera playback. Layouts and VU operations follow the Japanese ELF. */
#include "004_view.h"
typedef signed char s8; typedef unsigned char u8;
typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
#define NULL ((void *)0)
#define FIELD(p,t,off) (*(t)((char *)(p)+(off)))
typedef struct EventBaseParameters {
    s32 x, y, z, angle;
} EventBaseParameters;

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
} EventMotionState;

typedef struct EventMotionModel {
    char reserved00[0x1a];
    u8 state;
    char reserved1b[0x0d];
    u8 motion_type;
    char reserved29[0x27];
    EventMotionState motion;
} EventMotionModel;

typedef struct EventMotionActor {
    char reserved00[0x10];
    EventMotionModel model;
} EventMotionActor;

typedef struct EventManager {
    char reserved000[0x6a4];
    int bgm_fade, bgm_count, bgm_target, bgm_start;
    char reserved6b4[20];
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
typedef void (*EventCallback)(void *);
extern void set_evrob(void *), draw_evrob(void *);
extern EventManager *g_EventGetManagerPtr(void);
extern void *getList(unsigned short);
extern int g_EventGetEndFlag(void), g_EventGetFadeFlag(void), g_EventCheckStack(void), g_EventGetFadeType(void);
extern void InitUnitEvent(void), g_InitEventData(void), g_ClearEventData(void *), UnlinkList(void *), PopOfViewData(void), RecoverUnitEvent(void), KPutsStandard(void), kanji_fade(int), fade_start(int,int,int);
extern void g_SetEventStgEfctStat(int), g_EventSetBaseDynamic(int,float *,float *);
extern void sceVu0TransMatrix(VuMatrix,VuMatrix,VuVector);
extern void dismount_horse(void *), init_motion_table(void *,int), change_motion_type(void *,int);
extern void set_motion(float,int,void *), set_next_motion(float,int,void *);
extern int RideHorse(void *,void *);
extern void GetOriginalWeaponID(int,int *,int *), g_EventRunArc(void *), g_EventRotateUnit(unsigned int,float), g_EventArrowAim(unsigned short,float,float);
extern void g_SetEventSpecial(void *,void *,float), g_SetEventSuper(int,int,int,int,int,int,int);
extern void g_EventSaveFadeType(int), g_EventSetFadeFlag(int), g_EventSetEndFlag(int), g_EventSetCancelFlag(int), g_EventSetFinishFlag(int);
extern void msVoiceOn(int,int,int,unsigned char,unsigned char), msSeOnIdEvent(int,int,unsigned char,unsigned char,unsigned char,unsigned char), g_EventSoundSeData(void *);
extern void g_EventSoundStopID(void *), msSeOff(int), g_EventSoundFadeSet(void *), msSetBgmFading(int,int), kSndWrapBGMstop(void);
extern void set_sight_stage_range(float,float), g_EventShootArrowTarget(int,int,int,int,int,int), g_EventShowShip(int,int,int), g_EventMoveShip(int,float), g_EventShootCatapult(void *), SetMobjEventFlag(int), g_EventShowObject(int,int,int);
extern int fptosi(float);
extern s16 *g_EventSetIf(s16 *), *g_EventSetElse(s16 *);
extern void g_EventSetEndIf(s16 *), SetVibration(int,int,int), event_flag_on(int), event_flag_off(void), g_EventFlagSwing(void *), g_EventSetMakeMouth(unsigned char,int,int,int), set_face_anim(unsigned char,unsigned char,unsigned char), SetMobjEventMobj(void *,float *);
extern void g_SetEventName(int,int), g_SetEventNameDynamic(int,int,int), g_ClearEventName(int), g_EventChangeLight(float,float);
extern void playback_camera(void *,View *,float), SetCameraPos(float *), SetCameraInt(float *), SetCameraVsAng(float), SetCameraZAng(float), g_EventExecuteData(void);

static __inline__ void finish_actor(void *actor, int loop)
{
    char *model=(char *)actor+0x10;
    char *weapons=(char *)actor+0x260;
    FIELD(model,s8 *,0x1A)=loop?3:2;
    FIELD(model,s8 *,0x29)=0;
    FIELD(weapons,s8 *,0x11)=0x1F;
    FIELD(weapons,s8 *,0x10)=0x1F;
    FIELD(actor,EventCallback *,0x280)=set_evrob;
    FIELD(actor,EventCallback *,0x284)=draw_evrob;
}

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
    f32 temp_f24;
    f32 *temp_s1;
    f32 *temp_s1_2;
    f32 *temp_s1_3;
    f32 *temp_s1_4;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f22;
    f32 temp_f23;
    f32 temp_f2;
    f32 var_f12;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f20;
    f32 var_f20_2;
    f32 var_f21;
    f32 var_f21_2;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f3;
    s16 temp_a0_5;
    s16 temp_a0_6;
    s16 temp_a1_5;
    s16 temp_a1_6;
    int temp_s1_9;
    int temp_s2_5;
    s16 temp_s3_6;
    s16 temp_v1_4;
    s32 temp_a0_4;
    void *temp_a2_5;
    s32 temp_s1_10;
    s32 temp_s3_7;
    s32 temp_s4_6;
    s32 temp_s5_4;
    s32 temp_v0_6;
    s32 var_v0_4;
    s8 temp_s5;
    s8 temp_s5_2;
    s8 temp_s7;
    s8 temp_s7_2;
    int temp_v0;
    u16 temp_s3;
    u16 temp_s3_2;
    u16 temp_s4;
    u16 temp_s4_2;
    u8 temp_a1;
    u8 temp_a2_2;
    u8 var_a3;
    u8 var_a4;
    void **temp_s0;
    void **temp_s0_2;
    void *temp_a0_2;
    void *temp_a0_7;
    void *temp_a1_3;
    EventManager *manager;
    EventBaseParameters *base;
    void *temp_v0_5;
    u8 *unit_record;
    void *model;
    void *actor;
    s16 *command;

    event = arg0;
    if (gGameMode & 2) {
        manager = g_EventGetManagerPtr();
        if (event->frame == 1) {
            unsigned int id = event->id;
            EndEventDeadFlag_rob = 0;
            EndEventDeadFlag_evcont[id] = 0;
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
                camera_pos = camera.pos.f;
                camera_at = camera.at.f;
                EndEventDeadFlag_evcont[event->id] = temp_v0;
            } else {
                camera_pos = camera.pos.f;
                camera_at = camera.at.f;
                while (event->frame > event->next_frame) {
                    switch (command[0]) {
                        case 0x0:
                            base = (EventBaseParameters *) (command + 2);
                            basepos[3] = 1.0f;
                            basepos[1] = -(f32) base->y;
                            basepos[0] = (f32) base->x;
                            basepos[2] = -(f32) base->z;
                            var_f3 = -(((f32) base->angle * 3.1415927f) / 180.0f);
                            angle = var_f3;
                            if (var_f3 > 3.1415927f) {
                                var_f3 -= 6.2831855f;
                            } else if (var_f3 <= -3.1415927f) {
                                var_f3 += 6.2831855f;
                            }
                            angle = var_f3;
                            ee_unit_matrix(EvBaseMATRIX);
                            ee_vu0_rot_matrix_y(EvBaseMATRIX, EvBaseMATRIX, var_f3);
                            sceVu0TransMatrix(EvBaseMATRIX, EvBaseMATRIX, basepos);
                            EvBaseYANG = angle;
                            basepos[0] = FIELD(EvBaseMATRIX, f32 *, 0x30);
                            basepos[1] = FIELD(EvBaseMATRIX, f32 *, 0x34);
                            basepos[2] = FIELD(EvBaseMATRIX, f32 *, 0x38);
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
                        case 0x2:
                            basepos[0] = (f32) FIELD(command, s16 *, 6);
                            basepos[1] = -(f32) FIELD(command, s16 *, 8);
                            basepos[3] = 1.0f;
                            basepos[2] = -(f32) FIELD(command, s16 *, 0xA);
                            {
                                float a=(float)FIELD(command, s16 *, 0xC)*3.1415927f/180.0f;
                                float sn=ee_vu0_sin(a);
                                float cs=-ee_vu0_cos(a);
                                var_f2=ee_vu0_atan2(sn,cs)+EvBaseYANG;
                            }
                            angle = var_f2;
                            if (var_f2 > 3.1415927f) {
                                var_f2 -= 6.2831855f;
                            } else if (var_f2 <= -3.1415927f) {
                                var_f2 += 6.2831855f;
                            }
                            angle = var_f2;
                            sceVu0ApplyMatrix(basepos, EvBaseMATRIX, basepos);
                            temp_s3 = FIELD(command, u16 *, 2);
                            temp_s4 = (u16) FIELD(command, s32 *, 4);
                            temp_s0 = &EvrobLiveID[temp_s3];
                            horse = (s32) FIELD(command, u8 *, 0xE);
                            temp_s5 = FIELD(command, s8 *, 0x10);
                            motion = (s32) FIELD(command, u8 *, 0x12);
                            loop = (s32) FIELD(command, u8 *, 0x14);
                            temp_a1 = FIELD(command, u8 *, 0x1A);
                            temp_s7 = FIELD(command, s8 *, 0x18);
                            horse_motion = (s32) temp_a1;
                            temp_a0_2 = *temp_s0;
                            var_f20 = (f32) FIELD(command, s16 *, 0x16);
                            var_f21 = (f32) FIELD(command, s16 *, 0x1C);
                            actor = temp_a0_2;
                            if (temp_a0_2 == NULL) {
                                actor = getList(5);
                                if (actor != NULL) {
                                    *temp_s0 = actor;
                                    goto block_30;
                                }
                            } else {
block_30:
                                model = actor + 0x10;
                                temp_s1 = actor + 0x60;
                                if (FIELD(model, s32 *, 0x88) != 0) {
                                    dismount_horse(model);
                                }
                                FIELD(model, s8 *, 0x14) = (s8) temp_s3;
                                FIELD(model, f32 *, 0xA0) = basepos[0];
                                FIELD(model, f32 *, 0xA4) = basepos[1];
                                FIELD(model, f32 *, 0xA8) = basepos[2];
                                FIELD(model, s8 *, 0x1C) = 0;
                                FIELD(model, f32 *, 0xAC) = 1.0f;
                                FIELD(model, s8 *, 0x17) = 6;
                                FIELD(model, s8 *, 0x1D) = 1;
                                FIELD(model, s8 *, 0x16) = 1;
                                unit_record = unit_data_table[temp_s4];
                                FIELD(model, f32 *, 0xA4) = get_height2(actor + 0xB0, normal, &ground0, 1);
                                FIELD(model, f32 *, 0x94) = angle;
                                FIELD(model, u8 *, 0x25) = unit_record[0];
                                FIELD(model, u8 *, 0x26) = unit_record[2];
                                FIELD(model, u8 *, 0x27) = unit_record[3];
                                FIELD(model, u8 *, 0x2A) = unit_record[5];
                                FIELD(model, u8 *, 0x28) = unit_record[4];
                                if (temp_s5 > 0) {
                                    FIELD(model, u8 *, 0x28) = (u8) temp_s5;
                                    init_motion_table(temp_s1, temp_s5 & 0xFF);
                                }
                                if (var_f20 < 1.0f) {
                                    var_f20 = 1.0f;
                                }
                                set_motion(var_f20, motion, temp_s1);
                                if (horse != 0) {
                                    if (RideHorse(model, 0) != 0) {
                                        temp_s1_2 = FIELD(temp_s1, f32 **, 0x38);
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
                                    FIELD(temp_s1, f32 **, 0x38) = NULL;
                                }
                                finish_actor(actor, loop);
                            }
                            break;
                        case 0x3:
                            temp_f2 = EvBaseYANG + 3.1415927f;
                            angle = temp_f2;
                            if (temp_f2 > 3.1415927f) {
                                var_f1 = temp_f2 - 6.2831855f;
                            } else {
                                var_f1 = temp_f2;
                                if (var_f1 <= -3.1415927f) {
                                    var_f1 += 6.2831855f;
                                }
                            }
                            temp_s3_2 = FIELD(command, u16 *, 2);
                            angle = var_f1;
                            temp_a2_2 = (u8)manager->mode;
                            temp_s0_2 = &EvrobLiveID[temp_s3_2];
                            temp_s4_2 = (u16)manager->name_stage;
                            parent_horse = (s32) temp_a2_2;
                            temp_s5_2 = (s8) FIELD(command, s32 *, 4);
                            parent_motion = (s32) (u8) FIELD(command, s16 *, 6);
                            parent_loop = (s32) (u8) FIELD(command, s16 *, 8);
                            temp_s7_2 = (s8) FIELD(command, s16 *, 0xC);
                            parent_horse_motion = (s32) FIELD(command, u8 *, 0xE);
                            temp_a1_3 = *temp_s0_2;
                            var_f20_2 = (f32) FIELD(command, s16 *, 0xA);
                            temp_f24 = FIELD(EvBaseMATRIX, f32 *, 0x38);
                            var_f21_2 = (f32) FIELD(command, s16 *, 0x10);
                            temp_f22 = FIELD(EvBaseMATRIX, f32 *, 0x30);
                            temp_f23 = FIELD(EvBaseMATRIX, f32 *, 0x34);
                            if (temp_a1_3 == NULL) {
                                actor = getList(5);
                                if (actor != NULL) {
                                    *temp_s0_2 = actor;
                                    goto block_57;
                                }
                            } else {
                                actor = temp_a1_3;
block_57:
                                model = actor + 0x10;
                                temp_s1_3 = actor + 0x60;
                                if (FIELD(model, s32 *, 0x88) != 0) {
                                    dismount_horse(model);
                                }
                                FIELD(model, s8 *, 0x14) = (s8) temp_s3_2;
                                FIELD(model, f32 *, 0xA0) = temp_f22;
                                FIELD(model, f32 *, 0xA4) = temp_f23;
                                FIELD(model, f32 *, 0xA8) = temp_f24;
                                FIELD(model, s8 *, 0x1C) = 0;
                                FIELD(model, f32 *, 0xAC) = 1.0f;
                                FIELD(model, s8 *, 0x17) = 6;
                                FIELD(model, s8 *, 0x1D) = 1;
                                FIELD(model, s8 *, 0x16) = 1;
                                unit_record = unit_data_table[temp_s4_2];
                                FIELD(model, f32 *, 0xA4) = get_height2(actor + 0xB0, normal, &ground1, 1);
                                FIELD(model, f32 *, 0x94) = var_f1;
                                FIELD(model, u8 *, 0x25) = unit_record[0];
                                FIELD(model, u8 *, 0x26) = unit_record[2];
                                FIELD(model, u8 *, 0x27) = unit_record[3];
                                FIELD(model, u8 *, 0x2A) = unit_record[5];
                                FIELD(model, u8 *, 0x28) = unit_record[4];
                                if (temp_s5_2 > 0) {
                                    FIELD(model, u8 *, 0x28) = (u8) temp_s5_2;
                                    init_motion_table(temp_s1_3, temp_s5_2 & 0xFF);
                                }
                                if (var_f20_2 < 1.0f) {
                                    var_f20_2 = 1.0f;
                                }
                                set_motion(var_f20_2, parent_motion, temp_s1_3);
                                if (parent_horse != 0) {
                                    if (RideHorse(model, 0) != 0) {
                                        temp_s1_4 = FIELD(temp_s1_3, f32 **, 0x38);
                                        if (temp_s7_2 > 0) {
                                            if (temp_s7_2 == 0x1A) {
                                                change_motion_type(temp_s1_4, 0x1A);
                                            } else {
                                                change_motion_type(temp_s1_4, -1);
                                            }
                                            if (var_f21_2 < 1.0f) {
                                                var_f21_2 = 1.0f;
                                            }
                                            set_motion(var_f21_2, parent_horse_motion, temp_s1_4);
                                        }
                                    }
                                } else {
                                    FIELD(temp_s1_3, f32 **, 0x38) = NULL;
                                }
                                finish_actor(actor, parent_loop);
                            }
                            break;
                        case 0x4: {
                            u8 actor_id = FIELD(command, u8 *, 2);
                            s8 type = FIELD(command, s8 *, 4);
                            u8 motion_id = FIELD(command, u8 *, 6);
                            u8 repeats = FIELD(command, u8 *, 8);
                            EventMotionActor *actor = EvrobLiveID[actor_id];
                            s8 horse_type = FIELD(command, s8 *, 0xC);
                            u8 horse_motion_id = FIELD(command, u8 *, 0xE);

                            if (actor) {
                                EventMotionModel *model = &actor->model;
                                EventMotionState *work = &model->motion;

                                if (type > 0) {
                                    if (model->motion_type != type) {
                                        model->motion_type = type;
                                        change_motion_type(work, model->motion_type);
                                    }
                                    set_next_motion(actor->model.motion.frame, motion_id, work);
                                    model->state = repeats ? 3 : 2;
                                }
                                if (horse_type > 0 && work->horse) {
                                    EventMotionState *horse_work = work->horse;

                                    if (horse_type == 26) {
                                        change_motion_type(horse_work, 26);
                                    } else {
                                        change_motion_type(horse_work, -1);
                                    }
                                    set_next_motion(horse_work->frame, horse_motion_id, horse_work);
                                }
                            }
                            break;
                        }
                        case 0x5: {
                            int stage = manager->name_stage;
                            EventMotionActor *actor = EvrobLiveID[FIELD(command, u8 *, 2)];
                            s8 type = (s8) unit_data_table[stage][4];
                            u8 motion_id = FIELD(command, u8 *, 4);
                            u8 repeats = FIELD(command, u8 *, 6);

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
                            int motion_id;
                            u8 repeats;
                            EventMotionActor *actor;

                            if (manager->mode) {
                                motion_id = _nGeneHorseMot[manager->name_stage];
                            } else {
                                motion_id = _nGeneMot[manager->name_stage] * 3
                                          + FIELD(command, s16 *, 4) + 0x32;
                            }
                            repeats = FIELD(command, u8 *, 6);
                            actor = EvrobLiveID[FIELD(command, u8 *, 2)];
                            if (actor) {
                                EventMotionModel *model = &actor->model;
                                EventMotionState *work = &model->motion;

                                if (model->motion_type != 26) {
                                    model->motion_type = 26;
                                    change_motion_type(work, 26);
                                }
                                set_next_motion(actor->model.motion.frame, (u8)motion_id, work);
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
                            var_a4 = (u8) FIELD(command, s32 *, 4);
                            var_v0_4 = (u8) FIELD(command, u16 *, 2) * 4;
                            var_a3 = (u8) FIELD(command, s16 *, 6);
block_112:
                            temp_a2_5 = *(void **)((char *)EvrobLiveID + var_v0_4);
                            if (temp_a2_5 != 0) {
                                temp_v0_5 = temp_a2_5 + 0x260;
                                FIELD(temp_v0_5, u8 *, 0x10) = (u8) ((var_a3 < 0x20U) ? var_a3 : 0x1FU);
                                FIELD(temp_v0_5, u8 *, 0x11) = (u8) ((var_a4 < 0x20U) ? var_a4 : 0x1FU);
                            }
                            break;
                        case 0x1C:
                            temp_a0_4 = (s32) manager->name_stage;
                            if (temp_a0_4 < 0x1C) {
                                GetOriginalWeaponID(temp_a0_4, &weapon0, &weapon1);
                            } else {
                                weapon0 = 0x12;
                                weapon1 = 0x1F;
                            }
                            var_a4 = (u8) weapon1;
                            var_v0_4 = (u8) FIELD(command, u16 *, 2) * 4;
                            var_a3 = (u8) weapon0;
                            goto block_112;
                        case 0xA:
                            g_EventRunArc(command + 1);
                            break;
                        case 0xB:
                            temp_f12 = -(((f32) (s16) FIELD(command, s32 *, 4) * 3.1415927f) / 180.0f);
                            angle = temp_f12;
                            if (temp_f12 > 3.1415927f) {
                                var_f1_2 = temp_f12 - 6.2831855f;
                            } else {
                                var_f1_2 = temp_f12;
                                if (var_f1_2 <= -3.1415927f) {
                                    var_f1_2 += 6.2831855f;
                                }
                            }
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
                        case 0x23:
                            temp_f0 = -(f32) FIELD(command, s16 *, 6);
                            angle = temp_f0;
                            g_EventArrowAim(FIELD(command, u16 *, 2), -(f32) (s16) FIELD(command, s32 *, 4), temp_f0);
                            break;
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
                        case 0x12:
                            temp_v1_4 = FIELD(command, s16 *, 6);
                            if (temp_v1_4 >= 0) {
                                temp_a0_5 = (s16) FIELD(command, u16 *, 2);
                                temp_a1_5 = (s16) FIELD(command, s32 *, 4);
                                if (temp_a0_5 == 4) {
                                    msVoiceOn(4, temp_a1_5, temp_v1_4 * 5, (u8) FIELD(command, s16 *, 0xA), (u8) FIELD(command, s16 *, 8));
                                } else {
                                    msVoiceOn(temp_a0_5, temp_a1_5, temp_v1_4, (u8) FIELD(command, s16 *, 0xA), (u8) FIELD(command, s16 *, 8));
                                }
                            } else {
                                temp_a0_6 = (s16) FIELD(command, u16 *, 2);
                                temp_a1_6 = (s16) FIELD(command, s32 *, 4);
                                if (temp_a0_6 == 5) {
                                    msSeOnIdEvent(5, temp_a1_6, 0x7FU, (u8) FIELD(command, s16 *, 8), 0x3C, (u8) FIELD(command, s16 *, 0xC));
                                    g_EventSoundSeData(command);
                                } else {
                                    msSeOnIdEvent(temp_a0_6, temp_a1_6, (u8) FIELD(command, s16 *, 0xA), (u8) FIELD(command, s16 *, 8), 0x3C, (u8) FIELD(command, s16 *, 0xC));
                                }
                            }
                            break;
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
                            temp_s5_4 = fptosi(FIELD(EvBaseMATRIX, f32 *, 0x30));
                            temp_s3_7 = temp_s3_6 + temp_s5_4;
                            temp_s1_9 = -(s16) FIELD(command, s32 *, 4);
                            temp_s4_6 = fptosi(FIELD(EvBaseMATRIX, f32 *, 0x34));
                            temp_s1_10 = temp_s1_9 + temp_s4_6;
                            temp_s2_5 = -FIELD(command, s16 *, 6);
                            temp_v0_6 = fptosi(FIELD(EvBaseMATRIX, f32 *, 0x38));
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
                        case 0x2C:
                            basepos[0] = FIELD(EvBaseMATRIX, f32 *, 0x30);
                            basepos[1] = FIELD(EvBaseMATRIX, f32 *, 0x34);
                            basepos[2] = FIELD(EvBaseMATRIX, f32 *, 0x38);
                            basepos[3] = 1.0f;
                            SetMobjEventMobj(command, basepos);
                            break;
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
            var_f2_2 = (float)FIELD(temp_a0_7, u32 *, 8);
            if (manager->camera_running != 0) {
                manager->camera_frame = (f32) (manager->camera_frame + 1.0f);
            }
            var_f12 = manager->camera_frame;
            if (var_f2_2 <= var_f12) {
                var_f12 = var_f2_2 - 1.0f;
            }
            playback_camera(temp_a0_7, &camera, var_f12);
            camera.at.v.w = 1.0f;
            camera.pos.v.w = 1.0f;
            sceVu0ApplyMatrix(camera_pos, EvBaseMATRIX, camera_pos);
            sceVu0ApplyMatrix(camera_at, EvBaseMATRIX, camera_at);
            SetCameraPos(camera_pos);
            SetCameraInt(camera_at);
            SetCameraVsAng(camera.fov);
            SetCameraZAng(camera.rot.v.z);
            event->frame = (u16) (event->frame + 1);
            g_EventExecuteData();
        }
    }
}
