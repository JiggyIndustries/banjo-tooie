#include "core2/1EE0310.h"

extern void* D_80136EF0;

typedef struct {
    u8 pad0[0x60];
    s16 id;
    u8 pad1[0x12];
    u32 unused0 : 6, flat : 1, unused1 : 18, negative : 1, unused2 : 6;
    u32 unused3 : 24, count : 2, unused4 : 4, active : 1, unused5 : 1;
    u8 pad2[0x1A];
    s16 mode;
    u8 red, green, blue, alpha;
} LocalActor_80106A98;

void func_80106A20(void) {
}

void func_80106A28(void) {
    if (D_80136EF0 != NULL) {
        func_800B3370(D_80136EF0);
        D_80136EF0 = NULL;
    }
}

void func_80106A60()
{
    if(D_80136EF0)
    {
       D_80136EF0 = func_800B38E8(D_80136EF0);
    }
}

// Chooses the model lighting mode for the actor at draw time and sets its vertex buffer.
void func_80106A98(Actor* actor, void* unk_1)
{
    s32 lights;
    if (((LocalActor_80106A98 *)actor)->count) {
        if (((s32) ((LocalActor_80106A98 *)actor)->mode >> 15) != 0) {
            func_800DF660(3, ((LocalActor_80106A98 *)actor)->count, 0, ((LocalActor_80106A98 *)actor)->alpha);
            func_800DF720(func_80100AC4(((LocalActor_80106A98 *)actor)->id));
            return;
        }
        if (((LocalActor_80106A98 *)actor)->flat) {
            func_800DF660(2, ((LocalActor_80106A98 *)actor)->count, 0, ((LocalActor_80106A98 *)actor)->alpha);
            func_800DF720(func_80100AC4(((LocalActor_80106A98 *)actor)->id));
            return;
        }
        lights = func_80106C4C(((LocalActor_80106A98 *)actor));
        if (!func_800B27A0(((s32)unk_1))) {
            ((LocalActor_80106A98 *)actor)->count = 0;
            ((LocalActor_80106A98 *)actor)->negative = 0;
            return;
        }
        if (lights)
            func_800DF660(1, 0, lights, ((LocalActor_80106A98 *)actor)->alpha);
        else
            func_800DF660(1, ((LocalActor_80106A98 *)actor)->negative ? -(s32) ((LocalActor_80106A98 *)actor)->count : (s32) ((LocalActor_80106A98 *)actor)->count, 0,
                          ((LocalActor_80106A98 *)actor)->alpha);
        func_800DF720(func_80100AC4(((LocalActor_80106A98 *)actor)->id));
        return;
    }
    if (((LocalActor_80106A98 *)actor)->active)
        func_800DF5D8(((LocalActor_80106A98 *)actor)->red, ((LocalActor_80106A98 *)actor)->green, ((LocalActor_80106A98 *)actor)->blue, ((LocalActor_80106A98 *)actor)->alpha);
}

void* func_80106C08(void) {
    if (D_80136EF0 == NULL) {
        D_80136EF0 = func_800B3310(6);
    }
    return D_80136EF0;
}

void* func_80106C4C(Actor* arg0) {
    f32 sp64[3];
    s32 pad1;
    s32 count;
    s32 sp50[3];
    Unk800B3310Entry* first;
    Unk800B3310Entry* cur;
    s32 pad2;
    f32 sp38[3];
    s32 sp2C[3];
    void* handle;

    if (!arg0->unk78_1) {
        return NULL;
    }
    _subaddiefade_entrypoint_9(arg0, sp50);
    handle = func_80106C08();
    func_80106D60(arg0, handle, sp50);
    count = func_800B3494(handle, sp64, func_80103F38(arg0, sp64));
    func_800B37A4(handle, &first, &cur);
    if (count < arg0->unk7A_6 && arg0->unk74_6) {
        func_800C8960(sp2C, sp38);
        func_80106DA4(sp2C, sp50);
        func_800B36C0(handle, sp38, sp2C, count ? first->unk18 : 500.0f);
    }
    return handle;
}

void func_80106D60(Actor* arg0, void* arg1, s32* arg2) {
    s32 sp1C[3];

    func_800C87B8(sp1C);
    func_80106DA4(sp1C, arg2);
    func_800B38A8(arg1, sp1C);
}

void func_80106DA4(s32* arg0, s32* arg1) {
    s32 i;

    for (i = 0; i < 3; i++) {
        arg0[i] = (arg0[i] * arg1[i]) >> 8;
    }
}
