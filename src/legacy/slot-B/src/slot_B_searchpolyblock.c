typedef struct Poly{unsigned int pad;struct Poly*next;}Poly;
#if defined(DW2_PLATFORM) && DW2_PLATFORM == 1
typedef struct Block{unsigned char pad[__SIZEOF_POINTER__ == 8 ? 0x40 : 0x30];Poly*head;}Block;   /* PC (64-bit): FobjHeader, blocks at 0x40 */
#else
typedef struct Block{unsigned char pad[0x30];Poly*head;}Block;
#endif
extern float SearchPoly(Poly*,void*,void*,void*);
float SearchPolyBlock(Block*p,void*a,void*b,void*c,int all){Poly*poly=p->head;if(all){for(;poly;poly=poly->next){float result=SearchPoly(poly,a,b,c);if(result!=80000.0f)return result;}return 80000.0f;}return SearchPoly(poly,a,b,c);}
