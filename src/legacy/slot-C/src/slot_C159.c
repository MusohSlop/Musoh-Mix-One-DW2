extern volatile unsigned long long pad_data;
typedef struct {char pad0[0x20];float rot[4],pos[4],at[4];char gap50[0x44];float fov;} View159;
extern View159 GameView;
extern void AngMovOfView(void),MoveOfView(float);
extern int dprint(const char*,...);
extern int fptosi(float);
void pause_camera_cont(void){
 View159*view=&GameView;
 if(pad_data&0x02000000)view->fov+=1.0f;
 if(pad_data&0x01000000)view->fov-=1.0f;
 if(view->fov<5.0f)view->fov=5.0f;
 if(view->fov>120.0f)view->fov=120.0f;
 if(pad_data&0x20000000)AngMovOfView();else MoveOfView(10.0f);
 dprint("\n\n\n");
 dprint("pos:%d\t%d\t%d\n",fptosi(view->pos[0]),fptosi(view->pos[1]),fptosi(view->pos[2]));
 dprint("at :%d\t%d\t%d\n",fptosi(view->at[0]),fptosi(view->at[1]),fptosi(view->at[2]));
 dprint("rot:%d\t%d\t%d\n",fptosi(view->rot[0]*180.0f/3.1415927410125732f),fptosi(view->rot[1]*180.0f/3.1415927410125732f),fptosi(view->rot[2]*180.0f/3.1415927410125732f));
}
