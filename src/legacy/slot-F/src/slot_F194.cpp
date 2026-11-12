struct CVector{typedef float Row[4];Row v;operator Row&(){return v;}};
class CLightManager{public:CVector direction[3],color[3];float matrix[16];int enabled;void SetLightDirection(int,float,float,float);};
void CLightManager::SetLightDirection(int i,float x,float y,float z){direction[0][i]=-x;direction[1][i]=-y;direction[2][i]=-z;}
