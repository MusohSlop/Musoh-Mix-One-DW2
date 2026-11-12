extern "C" {void Unit__7CVector(void*),ScaleXYZ__7CVectorf(void*,float),sceVu0SubVector(void*,void*,void*),__apl__7CVectorRC7CVector(void*,void*),MakeViewMatrix__7CCamera(void*);float sqrtf(float);}
struct Vector{float x,y,z,w;Vector(){Unit__7CVector(this);}};
struct Camera{Vector position,target;float view[16];};
extern "C" void AddDistance__7CCameraf(Camera*s,float amount){Vector direction;direction.x=s->view[2];direction.y=s->view[6];direction.z=s->view[10];ScaleXYZ__7CVectorf(&direction,amount);Vector difference;sceVu0SubVector(&difference,&s->target,&s->position);if(sqrtf(difference.x*difference.x+difference.y*difference.y+difference.z*difference.z)<amount)__apl__7CVectorRC7CVector(&s->target,&direction);__apl__7CVectorRC7CVector(&s->position,&direction);MakeViewMatrix__7CCamera(s);}
