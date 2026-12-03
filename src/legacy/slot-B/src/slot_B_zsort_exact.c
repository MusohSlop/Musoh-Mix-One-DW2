#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): a sheet-list object (include/dw2_listobj.h): the list node's pointers named, the data 16-aligned at
   0x20, the depth at 0x26c on x86-64 */
typedef struct Effect{unsigned char pad[8];void*dw2_next,*dw2_prev;char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));unsigned char dw2_pad10[0x24c];float depth;}Effect;
#else
typedef struct Effect{unsigned char pad[0x25c];float depth;}Effect;
#endif
void Zsort(Effect**list,int first,int last){int i,j;Effect*x,*t;x=list[(first+last)/2];i=first;j=last;for(;;){while(list[i]->depth<x->depth)i++;while(x->depth<list[j]->depth)j--;if(i>=j)break;t=list[i];list[i]=list[j];list[j]=t;i++;j--;}if(first<i-1)Zsort(list,first,i-1);if(j+1<last)Zsort(list,j+1,last);}
