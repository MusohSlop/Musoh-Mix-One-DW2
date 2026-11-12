typedef struct MotionData { int a,b,c,d; } MotionData;
extern MotionData gMotionData[24];
extern int gMotionTable[25];
extern void init_motion_data2(MotionData *,int);
extern void init_event_motion(void);
void init_stage_motion(void){MotionData*m=gMotionData;int*t=gMotionTable;int i;for(i=0;*t!=-1;i++,t++,m++)init_motion_data2(m,i==0);init_event_motion();}
