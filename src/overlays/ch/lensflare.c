#include "ch/lensflare.h"

typedef struct {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
    /* 0x04 */ f32 size;
    /* 0x08 */ f32 distance;
    /* 0x0C */ u8 type;
} LensFlareSprite;

typedef struct {
    /* 0x00 */ s32 map;
    /* 0x04 */ LensFlareSprite* sprites;
} LensFlareMap;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ s32 index;
    /* 0x10 */ u8 pad10[0xC];
    /* 0x1C */ f32 intensity;
} LensFlareData;

#define LENSFLARE_DATA(a) ((LensFlareData*)(a)->actorData)
#define LENSFLARE_PROBE(a) (*(u8*)&(a)->unk50)

void func_808000FC_chlensflare(Actor* arg0, GraphicsBuffers* arg1);
void func_80800084_chlensflare(Actor* arg0);
s32 func_80800634_chlensflare(Actor* arg0, s32 arg1, s32 arg2);

// TU-NOTE: the .data of this overlay is defined here in C, values taken from the ROM.
// Its tables hold pointers to functions of this file; IDO's assembler schedules some of these
// functions differently unless the tables are defined in the same unit.
// D_808008F4_chlensflare = D_808008F0_chlensflare + 0x4 is a linker symbol in undefined_syms.us.txt.
// The extern of D_80800928_chlensflare is declared int[] to match the object.
LensFlareSprite D_808006B0_chlensflare[8] = {
    {255, 255, 100, 200, 2.0f, 0.5f, 1},
    {200, 180, 60, 180, 1.5f, 0.6f, 2},
    {255, 255, 100, 200, 2.0f, 0.7f, 3},
    {200, 180, 60, 180, 1.5f, 0.8f, 2},
    {200, 230, 70, 200, 1.0f, 0.9f, 3},
    {180, 230, 230, 180, 0.8f, 0.95f, 1},
    {180, 230, 230, 180, 0.8f, 0.98f, 2},
    {255, 235, 235, 110, 0.0f, 0.0f, 0},
};
LensFlareSprite D_80800730_chlensflare[7] = {
    {255, 255, 100, 200, 2.0f, 0.5f, 1},
    {200, 180, 60, 180, 1.5f, 0.6f, 2},
    {255, 255, 100, 200, 2.0f, 0.7f, 3},
    {200, 180, 60, 180, 1.5f, 0.8f, 2},
    {200, 230, 70, 200, 1.0f, 0.9f, 3},
    {180, 230, 230, 180, 0.8f, 0.95f, 1},
    {255, 235, 235, 110, 0.0f, 0.0f, 0},
};
LensFlareSprite D_808007A0_chlensflare[6] = {
    {255, 230, 160, 230, 2.0f, 0.7f, 1},
    {230, 230, 160, 200, 2.0f, 0.8f, 2},
    {200, 200, 230, 210, 2.0f, 0.9f, 3},
    {240, 180, 180, 220, 2.0f, 0.95f, 1},
    {240, 220, 160, 210, 2.0f, 0.97f, 2},
    {255, 255, 230, 120, 0.0f, 0.0f, 0},
};
LensFlareSprite D_80800800_chlensflare[8] = {
    {255, 255, 100, 0, 2.0f, 0.5f, 1},
    {250, 250, 100, 180, 1.21f, 0.3f, 2},
    {255, 255, 50, 180, 1.06f, 0.5f, 1},
    {255, 255, 50, 170, 1.25f, 0.7f, 2},
    {255, 255, 80, 110, 1.0f, 0.96f, 3},
    {190, 230, 230, 0, 0.8f, 0.95f, 1},
    {180, 230, 230, 0, 0.8f, 0.98f, 1},
    {255, 255, 180, 80, 0.0f, 0.0f, 0},
};
LensFlareSprite D_80800880_chlensflare[7] = {
    {255, 255, 160, 205, 0.9f, 0.6f, 3},
    {255, 255, 100, 125, 1.01f, 0.75f, 2},
    {255, 255, 150, 150, 1.11f, 0.91f, 3},
    {255, 255, 200, 230, 1.01f, 0.96f, 1},
    {200, 230, 70, 0, 1.0f, 0.9f, 3},
    {170, 230, 230, 0, 0.8f, 0.95f, 1},
    {255, 255, 155, 100, 0.71f, 0.0f, 0},
};
LensFlareMap D_808008F0_chlensflare[7] = {{184, D_80800730_chlensflare}, {256, D_80800800_chlensflare}, {310, D_80800880_chlensflare},
    {353, D_80800880_chlensflare}, {167, D_80800880_chlensflare}, {423, D_808007A0_chlensflare},
    {-1, D_808006B0_chlensflare}};
ActorData D_80800928_chlensflare = {279, 1022, 0xFFFF, 1, NULL, NULL, func_80105834, func_808000FC_chlensflare, 0, 0,
    0.0f, 0, 0, {{2, 1024}}, NULL, NULL, 0, 0, func_80800084_chlensflare, func_80107C2C,
    {{-32768, 1026}}, func_80800634_chlensflare, NULL};

