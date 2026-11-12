extern int _nHalfOffset,_nActiveBuff;
void g_SetActiveBuffForEffect(int a,int b){_nHalfOffset=a?0:8;_nActiveBuff=b?0:0x8c000;}
extern int *g_pDisplayInfo;
static inline int ExpandedHalf(int size){return size/2+1;}
static unsigned int uiBordPos[2][2]={{g_pDisplayInfo[2]-ExpandedHalf(g_pDisplayInfo[0]),g_pDisplayInfo[3]-ExpandedHalf(g_pDisplayInfo[1])},{g_pDisplayInfo[2]+g_pDisplayInfo[0]/2,g_pDisplayInfo[3]+g_pDisplayInfo[1]/2}};
static unsigned int uiUV[2][2]={{0,0},{g_pDisplayInfo[0],g_pDisplayInfo[1]}};
static unsigned int uiMaskTop[2][2]={{g_pDisplayInfo[2]-g_pDisplayInfo[0]/2,g_pDisplayInfo[3]-g_pDisplayInfo[1]/2},{g_pDisplayInfo[2]+g_pDisplayInfo[0]/2,g_pDisplayInfo[3]-g_pDisplayInfo[1]/2}};
static unsigned int uiMaskBottom[2][2]={{g_pDisplayInfo[2]-g_pDisplayInfo[0]/2,g_pDisplayInfo[3]+g_pDisplayInfo[1]/2-8},{g_pDisplayInfo[2]+g_pDisplayInfo[0]/2,g_pDisplayInfo[3]+g_pDisplayInfo[1]/2}};
