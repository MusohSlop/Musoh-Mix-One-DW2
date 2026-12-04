extern float FsOfsx;
void farscene_scroll(void){FsOfsx+=0.0625f;if(FsOfsx>1024.0f)FsOfsx-=1024.0f;}
extern unsigned char _byStgEfctSEID;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): the weather sheet, a sheet-list object (include/dw2_listobj.h): the list node's pointers named, its data 16-aligned at 0x20 on x86-64 */
struct Sheet47 {unsigned char pad[8];void *dw2_p8[2];char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char dw2_pad10[0x1ee];unsigned short count;};
#else
struct Sheet47 {unsigned char pad[0x1fe];unsigned short count;};
#endif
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
