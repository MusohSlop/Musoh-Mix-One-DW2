typedef struct Rect2 { float x, y, width, height; } Rect2;
typedef struct Point2 { float x, y; } Point2;

int check_line_rect(Rect2 *rect, Point2 *start, Point2 *end)
{
    int result = 0;
    float dx, dy, slope, intercept, left, right;
    if ((start->x < end->x ? end->x : start->x) < rect->x ||
        (end->x < start->x ? end->x : start->x) > rect->x + rect->width ||
        (start->y < end->y ? end->y : start->y) < rect->y ||
        (end->y < start->y ? end->y : start->y) > rect->y + rect->height)
        return 0;
    if (rect->x <= start->x && start->x <= rect->x + rect->width &&
        rect->y <= start->y && start->y <= rect->y + rect->height)
        return 1;
    if (rect->x <= end->x && end->x <= rect->x + rect->width &&
        rect->y <= end->y && end->y <= rect->y + rect->height)
        return 1;
    dy = end->y - start->y;
    if (dy == 0.0f) {
        if (rect->y <= start->y && start->y <= rect->y + rect->height)
            return 1;
    } else {
        dx = end->x - start->x;
        if (dx == 0.0f) {
            if (rect->x <= start->x && start->x <= rect->x + rect->width)
                return 1;
        } else {
            slope = dy / dx;
            intercept = start->y - start->x * slope;
            left = slope * rect->x + intercept;
            right = slope * (rect->x + rect->width) + intercept;
            if (rect->y <= (left < right ? right : left) &&
                (right < left ? right : left) <= rect->y + rect->height)
                result = 1;
        }
    }
    return result;
}
