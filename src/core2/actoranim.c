// Actor animation API on top of anctrl: plays entries of the actor's animation table, with
// getters/setters, a sound-on-frame helper and skeleton bone transform helpers.
#include "core2/actoranim.h"
#include "core1/init.h"
#include "core2/anim/anim_defrag.h"
#include "core2/cheat.h"
#include "core2/anim/boneoverride.h"

f32 func_8008B2AC(AnimCtrl *);
void func_8008B2DC(AnimCtrl *, f32);
AnimMtxList **func_800DF330(void);

ActorAnimation *__actor_getAnimationTable(Actor *arg0);

// func_80101BE0
s32 __subaddie_set_state(Actor *actor, u32 index)
{
    ActorAnimation *table;
    AnimCtrl *anim_ctrl;
    table = __actor_getAnimationTable(actor);

    actor->unk70_10 = index;
    if (table == 0) {
        return 0;
    }
    if (table[index].anim_index != 0) {
        anim_ctrl = func_80104248(actor);
        if (anim_ctrl == 0) {
            anim_ctrl = func_801042B8(actor);
            anctrl_reset(anim_ctrl);
        }
        if (anctrl_getPlaybackType(anim_ctrl) == 3) {
            anctrl_setPlaybackType(anim_ctrl, 2);
        }
        anctrl_setIndex(anim_ctrl, table[index].anim_index);
        anctrl_setDuration(anim_ctrl, table[index].duration);
        func_8008B188(anim_ctrl, 1);
    } else {
        func_80104328(actor);
    }
    return 1;
}

void func_80101CDC(Actor *actor, f32 duration)
{
    AnimCtrl *anim_ctrl = func_80104248(actor);
    if (anim_ctrl)
        anctrl_setDuration(anim_ctrl, duration);
}

f32 func_80101D0C(Actor *actor)
{
    AnimCtrl *anim_ctrl;
    anim_ctrl = func_80104248(actor);
    if (anim_ctrl) {
        return func_8008B2AC(anim_ctrl);
    }
    return 0.0f;
}

void func_80101D4C(Actor *actor)
{
    AnimCtrl *anim_ctrl;
    anim_ctrl = func_80104248(actor);
    if (anim_ctrl != 0) {
        anctrl_setPlaybackType(anim_ctrl, 1);
    }
}

void func_80101D7C(Actor *actor)
{
    AnimCtrl *anim_ctrl = func_80104248(actor);
    if (anim_ctrl != NULL) {
        anctrl_setPlaybackType(anim_ctrl, 2);
    }
}

void func_80101DAC(Actor *actor, s32 value)
{
    AnimCtrl *anim_ctrl;
    anim_ctrl = func_80104248(actor);
    if (anim_ctrl != 0) {
        func_8008B4A8(anim_ctrl, value);
    }
}

s32 func_80101DDC(Actor *actor)
{
    AnimCtrl *anim_ctrl = func_80104248(actor);
    if (anim_ctrl == 0) {
        return 0;
    }
    return anctrl_isStopped(anim_ctrl);
}

s32 func_80101E14(Actor *actor, f32 frame)
{
    AnimCtrl *anim_ctrl;
    anim_ctrl = func_80104248(actor);
    if (!anim_ctrl) {
        return 0;
    }
    return anctrl_isAt(anim_ctrl, frame);
}

s32 func_80101E4C(Actor *actor, f32 *frames)
{
    f32 *cursor;
    s32 i;
    cursor = frames;
    i = 0;
    if (*frames != -1.0f) {
        while (1) {
            if (func_80101E14(actor, *cursor) != 0) {
                return i + 1;
            }
            i++;
            cursor++;
            if (*cursor == -1.0f) {
                break;
            }
        }
    }
    return 0;
}

void func_80101EE4(Actor *actor, f32 timer)
{
    AnimCtrl *anim_ctrl;
    anim_ctrl = func_80104248(actor);
    if (anim_ctrl != 0) {
        func_8008B10C(anim_ctrl, timer);
        func_8008B2DC(anim_ctrl, timer);
    }
}

