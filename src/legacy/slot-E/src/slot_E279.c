typedef struct {float m[4][4];} Matrix;
typedef struct {char prefix[96];Matrix clip,unknown,screen,display;char gap[68];float fov,nearClip,farClip,distance;int mode;float scale;} Camera;
typedef struct {int width,height,x,y;float ratioX,ratioY;short flags;} Display;
extern Display *g_pDisplayInfo;
extern float tanf(float);
extern void GetViewClipMatrix__FR7CMatrixffffff(Matrix*,float,float,float,float,float,float);
extern void GetOrthoViewClipMatrix__FR7CMatrixfffffff(Matrix*,float,float,float,float,float,float,float);
void MakeClipMatrix__7CCamera(Camera *camera){
 float distance=224.0f/tanf(camera->fov*0.5f);camera->distance=distance;
 if(camera->mode==0){
 GetViewClipMatrix__FR7CMatrixffffff(&camera->clip,4095.9375f,4095.9375f,distance,camera->nearClip,camera->farClip,g_pDisplayInfo->ratioX);
 GetViewClipMatrix__FR7CMatrixffffff(&camera->display,g_pDisplayInfo->width,g_pDisplayInfo->height,distance,camera->nearClip,camera->farClip,g_pDisplayInfo->ratioX);
 }else GetOrthoViewClipMatrix__FR7CMatrixfffffff(&camera->clip,4095.9375f,4095.9375f,distance,camera->nearClip,camera->farClip,g_pDisplayInfo->ratioX,camera->scale);
 GetViewClipMatrix__FR7CMatrixffffff(&camera->screen,800.0f,640.0f,distance,camera->nearClip,camera->farClip,g_pDisplayInfo->ratioX);
}
