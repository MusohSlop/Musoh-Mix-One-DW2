typedef struct SeatEntry {unsigned int state,pad,index,tail;} SeatEntry;
typedef struct SeatAnimation {unsigned int active;unsigned char pad[36];} SeatAnimation;
typedef struct SeatState {unsigned char pad[0x12e40];SeatEntry seat[4];unsigned char pad2[0x2800];unsigned int used[256];unsigned char pad3[0x1ba0];unsigned int count;SeatAnimation animation[4];} SeatState;
extern SeatState kc;
void KPutsSeatClearFast(void){int i;for(i=0;i<4;i++){if(kc.seat[i].state){kc.animation[i].active=0;kc.seat[i].state=0;kc.used[kc.seat[i].index]=0;}}kc.count=0;}
