#include "046_situmes.h"

int set_situation_data_priority(int id, int kind, int timer, float x, float z)
{
    int i, j;

    if (situation_data.count >= 32)
        return 0;
    for (i = situation_data.count - 1; i >= 0; i--) {
        situation_data.id[i + 1] = situation_data.id[i];
        situation_data.kind[i + 1] = situation_data.kind[i];
        situation_data.timer[i + 1] = situation_data.timer[i];
        for (j = 0; j < 8; j++) {
            situation_data.point[i + 1][j].x = situation_data.point[i][j].x;
            situation_data.point[i + 1][j].z = situation_data.point[i][j].z;
        }
    }
    situation_data.id[0] = id;
    situation_data.kind[0] = kind;
    situation_data.timer[0] = timer;
    situation_data.point[0][0].x = x;
    situation_data.point[0][0].z = z;
    situation_data.points = 1;
    situation_data.count++;
    return 0;
}
