#include "su/baddiefade.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
} BaddieFadeData;

#define BADDIEFADE_DATA(a) ((BaddieFadeData *) (a)->actorData)

void func_80800450_subaddiefade(s32* dst, s32* src);

s32 subaddiefade_entrypoint_0(Actor* actor)
{
    return actor->alpha;
}

void subaddiefade_entrypoint_1(Actor* actor, s32 alpha)
{
    actor->alpha = alpha;
    actor->unk79_0 = 0;
}

void subaddiefade_entrypoint_2(Actor* actor)
{
    actor->alpha = 0;
    actor->unk79_0 = 1;
}

void subaddiefade_entrypoint_3(Actor* actor)
{
    actor->unk79_0 = 2;
}

void subaddiefade_entrypoint_4(Actor* actor)
{
    actor->unk79_0 = 1;
}

void subaddiefade_entrypoint_5(Actor* actor)
{
    actor->unk79_0 = 3;
}

void subaddiefade_entrypoint_6(Actor* actor, s32 delta)
{
    s32 alpha;

    alpha = actor->alpha + delta;
    actor->alpha = (((alpha > 255) ? 255 : alpha) < 0) ? 0 : ((alpha > 255) ? 255 : alpha);
}

void subaddiefade_entrypoint_7(Actor* actor)
{
    if (actor->unk74_4) {
        BADDIEFADE_DATA(actor)->unk4 += time_getDelta();
        if (BADDIEFADE_DATA(actor)->unk0 < BADDIEFADE_DATA(actor)->unk4) {
            BADDIEFADE_DATA(actor)->unk4 = BADDIEFADE_DATA(actor)->unk0;
        }
        switch (actor->unk79_0) {
            case 1:
                if (0.0f != BADDIEFADE_DATA(actor)->unk0) {
                    actor->alpha = (s32)((BADDIEFADE_DATA(actor)->unk4 / BADDIEFADE_DATA(actor)->unk0) * 255.0f);
                } else {
                    actor->alpha = 255;
                }
                if (actor->alpha == 255) {
                    actor->unk79_0 = 0;
                }
                break;
            case 2:
                if (0.0f != BADDIEFADE_DATA(actor)->unk0) {
                    actor->alpha = 255 - (s32)((BADDIEFADE_DATA(actor)->unk4 / BADDIEFADE_DATA(actor)->unk0) * 255.0f);
                } else {
                    actor->alpha = 0;
                }
                if (actor->alpha == 0) {
                    actor->unk79_0 = 0;
                }
                break;
        }
    } else {
        switch (actor->unk79_0) {
            case 1:
                actor->alpha = (actor->alpha + 7 > 255) ? 255 : actor->alpha + 7;
                if (actor->alpha == 255) {
                    actor->unk79_0 = 0;
                }
                break;
            case 2:
                actor->alpha = (actor->alpha - 7 < 0) ? 0 : actor->alpha - 7;
                if (actor->alpha == 0) {
                    if (!func_80107070(actor, 3)) {
                        actor_mark_delete(actor);
                    }
                }
                break;
            case 3:
                actor->alpha = (actor->alpha - 7 < 0) ? 0 : actor->alpha - 7;
                if (actor->alpha == 0) {
                    actor->unk79_0 = 0;
                }
                break;
        }
    }
}

void subaddiefade_entrypoint_8(Actor* actor, s32 alpha)
{
    actor->alpha = ml_clamp_i(alpha, 0, 255);
}

void subaddiefade_entrypoint_9(Actor* actor, s32* color)
{
    func_800F2EE0(color, actor->color);
}

void subaddiefade_entrypoint_10(Actor* actor, s32* color)
{
    func_800F2EFC(color, actor->color);
}

void subaddiefade_entrypoint_11(Actor* actor, s32* color)
{
    s32 gray[3];

    if (actor->unk70_2) {
        func_80800450_subaddiefade(gray, color);
        func_800F2F20(actor->color, gray);
    } else {
        func_800F2F20(actor->color, color);
    }
}

void subaddiefade_entrypoint_12(Actor* actor, s32 r, s32 g, s32 b)
{
    s32 color[3];

    ml_vec3i_assign_value(color, r, g, b);
    subaddiefade_entrypoint_11(actor, color);
}

void subaddiefade_entrypoint_13(Actor* actor, s32* color)
{
    s32 gray[3];

    if (actor->unk70_2) {
        func_80800450_subaddiefade(gray, color);
        func_800F2F20(actor->color, gray);
    } else {
        func_800F2F3C(actor->color, color);
    }
}

void func_80800450_subaddiefade(s32* dst, s32* src)
{
    s32 gray;

    gray = (src[0] + src[1] + src[2]) / 3.0f;
    dst[0] = gray;
    dst[1] = gray;
    dst[2] = gray;
}

void subaddiefade_entrypoint_14(Actor* actor)
{
    s32 color[3];

    func_800C87DC(color);
    subaddiefade_entrypoint_11(actor, color);
}