s32 chlensflare_entrypoint_0(void) {
    s32 i = 0;
    s32 map = map_getCurrent();

    if (!_gcskyDll_entrypoint_3()) {
        return 0;
    }
    while (D_808008F0_chlensflare[i].map != -1) {
        if (map == D_808008F0_chlensflare[i].map) {
            return 1;
        }
        i++;
    }
    return 0;
}

void func_80800084_chlensflare(Actor* arg0) {
    s32 map = map_getCurrent();
    s32 i;

    for (i = 0; TRUE; i++) {
        if (D_808008F0_chlensflare[i].map == -1) {
            actor_mark_delete(arg0);
            return;
        }
        if (map == D_808008F0_chlensflare[i].map) {
            LENSFLARE_DATA(arg0)->index = i;
            break;
        }
    }
    LENSFLARE_DATA(arg0)->intensity = 1.01f;
}

void func_808000FC_chlensflare(Actor* arg0, GraphicsBuffers* arg1) {
    f32 pos[3];
    f32 scale[3];
    f32 dir[3];
    f32 screen[2];
    f32 t;
    f32 pad;
    s32 i;
    s32 alpha;
    s32 color[3];
    f32 point[3];
    s32 prev;
    f32 diff[3];
    f32 cam[3];
    LensFlareSprite* sprites;

    if (!func_800BFFB4(0, 4, pos)) {
        return;
    }
    func_800E8830(LENSFLARE_PROBE(arg0), pos);
    if (func_800E88AC(LENSFLARE_PROBE(arg0), screen) == 1 || arg0->unk64_20) {
        t = (mlAbsF(screen[0] - 152.0f) * mlAbsF(screen[0] - 152.0f) + mlAbsF(screen[1] - 114.0f) * mlAbsF(screen[1] - 114.0f)) / 19602.0f;
        if (LENSFLARE_DATA(arg0)->intensity < t) {
            LENSFLARE_DATA(arg0)->intensity *= 1.35f;
            if (t < LENSFLARE_DATA(arg0)->intensity) {
                LENSFLARE_DATA(arg0)->intensity = t;
            } else {
                t = LENSFLARE_DATA(arg0)->intensity;
            }
        } else {
            LENSFLARE_DATA(arg0)->intensity /= 1.35f;
            if (LENSFLARE_DATA(arg0)->intensity < t) {
                LENSFLARE_DATA(arg0)->intensity = t;
            } else {
                t = LENSFLARE_DATA(arg0)->intensity;
            }
        }
    } else {
        if (LENSFLARE_DATA(arg0)->intensity < 1.01f) {
            LENSFLARE_DATA(arg0)->intensity *= 1.35f;
        }
        if (1.0f < LENSFLARE_DATA(arg0)->intensity) {
            LENSFLARE_DATA(arg0)->intensity = 1.01f;
            return;
        }
        t = LENSFLARE_DATA(arg0)->intensity;
    }
    if (1.0f < t) {
        return;
    }
    screen[0] = 304.0f - screen[0];
    screen[1] = 228.0f - screen[1];
    func_800E40DC(screen[0], screen[1], scale, dir);
    ml_getdiff_vec3f(dir, scale, pos);
    sprites = D_808008F0_chlensflare[LENSFLARE_DATA(arg0)->index].sprites;
    for (i = 0; sprites[i].type != 0; i++) {
    }
    if (sprites[i].r != 0) {
        ml_vec3i_assign_value(color, sprites[i].r, sprites[i].g, sprites[i].b);
        func_800B99CC(arg1, sprites[i].a * (1.0f - t), color);
    }
    prev = 0;
    func_800E2588(0);
    func_800E24F8(sprites[0].r, sprites[0].g, sprites[0].b);
    func_800E2594(arg1, asset_load(0x9D2));
    for (i = 0; sprites[i].type != 0; i++) {
        alpha = sprites[i].a * (1.0f - t);
        if (alpha == prev) {
            alpha++;
        }
        prev = alpha;
        func_800E24F8(sprites[i].r, sprites[i].g, sprites[i].b);
        ml_vec3f_assign_value(scale, sprites[i].size + t, sprites[i].size + t, sprites[i].size + t);
        ml_vec3f_copy(point, pos);
        ml_vec3f_translate_scale(point, dir, sprites[i].distance);
        func_800E3980(cam);
        ml_getdiff_vec3f(diff, point, cam);
        if (400000000.0f < ml_vec3f_magnitude_sq(diff)) {
            func_800EFA98(diff, diff, 20000.0f);
            ml_vec3f_sum(point, cam, diff);
        }
        switch (sprites[i].type) {
        case 1:
            func_800E2530(0.0f);
            func_800E2720(arg1, 0, 0, point, scale, alpha);
            break;
        case 2:
            func_800E2530(45.0f);
            func_800E2720(arg1, 0, 0, point, scale, alpha);
            break;
        case 3:
            func_800E2720(arg1, 1, 0, point, scale, alpha);
            break;
        }
    }
    func_800E2A14(arg1);
    arg0->unk64_20 = FALSE;
}

s32 func_80800634_chlensflare(Actor* arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x95) {
        LENSFLARE_PROBE(arg0) = func_800E8714(0);
        return 1;
    }
    return 0;
}

ActorData* chlensflare_entrypoint_1()
{
    return &D_80800928_chlensflare;
}
