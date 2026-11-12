extern void Unit__7CMatrix(void*),Mult__7CMatrixRC7CMatrix(void*,void*);
void Scale__7CMatrixRC7CVector(void*s,const float*v){float m[16];Unit__7CMatrix(m);m[0]=v[0];m[5]=v[1];m[10]=v[2];m[15]=v[3];Mult__7CMatrixRC7CMatrix(s,m);}
void Scale__7CMatrixRA3_Cf(void*s,const float*v){float m[16];Unit__7CMatrix(m);m[0]=v[0];m[5]=v[1];m[10]=v[2];m[15]=v[3];Mult__7CMatrixRC7CMatrix(s,m);}
void Scale__7CMatrixffff(void*s,float x,float y,float z,float w){float m[16];Unit__7CMatrix(m);m[0]=x;m[5]=y;m[10]=z;m[15]=w;Mult__7CMatrixRC7CMatrix(s,m);}
void Scale__7CMatrixfff(void*s,float x,float y,float z){float m[16];Unit__7CMatrix(m);m[0]=x;m[5]=y;m[10]=z;Mult__7CMatrixRC7CMatrix(s,m);}
