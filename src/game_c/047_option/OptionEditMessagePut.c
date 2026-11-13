struct Message73 {int value,previous,handle;};
struct Option73 {unsigned char pad0[0x38e24];struct Message73 messages[8];unsigned char pad1[0x12090];int enabled[24];};
extern struct Option73 *ocp;
extern int cote_msg_xy[8][2];
extern int OptionEditMessagePutSub(int,int,int,int);
void OptionEditMessagePut(void){unsigned i;for(i=0;i<8;i++){if(ocp->messages[i].handle==256||ocp->messages[i].value!=ocp->messages[i].previous){ocp->messages[i].handle=OptionEditMessagePutSub(ocp->messages[i].handle,ocp->messages[i].value,cote_msg_xy[i][0],cote_msg_xy[i][1]);ocp->messages[i].previous=ocp->messages[i].value;}if(i+16<24)ocp->enabled[i+16]=1;}}
