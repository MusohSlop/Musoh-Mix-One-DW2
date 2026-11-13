/* PlaneObj2.cpp: CPlaneData2::SetRowColumn */
#include "ee_macros.h"

struct CVector {
    float x, y, z, w;
    void Unit();
};

struct CPlaneVertex {
    CVector pos;                /* 0x00 */
    CVector normal;             /* 0x10 */
    float u, v;                 /* 0x20 */
    unsigned char r, g, b, a;   /* 0x28 */
    int pad;
    CPlaneVertex() { pos.Unit(); normal.Unit(); }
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
    float frows = rows;
    float fcols = cols;

    m_rows = rows;
    m_cols = cols;
    if (m_vertex)
        delete[] m_vertex;
    m_vertex = new CPlaneVertex[count];
    for (int i = 0; i <= rows; i++) {
        for (int j = 0; j <= cols; j++) {
            CPlaneVertex *v = &m_vertex[i * (m_cols + 1) + j];
            v->pos.x = width * (ee_div_s(1.0f, fcols) * j - 0.5f);
            v->pos.y = height * (ee_div_s(1.0f, frows) * i - 0.5f);
            v->pos.z = 0.0f;
            v->pos.w = 1.0f;
            v->normal.x = 0.0f;
            v->normal.w = 1.0f;
            v->normal.y = 0.0f;
            v->normal.z = -1.0f;
            v->u = j * 0.5f;
            v->a = 0x80;
            v->v = i * 0.5f;
            v->r = 0x7f;
            v->g = 0x7f;
            v->b = 0x7f;
        }
    }
}
