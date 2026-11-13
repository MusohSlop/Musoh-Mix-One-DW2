/* chk_column_plane: does the upright column (centre, radius, height) touch the 4-sided polygon
   poly[0..4] (poly[4] closes it)?  Tested in three projections (x/y, z/y, x/z): a projection
   passes when one polygon edge crosses the column's rectangle, or when the polygon's bounding
   box strictly contains the rectangle.  wave6/big5 first draft from m2c. */
typedef struct Rect2 { float x, y, width, height; } Rect2;
typedef struct Point2 { float x, y; } Point2;
typedef float CpVec[4];

extern int check_line_rect(Rect2 *rect, Point2 *start, Point2 *end);

#define CP_MIN(a, b) ((a) > (b) ? (b) : (a))
#define CP_MAX(a, b) ((a) < (b) ? (b) : (a))
#define CP_MIN4(f) CP_MIN(p[0][f], CP_MIN(p[1][f], CP_MIN(p[2][f], p[3][f])))
#define CP_MAX4(f) CP_MAX(p[0][f], CP_MAX(p[1][f], CP_MAX(p[2][f], p[3][f])))

int chk_column_plane(CpVec *poly, float *center, float height, float radius)
{
    CpVec p[5];
    Rect2 rect;
    int i, hit = 0;
    CpVec *src, *dst;
    float cx, cz, lo, hi;

    rect.height = height;
    rect.y = center[1];
    rect.width = 2.0f * radius;
    rect.x = center[0] - radius;
    for (i = 0, src = poly, dst = p; i < 5; i++, src++, dst++) {
        (*dst)[0] = (*src)[0];
        (*dst)[1] = (*src)[1];
    }
    for (i = 0; i < 4; i++)
        if (check_line_rect(&rect, (Point2 *)p[i], (Point2 *)p[i + 1])) break;
    if (i >= 4) {
        if (CP_MIN4(1) < rect.y && rect.y + rect.height < CP_MAX4(1)
            && CP_MIN4(0) < rect.x && rect.x + rect.width < CP_MAX4(0))
            goto zy;
        return hit;
    }

zy:
    rect.x = center[2] - radius;
    for (i = 0, src = poly, dst = p; i < 5; i++, src++, dst++) {
        (*dst)[0] = (*src)[2];
        (*dst)[1] = (*src)[1];
    }
    for (i = 0; i < 4; i++)
        if (check_line_rect(&rect, (Point2 *)p[i], (Point2 *)p[i + 1])) break;
    if (i >= 4) {
        if (CP_MIN4(1) < rect.y && rect.y + rect.height < CP_MAX4(1)
            && CP_MIN4(0) < rect.x && rect.x + rect.width < CP_MAX4(0))
            goto xz;
        return hit;
    }

xz:
    cx = center[0];
    cz = center[2];
    for (i = 0, src = poly, dst = p; i < 5; i++, src++, dst++) {
        (*dst)[0] = (*src)[0];
        (*dst)[1] = (*src)[2];
    }
    lo = cz - radius;
    if (CP_MIN4(1) < lo && cz + radius < CP_MAX4(1)) {
        lo = cx - radius;
        if (CP_MIN4(0) < lo && cx + radius < CP_MAX4(0))
            return 1;
    }
    rect.height = rect.width = 2.0f * radius;
    rect.x = cx - radius;
    rect.y = cz - radius;
    for (i = 0; i < 4; i++)
        if (check_line_rect(&rect, (Point2 *)p[i], (Point2 *)p[i + 1])) {
            hit = 1;
            break;
        }
    return hit;
}
