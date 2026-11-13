#include "ee_macros.h"
#include "040_cobcon.h"

#define FIELD_SIZE 5000.0f

int SetBoundingBox(Object *object, int link)
{
    FVector minimum = { 80000.0f, 80000.0f, 80000.0f, 0.0f };
    FVector maximum = { -80000.0f, -80000.0f, -80000.0f, 0.0f };
    Polygon *polygon = object->polygons;
    int i, j, k;
    int x0, z0, x1, z1;
    float *vertex;

    for (i = 0; i < object->count; i++, polygon++) {
        vertex = (float *)polygon->vertices;
        for (j = 0; j < polygon->count; j++, vertex += 4) {
            for (k = 0; k < 3; k++) {
                if (vertex[k] < minimum[k])
                    minimum[k] = vertex[k];
                else if (maximum[k] < vertex[k])
                    maximum[k] = vertex[k];
            }
        }
    }
    for (i = 0; i < 3; i++) {
        object->minimum[i] = minimum[i];
        object->maximum[i] = maximum[i];
    }
    if (!link)
        return 1;
    x0 = (int)ee_div_s(minimum[0], FIELD_SIZE);
    z0 = (int)ee_div_s(minimum[2], FIELD_SIZE);
    x1 = (int)ee_div_s(maximum[0], FIELD_SIZE) + 1;
    z1 = (int)ee_div_s(maximum[2], FIELD_SIZE) + 1;
    for (i = z0; i < z1; i++) {
        for (j = x0; j < x1; j++) {
            if (!SetCobjList(object, j, i))
                return 0;
        }
    }
    return 1;
}
