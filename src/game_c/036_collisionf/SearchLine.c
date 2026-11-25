#include "ee_macros.h"
#include "036_collisionf.h"

/* Plain block, not do/while(0): a loop note would raise the reference weights of delta and direction. */
#define NORMALIZE_SEGMENT() { ee_vsub_xyzw(delta, to, from); sceVu0Normalize(direction, delta); }
#define UPDATE_DIRECTION() { ee_copy16(to, position); NORMALIZE_SEGMENT() }
#define CHECK_LINE(record, open) \
    CalcPolyVert(position, normal, from, to, direction, (record)->vertex[2], (record)->vertex, 2, open)

int SearchLine(float *position, float *normal, LineSelection *selection, const float *from, float *to, int part)
{
    CVec4 delta;
    CVec4 direction;
    LineData *data = selection->data;
    int total = data->count;
    int i;
    short count = selection->count;
    short first = selection->first;
    const LineRecord *line;
    int result;

    if (selection->mode != 1) {
        switch (part) {
        case 0:
            count = selection->start;
            break;
        case 1:
            if (selection->mode == 2)
                count = selection->count - selection->start;
            else
                count = selection->end - selection->start;
            first += selection->start;
            break;
        case 2:
            count = selection->count - selection->end;
            first += selection->end;
            break;
        }
    }
    if (first > 0) {
        first--;
        count++;
    }
    if (first + count < total - 1)
        count++;
    line = data->lines + first;
    NORMALIZE_SEGMENT()
    for (i = 0; i < count; i++, line++) {
        result = CHECK_LINE(line, selection->closed == 0);
        if (result) {
            if (selection->closed == 1) {
                if (first + i == 0 || first + i == total - 1)
                    ioEdge = 1;
                else
                    ioEdge = 0;
            }
            if (result == 1) {
                UPDATE_DIRECTION()
            }
            if (result == 1 || result == 3) {
                if (first + i < total - 1) {
                    if (CHECK_LINE(line + 1, 0)) {
                        if (collAttr & 4) {
                            if (first + i + 1 < total - 1) {
                                UPDATE_DIRECTION()
                                CHECK_LINE(line + 2, 0);
                                return 1;
                            }
                        } else {
                            UPDATE_DIRECTION()
                            if (CHECK_LINE(line, 0))
                                return 1;
                        }
                        return 1;
                    }
                } else if (selection->closed == 0) {
                    const LineRecord *head = data->lines;
                    if (CHECK_LINE(head, 0))
                        return 1;
                }
            }
            if (result == 1 || result == 2) {
                if (first + i > 0) {
                    if (CHECK_LINE(line - 1, 0)) {
                        if (collAttr & 4) {
                            if (first + i - 1 > 0) {
                                UPDATE_DIRECTION()
                                if (CHECK_LINE(line - 2, 0))
                                    return 1;
                            }
                        }
                    }
                    return 1;
                } else if (selection->closed == 0) {
                    const LineRecord *end = &data->lines[total - 1];
                    if (CHECK_LINE(end, 0))
                        return 1;
                }
                return 1;
            }
        }
    }
    return 0;
}
