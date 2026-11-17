#include "ee_macros.h"
#include "059_evefunc.h"

static __inline__ void init_fix_fire(EveFire *fire, int id, int counter)
{
    Evrob *actor = EvrobLiveID[id];
    int frame = *(int *)0x70003ffc;
    EvrobRef *ref = actor->info->ref;
    EveObj *target;
    fire->counter = counter;
    fire->object[0] = ref->object[0];
    fire->object[1] = ref->object[1];
    target = (EveObj *)ref->object[frame];
    fire->position[0] = target->position[0];
    fire->position[1] = target->position[1];
    fire->position[2] = target->position[2];
}

void g_SetEventSpecial(EveObj *obj, short *cmd, float angle)
{
    sceVu0FVECTOR v;
    EveFire fire;
    Gobj *gobj;
    int i, id;
    float *p;
    float d;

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
    case 7: {
        float y = obj->position[1];
        float x = obj->position[0];
        float z = obj->position[2];
        fire.position[0] = cmd[1] + x;
        fire.position[1] = -(float)cmd[2] + y;
        fire.position[2] = -(float)cmd[3] + z;
        fire.counter = cmd[4];
        g_SetEffectFirePillarBlowUp(&fire, cmd[1]);
        break;
    }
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
        init_fix_fire(&fire, cmd[1], cmd[2]);
        g_SetEffectFixFire(&fire);
        break;
    case 23:
    case 25:
        d = -((cmd[1] * 3.1415927410125732f) / 180.0f);
        angle = angle + d;
        {
            float result;
            if (angle > 3.1415927410125732f)
                result = angle - 6.2831854820251465f;
            else {
                result = angle;
                if (result <= -3.1415927410125732f)
                    result += 6.2831854820251465f;
            }
            angle = result;
        }
        angle = angle + 3.1415927410125732f;
        {
            float result;
            if (angle > 3.1415927410125732f)
                result = angle - 6.2831854820251465f;
            else {
                result = angle;
                if (result <= -3.1415927410125732f)
                    result += 6.2831854820251465f;
            }
            angle = result;
        }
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
