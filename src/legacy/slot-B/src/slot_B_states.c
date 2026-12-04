#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct PadInfo {int unknown0;int actuator_on;int check0,check1;unsigned char unknown_tail[__SIZEOF_POINTER__ == 8 ? 72 : 60];} PadInfo;   /* (64-bit: 0x58 a port, its actuators' data pointers 8 bytes) */
#else
typedef struct PadInfo {int unknown0;int actuator_on;int check0,check1;unsigned char unknown_tail[60];} PadInfo;
#endif
extern PadInfo g_aPadInfo[2];
void SetActuatorOn(unsigned int port,int enabled) {if(port<2)g_aPadInfo[port].actuator_on=enabled;}
int isActuatorOn(unsigned int port) {if(port<2)return g_aPadInfo[port].actuator_on;return 0;}
typedef struct FadeData {int time,start_time;int mode,value;} FadeData;
extern FadeData fade_data;
void fade_start(int time,int value,int mode) {fade_data.time=time;fade_data.start_time=time;fade_data.value=value;fade_data.mode=mode;}
int fade_set_time(void) {int done;if(fade_data.time){fade_data.time--;done=0;}else done=1;return done;}
typedef struct MotionData {void *unknown;void *data;unsigned char unknown_tail[8];} MotionData;
extern MotionData gCommonMotion;
extern void free(void *);
void release_common_motion(void) {if(gCommonMotion.data)free(gCommonMotion.data);}
void FreeMotionData(MotionData *p) {if(p->data)free(p->data);}
extern void ReleaseWeaponModel(void),ReleaseHorseModel(void);
typedef struct MainData {unsigned char unknown[0x3e48];int initial_unit_count[2];int unit_count[2];unsigned char tail[0x48];} MainData;
extern MainData maindata;
void init_maindata_unit_cnt(int side,int count) {maindata.unit_count[side]=count;maindata.initial_unit_count[side]=count;}
void set_and_change_unit_cnt(int side,int count) {maindata.unit_count[side]-=count;}
