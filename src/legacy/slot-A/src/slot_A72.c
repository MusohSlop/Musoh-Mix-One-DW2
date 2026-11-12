typedef unsigned int u32;
extern unsigned short g_aPadData[34];extern volatile unsigned long long pad_data,pad_tr,pad_rp;
extern void CheckPadVSyncCallBack(void),CheckPadData(void);
void check_pad_data(void){CheckPadVSyncCallBack();CheckPadData();pad_data=(u32)(g_aPadData[0]|(g_aPadData[17]<<16));pad_tr=(u32)(g_aPadData[1]|(g_aPadData[18]<<16));pad_rp=(u32)(g_aPadData[2]|(g_aPadData[19]<<16));}
