#include "ee_macros.h"
#include "028_attack.h"

#define MINIMUM(a, b) ((a) < (b) ? (a) : (b))
#define MAXIMUM(a, b) ((a) < (b) ? (b) : (a))

int check_circle_line(const AtkPoint *center, const AtkPoint *start, const AtkPoint *end, float radius)
{
    float dy = end->y - start->y;

    if (dy == 0.0f) {
        if (center->y - radius <= start->y && start->y <= center->y + radius
            && center->x - radius <= MAXIMUM(start->x, end->x)
            && MINIMUM(start->x, end->x) <= center->x + radius)
            return 1;
    } else {
        float dx = end->x - start->x;
        if (dx == 0.0f) {
            if (center->x - radius <= start->x && start->x <= center->x + radius
                && center->y - radius <= MAXIMUM(start->y, end->y)
                && MINIMUM(start->y, end->y) <= center->y + radius)
                return 1;
        } else {
            float intercept = start->y - start->x * dy / dx;
            float limit = radius * ee_vu0_sqrt(dy * dy + dx * dx) / ee_fabs_mask(dx);
            if (-limit <= intercept && intercept <= limit
                && center->x - radius <= MAXIMUM(start->x, end->x)
                && MINIMUM(start->x, end->x) <= center->x + radius
                && center->y - radius <= MAXIMUM(start->y, end->y)
                && MINIMUM(start->y, end->y) <= center->y + radius)
                return 1;
        }
    }
    return 0;
}
