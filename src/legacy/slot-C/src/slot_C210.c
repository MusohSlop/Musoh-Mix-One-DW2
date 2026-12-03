typedef float Vec[4] __attribute__((aligned(16)));
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern void *memmove(void*,const void*,__SIZE_TYPE__);
#else
extern void *memmove(void*,const void*,unsigned int);
#endif
extern void sceVu0ApplyMatrix(float*,const float*,const float*);
void TraceVector(const float*hit,float locus[2][3][8],const float*matrix,float scale){
 Vec first,second;int i,j;float(*right)[8]=locus[1];
 for(i=0;i<2;i++)for(j=0;j<3;j++)memmove(locus[i][j]+1,locus[i][j],28);
 if(hit[3]<hit[5]){
  first[0]=0.0f;first[1]=0.0f;first[2]=hit[2];first[3]=1.0f;
  second[0]=0.0f;second[1]=0.0f;second[2]=-(hit[2]+hit[5]*scale);second[3]=1.0f;
 }else if(hit[0]<0.0f){

  second[0]=hit[0];second[1]=0.0f;second[2]=0.0f;first[0]=hit[0]+hit[3]*scale;second[3]=1.0f;first[1]=0.0f;first[2]=0.0f;first[3]=1.0f;
 }else{
  first[0]=hit[0];first[1]=0.0f;first[2]=0.0f;first[3]=1.0f;
  second[0]=hit[0]+hit[3]*scale;second[1]=0.0f;second[2]=0.0f;second[3]=1.0f;
 }
 sceVu0ApplyMatrix(first,matrix,first);sceVu0ApplyMatrix(second,matrix,second);
 for(j=0;j<3;j++){locus[0][j][0]=first[j];right[j][0]=second[j];}
}
