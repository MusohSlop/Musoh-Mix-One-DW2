#pragma interface
typedef float MatrixRaw[4][4];
extern "C" void sceVu0CopyMatrix(void*,const void*);
class CMatrix{public:MatrixRaw m;operator MatrixRaw&();CMatrix(const CMatrix&x){sceVu0CopyMatrix(this,const_cast<CMatrix&>(x));}void operator*=(const CMatrix&);};
struct CVector{float x,y,z,w;CVector(float a,float b,float c):x(a),y(b),z(c),w(1.0f){}void operator*=(const CMatrix&);void operator*=(float);};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseObj{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));CMatrix matrix;CVector position;char pad[7];unsigned char visible;public:bool ClipTest(CMatrix&);};
#else
class CBaseObj{CMatrix matrix;CVector position;char pad[7];unsigned char visible;public:bool ClipTest(CMatrix&);};
#endif
bool CBaseObj::ClipTest(CMatrix&view){CVector v(0,0,0);CMatrix m(matrix);m.m[3][0]=position.x;m.m[3][1]=position.y;m.m[3][2]=position.z;m*=view;v*=m;v*=1.0f/v.w;if(v.x< -1.0f||v.x>1.0f||v.y< -1.0f||v.y>1.0f||v.z< -1.0f||v.z>1.0f)visible=0;else visible=1;return visible!=0;}
