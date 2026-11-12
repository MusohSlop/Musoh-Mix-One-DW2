typedef struct PrintEntry {int active;int pad;int index;int tail;} PrintEntry;
typedef struct PrintLine {int type,mode;unsigned char tail[72];} PrintLine;
typedef struct PrintState {unsigned char pad[0x12e80];PrintEntry entry[256];unsigned char pad2[0x3848];PrintLine line[1];} PrintState;
extern PrintState kc;
int KPutsR2LChk(unsigned short id){if(id>=256||!kc.entry[id].active)return 0;if(kc.line[kc.entry[id].index].type==1){if(kc.line[kc.entry[id].index].mode==1)return 2;else if(kc.line[kc.entry[id].index].mode==2)return 3;}return 1;}
