typedef struct {char pad[148];float fov;char gap[16];int mode;char end[20];} View;
extern View GameView;
extern int ViewDebFlag;
extern void SetViewOneShot(View*,void*,void*,float,float);
void SetViewOfFall_Spot(void*a,void*b){View*v=&GameView;if(!ViewDebFlag){v->fov=41.53900146484375f;v->mode=0;SetViewOneShot(v,a,b,3.1415927410125732f,1000.0f);}}
