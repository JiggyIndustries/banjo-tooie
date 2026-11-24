#include "ch/drips.h"

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 height;
    /* 0x10 */ u8 inWater;
} DripsPoint;

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ s16 radius;
} DripsArea;

void func_80800260_chdrips(Actor* arg0);
void func_808005CC_chdrips(Actor* arg0);
void func_80800394_chdrips(Actor* arg0);

ActorData D_80800610_chdrips = {744, 881, 0, 1, NULL, func_80800260_chdrips, func_80105834, func_8010A730, 0, 0,
    0.0f, 0, 0, {{8, 5}}, func_808005CC_chdrips, NULL, 0, 0, func_80800394_chdrips,
    func_80107C2C, {{-32768, 514}}, NULL, 0, 0};
s32 D_80800658_chdrips[16] = {0x1D09DA, 0x20FFFF, 0xFEB4001B, 0xFAECFAEC, 0x70001, 0x150000, 0xCC0022, 0x5000A,
    0x50005, 0x2B0200, 0x2000016, 0x1000002C, 0xFFA600C8, 0xFFA6005A, 0x15E005A,
    0x51A0000};
s32 D_80800698_chdrips[10] = {0x1D09F3, 0x20FFFF, 0xFEB4001B, 0xFD44FD44, 0x70001, 0x220005, 0xA0014, 0x190000, 0, 0};

ActorData* chdrips_entrypoint_0()
{
    return &D_80800610_chdrips;
}

void chdrips_entrypoint_1(s32 arg0, f32* arg1)
{
    func_800C4140((((u16)(u32)(rand_fBounded(1.0f, 1.4f) * 1023.0f)) << 21) + 0xBBD53, arg1, 0x5DC012C);
    _fxripple_entrypoint_0(0, arg1);
}

void chdrips_entrypoint_2(s32 arg0, f32* arg1)
{
    s32 fx;

    fx = func_800B53A4(5);
    func_800BA6B0(fx, -50, 0, -50, 50, 0, 50);
    func_800BA4D0(fx, (s16)arg1[1]);
    func_800BABB8(fx, arg1, NULL, 1.0f, D_80800658_chdrips);
    func_800C4140((((u16)(u32)(rand_fBounded(1.0f, 1.4f) * 1023.0f)) << 21) + 0xBBD52, arg1, 0x5DC012C);
}

void func_80800260_chdrips(Actor* arg0)
{
    DripsPoint* point;
    s32 fx;

    if (rand_percentChance(arg0->rotation[1] * 0.333f * 0.0027777778f)) {
        point = actor_getAdditionalMem(arg0, 0);
        fx = func_800B53A4(1);
        point += arg0->unk6C_0;
        if (point->inWater) {
            func_800BA544(fx, &_chdrips_entrypoint_1);
        } else {
            func_800BA544(fx, &_chdrips_entrypoint_2);
        }
        func_800BA4D0(fx, (s16)point->height);
        func_800BABB8(fx, point->position, NULL, 1.0f, D_80800698_chdrips);
        func_800BA22C(fx, 1);
        arg0->unk6C_0 = rand_iBounded(0, arg0->unk74_7);
    }
}

void func_80800394_chdrips(Actor* arg0)
{
    DripsPoint* point;
    DripsArea* area;
    s32 count;
    f32 waterY;
    s32 i;
    f32 angle;

    if (arg0->unk70_25 == 0) {
        func_800FFA88(arg0->unk0);
        return;
    }
    if ((s32)arg0->unk74_7 < 51) {
        arg0->unk74_7 = 60;
    }
    arg0->unk74_7 = arg0->unk74_7 - 50;
    func_80100074(arg0, 0, arg0->unk74_7 * sizeof(DripsPoint));
    point = actor_getAdditionalMem(arg0, 0);
    count = func_800CC5F4(arg0->unk70_25 - 1);
    for (i = 0; i < (s32)arg0->unk74_7; i++) {
        area = func_800CC63C(arg0->unk70_25 - 1, rand_iBounded(0, count));
        angle = rand_fBounded(0.0f, 359.0f);
        ml_vec3f_getVecFromYaw(point->position, angle, rand_fBounded(0.0f, area->radius));
        ml_vec3f_add(point->position, area->position);
        if (!_subaddie3d_entrypoint_0(point->position, 0.0f, -5000.0f, &point->height)) {
            point->height = area->position[1];
        }
        if (!_subaddie3d_entrypoint_1(point->position, 0.0f, -5000.0f, &waterY)) {
            waterY = point->height - 50.0f;
        }
        if (point->height < waterY) {
            point->height = waterY;
            point->inWater = TRUE;
        } else {
            point->inWater = FALSE;
        }
        point++;
    }
}

void func_808005CC_chdrips(Actor* arg0)
{
    func_80100074(arg0, 0, 0);
}
