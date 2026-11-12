extern "C" void Unit__7CMatrix(void*),Unit__7CVector(void*);
struct Matrix{float v[16];Matrix(){Unit__7CMatrix(this);}};
struct Vector{float v[4];Vector(){Unit__7CVector(this);}};
struct Pair{Matrix a,b;};struct Micro{Pair matrix[2];int current;char pad[12];Micro(){current=0;}};
struct Planes{struct Plane{int direction,mask;void Set(int d,int m){mask=m;direction=d;}}planes[6];int count;Planes():count(6){planes[0].mask=2080;planes[0].direction=18;planes[1].mask=1040;planes[1].direction=2;planes[2].mask=520;planes[2].direction=17;planes[3].mask=260;planes[3].direction=1;planes[4].mask=130;planes[4].direction=16;planes[5].mask=65;planes[5].direction=0;}};
namespace CS{extern Matrix g_matL2C;extern Vector g_vecLightDir[3],g_vecLightColor[3],g_vecAmbient;extern Matrix g_matLightDir,g_matLightColor,g_matL2W,g_matW2L;extern Micro g_microMatrix;extern Planes g_scissorPlane;}
inline void*operator new(unsigned int,void*p){return p;}inline void*operator new[](unsigned int,void*p){return p;}
extern "C" void _GLOBAL_$I$_2CS$g_matL2C(){new(&CS::g_matL2C)Matrix;new(CS::g_vecLightDir)Vector[3];new(CS::g_vecLightColor)Vector[3];new(&CS::g_vecAmbient)Vector;new(&CS::g_matLightDir)Matrix;new(&CS::g_matLightColor)Matrix;new(&CS::g_matL2W)Matrix;new(&CS::g_matW2L)Matrix;new(&CS::g_microMatrix)Micro;new(&CS::g_scissorPlane)Planes;}
