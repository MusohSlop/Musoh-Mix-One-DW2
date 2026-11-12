#pragma interface
namespace CU {
template<class T,int N>struct CPtrArray{
 T*items[N];int count,pad[2];
 int Count(){return count;}
 void Clear(){for(int i=0;i<count;i++)items[i]=0;count=0;}
};
}
class Human;class Horse;class ClothData;class ClothObj;class FixModel;
class CBaseObj{public:char pad[92];virtual~CBaseObj();};
class CEffect3D:public CBaseObj{public:virtual~CEffect3D();};
class CEffect2D:public CBaseObj{public:virtual~CEffect2D();};
class CLocus:public CBaseObj{public:virtual~CLocus();};
extern "C" {
void ClearStage__2SRv(void),MEMFREE(void*);
void DeleteAll__H2Z10CClothDatai4096__2CURQ22CUt9CPtrArray2ZX01iY11_v(void*);
void DeleteAll__H2Z9CClothObji4096__2CURQ22CUt9CPtrArray2ZX01iY11_v(void*);
void DeleteAll__H2Z12CFixModelObji4096__2CURQ22CUt9CPtrArray2ZX01iY11_v(void*);
}
class CSceneManager{public:void Clear();};
class CBaseScene:public CSceneManager{
public:
 static CU::CPtrArray<Human,4096>m_leaderArray,m_soldierArray;
 static CU::CPtrArray<Horse,4096>m_horseArray;
 static CU::CPtrArray<ClothData,4096>m_clothDataArray;
 static CU::CPtrArray<ClothObj,4096>m_clothArray;
 static CU::CPtrArray<FixModel,4096>m_stageArray;
 static CEffect3D*m_pEffect3D;
 static CEffect2D*m_pEffect2D;
 static CLocus*m_pLocus;
 static void*m_pData;
 void Clear();
};
void CBaseScene::Clear(){
 CSceneManager::Clear();ClearStage__2SRv();
 m_leaderArray.Clear();m_horseArray.Clear();m_soldierArray.Clear();
 DeleteAll__H2Z10CClothDatai4096__2CURQ22CUt9CPtrArray2ZX01iY11_v(&m_clothDataArray);
 DeleteAll__H2Z9CClothObji4096__2CURQ22CUt9CPtrArray2ZX01iY11_v(&m_clothArray);
 DeleteAll__H2Z12CFixModelObji4096__2CURQ22CUt9CPtrArray2ZX01iY11_v(&m_stageArray);
 delete m_pEffect3D;m_pEffect3D=0;
 delete m_pEffect2D;m_pEffect2D=0;
 delete m_pLocus;m_pLocus=0;
 if(m_pData){MEMFREE(m_pData);m_pData=0;}
}
