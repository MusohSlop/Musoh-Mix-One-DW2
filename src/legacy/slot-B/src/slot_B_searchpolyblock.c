typedef struct Poly{unsigned int pad;struct Poly*next;}Poly;
typedef struct Block{unsigned char pad[0x30];Poly*head;}Block;
extern float SearchPoly(Poly*,void*,void*,void*);
float SearchPolyBlock(Block*p,void*a,void*b,void*c,int all){Poly*poly=p->head;if(all){for(;poly;poly=poly->next){float result=SearchPoly(poly,a,b,c);if(result!=80000.0f)return result;}return 80000.0f;}return SearchPoly(poly,a,b,c);}
