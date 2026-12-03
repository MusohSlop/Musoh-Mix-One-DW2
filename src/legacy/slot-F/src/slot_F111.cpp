extern "C"{extern char _vt$8CBaseObj[],_vt$13CBaseModelObj[],_vt$14CLightModelObj[],_vt$9CModelObj[];extern float g_fPI;void Unit__7CMatrix(void*),Unit__7CVector(void*),RotateX__7CMatrixf(void*,float),__Q213CBaseModelObj11SMotionInfo(void*),SetMotion__13CBaseModelObjP11CMotionData(void*,void*),InitEnvelope__14CLightModelObj(void*),exit(int);}
struct Matrix{float m[16];Matrix(){Unit__7CMatrix(this);}};struct Vector{float x,y,z,w;Vector(){Unit__7CVector(this);}void Set(float a,float b,float c,float d){x=a;y=b;z=c;w=d;}};
struct Header{char pad[16];int count;};struct CModelData{Header*header;int Count(){return header->count;}};struct CMotionData{};
struct Position{float x,y,z,w;void Set(float a,float b,float c,float d){x=a;y=b;z=c;w=d;}};
struct Base{float mat[16];Position position;float scale;short texture;unsigned char active,visible,flags;char pad[3];void*vtable;Base(int tex){vtable=_vt$8CBaseObj;Unit__7CMatrix(this);position.Set(0,0,0,1);scale=1;texture=tex;active=1;visible=1;flags=0;}};
struct ModelBase:Base{ModelBase(int texture):Base(texture){vtable=_vt$13CBaseModelObj;}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct MotionInfo{void*data;char rest[12];MotionInfo(){__Q213CBaseModelObj11SMotionInfo(this);}};
#else
struct MotionInfo{char data[16];MotionInfo(){__Q213CBaseModelObj11SMotionInfo(this);}};
#endif
struct Triple{Matrix a,b,c;};struct Envelope{Matrix a;Vector b;};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
struct CLightModelObj:ModelBase{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));Matrix first[2];void*current;int pad0;MotionInfo motionInfo0,motionInfo1;Triple*matrices[2];Envelope*envelopes;CModelData*model;int field280,field284;char pad1[4]; char dw2_a124[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_pad1_124[12];void*field304,*field308;CLightModelObj(CModelData*m,CMotionData*motion,int texture);};
#else
struct CLightModelObj:ModelBase{Matrix first[2];int current,pad0;MotionInfo motionInfo0,motionInfo1;Triple*matrices[2];Envelope*envelopes;CModelData*model;int field280,field284;char pad1[16];void*field304,*field308;CLightModelObj(CModelData*m,CMotionData*motion,int texture);};
#endif
CLightModelObj::CLightModelObj(CModelData*m,CMotionData*motion,int texture):ModelBase(texture){model=m;RotateX__7CMatrixf(this,g_fPI);field280=0;field284=1;current=0;for(int i=0;i<2;i++){matrices[i]=new Triple[model->Count()];if(!matrices[i])exit(0);}envelopes=new Envelope[model->Count()];if(motion)SetMotion__13CBaseModelObjP11CMotionData(this,motion);field304=0;field308=0;vtable=_vt$14CLightModelObj;InitEnvelope__14CLightModelObj(this);}
