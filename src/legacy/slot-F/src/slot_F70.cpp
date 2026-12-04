extern "C" {void*__opRA3_A3_f__7CMatrix(void*);void sceVu0CopyMatrix(void*,void*),__aml__7CMatrixRC7CMatrix(void*,void*),__aml__7CVectorRC7CMatrix(void*,void*),__adv__7CVectorf(void*,float),sceVu0FTOI4Vector(void*,void*);extern float g_fEpsilon;}
struct Matrix{float m[16];Matrix(const Matrix&v){sceVu0CopyMatrix(this,__opRA3_A3_f__7CMatrix((void*)&v));}};
struct Vector{float x,y,z,w;Vector(float a,float b,float c):x(a),y(b),z(c),w(1){}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
struct Triple{Matrix a,b,world;};struct Obj{char pad[0x130];Triple*matrices[2];void*base,*model;int current,previous,fog;};
#else
struct Triple{Matrix a,b,world;};struct Obj{char pad[264];Triple*matrices[2];void*base,*model;int current,previous,fog;};
#endif
extern "C" void CalcFog__13CBaseModelObjRC7CMatrixff(Obj*s,Matrix*view,float scale,float offset){Matrix mat(s->matrices[s->current]->world);__aml__7CMatrixRC7CMatrix(&mat,view);Vector origin(0,0,0);__aml__7CVectorRC7CMatrix(&origin,&mat);__adv__7CVectorf(&origin,origin.w);float f[4];int result[4];f[0]=255.0f-scale*(origin.z-offset);if(f[0]<g_fEpsilon)f[0]=0;else if(f[0]>255.0f)f[0]=255.0f;sceVu0FTOI4Vector(result,f);s->fog=result[0];}
