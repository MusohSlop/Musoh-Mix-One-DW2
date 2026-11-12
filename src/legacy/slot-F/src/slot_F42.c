/* Reconstructs the observed C++ array ABI: element count 16 bytes before data. */
typedef struct{char header[16];void*data[2];} Envelope;
extern char _vt$14CLightModelObj[];
extern void _$_Q214CLightModelObj13CEnvelopePrim(void*,int),_$_13CBaseModelObj(void*,int),__builtin_vec_delete(void*);
typedef struct {char pad[304];Envelope*array;} Light;
void _$_14CLightModelObj(Light*s,int flags){Envelope*p;*(void**)((char*)s+92)=_vt$14CLightModelObj;if(s->array){p=s->array+*(int*)((char*)s->array-16);while(s->array!=p){--p;_$_Q214CLightModelObj13CEnvelopePrim(p,0);}__builtin_vec_delete((char*)s->array-16);}_$_13CBaseModelObj(s,flags);}
