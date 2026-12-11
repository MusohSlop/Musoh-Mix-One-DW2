/* Nonmatching alternate: score1349; delayed model-index arithmetic restores the original512-byte frame. */
/* Event command dispatch and camera playback. Layouts and VU operations follow the Japanese ELF. */
#include "004_view.h"
typedef signed char s8; typedef unsigned char u8;
typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32;
#define NULL ((void *)0)
#define FIELD(p,t,off) (*(t)((char *)(p)+(off)))
typedef struct SchedulerMotionData {
    int reserved;
    int frames;                 /* 0x04 */
} SchedulerMotionData;

typedef struct SchedulerMotion {
    float frame;                /* 0x00 */
    char pad04[0x2c];
    SchedulerMotionData *data;         /* 0x30 */
    char pad34[4];
    struct SchedulerMotion *weapon;    /* 0x38: horse / weapon motion */
    char gap3c[8];
    float angle;                /* 0x44 */
    char gap48[8];
    float position[4];          /* 0x50 */
} SchedulerMotion;

typedef struct SchedulerModel {
    char pad[0x14];
    u8 id, pad15, visible, kind, pad18, pad19, state, pad1b, flag1c, flag1d;   /* 0x14 */
    char pad1e[7];
    u8 model, a, b, type, flag29, c;                                           /* 0x25 */
    char gap[0x25];
    SchedulerMotion motion;            /* 0x50 */
} SchedulerModel;

typedef struct SchedulerActor {
    char header[0x10];
    SchedulerModel model;              /* 0x10 */
} SchedulerActor;


typedef struct EventScript {
    u16 reserved00, id;
    char reserved04[12];
    u16 frame, next_frame;
    char reserved14[0x48];
    void *command, *camera;
} EventScript;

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
extern u8 maindata[], unit_data_table[];
typedef void (*EventCallback)(void *);
extern void set_evrob(void *), draw_evrob(void *);
extern EventManager *g_EventGetManagerPtr(void);
extern void *getList(unsigned short);
extern int g_EventGetEndFlag(void), g_EventGetFadeFlag(void), g_EventCheckStack(void), g_EventGetFadeType(void);
extern void InitUnitEvent(void), g_InitEventData(void), g_ClearEventData(void *), UnlinkList(void *), PopOfViewData(void), RecoverUnitEvent(void), KPutsStandard(void), kanji_fade(int), fade_start(int,int,int);
extern void g_SetEventStgEfctStat(int), g_EventSetBaseDynamic(int,float *,float *);
extern void sceVu0TransMatrix(VuMatrix,VuMatrix,VuVector);
extern void dismount_horse(void *), init_motion_table(void *,int), change_motion_type(void *,int);
extern void set_motion(float,int,void *), set_next_motion(int,void *,float);
extern int RideHorse(void *,void *);
extern void GetOriginalWeaponID(int,int *,int *), g_EventRunArc(void *), g_EventRotateUnit(unsigned short,float), g_EventArrowAim(unsigned short,float,float);
extern void g_SetEventSpecial(void *,void *,float), g_SetEventSuper(int,int,int,int,int,int,int);
extern void g_EventSaveFadeType(int), g_EventSetFadeFlag(int), g_EventSetEndFlag(int), g_EventSetCancelFlag(int), g_EventSetFinishFlag(int);
extern void msVoiceOn(int,int,int,unsigned char,unsigned char), msSeOnIdEvent(int,int,unsigned char,unsigned char,int,unsigned char), g_EventSoundSeData(void *);
extern void g_EventSoundStopID(void *), msSeOff(int), g_EventSoundFadeSet(void *), msSetBgmFading(int,int), kSndWrapBGMstop(void);
extern void set_sight_stage_range(float,float), g_EventShootArrowTarget(int,int,int,int,int,int), g_EventShowShip(int,int,int), g_EventMoveShip(int,float), g_EventShootCatapult(void *), SetMobjEventFlag(unsigned char), g_EventShowObject(int,int,int);
extern int fptosi(float);
extern void *g_EventSetIf(void *), *g_EventSetElse(void *);
extern void g_EventSetEndIf(void *), SetVibration(int,int,int), event_flag_on(int), event_flag_off(void), g_EventFlagSwing(void *), g_EventSetMakeMouth(unsigned char,int,int,int), set_face_anim(unsigned char,int,unsigned char), SetMobjEventMobj(void *,float *);
extern void g_SetEventName(int,int), g_SetEventNameDynamic(int,int,int), g_ClearEventName(int), g_EventChangeLight(float,float);
extern void playback_camera(void *,View *,float), SetCameraPos(float *), SetCameraInt(float *), SetCameraVsAng(float), SetCameraZAng(float), g_EventExecuteData(void);

