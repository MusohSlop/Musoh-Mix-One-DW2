#pragma interface
struct ModelInfo{char prefix[16];int nodeCount;};
class CModelData{public:ModelInfo*info;int NodeCount()const{return info->nodeCount;}};
class CMotionData;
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
class CHumanObj:public CBaseModelObj{public:char extra[16];CBaseModelObj weapons[2];void SetWeapon(CModelData*,CModelData*,CMotionData*,CMotionData*);};
void CHumanObj::SetWeapon(CModelData*first,CModelData*second,CMotionData*motion1,CMotionData*motion2){
 bool small=data->NodeCount()<33;
 int bone1=small?18:25;
 int bone2=!small?23:16;
 if(first){CBaseModelObj&weapon=weapons[0];weapon.SetData(first);weapon.SetMotion(motion1);weapon.Attach(this,bone1);}else weapons[0].Detach();
 if(second){CBaseModelObj&weapon=weapons[1];weapon.SetData(second);weapon.SetMotion(motion2);weapon.Attach(this,bone2);}else weapons[1].Hide();
}
