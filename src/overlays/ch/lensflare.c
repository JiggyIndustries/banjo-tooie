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
u32 D_808006B0_chlensflare[32] = {
    0xFFFF64C8, 0x40000000, 0x3F000000, 0x1000000, 0xC8B43CB4, 0x3FC00000, 0x3F19999A, 0x2000000,
    0xFFFF64C8, 0x40000000, 0x3F333333, 0x3000000, 0xC8B43CB4, 0x3FC00000, 0x3F4CCCCD, 0x2000000,
    0xC8E646C8, 0x3F800000, 0x3F666666, 0x3000000, 0xB4E6E6B4, 0x3F4CCCCD, 0x3F733333, 0x1000000,
    0xB4E6E6B4, 0x3F4CCCCD, 0x3F7AE148, 0x2000000, 0xFFEBEB6E, 0x0,        0x0,        0x0};
u32 D_80800730_chlensflare[28] = {
    0xFFFF64C8, 0x40000000, 0x3F000000, 0x1000000,  0xC8B43CB4, 0x3FC00000, 0x3F19999A,
    0x2000000,  0xFFFF64C8, 0x40000000, 0x3F333333, 0x3000000,  0xC8B43CB4, 0x3FC00000,
    0x3F4CCCCD, 0x2000000,  0xC8E646C8, 0x3F800000, 0x3F666666, 0x3000000,  0xB4E6E6B4,
    0x3F4CCCCD, 0x3F733333, 0x1000000,  0xFFEBEB6E, 0x0,        0x0,        0x0};
u32 D_808007A0_chlensflare[24] = {
    0xFFE6A0E6, 0x40000000, 0x3F333333, 0x1000000, 0xE6E6A0C8, 0x40000000, 0x3F4CCCCD, 0x2000000,
    0xC8C8E6D2, 0x40000000, 0x3F666666, 0x3000000, 0xF0B4B4DC, 0x40000000, 0x3F733333, 0x1000000,
    0xF0DCA0D2, 0x40000000, 0x3F7851EC, 0x2000000, 0xFFFFE678, 0x0,        0x0,        0x0};
u32 D_80800800_chlensflare[32] = {
    0xFFFF6400, 0x40000000, 0x3F000000, 0x1000000, 0xFAFA64B4, 0x3F9AE148, 0x3E99999A, 0x2000000,
    0xFFFF32B4, 0x3F87AE14, 0x3F000000, 0x1000000, 0xFFFF32AA, 0x3FA00000, 0x3F333333, 0x2000000,
    0xFFFF506E, 0x3F800000, 0x3F75C28F, 0x3000000, 0xBEE6E600, 0x3F4CCCCD, 0x3F733333, 0x1000000,
    0xB4E6E600, 0x3F4CCCCD, 0x3F7AE148, 0x1000000, 0xFFFFB450, 0x0,        0x0,        0x0};
u32 D_80800880_chlensflare[28] = {
    0xFFFFA0CD, 0x3F666666, 0x3F19999A, 0x3000000,  0xFFFF647D, 0x3F8147AE, 0x3F400000,
    0x2000000,  0xFFFF9696, 0x3F8E147B, 0x3F68F5C3, 0x3000000,  0xFFFFC8E6, 0x3F8147AE,
    0x3F75C28F, 0x1000000,  0xC8E64600, 0x3F800000, 0x3F666666, 0x3000000,  0xAAE6E600,
    0x3F4CCCCD, 0x3F733333, 0x1000000,  0xFFFF9B64, 0x3F35C28F, 0x0,        0x0};
LensFlareMap D_808008F0_chlensflare[7] = {{184, D_80800730_chlensflare}, {256, D_80800800_chlensflare}, {310, D_80800880_chlensflare},
    {353, D_80800880_chlensflare}, {167, D_80800880_chlensflare}, {423, D_808007A0_chlensflare},
    {-1, D_808006B0_chlensflare}};
ActorData D_80800928_chlensflare = {279, 1022, 0xFFFF, 1, NULL, NULL, func_80105834, func_808000FC_chlensflare, 0, 0,
    0.0f, 0, 0, {{2, 1024}}, NULL, NULL, 0, 0, func_80800084_chlensflare, func_80107C2C,
    {{-32768, 1026}}, func_80800634_chlensflare, 0, 0};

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
