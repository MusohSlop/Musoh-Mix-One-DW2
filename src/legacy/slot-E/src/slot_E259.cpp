class CVector {
public:
    float v[4];
    CVector(float x,float y,float z) { v[0]=x;v[1]=y;v[2]=z;v[3]=1; }
} __attribute__((aligned(16)));
extern "C" {
extern void *_13CSceneManager$m_pCamera;
extern float g_fPI;
extern float _16_GLOBAL_$N$g_pad$g_viewInfo[60];
extern void SetCamera__7CCameraR7CVectorT1f(void *,CVector &,CVector &,float);
extern void SetFov__7CCameraf(void *,float);
extern void SetClip__7CCameraff(void *,float,float);
void ResetCamera__16_GLOBAL_$N$g_padv(void) {
    CVector eye(0,-100,-200),target(0,-50,0);
    SetCamera__7CCameraR7CVectorT1f(_13CSceneManager$m_pCamera,eye,target,0);
    _16_GLOBAL_$N$g_pad$g_viewInfo[53]=g_fPI*25/180;
    SetFov__7CCameraf(_13CSceneManager$m_pCamera,_16_GLOBAL_$N$g_pad$g_viewInfo[53]);
    SetClip__7CCameraff(_13CSceneManager$m_pCamera,1.5f,100000.0f);
}
}
