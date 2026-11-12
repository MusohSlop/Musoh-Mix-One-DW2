#include "ee_macros.h"
#include "059_evefunc.h"

void g_SetEventSpecial(EveObj *obj, short *cmd, float angle)
{
    sceVu0FVECTOR v;
    EveFire fire;
    Gobj *gobj;
    EvrobRef *ref;
    int i, id;
    float *p;
    float d;
    EveObj *target;

    switch (cmd[0]) {
    case 0:
        g_InitEvSandSmoke0();
        break;
    case 1:
        g_InitEvSandSmoke1();
        break;
    case 2:
    case 3:
        g_InitEventPolyFog(cmd[0], cmd[1]);
        break;
    case 4:
        g_InitEvBlast();
        break;
    case 7:
        fire.position[0] = cmd[1] + obj->position[0];
        fire.position[1] = -(float)cmd[2] + obj->position[1];
        fire.position[2] = -(float)cmd[3] + obj->position[2];
        fire.counter = cmd[4];
        g_SetEffectFirePillarBlowUp(&fire, cmd[1]);
        break;
    case 16:
        id = cmd[1];
        for (gobj = pGobjHead; gobj; gobj = gobj->next) {
            if (id != gobj->type) {
                continue;
            }
            for (i = 0; i < 20; i++) {
                if (gobj == _sMotEveData.ship[i]) {
                    break;
                }
            }
            if (i < 20) {
                set_fire_ship(i, 1);
            }
        }
        break;
    case 18:
        start_event_fire_tent(cmd[1]);
        break;
    case 19:
        v[0] = obj->position[0];
        v[1] = obj->position[1];
        v[2] = obj->position[2];
        v[3] = obj->position[3];
        g_SetEffectSyokuFire(v);
        start_fire_gobject(cmd[1]);
        break;
    case 20:
        ref = EvrobLiveID[cmd[1]]->info->ref;
        fire.counter = cmd[2];
        fire.object[0] = ref->object[0];
        fire.object[1] = ref->object[1];
        target = (EveObj *)ref->object[*(int *)0x70003ffc];
        fire.position[0] = target->position[0];
        fire.position[1] = target->position[1];
        fire.position[2] = target->position[2];
        g_SetEffectFixFire(&fire);
        break;
    case 23:
    case 25:
        d = -ee_div_s(cmd[1] * 3.1415927410125732f, 180.0f);
        angle = eve_normalize_angle(angle + d);
        angle = eve_normalize_angle(angle + 3.1415927410125732f);
        _sMotEveData.light_angle = angle;
        _sMotEveData.light_reflect = 1;
        _sMotEveData.light_count = 0;
        break;
    case 24:
        v[0] = obj->position[0];
        v[1] = obj->position[1];
        v[2] = obj->position[2];
        v[3] = obj->position[3];
        _EventSetMeteor(cmd + 1, v);
        break;
    case 26:
        ee_copy16(v, EvrobLiveID[cmd[1]]->position);
        p = EvrobLiveID[cmd[2]]->position;
        ee_vsub_xyzw(v, p, v);
        if (cmd[3]) {
            effect_hit(p, v);
        } else {
            effect_hit_light(p, v);
        }
        break;
    case 27:
        v[0] = obj->position[0];
        v[1] = obj->position[1];
        v[2] = obj->position[2];
        v[3] = obj->position[3];
        g_SetEffectPaperSoldier(v);
        break;
    case 28:
    case 29:
    case 30:
        start_fire_gobject(cmd[1]);
        g_InitStgEfctFire();
        break;
    case 31:
        g_StopEvBlast();
        break;
    }
}