f32 func_80101F24(Actor *actor)
{
    AnimCtrl *anim_ctrl = func_80104248(actor);
    if (anim_ctrl != 0) {
        return anctrl_getAnimTimer(anim_ctrl);
    }
    return 0.0f;
}

s32 func_80101F64(Actor *actor, s32 index)
{
    ActorAnimation *table;
    AnimCtrl *anim_ctrl;
    table = __actor_getAnimationTable(actor);
    anim_ctrl = func_80104248(actor);
    if (anim_ctrl == 0)
        return 1;
    if (table != 0)
        return anctrl_getIndex(anim_ctrl) != table[index].anim_index;
    return 1;
}

// subaddie_set_state?
void func_80101FDC(Actor* arg0, u32 arg1)
{
    s32 sp1C;
    AnimCtrl* temp_v0;

    sp1C = func_80101F64(arg0, arg1);
    if (__subaddie_set_state(arg0, arg1) != 0)
    {
        temp_v0 = func_80104248(arg0);
        if ((temp_v0 != NULL) && (sp1C != 0))
        {
            anctrl_start(temp_v0);
        }
    }
}

f32 func_8010203C(Actor *actor, s32 index)
{
    ActorAnimation *table;

    table = __actor_getAnimationTable(actor);

    if (table == 0) {
        return 0.0f;
    }

    return table[index].duration;
}

void func_80102078(Actor *actor, f32 value)
{
    AnimCtrl *anim_ctrl;
    anim_ctrl = func_80104248(actor);

    if (anim_ctrl != 0) {
        func_8008B1C8(anim_ctrl, value);
    }
}

void func_801020A8(Actor *actor)
{
    AnimCtrl *anim_ctrl;
    anim_ctrl = func_80104248(actor);

    if (anim_ctrl != 0) {
        func_8008B1C8(anim_ctrl, 0.2f);
    }
}

void func_801020DC(Actor *actor, s32 smooth)
{
    AnimCtrl *anim_ctrl;
    anim_ctrl = func_80104248(actor);

    if (anim_ctrl != NULL) {
        anctrl_setSmoothTransition(anim_ctrl, smooth == 1 ? 1 : 0);
    }
}

s32 func_80102128(Actor *actor, s32 param_1, s32 param_2, f32 chance, s32 index)
{
    if ((globalTimer_getTimeMasked(param_1) == param_2) && (rand_percentChance(chance) != 0)) {
        if (index != -1) {
            func_80102424(actor, index);
        }
        return 1;
    }

    return 0;
}

void func_80102190(Actor *actor, s32 clear)
{
    if (clear != 0) {
        actor->unk74_27 = 0;
    } else {
        actor->unk74_27 = 1;
    }
}

int func_801021BC(Actor *actor, s32 index)
{
    ActorAnimation *table = __actor_getAnimationTable(actor);
    return table != 0 && table[index].anim_index != 0;
}

void func_80102204(Actor *actor)
{
    ModelBin *unk_0;
    DbAnim *unk_1;
    BoneTransformList *unk_2;
    AnimMtxList **unk_3;
    VertexList *unk_4;
    AnimCtrl *anim_ctrl;

    anim_ctrl = func_80104248(actor);

    if (anim_ctrl != 0) {
        unk_0 = actor_getModel(actor->unk0);
        func_8008B304(anim_ctrl);
        unk_2 = func_8008B4D4(anim_ctrl);
        unk_3 = func_800DF330();
        unk_4 = actor_getCurrentVertexList(actor, unk_0);
        unk_1 = func_800B26F0(unk_0);
        animMtxList_setBoned(unk_3, modelbin_getSkeleton(unk_0), unk_2);
        _dbanim_entrypoint_0(unk_1, unk_4, *unk_3);
        if (actor->unk70_24) {
            _dbanim_entrypoint_0(unk_1, func_80103D00(actor, unk_0), *unk_3);
        }
        modelRender_setBoneTransformList(NULL);
        func_800DF72C(NULL);
    }
}

