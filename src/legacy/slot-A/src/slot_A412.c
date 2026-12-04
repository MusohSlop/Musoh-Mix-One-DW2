#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a motion is 0x20 bytes on x86-64 (its three pointers: init_motion_data2's Motion) */
typedef struct MotionData { int a,b,c,d; int dw2_rest[__SIZEOF_POINTER__ == 8 ? 4 : 0]; } MotionData;
#else
typedef struct MotionData { int a,b,c,d; } MotionData;
#endif
extern MotionData gMotionData[24];
extern int gMotionTable[25];
extern void init_motion_data2(MotionData *,int);
extern void init_event_motion(void);
void init_stage_motion(void){MotionData*m=gMotionData;int*t=gMotionTable;int i;for(i=0;*t!=-1;i++,t++,m++)init_motion_data2(m,i==0);init_event_motion();}
