extern volatile unsigned long long pad_data;
typedef struct {char pad[148];float fov;char rest[40];} View;extern View GameView;
void VsAngOfView(void){View*v=&GameView;if(pad_data&0x2000000)v->fov+=1.0f;if(pad_data&0x1000000)v->fov-=1.0f;if(v->fov<5.0f)v->fov=5.0f;if(v->fov>120.0f)v->fov=120.0f;}
