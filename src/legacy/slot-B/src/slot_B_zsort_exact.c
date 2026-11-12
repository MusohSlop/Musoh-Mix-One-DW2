typedef struct Effect{unsigned char pad[0x25c];float depth;}Effect;
void Zsort(Effect**list,int first,int last){int i,j;Effect*x,*t;x=list[(first+last)/2];i=first;j=last;for(;;){while(list[i]->depth<x->depth)i++;while(x->depth<list[j]->depth)j--;if(i>=j)break;t=list[i];list[i]=list[j];list[j]=t;i++;j--;}if(first<i-1)Zsort(list,first,i-1);if(j+1<last)Zsort(list,j+1,last);}
