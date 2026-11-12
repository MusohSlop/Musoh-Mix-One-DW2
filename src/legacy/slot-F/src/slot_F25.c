typedef struct{int x,y,w,h;float pad,depth;}Display;
extern Display *g_pDisplayInfo;
extern void GetClipScreenMatrix__FR7CMatrixfffff(void*,float,float,float,float,float);
void MakeScreenMatrix__7CCamera(void*s){GetClipScreenMatrix__FR7CMatrixfffff((char*)s+160,4095.9375f,4095.9375f,(float)g_pDisplayInfo->w,(float)g_pDisplayInfo->h,g_pDisplayInfo->depth);GetClipScreenMatrix__FR7CMatrixfffff((char*)s+352,(float)g_pDisplayInfo->x,(float)g_pDisplayInfo->y,(float)g_pDisplayInfo->w,(float)g_pDisplayInfo->h,g_pDisplayInfo->depth);}
