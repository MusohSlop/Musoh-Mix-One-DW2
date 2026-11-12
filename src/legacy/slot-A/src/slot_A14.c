typedef signed int s32;
typedef unsigned char u8;
extern void _$_10CBaseScene(void *,s32);
extern void _$_13CSceneManager(void *,s32);
#define DESTRUCTOR(name,table,off,parent) extern u8 table[]; void name(void *self,s32 flags) {*(void **)((u8 *)self+off)=table;parent(self,flags);}
DESTRUCTOR(_$_10CBaseScene,_vt$10CBaseScene,0,_$_13CSceneManager)
