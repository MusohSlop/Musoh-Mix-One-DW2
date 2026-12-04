typedef struct{short adjust,reserved;void(*call)(void*);}Entry;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
typedef struct{char pad[96];Entry*vtable;}Obj;
#else
typedef struct{char pad[92];Entry*vtable;}Obj;
#endif
typedef struct{Obj*items[512];int count,unused[2];}Array;
extern Array _13CSceneManager$m_objArray;
int Update__13CSceneManager(void*s){int i;for(i=0;i<_13CSceneManager$m_objArray.count;i++){Obj*o=_13CSceneManager$m_objArray.items[i];Entry*v=o->vtable;v[2].call((char*)o+v[2].adjust);}return 1;}
