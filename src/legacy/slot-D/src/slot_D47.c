extern float FsOfsx;
void farscene_scroll(void){FsOfsx+=0.0625f;if(FsOfsx>1024.0f)FsOfsx-=1024.0f;}
extern unsigned char _byStgEfctSEID;
struct Sheet47 {unsigned char pad[0x1fe];unsigned short count;};
extern struct Sheet47 *_psSheetObj;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void msSeOnIdEnv(int,int,int,int,int),msSeModifyIdEnv(int,unsigned char,unsigned char,unsigned int);
#define msSeModifyIdEnv(a,b,c,d) (msSeModifyIdEnv)(a,b,c,(unsigned char)(d))   /* PC: as defined; the caller passes a byte */
#else
extern void msSeOnIdEnv(int,int,int,int,int),msSeModifyIdEnv(int,unsigned char,int,unsigned char);
#endif
void _UpDateWindEnv(void){if(_byStgEfctSEID==255){_byStgEfctSEID=0;msSeOnIdEnv(0,0,127,64,0);}else msSeModifyIdEnv(0,_psSheetObj->count*127/300,64,_byStgEfctSEID);}
struct SS47 {unsigned char pad[0xc6];short x0,y0,x1,y1;unsigned char tail[82];};
extern struct SS47 ss_init_data;
extern int gResV_div;
extern void g_ivector_ADD_gScreen(int *);
void ss_set_waku_def(int *v){v[0]=ss_init_data.x0-8;v[1]=(ss_init_data.y0-8)/gResV_div;v[2]=ss_init_data.x1+8;v[3]=(ss_init_data.y1+8)/gResV_div;g_ivector_ADD_gScreen(v);}
