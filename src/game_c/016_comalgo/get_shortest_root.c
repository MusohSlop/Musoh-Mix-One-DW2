enum {
    START_NODE = 0, END_NODE = 1, ENDPOINT_COUNT = 2,
    SEARCH_CAPACITY = 54, NO_ROUTE = 255, MAX_PATH_STEPS = 2, NO_DIRECTION = 8
};

struct Point { unsigned char x, z; };
struct SearchNode {
    int distance;
    struct Point point;
    unsigned char visited, previous;
    unsigned char pad8[8];
};
struct Algorithm {
    unsigned char pad0[8];
    int waypoint_count;
    unsigned char pad12[68];
};
typedef unsigned char DistanceRow[SEARCH_CAPACITY];

extern struct SearchNode search_map_data[SEARCH_CAPACITY];
extern struct Algorithm algo_buff;
extern DistanceRow mutual_dist_low[SEARCH_CAPACITY], mutual_dist_high[SEARCH_CAPACITY];
extern int check_between_wall(struct Point *, struct Point *, unsigned char);
extern int check_wall(struct Point *, struct Point *, unsigned char);
extern int rand(void);

static __inline__ int Step(unsigned int first, unsigned int last)
{
    if (first == last)
        return 0;
    if (first < last)
        return 1;
    return -1;
}

static __inline__ int Direction(int *delta)
{
    int direction;
    if (delta[0] == 0) {
        if (delta[1] == 0)
            direction = NO_DIRECTION;
        else if (delta[1] > 0)
            direction = 0;
        else
            direction = 4;
    } else if (delta[0] > 0) {
        direction = 2;
        if (delta[1] != 0)
            direction = delta[1] > 0 ? 1 : 3;
    } else {
        direction = 6;
        if (delta[1] != 0)
            direction = delta[1] > 0 ? 7 : 5;
    }
    return direction;
}

int get_shortest_root(struct Point *start, struct Point *end, struct Point *out,
                      unsigned char *direction, unsigned char mode)
{
    struct Point path[MAX_PATH_STEPS], point, trial;
    int delta[2];
    DistanceRow *distance;
    struct SearchNode *node;
    int success = 1, i, j, current, best, steps, next, one;

    node = search_map_data;
    for (i = 0; i < algo_buff.waypoint_count + ENDPOINT_COUNT; ++i, ++node) {
        node->distance = NO_ROUTE;
        node->visited = 0;
        node->previous = 0;
    }
    search_map_data[START_NODE].point.x = start->x;
    search_map_data[START_NODE].point.z = start->z;
    search_map_data[END_NODE].point.x = end->x;
    search_map_data[END_NODE].point.z = end->z;
    if (mode & 1)
        distance = mutual_dist_low;
    else
        distance = mutual_dist_high;
    for (i = 0; i < ENDPOINT_COUNT; ++i) {
        for (j = 0; j < algo_buff.waypoint_count + ENDPOINT_COUNT; ++j) {
            if (j >= i) {
                int length = check_between_wall(&search_map_data[i].point,
                                                &search_map_data[j].point, mode);
                ((unsigned char *)distance)[j * SEARCH_CAPACITY + i] = length;
                ((unsigned char *)distance)[i * SEARCH_CAPACITY + j] = length;
            }
        }
    }

    next = END_NODE;
    search_map_data[END_NODE].distance = 0;
    do {
        current = next;
        best = NO_ROUTE;
        search_map_data[current].visited = 1;
        node = search_map_data;
        for (i = 0; i < algo_buff.waypoint_count + ENDPOINT_COUNT; ++i, ++node) {
            if (node->visited)
                continue;
            if (distance[current][i] < NO_ROUTE) {
                int total = search_map_data[current].distance + distance[current][i];
                if (total < node->distance) {
                    node->distance = total;
                    node->previous = current;
                } else if (total == node->distance) {
                    if (!(rand() & 1)) {
                        int tied_distance = search_map_data[current].distance + distance[current][i];
                        node->previous = current;
                        node->distance = tied_distance;
                    }
                }
            }
            if (node->distance < best) {
                best = node->distance;
                next = i;
            }
        }
        if (next == START_NODE)
            goto found;
    } while (current != next);
    success = 0;
found:
    if (success) {
        current = START_NODE;
        steps = 0;
        while (current != (one = END_NODE) && steps < MAX_PATH_STEPS) {
            /* FAKEMATCH: redundant set (the loop test re-assigns one) makes one a
               twice-set loop register, so loop.c keeps the test's 1 in place. */
            one = END_NODE;
            next = search_map_data[current].previous;
            point.x = search_map_data[current].point.x;
            point.z = search_map_data[current].point.z;
            do {
                int dx = Step(point.x, search_map_data[next].point.x);
                int dz = Step(point.z, search_map_data[next].point.z);
                if (dx == 0 && dz == 0) {
                    current = next;
                    break;
                }
                trial.x = point.x + dx;
                trial.z = point.z + dz;
                if (check_wall(&point, &trial, mode) && dx && dz) {
                    trial.x = point.x + dx;
                    trial.z = point.z;
                    if (check_wall(&point, &trial, mode)) {
                        dx = 0;
                        trial.x = point.x;
                        trial.z = point.z + dz;
                    } else {
                        dz = 0;
                    }
                }
                point.x += dx;
                point.z += dz;
                path[steps].x = point.x;
                path[steps].z = point.z;
                ++steps;
            } while (steps < MAX_PATH_STEPS);
        }
        if (steps == 0) {
            out->x = search_map_data[END_NODE].point.x;
            path[0].x = out->x;
            path[1].x = out->x;
            out->z = search_map_data[END_NODE].point.z;
            path[0].z = out->z;
            path[1].z = out->z;
        } else if (steps == one) {
            out->x = path[0].x;
            out->z = path[0].z;
            path[1].x = path[0].x;
            path[1].z = path[0].z;
            path[0].x = search_map_data[START_NODE].point.x;
            path[0].z = search_map_data[START_NODE].point.z;
        } else {
            out->x = path[0].x;
            out->z = path[0].z;
        }
        if (direction && (path[0].x != path[1].x || path[0].z != path[1].z)) {
            delta[0] = path[1].x - path[0].x;
            delta[1] = path[1].z - path[0].z;
            *direction = Direction(delta);
        }
    }
    return success;
}
