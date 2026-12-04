/* Reconstructs the observed C++ array ABI: element count 16 bytes before data. */
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): members at their x86-64 offsets (the classes' layouts as the C++ units compile them on
   x86-64: tools/pc_port/m64_views.py); pointer members are 8 bytes */
typedef struct{char header[24];void*data[2];} Envelope;
#else
typedef struct{char header[16];void*data[2];} Envelope;
#endif
extern char _vt$14CLightModelObj[];
extern void _$_Q214CLightModelObj13CEnvelopePrim(void*,int),_$_13CBaseModelObj(void*,int),__builtin_vec_delete(void*);
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
typedef struct {char pad[368];Envelope*array;} Light;
void _$_14CLightModelObj(Light*s,int flags){Envelope*p;*(void**)((char*)s+96)=_vt$14CLightModelObj;if(s->array){p=s->array+*(int*)((char*)s->array-16);while(s->array!=p){--p;_$_Q214CLightModelObj13CEnvelopePrim(p,0);}__builtin_vec_delete((char*)s->array-16);}_$_13CBaseModelObj(s,flags);}
#else
typedef struct {char pad[304];Envelope*array;} Light;
void _$_14CLightModelObj(Light*s,int flags){Envelope*p;*(void**)((char*)s+92)=_vt$14CLightModelObj;if(s->array){p=s->array+*(int*)((char*)s->array-16);while(s->array!=p){--p;_$_Q214CLightModelObj13CEnvelopePrim(p,0);}__builtin_vec_delete((char*)s->array-16);}_$_13CBaseModelObj(s,flags);}
#endif
