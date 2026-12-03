#pragma interface
struct ModelInfo{char prefix[16];int nodeCount;};
class CModelData{public:ModelInfo*info;int NodeCount()const{return info->nodeCount;}};
class CMotionData;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CBaseModelObj{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));
public:
 char prefix[86];unsigned char visible;char padding[5]; void *dw2_p5c; char dw2_a60[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_padding_60[128];
 CBaseModelObj*parent;int parentBone;char reserved[0]; void *dw2_pe8; char dw2_reserved_ec[12]; void *dw2_pf8; char dw2_reserved_fc[12]; void *dw2_p108[3];
 CModelData*data;int unused,bound;char tail[4]; char dw2_a124[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); char dw2_tail_124[12]; void *dw2_p130[2]; char dw2_tail_138[8];
 void SetMotion(CMotionData*);
 void Attach(CBaseModelObj*owner,int bone){parentBone=bone;bound=1;parent=owner;visible=1;}
 void Detach(){bound=0;visible=0;parent=0;}
 void Hide(){bound=0;visible=0;}
 void SetData(CModelData*model){data=model;}
};
#else
class CBaseModelObj{
public:
 char prefix[86];unsigned char visible;char padding[137];
 CBaseModelObj*parent;int parentBone;char reserved[44];
 CModelData*data;int unused,bound;char tail[32];
 void SetMotion(CMotionData*);
 void Attach(CBaseModelObj*owner,int bone){parentBone=bone;bound=1;parent=owner;visible=1;}
 void Detach(){bound=0;visible=0;parent=0;}
 void Hide(){bound=0;visible=0;}
 void SetData(CModelData*model){data=model;}
};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CHumanObj:public CBaseModelObj{ char dw2_a0[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));char dw2_a140[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1))); public:void*dw2_p140;char extra[12];CBaseModelObj weapons[2];void SetWeapon(CModelData*,CModelData*,CMotionData*,CMotionData*);};
#else
class CHumanObj:public CBaseModelObj{public:char extra[16];CBaseModelObj weapons[2];void SetWeapon(CModelData*,CModelData*,CMotionData*,CMotionData*);};
#endif
void CHumanObj::SetWeapon(CModelData*first,CModelData*second,CMotionData*motion1,CMotionData*motion2){
 bool small=data->NodeCount()<33;
 int bone1=small?18:25;
 int bone2=!small?23:16;
 if(first){CBaseModelObj&weapon=weapons[0];weapon.SetData(first);weapon.SetMotion(motion1);weapon.Attach(this,bone1);}else weapons[0].Detach();
 if(second){CBaseModelObj&weapon=weapons[1];weapon.SetData(second);weapon.SetMotion(motion2);weapon.Attach(this,bone2);}else weapons[1].Hide();
}
