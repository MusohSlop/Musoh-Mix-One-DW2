/* Element counts precede array data by 16 bytes in the observed C++ ABI. */
typedef struct{void* data;int extra;}Skeleton;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
/* (first, second: CModelData's shape and skinned counts, ints at 56 and 60; alias: its pad2c at 68) */
typedef struct{void*data;void*prims;void*buffer;Skeleton*skeleton;void*extra;void*cache;int pad[2];int first,second;int count,alias;}Model;
#else
typedef struct{void*data;void*prims;void*buffer;Skeleton*skeleton;void*extra;void*cache;int pad[2];void*first;void*second;int count,alias;}Model;
#endif
extern void __builtin_vec_delete(void*),MEMFREE(void*),_$_Q210CModelData12SSkeletonObj(void*,int);
static inline void clear(Model*s){Skeleton*p;if(s->buffer)__builtin_vec_delete(s->buffer);s->buffer=0;if(s->skeleton){p=s->skeleton+*(int*)((char*)s->skeleton-16);while(s->skeleton!=p){--p;_$_Q210CModelData12SSkeletonObj(p,0);}__builtin_vec_delete((char*)s->skeleton-16);}s->skeleton=0;if(s->extra)__builtin_vec_delete(s->extra);s->extra=0;if(s->cache){MEMFREE(s->cache);s->cache=0;}s->first=0;s->second=0;if(!s->alias&&s->data){MEMFREE(s->data);s->data=0;}}
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
extern unsigned char Create__10CModelDatai(Model*,int);   /* as defined */
#else
extern int Create__10CModelDatai(Model*,int);
#endif
int Create__10CModelDataPUI80i(Model*s,void*data,int index){clear(s);s->data=data;s->alias=1;return Create__10CModelDatai(s,index);}
