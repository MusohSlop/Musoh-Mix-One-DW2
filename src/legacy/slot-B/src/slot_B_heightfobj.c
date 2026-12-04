#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Obj {void*p;struct Obj*next;unsigned char pad[8];char dw2_a10[0] __attribute__((aligned(__SIZEOF_POINTER__ == 8 ? 16 : 1)));float lo[4],hi[4];}Obj;   /* PC (64-bit): FobjHeader, min at 0x20 */
#else
typedef struct Obj {void*p;struct Obj*next;unsigned char pad[8];float lo[4],hi[4];}Obj;
#endif
typedef struct Poly {void*p;struct Poly*next;void*data;}Poly;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Cell {Obj*obj;void *p[4];Poly*poly;void *p2[2];}Cell;
#else
typedef struct Cell {Obj*obj;unsigned char p[16];Poly*poly;unsigned char p2[8];}Cell;
#endif
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
/* PC (64-bit): b is get_height2's mode, an int (SearchPolyBlock's `all`) */
extern Cell fieldObj[16][16];extern float SearchPolyBlock(Obj*,void*,float*,void*,int);
float GetHeightFobj(int x,int z,float*position,void*a,int b){Cell*cell=(Cell*)((unsigned char*)fieldObj+(x*sizeof(Cell)+z*16*sizeof(Cell)));Obj*p=cell->obj;Poly*q=cell->poly;if(!p)return 0.0f;while(p){if(p->hi[0]>=position[0]&&position[0]>=p->lo[0]&&p->hi[2]>=position[2]&&position[2]>=p->lo[2]){float h=SearchPolyBlock(p,q->data,position,a,b);if(h!=80000.0f)return h;}p=p->next;q=q->next;}return 0.0f;}
#else
extern Cell fieldObj[16][16];extern float SearchPolyBlock(Obj*,void*,float*,void*,void*);
float GetHeightFobj(int x,int z,float*position,void*a,void*b){Cell*cell=(Cell*)((unsigned char*)fieldObj+(x*sizeof(Cell)+z*16*sizeof(Cell)));Obj*p=cell->obj;Poly*q=cell->poly;if(!p)return 0.0f;while(p){if(p->hi[0]>=position[0]&&position[0]>=p->lo[0]&&p->hi[2]>=position[2]&&position[2]>=p->lo[2]){float h=SearchPolyBlock(p,q->data,position,a,b);if(h!=80000.0f)return h;}p=p->next;q=q->next;}return 0.0f;}
#endif
