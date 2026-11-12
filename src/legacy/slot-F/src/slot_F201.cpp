struct CMatrix{float m[4][4];};
struct CVector{float x,y,z,w;CVector(float a,float b,float c){x=a;y=b;z=c;w=1.0f;}void operator*=(const CMatrix&);} __attribute__((aligned(16)));
struct CCamera{char pad[96];CMatrix projection;char gap[444-160];float nearZ,farZ,fogNear,fogFar,scale;void SetFog(float,float,unsigned char);};
void CCamera::SetFog(float near,float far,unsigned char level){CVector a(0,0,near),b(0,0,far);a*=projection;b*=projection;float az=a.z/a.w,bz=b.z/b.w;nearZ=az;farZ=bz;a.z=az;b.z=bz;fogFar=far;fogNear=near;scale=level/(b.z-a.z);}
