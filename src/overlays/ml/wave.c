#include "ml/wave.h"

void mlwave_entrypoint_0(MlWave* wave, f32 period, f32 arg2)
{
    wave->unkC = arg2;
    wave->unk10 = arg2;
    wave->unk8 = period;
    wave->unk14 = 100.0f;
    wave->unk0 = 0.0f;
    if (period != 0) {
        wave->unk4 = 6.2831855f / period;
    } else {
        wave->unk4 = 0.0f;
    }
    wave->unk18 = 0.0f;
}

void mlwave_entrypoint_1(MlWave* wave)
{
    f32 dt;

    dt = time_getDelta();
    wave->unk18 = mlwave_entrypoint_6(wave);
    wave->unkC = func_800F15F8(wave->unkC, wave->unk10, wave->unk14 * dt);
    wave->unk0 += wave->unkC * dt;
}

void mlwave_entrypoint_2(MlWave* wave, f32 min, f32 max)
{
    f32 r;

    r = rand_fBounded(min, max);
    wave->unk0 = wave->unk8 * r;
    wave->unk18 = mlwave_entrypoint_6(wave);
}

void mlwave_entrypoint_3(MlWave* wave, f32 arg1, f32 arg2)
{
    wave->unk10 = arg1;
    wave->unk14 = arg2;
}

f32 mlwave_entrypoint_4(MlWave* wave, f32 arg1, f32 min, f32 max)
{
    return ml_map_f(func_8001395C(wave->unk4 * (arg1 - wave->unk0)), -1.0f, 1.0f, min, max);
}

f32 mlwave_entrypoint_5(MlWave* wave, f32 min, f32 max)
{
    return mlwave_entrypoint_4(wave, 0.0f, min, max);
}

f32 mlwave_entrypoint_6(MlWave* wave)
{
    return ml_map_f(ml_remainder_f(wave->unk0, wave->unk8), 0.0f, (wave->unk0 < 0) ? -wave->unk8 : wave->unk8, 0.0f, 1.0f);
}

void mlwave_entrypoint_7(MlWave* wave, f32 arg1)
{
    wave->unk18 = arg1;
    wave->unk0 = wave->unk8 * arg1;
}

s32 mlwave_entrypoint_8(MlWave* wave, f32 arg1)
{
    f32 cur;
    f32 prev;

    prev = wave->unk18;
    cur = mlwave_entrypoint_6(wave);
    if (wave->unkC > 0.0f) {
        return (prev < cur) ? ((prev <= arg1) && (arg1 < cur)) : ((prev <= arg1) || (arg1 < cur));
    }
    return (cur < prev) ? ((arg1 <= prev) && (cur < arg1)) : ((arg1 <= prev) || (cur < arg1));
}

s32 mlwave_entrypoint_9(MlWave* wave, f32* list)
{
    while (*list != -1.0f) {
        if (mlwave_entrypoint_8(wave, *list)) {
            return TRUE;
        }
        list++;
    }
    return FALSE;
}
