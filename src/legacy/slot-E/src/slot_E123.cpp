typedef unsigned char u8;
class CVector { public: float values[4]; CVector(float x,float y,float z) { values[0]=x;values[1]=y;values[2]=z;values[3]=1; } };
inline void *operator new(unsigned int,void *where) { return where; }
typedef struct {
    float matrix[16];
    CVector position;
    float scale;
    short id;
    u8 active,visible,flag,padding[3];
    void *vtable;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1 && __SIZEOF_POINTER__ == 8
/* PC (64-bit): CPlaneObj2's members from 0x70 (CBaseObj is 16-aligned on x86-64): m_pData 0x70, m_u 0x78 */
    char dw2_a68[0] __attribute__((aligned(16))); void *data;
#else
    void *data;
#endif
    float u,v,du,dv;
} Plane;
extern "C" {
extern unsigned int _vt$8CBaseObj[14];
extern unsigned int _vt$10CPlaneObj2[14];
extern void Unit__7CMatrix(void *);
void *__10CPlaneObj2R11CPlaneData2i(Plane *self,void *data,int id) {
    self->vtable=_vt$8CBaseObj;
    Unit__7CMatrix(self->matrix);
    new (&self->position) CVector(0,0,0);
    self->scale=1;
    self->id=id;
    self->active=1;
    self->visible=1;
    self->flag=0;
    self->vtable=_vt$10CPlaneObj2;
    self->data=data;
    self->du=1.0f/600.0f;
    self->dv=1.0f/600.0f;
    self->u=self->v=0;
    return self;
}
}
