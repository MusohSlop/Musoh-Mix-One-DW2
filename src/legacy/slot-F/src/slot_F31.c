typedef unsigned int u32;
extern u32 _2PU$g_enableAlphaEnv2[20];
extern u32*AddChunk__Q22PU19SVifEnableAlphaEnv2PUiUc(void*,u32*,unsigned char);
u32*EnableAlphaBlend__2PUPUiUc(u32*p,unsigned char alpha){p[0]=0x10000005;p[1]=0;p[2]=0;p[3]=0;return AddChunk__Q22PU19SVifEnableAlphaEnv2PUiUc(_2PU$g_enableAlphaEnv2,p+4,alpha);}
typedef struct{unsigned char tries,speed,pattern;}ReadMode;
extern int sceCdDiskReady(int),sceCdRead(u32,u32,void*,ReadMode*),sceCdSync(int),sceCdGetError(void);
void Read__Q22FU5CFilePvUiUi(u32*s,void*buffer,u32 offset,u32 count){ReadMode mode;mode.tries=10;mode.speed=1;mode.pattern=0;do{}while(sceCdDiskReady(1)!=2||!sceCdRead(*s+offset,count,buffer,&mode));}
void ReadB__Q22FU5CFilePvUiUi(u32*s,void*buffer,u32 offset,u32 count){ReadMode mode;mode.tries=10;mode.speed=1;mode.pattern=0;for(;;){if(sceCdDiskReady(1)!=2)continue;if(!sceCdRead(*s+offset,count,buffer,&mode))continue;sceCdSync(0);if(!sceCdGetError())break;}}
