#define OC_REGION_ONLY
#include "047_option.h"
extern int gstatus[2024];
extern unsigned char pui8OperatingData[26];
extern char bgmtest_title[19][OC_BGM_TITLE];
struct Option81{unsigned char pad[OC_OFS(0x38db0)];int kind,handle;};
extern struct Option81 *ocp;
extern void SetActuator(int,int,unsigned char*),kSndWrapSetOutputMode(int),kSndWrapBGMvolume(int),kSndWrapFlush(int),msSeSetVolume(int),OBGMTestKPutsEria(int);
extern int Kajyuu(int,int,int,int),KPuts(char*);
int OptionSpecialCommand2(int frame,unsigned short *cmd){switch(cmd[13]){case 4:if(gstatus[17]==1){SetActuator(0,0,pui8OperatingData);SetActuator(0,1,pui8OperatingData);}return 0;case 5:kSndWrapSetOutputMode(gstatus[24]);return 0;case 6:kSndWrapBGMvolume(Kajyuu(8191,gstatus[25]&15,0,15-(gstatus[25]&15)));kSndWrapFlush(1);return 0;case 7:msSeSetVolume(Kajyuu(16383,gstatus[26]&15,0,15-(gstatus[26]&15)));kSndWrapFlush(1);return 0;case 8:if(ocp->kind!=gstatus[27]&&(unsigned)gstatus[27]<19){OBGMTestKPutsEria(2);OBGMTestKPutsEria(0);ocp->handle=KPuts(bgmtest_title[gstatus[27]]);ocp->kind=gstatus[27];OBGMTestKPutsEria(1);}return 0;}return 0;}
