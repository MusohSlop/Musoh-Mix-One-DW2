typedef struct{short adjust;short reserved;int (*call)(void*);} VEntry;
typedef struct{void*data;int alias;VEntry*vtable;} Reader;
extern Reader *_13CSceneManager$m_pSceneReader;
extern int Read__10CSdfReaderPCc(void*,const char*);
int ReadFromSDF__13CSceneManagerPCc(void*s,const char*f){VEntry*v;if(!Read__10CSdfReaderPCc(_13CSceneManager$m_pSceneReader,f))return 0;v=*(VEntry**)s;return v[9].call((char*)s+v[9].adjust);}
extern void MEMFREE(void*),__builtin_delete(void*);
