extern "C" {
typedef struct{float position[4],target[4],matrix[16];char pad[320];float roll;}Camera;
extern void sceVu0SubVector(void*,void*,void*),sceVu0Normalize(void*,void*),sceVu0OuterProduct(void*,void*,void*),sceVu0CameraMatrix(void*,void*,void*,void*),RotateZ__7CMatrixf(void*,float);
void MakeViewMatrix__7CCamera(Camera*s){float look[4],right[4],up[4],perpendicular[4];sceVu0SubVector(look,s->target,s->position);sceVu0Normalize(look,look);if(look[0]<0.0001f&&look[0]>-0.0001f&&look[2]<0.0001f&&look[2]>-0.0001f){up[0]=-look[1];up[1]=up[2]=0.0f;}else{up[0]=up[2]=0.0f;up[1]=1.0f;}sceVu0OuterProduct(right,up,look);sceVu0Normalize(right,right);sceVu0OuterProduct(perpendicular,look,right);sceVu0CameraMatrix(s->matrix,s->position,look,perpendicular);RotateZ__7CMatrixf(s->matrix,s->roll);}

}
