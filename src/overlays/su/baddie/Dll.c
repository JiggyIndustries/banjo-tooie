#include "su/baddieDll.h"

void subaddieDll_entrypoint_0(Actor* actor)
{
    u32 sp1C;

    if (!actor->unk0->unk12_0) {
        sp1C = func_8010A698(actor);
        actor->unk0->unk12_0 = TRUE;
        func_80103014(actor);
        func_8010A654(actor, sp1C);
    }
}

s32 subaddieDll_entrypoint_1(Actor* actor)
{
    return subaddieDll_entrypoint_2(actor, actor->position);
}

s32 subaddieDll_entrypoint_2(Actor* actor, f32 position[3])
{
    actor->unk70_25 = func_800CBC3C(position) + 1;
    if (actor->unk70_25 == 0) {
        return FALSE;
    }
    actor->unk70_4 = func_800CC338(position, actor->unk70_25 - 1, 0) + 1;
    return TRUE;
}

s32 subaddieDll_entrypoint_3(Actor* actor)
{
    s32 index;

    if (actor->unk70_25 == 0 || actor->unk70_4 == 0) {
        return FALSE;
    }
    index = func_800CC338(actor->position, actor->unk70_25 - 1, actor->unk70_4 - 1);
    if (index != -1) {
        actor->unk70_4 = index + 1;
        return TRUE;
    }
    return FALSE;
}

void subaddieDll_entrypoint_4(Actor* actor, u32 clear)
{
    if (clear) {
        actor->unk7C = 0;
    } else {
        actor->unk7C = actor_getActorData(actor)->unk18;
    }
}

s32 subaddieDll_entrypoint_5(Actor* actor, Unk80132ED0* marker)
{
    s32 index;

    if (marker->unk24_22) {
        return FALSE;
    }
    index = marker->unk18_5;
    if (func_800F52B8(index, actor->unk0) != 0xB) {
        return FALSE;
    }
    if (character_getFloorMarker(index) != actor->unk0) {
        return FALSE;
    }
    return TRUE;
}

void func_80800260_subaddieDll(Actor* actor, s32 offset)
{
    s32 delta;

    delta = globalTimer_getTimeMasked(1) ? offset : -offset;
    actor->position[0] += delta;
    actor->position[2] += delta;
}

s32 subaddieDll_entrypoint_6(Actor* actor, s32 offset)
{
    if (func_800F52B8(character_getActiveIndex(), actor->unk0) != 0xB) {
        return TRUE;
    }
    func_80800260_subaddieDll(actor, offset);
    return FALSE;
}

void subaddieDll_entrypoint_7(Actor* actor, s32 offset)
{
    func_80800260_subaddieDll(actor, offset);
}

Actor* subaddieDll_entrypoint_8(Unk80132ED0* marker)
{
    Actor* actor;

    actor = actorList_getFromMarker(marker);
    actor_disableCollision(actor);
    return actor;
}

void subaddieDll_entrypoint_9(Unk80132ED0* marker, s32 flag)
{
    flag_setValueTrue(flag);
    subaddieDll_entrypoint_8(marker);
}

void subaddieDll_entrypoint_10(PropId propId, s16 bounds[4])
{
    s32 ids[2];
    s32 i;
    Prop* props[2];
    s32 a;
    s32 b;

    ids[0] = propId;
    ids[1] = -1;
    _gccubesearch_entrypoint_7(ids, props, 2);
    for (i = 0; i < 2; i++) {
        a = props[0]->position[i * 2];
        b = props[1]->position[i * 2];
        bounds[i] = (a < b) ? a : b;
        bounds[i + 2] = (b < a) ? a : b;
    }
}

s32 subaddieDll_entrypoint_11(Actor* actor, s32 angle, s32 distance)
{
    f32 position[3];

    if (actor->unk70_25 == 0) {
        return TRUE;
    }
    ml_vec3f_copy(position, actor->position);
    ml_translateAngleDist(position, angle, distance);
    if (func_800CC338(position, actor->unk70_25 - 1, actor->unk70_4 - 1) == -1) {
        return FALSE;
    }
    return TRUE;
}

void subaddieDll_entrypoint_12(s16 bounds[4], s16 out[2])
{
    out[0] = rand_iBounded(bounds[0], bounds[2]);
    out[1] = rand_iBounded(bounds[1], bounds[3]);
}