static __inline__ void finish_actor(void *actor, int loop)
{
    SchedulerModel *model=(SchedulerModel *)((char *)actor+0x10);
    char *weapons=(char *)actor+0x260;
    model->state=loop?3:2;
    model->flag29=0;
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
    f32 *temp_a0_3;
    f32 temp_f24;
    f32 *temp_s1;
    f32 *temp_s1_2;
    f32 *temp_s1_3;
    f32 *temp_s1_4;
    f32 *temp_s2;
    f32 *temp_s2_2;
    f32 *temp_s2_3;
    f32 *temp_s2_4;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f20;
    f32 temp_f21;
    f32 temp_f22;
    f32 temp_f22_2;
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
    s32 temp_a2_4;
    void *temp_a2_5;
    s32 temp_s1_10;
    s32 temp_s3_7;
    s32 temp_s4_6;
    s32 temp_s5_4;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_6;
    s32 var_a0;
    s32 var_v0_4;
    s8 temp_a1_4;
    s8 temp_s5;
    s8 temp_s5_2;
    s8 temp_s5_3;
    s8 temp_s7;
    s8 temp_s7_2;
    int temp_v0;
    s8 temp_v1_2;
    s8 temp_v1_3;
    s8 var_v0_3;
    u16 temp_s3;
    u16 temp_s3_2;
    u16 temp_s4;
    u16 temp_s4_2;
    u8 temp_a1;
    u8 temp_a2_2;
    u8 temp_s3_3;
    u8 temp_s3_4;
    u8 temp_s3_5;
    u8 temp_s4_3;
    u8 temp_s4_4;
    u8 temp_s4_5;
    u8 temp_s7_3;
    u8 var_a3;
    u8 var_a4;
    void **temp_s0;
    void **temp_s0_2;
    void *temp_a0_2;
    void *temp_a0_7;
    void *temp_a1_3;
    void *temp_a2;
    void *temp_a2_3;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_6;
    void *temp_s1_5;
    void *temp_s1_6;
    void *temp_s1_7;
    void *temp_s1_8;
    EventManager *manager;
    void *temp_v0_2;
    void *temp_v0_5;
    SchedulerModel *model;
    void *actor;
    char *command;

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
                while (event->next_frame < event->frame) {
                    switch (FIELD(command, s16 *, 0)) {
                        case 0x0:
                            temp_v0_2 = command + 4;
                            basepos[3] = 1.0f;
                            basepos[1] = -(f32) FIELD(temp_v0_2, s32 *, 4);
                            basepos[0] = (f32) FIELD(command, s32 *, 4);
                            basepos[2] = -(f32) FIELD(temp_v0_2, s32 *, 8);
                            var_f3 = -(((f32) FIELD(temp_v0_2, s32 *, 0xC) * 3.1415927f) / 180.0f);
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
                                if (model->motion.weapon != 0) {
                                    dismount_horse(model);
                                }
                                model->id = (s8) temp_s3;
                                model->motion.position[0] = basepos[0];
                                model->motion.position[1] = basepos[1];
                                model->motion.position[2] = basepos[2];
                                model->flag1c = 0;
                                model->motion.position[3] = 1.0f;
                                model->kind = 6;
                                model->flag1d = 1;
                                model->visible = 1;
                                model->motion.position[1] = get_height2(actor + 0xB0, normal, &ground0, 1);
                                temp_v0_3 = temp_s4 * 7;
                                model->motion.angle = angle;
                                temp_a2 = unit_data_table + temp_v0_3;
                                model->model = (u8) *(temp_v0_3 + unit_data_table);
                                model->a = (u8) FIELD(temp_a2, u8 *, 2);
                                model->b = (u8) FIELD(temp_a2, u8 *, 3);
                                model->c = (u8) FIELD(temp_a2, u8 *, 5);
                                model->type = (u8) FIELD(temp_a2, u8 *, 4);
                                if (temp_s5 > 0) {
                                    model->type = (u8) temp_s5;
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
                                if (model->motion.weapon != 0) {
                                    dismount_horse(model);
                                }
                                model->id = (s8) temp_s3_2;
                                model->motion.position[0] = temp_f22;
                                model->motion.position[1] = temp_f23;
                                model->motion.position[2] = temp_f24;
                                model->flag1c = 0;
                                model->motion.position[3] = 1.0f;
                                model->kind = 6;
                                model->flag1d = 1;
                                model->visible = 1;
                                model->motion.position[1] = get_height2(actor + 0xB0, normal, &ground1, 1);
                                temp_v0_4 = temp_s4_2 * 7;
                                model->motion.angle = var_f1;
                                temp_a2_3 = unit_data_table + temp_v0_4;
                                model->model = (u8) *(temp_v0_4 + unit_data_table);
                                model->a = (u8) FIELD(temp_a2_3, u8 *, 2);
                                model->b = (u8) FIELD(temp_a2_3, u8 *, 3);
                                model->c = (u8) FIELD(temp_a2_3, u8 *, 5);
                                model->type = (u8) FIELD(temp_a2_3, u8 *, 4);
                                if (temp_s5_2 > 0) {
                                    model->type = (u8) temp_s5_2;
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
                        case 0x4:
                            temp_a1_4 = (s8) FIELD(command, s32 *, 4);
                            temp_s3_3 = (u8) FIELD(command, s16 *, 6);
                            temp_s4_3 = (u8) FIELD(command, s16 *, 8);
                            temp_s1_5 = EvrobLiveID[(u8) FIELD(command, u16 *, 2)];
                            temp_s5_3 = (s8) FIELD(command, s16 *, 0xC);
                            temp_s7_3 = FIELD(command, u8 *, 0xE);
                            if (temp_s1_5 != NULL) {
                                temp_s0_3 = temp_s1_5 + 0x10;
                                temp_s2 = temp_s1_5 + 0x60;
                                if (temp_a1_4 > 0) {
                                    if (FIELD(temp_s0_3, u8 *, 0x28) != temp_a1_4) {
                                        FIELD(temp_s0_3, u8 *, 0x28) = (u8) temp_a1_4;
                                        change_motion_type(temp_s2, temp_a1_4 & 0xFF);
                                    }
                                    set_next_motion(temp_s3_3, temp_s2, FIELD(temp_s1_5, f32 *, 0x60));
                                    var_v0_3 = 3;
                                    if (temp_s4_3 == 0) {
                                        var_v0_3 = 2;
                                    }
                                    FIELD(temp_s0_3, s8 *, 0x1A) = var_v0_3;
                                }
                                if (temp_s5_3 > 0) {
                                    temp_a0_3 = FIELD(temp_s2, f32 **, 0x38);
                                    if (temp_a0_3 != NULL) {
                                        if (temp_s5_3 == 0x1A) {
                                            change_motion_type(temp_a0_3, 0x1A);
                                        } else {
                                            change_motion_type(temp_a0_3, -1);
                                        }
                                        set_next_motion(temp_s7_3, temp_a0_3, *temp_a0_3);
                                    }
                                }
                            }
                            break;
                        case 0x5:
                            temp_a2_4 = (s32) manager->name_stage;
                            temp_s1_6 = EvrobLiveID[(u8) FIELD(command, u16 *, 2)];
                            temp_v1_2 = FIELD((unit_data_table + (temp_a2_4 * 7)), s8 *, 4);
                            temp_s3_4 = (u8) FIELD(command, s32 *, 4);
                            temp_s4_4 = (u8) FIELD(command, s16 *, 6);
                            if (temp_s1_6 != NULL) {
                                temp_s0_4 = temp_s1_6 + 0x10;
                                temp_s2_2 = temp_s1_6 + 0x60;
                                if (temp_v1_2 > 0) {
                                    if (FIELD(temp_s0_4, u8 *, 0x28) != temp_v1_2) {
                                        FIELD(temp_s0_4, u8 *, 0x28) = (u8) temp_v1_2;
                                        change_motion_type(temp_s2_2, temp_v1_2 & 0xFF);
                                    }
                                    set_next_motion(temp_s3_4, temp_s2_2, FIELD(temp_s1_6, f32 *, 0x60));
                                    if (temp_s4_4 != 0) {
                                        FIELD(temp_s0_4, s8 *, 0x1A) = 3;
                                    } else {
                                        FIELD(temp_s0_4, s8 *, 0x1A) = 2;
                                    }
                                }
                            }
                            break;
                        case 0x6:
                            if ((s32) manager->mode != 0) {
                                var_a0 = _nGeneHorseMot[manager->name_stage];
                            } else {
                                var_a0 = (_nGeneMot[manager->name_stage] * 3) + (s16) FIELD(command, s32 *, 4) + 0x32;
                            }
                            temp_s4_5 = (u8) FIELD(command, s16 *, 6);
                            temp_s0_5 = EvrobLiveID[(u8) FIELD(command, u16 *, 2)];
                            if (temp_s0_5 != NULL) {
                                temp_s1_7 = temp_s0_5 + 0x10;
                                temp_s2_3 = temp_s0_5 + 0x60;
                                if (FIELD(temp_s1_7, u8 *, 0x28) != 0x1A) {
                                    FIELD(temp_s1_7, u8 *, 0x28) = 0x1AU;
                                    change_motion_type(temp_s2_3, 0x1A);
                                }
                                set_next_motion(var_a0 & 0xFF, temp_s2_3, FIELD(temp_s0_5, f32 *, 0x60));
                                if (temp_s4_5 != 0) {
                                    FIELD(temp_s1_7, s8 *, 0x1A) = 3;
                                } else {
                                    FIELD(temp_s1_7, s8 *, 0x1A) = 2;
                                }
                            }
                            break;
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
                            g_EventRunArc(command + 2);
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
                        case 0xC:
                            temp_f21 = (f32) FIELD(command, s16 *, 8);
                            temp_f22_2 = (f32) FIELD(command, s16 *, 0xA);
                            temp_s0_6 = EvrobLiveID[(u8) FIELD(command, u16 *, 2)];
                            temp_v1_3 = (s8) FIELD(command, s32 *, 4);
                            temp_f20 = (f32) FIELD(command, s16 *, 0xC);
                            temp_s3_5 = (u8) FIELD(command, s16 *, 6);
                            if (temp_s0_6 != NULL) {
                                temp_s1_8 = temp_s0_6 + 0x10;
                                temp_s2_4 = temp_s0_6 + 0x60;
                                if (temp_v1_3 > 0) {
                                    if (FIELD(temp_s1_8, u8 *, 0x28) != temp_v1_3) {
                                        FIELD(temp_s1_8, u8 *, 0x28) = (u8) temp_v1_3;
                                        change_motion_type(temp_s2_4, temp_v1_3 & 0xFF);
                                    }
                                    set_next_motion(temp_s3_5, temp_s2_4, FIELD(temp_s0_6, f32 *, 0x60));
                                    FIELD(temp_s1_8, s8 *, 0x1A) = 2;
                                    FIELD(temp_s2_4, f32 *, 0xC) = ee_vu0_atan2(temp_f21,-temp_f20);
                                    FIELD(temp_s2_4, f32 *, 0x10) = ee_vu0_sqrt(temp_f21*temp_f21+temp_f20*temp_f20);
                                    FIELD(temp_s2_4, f32 *, 0x14) = ee_fabs_mask(temp_f22_2);
                                }
                            }
                            break;
                        case 0x23:
                            temp_f0 = -(f32) FIELD(command, s16 *, 6);
                            angle = temp_f0;
                            g_EventArrowAim(FIELD(command, u16 *, 2), -(f32) (s16) FIELD(command, s32 *, 4), temp_f0);
                            break;
                        case 0xE:
                            g_SetEventSpecial(EvBaseMATRIX, command + 2, EvBaseYANG);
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
                            SetMobjEventFlag((u8) FIELD(command, u16 *, 2));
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
                            set_face_anim((u8) FIELD(command, u16 *, 2), 0, (u8) FIELD(command, s32 *, 4));
                            set_face_anim((u8) FIELD(command, u16 *, 2), 3, (u8) FIELD(command, s16 *, 6));
                            set_face_anim((u8) FIELD(command, u16 *, 2), 2, (u8) FIELD(command, s16 *, 8));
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
                    command += 0x20;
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
