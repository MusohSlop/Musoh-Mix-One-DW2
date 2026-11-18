/* HorseObj.h: inline CHorseObj(CModelData*, int) constructor (CLightModelObj / CBaseModelObj /
   CBaseObj constructors inlined). Layout follows legacy slot-F F111 (CLightModelObj ctor). */
extern "C"{extern char _vt$8CBaseObj[],_vt$13CBaseModelObj[],_vt$14CLightModelObj[],_vt$9CHorseObj[];extern float g_fPI;void Unit__7CMatrix(void*),Unit__7CVector(void*),RotateX__7CMatrixf(void*,float),__Q213CBaseModelObj11SMotionInfo(void*),InitEnvelope__14CLightModelObj(void*),exit(int);}
struct Matrix{float m[16];Matrix(){Unit__7CMatrix(this);}};struct Vector{float x,y,z,w;Vector(){Unit__7CVector(this);}};
struct Header{char pad[16];int count;};struct CModelData{Header*header;int Count(){return header->count;}};
struct Position{float x,y,z,w;void Set(float a,float b,float c,float d){x=a;y=b;z=c;w=d;}};
struct Base{float mat[16];Position position;float scale;short texture;unsigned char active,visible,flags;char pad[3];void*vtable;Base(int tex){vtable=_vt$8CBaseObj;Unit__7CMatrix(this);position.Set(0,0,0,1);scale=1;texture=tex;active=1;visible=1;flags=0;}};
struct ModelBase:Base{ModelBase(int texture):Base(texture){vtable=_vt$13CBaseModelObj;}};
struct MotionInfo{char data[16];MotionInfo(){__Q213CBaseModelObj11SMotionInfo(this);}};
struct Triple{Matrix a,b,c;};struct Envelope{Matrix a;Vector b;};
struct CLightModelObj:ModelBase{Matrix first[2];int current,pad0;MotionInfo motionInfo0,motionInfo1;Triple*matrices[2];Envelope*envelopes;CModelData*model;int field280,field284;char pad1[16];void*field304,*field308;
 CLightModelObj(CModelData*m,int texture):ModelBase(texture){model=m;RotateX__7CMatrixf(this,g_fPI);field280=0;field284=1;current=0;for(int i=0;i<2;i++){matrices[i]=new Triple[model->Count()];if(!matrices[i])exit(0);}envelopes=new Envelope[model->Count()];field304=0;field308=0;vtable=_vt$14CLightModelObj;InitEnvelope__14CLightModelObj(this);}};
struct HorseMotionB{int motion,loop,end,frame;};
struct CHorseObj:CLightModelObj{int pad138[2];HorseMotionB mb;CHorseObj(CModelData*m,int texture);};
CHorseObj::CHorseObj(CModelData *m, int texture) : CLightModelObj(m, texture)
{
    HorseMotionB *range = &mb;
    range->loop = 0;
    vtable = _vt$9CHorseObj;
    mb.motion = 0;
    range->end = 0;
    range->frame = 0;
}
