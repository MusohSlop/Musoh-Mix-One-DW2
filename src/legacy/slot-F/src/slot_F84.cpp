typedef unsigned U;typedef unsigned long long U64;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern "C" {void*__opRA3_A3_f__7CMatrix(void*);void sceVu0CopyMatrix(void*,void*);void Translate__7CMatrixRC7CVector(void*,void*);void*memcpy(void*,const void*,__SIZE_TYPE__);}
#else
extern "C" {void*__opRA3_A3_f__7CMatrix(void*);void sceVu0CopyMatrix(void*,void*);void Translate__7CMatrixRC7CVector(void*,void*);void*memcpy(void*,const void*,unsigned);}
#endif
struct Matrix{float m[16];Matrix(const Matrix&v){sceVu0CopyMatrix(this,__opRA3_A3_f__7CMatrix((void*)&v));}};
struct Vector{float x,y,z,w;};struct Obj{Matrix world;Vector position;float scale;};
static inline int ThreeComponentWords(int n){return n*3+1;}
static inline int TwoComponentWords(int n){return n*2+1;}
static inline int FixedAndIndexWords(int n){return n+24;}
static inline int RemainingWords(int n){return FixedAndIndexWords(n)+n*3;}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC: the plane's packet path (CPlaneObj2::AddChunkNormalPacket without the scene natives) is gone: nothing calls this */
extern "C" U*PresetChunk__8CBaseObjPUii(Obj*s,U*p,int count){(void)s;(void)count;return p;}
#else
static inline U*BeginPacket(U*p,int words){p[0]=0x10000000|((words+3)/4);p[1]=0;return p+2;}
extern "C" U*PresetChunk__8CBaseObjPUii(Obj*s,U*p,int count){int words=TwoComponentWords(count)+ThreeComponentWords(count)+RemainingWords(count);p=BeginPacket(p,words);p[0]=0x60018111;p[1]=0;p[2]=0x6c048112;Matrix mat(s->world);mat.m[15]=s->scale;Translate__7CMatrixRC7CVector(&mat,&s->position);memcpy(p+3,&mat,64);p[19]=0x6c018000;((U64*)(p+20))[0]=((U64)0x30064000<<32)|(count|0x8000);((U64*)(p+20))[1]=0x412;return p+24;}
#endif
