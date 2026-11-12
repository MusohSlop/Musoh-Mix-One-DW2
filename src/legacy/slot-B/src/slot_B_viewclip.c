extern void Unit__7CMatrix(float*),__aml__7CMatrixRC7CMatrix(float*,float*);
void GetViewClipMatrix__FR7CMatrixffffff(float*m,float width,float height,float projection,float near,float far,float aspect){
 float temp[16];float x=width*far/(projection*2.0f),y=height*far/aspect/(projection*2.0f),ratio=near/far;
 Unit__7CMatrix(m);m[0]=1.0f/x;m[5]=1.0f/y;m[10]=1.0f/far;
 Unit__7CMatrix(temp);temp[10]=-(ratio+1.0f)/(ratio-1.0f);temp[14]=(ratio*2.0f)/(ratio-1.0f);temp[11]=1.0f;temp[15]=0;
 __aml__7CMatrixRC7CMatrix(m,temp);
}
void GetOrthoViewClipMatrix__FR7CMatrixfffffff(float*m,float width,float height,float projection,float near,float far,float aspect,float size){
 float temp[16];float x=width*0.5f,y=height*0.5f/aspect,ratio=near/far;
 Unit__7CMatrix(m);m[0]=1.0f/x;m[5]=1.0f/y;m[10]=1.0f/far;
 Unit__7CMatrix(temp);temp[10]=-(ratio+1.0f)/(ratio-1.0f);temp[14]=(ratio*2.0f)/(ratio-1.0f);temp[15]=1.0f/size;
 __aml__7CMatrixRC7CMatrix(m,temp);
}
