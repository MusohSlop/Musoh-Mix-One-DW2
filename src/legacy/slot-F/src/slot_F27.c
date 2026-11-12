typedef struct{short adjust,reserved;void(*call)(void*);}Entry;
typedef struct{char pad[92];Entry*vtable;}Obj;
typedef struct{Obj*items[512];int count,unused[2];}Array;
extern Array _13CSceneManager$m_objArray;
int Update__13CSceneManager(void*s){int i;for(i=0;i<_13CSceneManager$m_objArray.count;i++){Obj*o=_13CSceneManager$m_objArray.items[i];Entry*v=o->vtable;v[2].call((char*)o+v[2].adjust);}return 1;}
