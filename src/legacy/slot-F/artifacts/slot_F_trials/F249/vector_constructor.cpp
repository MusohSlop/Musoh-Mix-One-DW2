#pragma interface
extern "C" void exit(int);
extern float g_fPI;
class CMatrix{public:float values[16];void Unit();void RotateX(float);CMatrix(){Unit();}};
class CVector{public:float x,y,z,w;void Unit();CVector(){Unit();}CVector(float a,float b,float c,float d){x=a;y=b;z=c;w=d;}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseObj{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));public:CMatrix root;CVector position;float scale;short texture;unsigned char visible,active,flags;char padding[3];virtual~CBaseObj();CBaseObj(int material):position(0,0,0,1){scale=1;texture=material;visible=1;active=1;flags=0;}};
#else
class CBaseObj{public:CMatrix root;CVector position;float scale;short texture;unsigned char visible,active,flags;char padding[3];virtual~CBaseObj();CBaseObj(int material):position(0,0,0,1){scale=1;texture=material;visible=1;active=1;flags=0;}};
#endif
struct ModelHeader{char prefix[16];int count;};
class CModelData{public:ModelHeader*header;};
class CMotionData;
struct MatrixSet{CMatrix local,related,world;};
struct BaseMatrix{CMatrix matrix;CVector vector;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseModelObj:public CBaseObj{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
 struct SMotionInfo{CMotionData*data;int first,last,current;SMotionInfo();};
 CMatrix currentWorld[2];CBaseModelObj*parent;int parentIndex;SMotionInfo motion,previousMotion;
 MatrixSet*matrices[2];BaseMatrix*base;CModelData*model;int current,activeBuffer;
 virtual~CBaseModelObj();void SetMotion(CMotionData*);CBaseModelObj(CModelData*,CMotionData*,int);
};
#else
class CBaseModelObj:public CBaseObj{
public:
 struct SMotionInfo{CMotionData*data;int first,last,current;SMotionInfo();};
 CMatrix currentWorld[2];CBaseModelObj*parent;int parentIndex;SMotionInfo motion,previousMotion;
 MatrixSet*matrices[2];BaseMatrix*base;CModelData*model;int current,activeBuffer;
 virtual~CBaseModelObj();void SetMotion(CMotionData*);CBaseModelObj(CModelData*,CMotionData*,int);
};
#endif
CBaseModelObj::CBaseModelObj(CModelData*data,CMotionData*motionData,int material):CBaseObj(material){
 model=data;root.RotateX(g_fPI);current=0;activeBuffer=1;parent=0;
 for(int i=0;i<2;i++){matrices[i]=new MatrixSet[model->header->count];if(!matrices[i])exit(0);}
 base=new BaseMatrix[model->header->count];
 if(motionData)SetMotion(motionData);
}
