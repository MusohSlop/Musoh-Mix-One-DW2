#include "059_evefunc.h"


void _EventRunArcUnit(void)
{
    int i;

    for (i = 0; i < 20; i++) {
        if (_sRunArc[i].id != -1 && _sRunArc[i].count) {
            EvrobModel *model;
            _sRunArc[i].count--;
            model = EVROB_MODEL(EvrobLiveID[_sRunArc[i].id]);
            if (model->parent) {
                float angle;
                model = model->parent;
                angle = model->rot_y + _sRunArc[i].speed;
                model->rot_y = angle;
                if (angle > 3.1415927410125732f)
                    angle -= 6.2831854820251465f;
                else if (angle <= -3.1415927410125732f)
                    angle += 6.2831854820251465f;
                model->rot_y = angle;
            } else {
                float rot;
                rot = model->rot_y + _sRunArc[i].speed;
                model->rot_y = rot;
                if (rot > 3.1415927410125732f)
                    rot -= 6.2831854820251465f;
                else if (rot <= -3.1415927410125732f)
                    rot += 6.2831854820251465f;
                model->rot_y = rot;
            }
        }
    }
}
