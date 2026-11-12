struct CMatrix{typedef float Rows[4][4];Rows m;operator Rows&(){return m;}};
class CCamera{char pad[32];CMatrix matrix;public:void GetLookAtCameraMatrix(CMatrix&);};
void CCamera::GetLookAtCameraMatrix(CMatrix&out){for(int i=0;i<3;i++){float*dest=out[i];for(int j=0;j<3;j++){float value=matrix[j][i];dest[j]=value;}}}
