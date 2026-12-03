typedef unsigned int UI80 __attribute__((mode(TI)));
struct Header{unsigned short textures,models,motions,pad[5];unsigned offsets[1];};
struct Reader{Header*header;int Textures(){return header->textures;}int Models(){return header->models;}int Motions(){return header->motions;}UI80*GetTexture(int i){return (UI80*)header+header->offsets[i];}UI80*GetModel(int i){return (UI80*)header+header->offsets[header->textures+i];}UI80*GetMotion(int i){return (UI80*)header+header->offsets[header->textures+header->models+i];}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class TextureManager{public:char pad[0]; void *dw2_p0[4096]; char dw2_pad_4000[4]; void *dw2_p4004[4098]; char dw2_pad_800c[4]; void *dw2_p8010[2]; char dw2_pad_8018[16];virtual ~TextureManager();virtual void clear();virtual void read();virtual int add(UI80*);};
#else
class TextureManager{public:char pad[32808];virtual ~TextureManager();virtual void clear();virtual void read();virtual int add(UI80*);};
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
class CModelData{public:void*ptr[6];unsigned data[6];CModelData(){ptr[0]=0;ptr[2]=0;data[0]=0;data[2]=0;ptr[4]=0;ptr[3]=0;ptr[5]=0;}~CModelData();};
#else
class CModelData{public:unsigned data[12];CModelData(){data[0]=0;data[2]=0;data[6]=0;data[8]=0;data[4]=0;data[3]=0;data[5]=0;}~CModelData();};
#endif
class CMotionData{public:void*data;int state;CMotionData(){data=0;}};
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
template<class T>struct Array{T*items[512];int count;void*pad[2];void Add(T*v){items[count++]=v;}};
#else
template<class T>struct Array{T*items[512];int count;int pad[2];void Add(T*v){items[count++]=v;}};
#endif
extern "C" {extern Reader*_13CSceneManager$m_pSceneReader;extern TextureManager*_13CSceneManager$m_pTexManager;extern Array<CModelData>_13CSceneManager$m_modelArray;extern Array<CMotionData>_13CSceneManager$m_motionArray;int Create__10CModelDataPUI80i(CModelData*,UI80*,int),Create__11CMotionDataPUI80(CMotionData*,UI80*);
int CreateFromSdfReader__13CSceneManager(void*self){int i;for(i=0;i<_13CSceneManager$m_pSceneReader->Textures();i++){_13CSceneManager$m_pTexManager->add(_13CSceneManager$m_pSceneReader->GetTexture(i));}for(i=0;i<_13CSceneManager$m_pSceneReader->Models();i++){UI80*data=_13CSceneManager$m_pSceneReader->GetModel(i);CModelData*m=new CModelData;if(!Create__10CModelDataPUI80i(m,data,0)){delete m;return 0;}_13CSceneManager$m_modelArray.Add(m);}for(i=0;i<_13CSceneManager$m_pSceneReader->Motions();i++){UI80*data=_13CSceneManager$m_pSceneReader->GetMotion(i);CMotionData*m=new CMotionData;Create__11CMotionDataPUI80(m,data);_13CSceneManager$m_motionArray.Add(m);}return 1;}}
