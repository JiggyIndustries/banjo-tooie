#include "su/freezy.h"

s16 D_80800300_sufreezy[10] = {19, SFX_52B_FREEZE, 24, 1, 1250, 2500, 13, 230, 281, 0};
s16 D_80800314_sufreezy[10] = {19, SFX_48D_GLASS_BREAKING_7, 24, 1, 1250, 2500, 13, 307, 332, 0};
s16 D_80800328_sufreezy[36] = {
    29, ASSET_75E_MODEL_ICE_SHARD, 22, 5510, 43, 307, 409, 39, 200, 200, 400, 400, 45, 500, 600, 27, -1000, -800, 34,
    256, 307, 128, 153, 21, 0, 204, 14, 30, 50, 7, 0, 0, 0, 0, 0, 0
};

void sufreezy_entrypoint_0(Actor* arg0)
{
    arg0->unk58 = rand_fBounded(6.0f, 10.0f);
}

void sufreezy_entrypoint_1(Actor* arg0)
{
    sufreezy_entrypoint_0(arg0);
}

void sufreezy_entrypoint_2(Actor* arg0)
{
    Actor* linked;

    linked = _subaddielink_entrypoint_4(actor_getAdditionalMem(arg0, 1));
    actor_disableCollision(arg0);
    if (linked) {
        linked->unk7A_2 = 0;
        func_80102190(linked, 0);
        actor_enableCollision(linked);
        event_sendToActor(linked, EVENT_04_UNFROZEN, 0);
    }
    _subaddielink_entrypoint_0(actor_getAdditionalMem(arg0, 1));
}

void sufreezy_entrypoint_3(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_2(arg0, NULL, D_80800300_sufreezy);
}

void sufreezy_entrypoint_4(Unk80132ED0* marker, s32 arg1)
{
    Actor* actor;

    actor = actorList_getFromMarker(marker);
    func_800BBCB8(actor->position, actor->position, actor->scale, arg1, D_80800328_sufreezy);
    _subaddieaudioquick_entrypoint_2(actor, NULL, D_80800314_sufreezy);
    func_801094E0(actor->position, actor->scale * 1.4f);
}

void sufreezy_entrypoint_5(Unk80132ED0* marker, Unk80132ED0* other)
{
    actor_disableCollision(actorList_getFromMarker(marker));
    if (_sueggmisc_entrypoint_0(other)) {
        event_sendToActorByMarker(other, EVENT_05_EXPLODE, 0);
    }
}

void sufreezy_entrypoint_6(Unk80132ED0* marker, s32 arg1)
{
    Actor* actor;

    actor = actorList_getFromMarker(marker);
    actor->unk58 = rand_fBounded(6.0f, 10.0f);
}

void sufreezy_entrypoint_7(Unk80132ED0* marker, s32 arg1)
{
    Actor* actor;
    Actor* linked;
    s32 hit;

    actor = actorList_getFromMarker(marker);
    linked = _subaddielink_entrypoint_4(actor_getAdditionalMem(actor, 1));
    actor_disableCollision(actor);
    actor_enableCollision(linked);
    func_80102190(linked, 0);
    linked->unk7A_2 = 0;
    event_sendToActor(linked, EVENT_04_UNFROZEN, 0);
    hit = _glhittableDll_entrypoint_4(marker, linked->unk0);
    if (_glhittableDll_entrypoint_2(hit)) {
        func_800EB2DC(linked->unk0, marker, hit);
    } else {
        marker_callCollisionFunc(linked->unk0, marker, 2);
    }
    _subaddielink_entrypoint_0(actor_getAdditionalMem(actor, 1));
}
