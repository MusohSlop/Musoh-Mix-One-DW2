extern "C" {void*__opRA3_f__7CVector(void*);void sceVu0CopyVector(void*,void*);float sqrtf(float);extern char _vt$23CEulerSpringInteraction[];}
struct CVector{float x,y,z,w;CVector(const CVector&s){sceVu0CopyVector(this,__opRA3_f__7CVector((void*)&s));}CVector&operator-=(const CVector&);float Length(){return sqrtf(x*x+y*y+z*z);}} __attribute__((aligned(16)));
static inline float Damping(float k,float mass){return sqrtf(k*4.0f/mass);}
struct Spring{void*vtable;unsigned first,second;float stiffness,damping,length;Spring(unsigned a,unsigned b,float k,float d,float l){first=a;second=b;vtable=_vt$23CEulerSpringInteraction;stiffness=k;damping=d;length=l;}};
struct Array{Spring*items[4096];int count;void Append(Spring*p){items[count++]=p;}};
struct Data{char pad[44];unsigned char*flags;int gap;CVector*positions;CVector&Get(int i){return positions[i];}bool IsFixed(int i){return (flags[i]&1)!=0;}};
struct Cloth{char pad[96];Data*data;char gap[0xc0e8-100];Array springs;};
extern "C" void CreateSpringInteraction__14CEulerClothObjiiff(Cloth*self,int first,int second,float stiffness,float length){if(first==-1||second==-1)return;if(self->data->IsFixed(first)&&self->data->IsFixed(second))return;if(length<0.0f){CVector delta(self->data->Get(first));delta-=self->data->Get(second);length=delta.Length();}float k=stiffness/length;float d=Damping(k,2.0f);self->springs.Append(new Spring(first,second,k,d,length));}
