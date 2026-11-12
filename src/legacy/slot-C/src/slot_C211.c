void ScaleMatrix(float matrix[4][4],float*scale){
 int i,j;
 for(i=0;i<3;i++)for(j=0;j<4;j++)matrix[j][i]*=scale[i];
}
void SetMinMax(float*p,float*min,float*max){
 int i;for(i=0;i<3;i++){if(p[i]>max[i])max[i]=p[i];if(p[i]<min[i])min[i]=p[i];}
}
unsigned char CheckInLineBox(float*p,float*min,float*max){
 if(p[4]>max[0] || min[0]>p[8] || max[2]<p[6] || min[2]>p[10])return 0;return 1;
}
