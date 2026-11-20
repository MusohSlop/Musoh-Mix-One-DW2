/* chk_column_plane: does the upright column (centre, radius, height) touch the 4-sided polygon
   poly[0..4] (poly[4] closes it)?  Tested in three projections (x/y, z/y, x/z): a projection
   passes when one polygon edge crosses the column's rectangle, or when the polygon's bounding
   box strictly contains the rectangle.  wave6/big5 first draft from m2c. */
typedef struct Rect2 { float x, y, width, height; } Rect2;
typedef struct Point2 { float x, y; } Point2;
typedef float CpVec[4];
typedef struct ProjectedVertex {
    Point2 point;
    float unused[2];
} ProjectedVertex;

extern int check_line_rect(Rect2 *rect, Point2 *start, Point2 *end);

#define CP_MIN(a, b) ((a) > (b) ? (b) : (a))
#define CP_MAX(a, b) ((a) < (b) ? (b) : (a))
#define CP_MIN4(f) CP_MIN(p[0].point.f, CP_MIN(p[1].point.f, CP_MIN(p[2].point.f, p[3].point.f)))
#define CP_MAX4(f) CP_MAX(p[0].point.f, CP_MAX(p[1].point.f, CP_MAX(p[2].point.f, p[3].point.f)))

int chk_column_plane(CpVec *poly, float *center, float height, float radius)
{
    ProjectedVertex p[5];
    Rect2 rect;
    int i, hit = 0;
    CpVec *src;
    ProjectedVertex *dst;
    float cx, cz, lo, a, b;

    rect.height = height;
    rect.y = center[1];
    rect.width = 2.0f * radius;
    rect.x = center[0] - radius;
    for (i = 0, src = poly, dst = p; i < 5; i++, src++, dst++) {
        a = (*src)[0];
        b = (*src)[1];
        dst->point.x = a;
        dst->point.y = b;
    }
    for (i = 0; i < 4; i++)
        if (check_line_rect(&rect, &p[i].point, &p[i + 1].point)) break;
    if (i < 4 || (CP_MIN4(y) < rect.y && rect.y + rect.height < CP_MAX4(y)
            && CP_MIN4(x) < rect.x && rect.x + rect.width < CP_MAX4(x))) {
    rect.x = center[2] - radius;
    for (i = 0, src = poly, dst = p; i < 5; i++, src++, dst++) {
        a = (*src)[2];
        b = (*src)[1];
        dst->point.x = a;
        dst->point.y = b;
    }
    for (i = 0; i < 4; i++)
        if (check_line_rect(&rect, &p[i].point, &p[i + 1].point)) break;
    if (i < 4 || (CP_MIN4(y) < rect.y && rect.y + rect.height < CP_MAX4(y)
            && CP_MIN4(x) < rect.x && rect.x + rect.width < CP_MAX4(x))) {
    cx = center[0];
    cz = center[2];
    for (i = 0, dst = p; i < 5; i++, dst++) {
        a = poly[i][0];
        b = poly[i][2];
        dst->point.x = a;
        dst->point.y = b;
    }
    lo = cz - radius;
    if (CP_MIN4(y) < lo && cz + radius < CP_MAX4(y)) {
        lo = cx - radius;
        if (CP_MIN4(x) < lo && cx + radius < CP_MAX4(x)) {
            hit = 1;
            goto done;
        }
    }
    { /* FAKEMATCH: never & 2/4 is 0 only by combine's nonzero bits, so cse/gcse see cx and cz
         redefined here and PRE leaves the join's subtractions alone; combine deletes it all */
        int never = hit != 0;
        cx = cx * (float)(1 + (never & 2));
        cz = cz * (float)(1 + (never & 4));
    }
    rect.x = cx - radius;
    rect.y = cz - radius;
    rect.height = rect.width = 2.0f * radius;
    for (i = 0; i < 4; i++)
        if (check_line_rect(&rect, &p[i].point, &p[i + 1].point)) {
            hit = 1;
            break;
        }
    }
    }
done:
    return hit;
}
