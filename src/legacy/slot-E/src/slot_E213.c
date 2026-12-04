typedef float Vector[4] __attribute__((aligned(16)));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct {char pad[32]; void *dw2_p20; void *dw2_p24; void *dw2_p28; void *dw2_p2c; void *dw2_p30; void *dw2_p34; void *dw2_p38; char dw2_pad_3c[4];float direction[4],position[4];} Frame;
#else
typedef struct {char pad[64];float direction[4],position[4];} Frame;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct { char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char pad0[22];unsigned char kind,motion;char pad1[4];unsigned char flag;char pad2[9];unsigned char char_id,param1,param2;char pad3[39];Frame frame;char pad4[96]; void *dw2_p110[3]; char dw2_pad4_11c[4]; char dw2_a120[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad4_120[128]; char dw2_a1a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad4_1a0[92]; void *dw2_p1fc; char dw2_pad4_200[28]; void *dw2_p21c; char dw2_pad4_220[48];} Unit;
#else
typedef struct {char pad0[22];unsigned char kind,motion;char pad1[4];unsigned char flag;char pad2[9];unsigned char char_id,param1,param2;char pad3[39];Frame frame;char pad4[416];} Unit;
#endif
extern Unit *stgclear_unit;
extern int gGameMode;
extern unsigned char maindata[];
extern float WinPoseRotY[],gZeroVector[4];
extern void *memalign(unsigned,unsigned);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void FlushCache(int),SetCameraPos(float*),SetCameraInt(float*),SetView(void),make_stage_clip_matrix(void),set_light_vector(int,float*),set_light_color(int,float*),SetAmbient(float*),SetLocalLight(float*,float*,int,float),SetLight(void),SetFogOff(void),init_motion_table(Frame*,int),set_motion(float,int,Frame*),GetOriginalWeaponID(int,int*,int*),SetDispModelWeapon(Unit*,int,int);
#define set_motion(m,w,f) (set_motion)(f,m,w)   /* PC: as defined, the float first */
#else
extern void FlushCache(int),SetCameraPos(float*),SetCameraInt(float*),SetView(void),make_stage_clip_matrix(void),set_light_vector(int,float*),set_light_color(int,float*),SetAmbient(float*),SetLocalLight(float*,float*,int,float),SetLight(void),SetFogOff(void),init_motion_table(Frame*,int),set_motion(int,Frame*,float),GetOriginalWeaponID(int,int*,int*),SetDispModelWeapon(Unit*,int,int);
#endif
void stgclear_model_init(float *camera,float *target,float *direction,float *position) {
 int mode,weapon1,weapon2;
 Frame *frame;
 stgclear_unit=memalign(16,sizeof(Unit));
#if !(defined(DW2_PLATFORM) && DW2_PLATFORM == 1)   /* PC: no data cache to write back */
 FlushCache(0);
#endif
 camera[0]=0;camera[1]=-110;camera[2]=450;camera[3]=1;
 target[0]=100;target[1]=-110;target[2]=0;target[3]=1;
 SetCameraPos(camera);SetCameraInt(target);SetView();make_stage_clip_matrix();
 {
 Vector light_direction={1,-1,-1,1};
 Vector light_color={12.8f,12.8f,12.8f,0};
 Vector ambient={12.8f,12.8f,12.8f,1};
 Vector local_color={230.4f,230.4f,230.4f,0};
 Vector local_position={0,-250,250,1};
 set_light_vector(0,light_direction);set_light_color(0,light_color);
 set_light_vector(1,gZeroVector);set_light_color(1,gZeroVector);
 set_light_vector(2,gZeroVector);set_light_color(2,gZeroVector);
 SetAmbient(ambient);SetLocalLight(local_position,local_color,-1,1000);SetLight();SetFogOff();
 }
 direction[0]=0;direction[1]=WinPoseRotY[maindata[0x3e90]];direction[2]=0;direction[3]=1;
 position[0]=0;position[1]=0;position[2]=0;position[3]=1;
 frame=&stgclear_unit->frame;mode=gGameMode;gGameMode=4;
 frame->direction[0]=direction[0];frame->direction[1]=direction[1];frame->direction[2]=direction[2];frame->direction[3]=direction[3];
 frame->position[0]=position[0];frame->position[1]=position[1];frame->position[2]=position[2];frame->position[3]=position[3];
 stgclear_unit->flag=0;stgclear_unit->kind=1;stgclear_unit->motion=6;stgclear_unit->char_id=maindata[0x3e90];stgclear_unit->param2=0;stgclear_unit->param1=0;
 init_motion_table(frame,stgclear_unit->param2);
 set_motion((gGameMode&0x40)?62:60,frame,0);
 GetOriginalWeaponID(stgclear_unit->char_id,&weapon1,&weapon2);
 SetDispModelWeapon(stgclear_unit,weapon1,weapon2);gGameMode=mode;
}
