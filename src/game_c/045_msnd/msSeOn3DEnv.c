#include "ee_macros.h"
#include "045_msnd.h"

#define PI 3.1415927410125732f

static __inline__ void QueueSound(U32 word)
{
    if (uSndBatchCnt >= 127) kesSndProcessBatch(1, uSndBatchCnt, uSndBatchBuf);
    uSndBatchBuf[uSndBatchCnt] = word;
    uSndBatchCnt++;
}

static __inline__ U32 ProgramWord(U32 id, Byte volume, Byte pan)
{
    U32 program = (id << 14) | pan;
    U32 level = (volume << 7) | 0x70000000;
    return program | level | 0x80000000;
}

static __inline__ U32 NoteWord(Byte volume, Byte pitch)
{
    U32 body = (volume << 7) | pitch;
    return body | 0x20000000;
}

static __inline__ int SpatialParams(SoundParams *params, U32 id, const SndVector *position)
{
    SndVector view;
    float angle, pan, x, z, distance, factor;
    sceVu0ApplyMatrix(&view, GsWVMATRIX, position);
    angle = ee_vu0_atan2(view.x, view.z);
    if (angle < -PI) pan = -PI;
    else if (angle > PI) pan = PI;
    else pan = angle;
    params->pan = fptoui((pan + PI) * 63.0f / PI);
    x = ee_fabs_mask(view.x);
    z = ee_fabs_mask(view.z);
    if (x < z) distance = x + z - x * 0.5f;
    else distance = x + z - z * 0.5f;
    if (distance > 4000.0f) return 0;
    if (distance < 500.0f) factor = 1.0f;
    else factor = 3000.0f / (distance + 2500.0f);
    params->volume = fptoui((float)seVol[5][id] * factor);
    return 1;
}

static __inline__ void PlayEnv(U32 id, Byte volume, Byte pan)
{
    if (id >= portDef[5][2]) return;
    if (g_fSeEnable) {
        U32 bank = 5U << 25;
        QueueSound(bank | ProgramWord(id, volume, pan));
        QueueSound(bank | NoteWord(volume, 60));
    }
}

void msSeOn3DEnv(U32 id, const SndVector *position)
{
    SoundParams params;
    if (SpatialParams(&params, id, position)) PlayEnv(id, params.volume, params.pan);
}
