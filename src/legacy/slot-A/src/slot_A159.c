extern float GameView[48];
extern void sceVu0OuterProduct(float*,float*,float*),sceVu0Normalize(float*,float*);
void GetViewRvec(float*out){sceVu0OuterProduct(out,GameView,GameView+4);sceVu0Normalize(out,out);}
