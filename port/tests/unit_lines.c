/* Exercise the real file reader, sub-cell chains and line tests with a
   synthetic path. A previous occupant of the arena leaves a plausible
   wall just after the last valid segment. Its contents must not matter. */
#include <assert.h>
#include <string.h>
#include "032_fobcon.h"

extern void *SetULine(void *);
extern int CollisionDetectUnitLine(const float *, const float *, int);
FobCell fieldObj[16][16];
LineHeader *pULineListHead, *pULineListTail;
unsigned char *pUlHeap;
float normalUL[4] __attribute__((aligned(16)));
static unsigned char arena[4096] __attribute__((aligned(16)));

/* All positions in this test are finite and within the first cell. */
int fptosi(float value) { return (int)value; }

static int cross_wall(float from, float to)
{
    float start[4] __attribute__((aligned(16))) = {from, 0, 200, 1};
    float end[4] __attribute__((aligned(16))) = {to, 0, 200, 1};
    return CollisionDetectUnitLine(start, end, 0);
}

static void run(int leave_wall)
{
    struct {
        int points;
        short cell[4], first[4];
        float path_a[2][3];
        short last[4];
        float path_b[2][3];
    } input = {
        4, {0, 0, 4, 0}, {0, 0, 2, 1},
        {{100, 0, 100}, {100, 0, 500}},
        {0, 0, 2, 2},
        {{300, 0, 500}, {300, 0, 100}}
    };
    const LineSeg stale = {
        {{500, 0, 100, 1}}, {{500, 0, 500, 1}}, {{-1, 0, 0, 500}}
    };
    ULineBlock *head;

    memset(fieldObj, 0, sizeof fieldObj);
    memset(arena, 0, sizeof arena);
    pULineListHead = pULineListTail = 0;
    pUlHeap = arena;
    if (leave_wall)
        memcpy(arena + 3 * sizeof(LineSeg), &stale, sizeof stale);

    assert(SetULine(&input) == (void *)(&input + 1));
    assert(pULineListHead->count == 3);
    head = fieldObj[0][0].ublocks[0];
    assert(head && head->next && !head->next->next);
    assert(cross_wall(50, 150) == 2);
    assert(cross_wall(350, 250) == 4);
    assert(cross_wall(450, 550) == 0);
    assert(head->start == 0 && head->count == 2);
    assert(head->next->start == 2 && head->next->count == 1);
}

int main(void)
{
    run(1);
    run(0);
    return 0;
}
