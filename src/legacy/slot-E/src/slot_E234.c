extern float GsWSMATRIX[4][4];
extern int gScreenX,gScreenY,gResV_div;
extern void sceVu0RotTransPers(int *,float [4][4],float *,int);
void g_3Dto2D(int *out,float *in) {
 sceVu0RotTransPers(out,GsWSMATRIX,in,0);
 out[0]=(out[0]>>4)-gScreenX;
 out[1]=((out[1]>>4)-gScreenY)*gResV_div;
}
