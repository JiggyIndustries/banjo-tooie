#include "ch/blink.h"

typedef struct {
    /* 0x0 */ f32 delay;
    /* 0x4 */ u8 index;
    /* 0x8 */ f32 target;
    /* 0xC */ f32 time;
} BlinkStep;

typedef struct {
    /* 0x0 */ s32 unk0[2];
    /* 0x8 */ s32 unk8;
} BlinkInfo;

BlinkStep D_80800430_chblink[21] = {{2.0f, 1, 1.0f, 0.1f}, {0.034f, 0, 1.0f, 0.1f}, {0.1f, 1, 0.0f, 0.1f}, {0.034f,
    0, 0.0f, 0.1f}, {5.0f, 1, 1.0f, 0.06f}, {0.034f, 0, 1.0f, 0.06f}, {0.06f, 1,
    0.0f, 0.06f}, {0.034f, 0, 0.0f, 0.06f}, {0.2f, 1, 1.0f, 0.09f}, {0.034f, 0, 1.0f,
    0.09f}, {0.09f, 1, 0.0f, 0.09f}, {0.034f, 0, 0.0f, 0.09f}, {1.0f, 1, 1.0f, 0.1f},
    {0.034f, 0, 1.0f, 0.1f}, {0.1f, 1, 0.0f, 0.1f}, {0.034f, 0, 0.0f, 0.1f}, {5.0f,
    1, 1.0f, 0.1f}, {0.034f, 0, 1.0f, 0.1f}, {0.1f, 1, 0.0f, 0.1f}, {0.034f, 0, 0.0f,
    0.1f}, {0.0f, 2, 0.0f, 0.0f}};
BlinkInfo D_80800580_chblink[4] = {{{52, 53}, 8}, {{1, -1}, 4}, {{3, 3}, 4}, {{56, 57}, 8}};

void chblink_entrypoint_0(Blink* arg0, s32 arg1)
{
    arg0->unk28 = arg1;
    arg0->timer = rand_fBounded(0.0f, 5.0f);
    arg0->step = rand_iBounded(0, 0x14);
}

s16 chblink_entrypoint_1(s32 type)
{
    s16 id;
    Blink* blink;
    s32 i;

    id = handle_alloc(0, sizeof(Blink));
    blink = handle_getPointer(id);
    blink->type = type;
    for (i = 0; i < 2; i++) {
        blink->value[i] = blink->target[i] = blink->speed[i] = 0.0f;
    }
    chblink_entrypoint_0(blink, 2);
    return id;
}

void func_808000CC_chblink(Blink* arg0, s32 index, f32 target, f32 time)
{
    arg0->target[index] = target;
    if (time != 0.0f) {
        arg0->speed[index] = (arg0->target[index] - arg0->value[index]) / time;
    } else {
        arg0->value[index] = arg0->target[index];
    }
}

void func_80800118_chblink(Blink* arg0, BlinkStep* steps, s32 loop)
{
    f32 dt;
    BlinkStep* step;

    dt = time_getDelta();
    while (dt > 0.0f) {
        arg0->timer -= dt;
        if (arg0->timer > 0.0f) {
            break;
        }
        dt = mlAbsF(arg0->timer);
        step = &steps[arg0->step];
        func_808000CC_chblink(arg0, step->index, step->target, step->time);
        step++;
        if (step->index == 2) {
            if (!loop) {
                chblink_entrypoint_0(arg0, 1);
                break;
            }
            step = steps;
            arg0->step = 0;
        } else {
            arg0->step++;
        }
        arg0->timer = step->delay;
    }
}

void chblink_entrypoint_2(s16 arg0)
{
    Blink* blink;
    f32 dt;
    s32 i;

    blink = handle_getPointer(arg0);
    dt = time_getDelta();
    func_80800118_chblink(blink, D_80800430_chblink, TRUE);
    for (i = 0; i < 2; i++) {
        if (blink->target[i] != blink->value[i]) {
            blink->value[i] += blink->speed[i] * dt;
            if ((blink->speed[i] > 0.0f && blink->value[i] > blink->target[i]) || (blink->speed[i] < 0.0f && blink->value[i] < blink->target[i])) {
                blink->value[i] = blink->target[i];
            }
        }
    }
}

void chblink_entrypoint_3(s16 arg0)
{
    handle_free(arg0);
}

void chblink_entrypoint_4(s16 arg0)
{
    Blink* blink;
    s32 i;
    s32 id;

    blink = handle_getPointer(arg0);
    for (i = 0; i < 2; i++) {
        id = D_80800580_chblink[blink->type].unk0[i];
        if (id != -1) {
            modelRender_setAppendageVisibility(id, ml_mapNormal_f(blink->value[0], 1.0f, D_80800580_chblink[blink->type].unk8));
        }
    }
}
