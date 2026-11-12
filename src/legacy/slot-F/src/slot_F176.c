extern void Unit__7CMatrix(void*),Mult__7CMatrixRC7CMatrix(void*,void*);
void Scale__7CMatrixf(void*s,float k){float m[16];Unit__7CMatrix(m);m[15]=1.0f/k;Mult__7CMatrixRC7CMatrix(s,m);}
