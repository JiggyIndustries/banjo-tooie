#include "ch/rainripples.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 index;
    /* 0x14 */ f32 height;
} RainRipplesData;

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ s16 unkC;
} RainRipplesPoint;

#define RAINRIPPLES_DATA(a) ((RainRipplesData*)(a)->actorData)

f32 func_808001FC_chrainripples(Actor* arg0);

void func_80800040_chrainripples(Actor* arg0);
void func_8080000C_chrainripples(Actor* arg0);

ActorData D_80800290_chrainripples = {MARKER_0A5_RAIN_RIPPLES, PROP_3DF_RAIN_RIPPLES, 0, 1, NULL, func_80800040_chrainripples, func_80105834, actor_draw,
    0x1388, 0, 0.0f, 0, 0, {{0, 1}}, NULL, NULL, 0, 0, func_8080000C_chrainripples,
    actor_new, {{-32768, 1538}}, NULL, NULL};
s16 D_808002D8_chrainripples[20] = {29, ASSET_9DB_SPRITE_RIPPLE, 22, 4609, 43, 204, 256, 21, 0, 128, 34, 25, 25, 153, 256, 31, -1, -512, 282, 0};

ActorData* chrainripples_entrypoint_0(void)
{
    return &D_80800290_chrainripples;
}

void func_8080000C_chrainripples(Actor* arg0)
{
    RAINRIPPLES_DATA(arg0)->height = func_808001FC_chrainripples(arg0) + 4.0f;
}

void func_80800040_chrainripples(Actor* arg0)
{
    FxRain *rain;
    s32 count;
    s32 max;
    s32 i;
    Emitter *fx;
    RainRipplesPoint* point;
    f32 pos[3];
    f32 delta;

    rain = func_800B7C98();
    if (rain && _fxrain_entrypoint_3(rain)) {
        delta = time_getDelta();
        count = arg0->unk74_7 * delta;
        max = func_800CC5F4(arg0->unk70_25 - 1);
        fx = NULL;
        if (count != 0) {
            fx = func_800B5BE4(3);
        }
        for (i = 0; i < count; i++) {
            point = func_800CC63C(arg0->unk70_25 - 1, RAINRIPPLES_DATA(arg0)->index);
            ml_vec3f_copy(pos, point->position);
            ml_translateAngleDist(pos, rand_fBounded(0.0f, 359.0f), rand_fBounded(0.0f, point->unkC));
            pos[1] = RAINRIPPLES_DATA(arg0)->height;
            func_800BABB8(fx, pos, NULL, 1.0f, D_808002D8_chrainripples);
            RAINRIPPLES_DATA(arg0)->index++;
            if (RAINRIPPLES_DATA(arg0)->index >= max) {
                RAINRIPPLES_DATA(arg0)->index = 0;
            }
        }
    }
}

f32 func_808001FC_chrainripples(Actor* arg0)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    ml_vec3f_copy(sp34, arg0->position);
    ml_vec3f_copy(sp28, arg0->position);
    sp34[1] += 100.0f;
    sp28[1] -= 100.0f;
    if (mapModel_intersectLine(sp34, sp28, sp1C, 0x1F00)) {
        return sp28[1];
    }
    return arg0->position[1];
}
