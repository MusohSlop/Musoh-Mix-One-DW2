#include "ee_macros.h"
#include "059_evefunc.h"

void g_ClearEventData(EventScript *ev)
{
    sceVu0FVECTOR w;
    sceVu0FVECTOR v;
    short *cmd;
    Gobj *obj;
    struct Catapult *c;
    int i;

    while (!g_EventGetFinishFlag()) {
        cmd = ev->cmd;
        while (ev->wait < ev->frame) {
            switch (cmd[0]) {
            case 7:
                ev->wait = cmd[1] - 2;
                break;
            case 14:
                _SetCancelEventSpecial(cmd + 1);
                break;
            case 36:
                if (cmd[2] < 0) {
                    msSeOff(cmd[1]);
                } else {
                    g_EventSoundStopID(cmd);
                }
                break;
            case 40:
                g_EventSoundStopID(cmd);
                break;
            case 20:
                kSndWrapBGMstop();
                break;
            case 24:
                g_EventShowShip(cmd[1], cmd[2], cmd[3]);
                break;
            case 25:
                g_EventMoveShip(cmd[1], cmd[2]);
                break;
            case 27:
                SetMobjEventFlag(cmd[1]);
                break;
            case 31:
                g_EventShowObject(cmd[1], cmd[2], cmd[3]);
                break;
            case 32:
                cmd = g_EventSetIf(cmd);
                break;
            case 33:
                cmd = g_EventSetElse(cmd);
                break;
            case 34:
                g_EventSetEndIf(cmd);
                break;
            case 38:
                if (cmd[2]) {
                    event_flag_on(cmd[1]);
                } else {
                    event_flag_off();
                }
                break;
            case 255:
                g_EventSetFinishFlag(1);
                break;
            }
            if (g_EventGetFinishFlag()) {
                break;
            }
            cmd += 16;
            ev->cmd = cmd;
        }
        ev->frame++;
        _EventMoveShipUnit();
    }
    for (i = 0; i < 20; i++) {
        obj = _sMotEveData.ship[i];
        if (obj) {
            set_splash_ship(i, 0);
            set_fire_ship(i, 0);
            v[0] = _sMotEveData.ship_position[i][0];
            v[1] = _sMotEveData.ship_position[i][1];
            v[2] = _sMotEveData.ship_position[i][2];
            _sMotEveData.ship[i] = 0;
            v[0] -= obj->position[0];
            v[1] -= obj->position[1];
            v[2] -= obj->position[2];
            obj->position[0] = _sMotEveData.ship_position[i][0];
            obj->position[1] = _sMotEveData.ship_position[i][1];
            obj->position[2] = _sMotEveData.ship_position[i][2];
            obj->box[0][0] += v[0];
            obj->box[0][1] += v[1];
            obj->box[0][2] += v[2];
            obj->box[1][0] += v[0];
            obj->box[1][1] += v[1];
            obj->box[1][2] += v[2];
            ee_vu0_rotzyx_trans(obj->matrix, obj->rotation, obj->position);
        }
    }
    for (i = 0; i < 2; i++) {
        if (_sMotEveData.plcon_on[i]) {
            KPutsPlconClear(_sMotEveData.plcon_id[i]);
            _sMotEveData.plcon_on[i] = 0;
        }
    }
    init_sight_stage_range();
    SetCameraZAng(0.0f);
    init_splash_ship_table(0);
    g_bEventNow = 0;
    set_light_color(0, _sMotEveData.light_save[0]);
    set_light_color(1, _sMotEveData.light_save[1]);
    set_light_color(2, _sMotEveData.light_save[2]);
    set_light_vector(2, _sMotEveData.light_save[3]);
    SetAmbient(_sMotEveData.light_save[4]);
    w[0] = 0.0f;
    w[1] = 0.0f;
    w[2] = 0.0f;
    w[3] = 1.0f;
    incdec_light_cof(15, w);
    for (i = 0, c = _sMotEveData.catapult; i < 7; i++, c++) {
        if (c->active) {
            c->active = 0;
            c->arm->rotation[2] = c->arm_angle;
            ee_vu0_rotzyx_trans(c->arm->matrix, c->arm->rotation, c->arm->position);
            c->bucket->rotation[2] = c->bucket_angle;
            ee_vu0_rotzyx_trans(c->bucket->matrix, c->bucket->rotation, c->bucket->position);
        }
    }
    g_StopStgEfctAllSE();
    msSeAllOff();
}
