/* PlaneObj2.cpp: CPlaneData2::SetRowColumn */
#include "ee_macros.h"

struct CVector {
    float x, y, z, w;
    void Unit();
    CVector() { Unit(); }
    void Set(float a,float b,float c,float d) { x=a; y=b; z=c; w=d; }
};

struct CPlaneVertex {
    CVector pos;                /* 0x00 */
    CVector normal;             /* 0x10 */
    float u, v;                 /* 0x20 */
    unsigned char r, g, b, a;   /* 0x28 */
    int pad;
    CPlaneVertex() {}
};

class CPlaneData2 {
public:
    CPlaneVertex *m_vertex;     /* 0x00 */
    int m_rows;                 /* 0x04 */
    int m_cols;                 /* 0x08 */
    void SetRowColumn(int rows, int cols, float width, float height);
};

void CPlaneData2::SetRowColumn(int rows, int cols, float width, float height)
{
    int count = (rows + 1) * (cols + 1);

    m_rows = rows;
    m_cols = cols;
    if (m_vertex)
        delete[] m_vertex;
    m_vertex = new CPlaneVertex[count];
    float invRows = 1.0f / rows;
    float invCols = 1.0f / cols;
    for (int i = 0; i <= rows; i++) {
        for (int j = 0; j <= cols; j++) {
            CPlaneVertex *v = &m_vertex[i * (m_cols + 1) + j];
            v->pos.x = width * (invCols * j - 0.5f);
            v->pos.y = height * (invRows * i - 0.5f);
            v->pos.z = 0.0f;
            v->pos.w = 1.0f;
            v->normal.Set(0,0,-1,1);
            v->u = j * 0.5f;
            v->v = i * 0.5f;
            v->r = 0x7f;
            v->g = 0x7f;
            v->b = 0x7f;
            v->a = 0x80;
        }
    }
}
