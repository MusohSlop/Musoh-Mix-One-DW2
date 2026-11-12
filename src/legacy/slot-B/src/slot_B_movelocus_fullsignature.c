typedef struct Locus{float points[2][3][8],coeff[2][3][4];unsigned char p[0xd80];int count;}Locus;
extern void TraceVector(void*,Locus*,void*,float),make_approx_func(float*,float*);
void MoveLocus(Locus*p,void*data,void*matrix,float scale){int i,j,k;TraceVector(data,p,matrix,scale);if(!p->count){for(i=0;i<2;i++)for(j=0;j<3;j++)for(k=1;k<8;k++)p->points[i][j][k]=p->points[i][j][0];}if(p->count<8)p->count++;for(i=0;i<2;i++)for(j=0;j<3;j++)make_approx_func(p->points[i][j],p->coeff[i][j]);}