s32 func_801022E4(Actor *actor)
{
    AnimCtrl *anim_ctrl;
    anim_ctrl = func_80104248(actor);

    if (anim_ctrl != 0) {
        return anctrl_getIndex(anim_ctrl);
    }

    return 0;
}

s32 func_80102320(Actor *actor, f32 start, f32 end)
{
    AnimCtrl *anim_ctrl;
    f32 timer;
    anim_ctrl = func_80104248(actor);

    if (anim_ctrl != 0) {
        timer = anctrl_getAnimTimer(anim_ctrl);
        return ((start <= timer) && (timer <= end)) ? 1 : 0;
    }

    return 0;
}

// func_80102394
ActorAnimation *__actor_getAnimationTable(Actor *arg0)
{
    if (arg0->unk79_3)
    {
        event_sendToActor(arg0, EVENT_99_GET_ANIMATIONS, 0);
        return event_getPointer();
    }
    return actor_getActorData(arg0)->unk8;
}

s32 func_801023E4(Actor *actor, s32 index)
{
    ActorAnimation *table;
    table = __actor_getAnimationTable(actor);

    if (!table) {
        return 0;
    }

    return table[index].flags;
}

void func_80102424(Actor *actor, s32 index)
{
    ActorAnimation *table;
    AnimCtrl *anim_ctrl;
    s32 pre_flags;
    s32 flags;
    table = __actor_getAnimationTable(actor);
    anim_ctrl = func_80104248(actor);

    if (anim_ctrl && table) {
        pre_flags = table[index].flags;
        anctrl_setSmoothTransition(anim_ctrl, pre_flags & 0x200 ? 0 : 1);
    }

    func_80101FDC(actor, index);
    anim_ctrl = func_80104248(actor);

    if (anim_ctrl) {
        flags = table[index].flags;
        if (flags & 1) {
            anctrl_setPlaybackType(anim_ctrl, 2);
            func_8008B4A8(anim_ctrl, flags & 0x100 ? 0 : 1);
        }
        if (flags & 2)
            anctrl_setPlaybackType(anim_ctrl, 1);
        if (flags & 4)
            anctrl_setPlaybackType(anim_ctrl, 3);
        if (flags & 8)
            func_8008B188(anim_ctrl, 1);
        if (flags & 0x10)
            func_8008B188(anim_ctrl, 0);
        if (flags & 0x800)
            func_8008B188(anim_ctrl, rand_percentChance(0.5f) ? 1 : 0);
        if (flags & 0x40)
            func_8008B10C(anim_ctrl, 0);
        if (flags & 0x80)
            func_8008B10C(anim_ctrl, 0.999f);
        if (flags & 0x400)
            func_8008B10C(anim_ctrl, rand_f());
        func_80102190(actor, flags & 0x20 ? 1 : 0);
    }
}

Unkfunc_800E0960_1 *func_8010262C(Unk80132ED0 *desc, u32 param_1)
{
    Unkfunc_800E0960_1 *result;
    AnimMtxList *unk_0;
    s16 unk_1;
    s16 id;
    id = desc->unk10;
    result = NULL;

    if (id && param_1) {
        unk_0 = func_800AE080(id);
        result = func_800AE6BC(unk_0);
        if (!result) {
            unk_1 = func_800E09B8(param_1);
            func_800AE6FC(unk_0, unk_1);
            result = func_800E0A28(unk_1);
        }
        func_800E0ACC(result);
        func_800E0AF0(result, 1.0f);
    }

    return result;
}

void func_801026CC(Actor *actor, Vec3f params, f32 value)
{
    f32 duration;
    if (cheat_isActive(8))
        value *= 1.5f;
    if (value < 100.0f)
        duration = params.pos.x;
    else
        duration = (value - 100.0f) * params.pos.y + params.pos.x;
    if (duration < params.pos.z)
        duration = params.pos.z;
    func_80101CDC(actor, duration);
}
