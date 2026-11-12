#include "ee_macros.h"
#include "028_attack.h"

#define MINIMUM(a, b) ((a) > (b) ? (b) : (a))
#define MAXIMUM(a, b) ((a) < (b) ? (b) : (a))

int check_circle_line(const AtkPoint *center, const AtkPoint *start, const AtkPoint *end, float radius)
{
    float dy = end->y - start->y;
    int hit = 0;

    if (dy == 0.0f) {
        if (center->y - radius <= start->y && start->y <= center->y + radius
            && center->x - radius <= MAXIMUM(start->x, end->x)
            && MINIMUM(start->x, end->x) <= center->x + radius)
            hit = 1;
    } else {
        float dx = end->x - start->x;
        if (dx == 0.0f) {
            if (center->x - radius <= start->x && start->x <= center->x + radius
                && center->y - radius <= MAXIMUM(start->y, end->y)
                && MINIMUM(start->y, end->y) <= center->y + radius)
                hit = 1;
        } else {
            float slope = ee_div_s(start->x * dy, dx);
            float length = ee_vu0_sqrt(dy * dy + dx * dx);
            float intercept = start->y - slope;
            float scale = ee_fabs_mask(dx);
            float limit = ee_div_s(radius * length, scale);
            if (-limit <= intercept && intercept <= limit
                && center->x - radius <= MAXIMUM(start->x, end->x)
                && MINIMUM(start->x, end->x) <= center->x + radius
                && center->y - radius <= MAXIMUM(start->y, end->y)
                && MINIMUM(start->y, end->y) <= center->y + radius)
                hit = 1;
        }
    }
    return hit;
}
