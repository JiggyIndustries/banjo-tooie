#include "su/baddiedraw25d.h"

void subaddiedraw25d_entrypoint_0(Actor* arg0)
{
    arg0->unk7C_12 = TRUE;
}

void subaddiedraw25d_entrypoint_1(Actor* arg0, GraphicsBuffers* arg1)
{
    f32 scale[3];
    f32 rotation[3];
    Unk80132ED0* marker;
    ImageStruct* sprite;

    marker = arg0->unk0;
    sprite = func_80103AE4(marker);
    scale[0] = scale[1] = scale[2] = arg0->scale;
    ml_vec3f_assign_value(rotation, arg0->rotation[0], arg0->rotation[1], 0.0f);
    if (arg0->unk79_0) {
        func_800E257C(arg0->alpha);
        func_800E2588(1);
    } else if (func_800AF5A8(sprite) & 0xB00) {
        func_800E2588(1);
    } else {
        func_800E2588(3);
    }
    if (arg0->unk7A_1) {
        func_800E24F8(arg0->unk98, arg0->unk99, arg0->unk9A);
    }
    subaddiedraw25d_entrypoint_3(arg0);
    func_800E24E4((s32)_subaddiedraw25d_entrypoint_0, (s32)arg0);
    func_800E2C54(arg1, sprite, marker->unk0->unkA_11, marker->unk0->unkA_5, arg0->position, rotation, scale);
}

void subaddiedraw25d_entrypoint_2(Actor* arg0, GraphicsBuffers* arg1)
{
    f32 scale[3];
    Unk80132ED0* marker;
    ImageStruct* sprite;

    marker = arg0->unk0;
    sprite = func_80103AE4(marker);
    scale[0] = scale[1] = scale[2] = arg0->scale;
    if (arg0->unk79_0) {
        func_800E257C(arg0->alpha);
        func_800E2588(1);
    } else if (func_800AF5A8(sprite) & 0xB00) {
        func_800E2588(1);
    } else {
        func_800E2588(3);
    }
    if (arg0->unk7A_1) {
        func_800E24F8(arg0->unk98, arg0->unk99, arg0->unk9A);
    }
    subaddiedraw25d_entrypoint_3(arg0);
    func_800E24E4((s32)_subaddiedraw25d_entrypoint_0, (s32)arg0);
    func_800E2AA4(arg1, sprite, marker->unk0->unkA_11, marker->unk0->unkA_5, arg0->position, scale);
}

void subaddiedraw25d_entrypoint_3(Actor* arg0)
{
    s32 unk1A;

    func_800E24C0(arg0->unk70_20);
    unk1A = actor_getActorData(arg0)->unk1A;
    if (unk1A) {
        func_800E249C(unk1A);
    } else if (!arg0->unk0->unk12_0) {
        func_800E249C(func_800D2F20());
    }
}
