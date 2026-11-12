/* Element counts precede array data by 16 bytes in the observed C++ ABI. */
typedef struct{void* data;int extra;}Skeleton;
typedef struct{void*data;void*prims;void*buffer;Skeleton*skeleton;void*extra;void*cache;int pad[2];void*first;void*second;int count,alias;}Model;
extern void __builtin_vec_delete(void*),MEMFREE(void*),_$_Q210CModelData12SSkeletonObj(void*,int);
void Clear__10CModelData(Model*s){Skeleton*p;if(s->buffer)__builtin_vec_delete(s->buffer);s->buffer=0;if(s->skeleton){p=s->skeleton+*(int*)((char*)s->skeleton-16);while(s->skeleton!=p){--p;_$_Q210CModelData12SSkeletonObj(p,0);}__builtin_vec_delete((char*)s->skeleton-16);}s->skeleton=0;if(s->extra)__builtin_vec_delete(s->extra);s->extra=0;if(s->cache){MEMFREE(s->cache);s->cache=0;}s->first=0;s->second=0;if(!s->alias&&s->data){MEMFREE(s->data);s->data=0;}}
