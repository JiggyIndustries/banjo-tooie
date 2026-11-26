#include "core2/1EE0310.h"

Unk800B3310 *D_80136EF0;

void func_80106A20(void) {
}

void func_80106A28(void) {
    if (D_80136EF0 != NULL) {
        func_800B3370(D_80136EF0);
        D_80136EF0 = NULL;
    }
}

void func_80106A60(void)
{
    if(D_80136EF0)
    {
       D_80136EF0 = func_800B38E8(D_80136EF0);
    }
}

// Chooses the model lighting mode for the actor at draw time and sets its vertex buffer.
void func_80106A98(Actor* actor, ModelBin *unk_1)
{
    Unk800B3310 *lights;
    if (actor->unk7A_6) {
        if (actor->unk94_15) {
            func_800DF660(3, actor->unk7A_6, NULL, actor->alpha);
            func_800DF720(func_80100AC4(actor->unk60));
            return;
        }
        if (actor->unk74_25) {
            func_800DF660(2, actor->unk7A_6, NULL, actor->alpha);
            func_800DF720(func_80100AC4(actor->unk60));
            return;
        }
        lights = func_80106C4C(actor);
        if (!func_800B27A0((unk_1))) {
            actor->unk7A_6 = 0;
            actor->unk74_6 = 0;
            return;
        }
        if (lights)
            func_800DF660(1, 0, lights, actor->alpha);
        else
            func_800DF660(1, actor->unk74_6 ? -(s32) actor->unk7A_6 : (s32) actor->unk7A_6, NULL,
                          actor->alpha);
        func_800DF720(func_80100AC4(actor->unk60));
        return;
    }
    if (actor->unk78_1)
        func_800DF5D8(actor->unk98, actor->unk99, actor->unk9A, actor->alpha);
}

Unk800B3310 *func_80106C08(void) {
    if (D_80136EF0 == NULL) {
        D_80136EF0 = func_800B3310(6);
    }
    return D_80136EF0;
}

Unk800B3310 *func_80106C4C(Actor* arg0) {
    f32 sp64[3];
    s32 pad1;
    s32 count;
    s32 sp50[3];
    Unk800B3310Entry* first;
    Unk800B3310Entry* cur;
    s32 pad2;
    f32 sp38[3];
    s32 sp2C[3];
    Unk800B3310 *handle;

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

void func_80106D60(Actor* arg0, Unk800B3310 *arg1, s32* arg2) {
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
