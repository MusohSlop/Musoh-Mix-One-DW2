#pragma interface
typedef float VectorRows[4];typedef float MatrixRows[4][4];
extern "C" void sceVu0CopyVector(float*,const float*);
class CVector{public:VectorRows values;void Unit();void ScaleXYZ(float);CVector &SetXYZ(float x,float y,float z){values[0]=x;values[1]=y;values[2]=z;return *this;}CVector &SetX(float x){values[0]=x;return *this;} CVector &SetY(float y){values[1]=y;return *this;} CVector &SetZ(float z){values[2]=z;return *this;} void operator+=(const CVector&);operator VectorRows&();CVector(){Unit();}CVector(const CVector&other){sceVu0CopyVector(values,(VectorRows&)(CVector&)other);}};
inline CVector::operator VectorRows&(){return values;}
class CMatrix{public:MatrixRows values;operator MatrixRows&(){return values;}};
class CCamera{public:CVector position,target;CMatrix view;void MakeViewMatrix();void AddTranslation(float,float);};
void CCamera::AddTranslation(float vertical,float horizontal){
 CVector up;up.SetXYZ(view.values[0][1],view.values[1][1],view.values[2][1]);
 CVector right;float x=view.values[0][0],y=view.values[1][0],z=view.values[2][0];
 CVector &rightRow=right.SetX(x).SetY(y).SetZ(z);
 up.ScaleXYZ(vertical);rightRow.ScaleXYZ(horizontal);
 CVector delta(up);delta+=rightRow;
 position+=delta;target+=delta;MakeViewMatrix();
}
