typedef unsigned long long u64;
extern u64 pad_tr;
extern void check_pad_data(void),kSndWrapFlush(int),msSeOnMenu(int,int);
int movie_skip_key(void){int result;check_pad_data();result=0;if(pad_tr&8){msSeOnMenu(4,112);kSndWrapFlush(1);result=1;}return result;}
extern int gScreenX,gScreenY;
void g_ivector_ADD_gScreen(int *v){int a=v[0],b=v[1],c=v[2],d=v[3];v[0]=a+gScreenX;v[1]=b+gScreenY;v[2]=c+gScreenX;v[3]=d+gScreenY;}
