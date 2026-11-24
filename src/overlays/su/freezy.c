#include "su/freezy.h"

s32 D_80800300_sufreezy[5] = {0x13052B, 0x180001, 0x4E209C4, 0xD00E6, 0x1190000};
s32 D_80800314_sufreezy[5] = {0x13048D, 0x180001, 0x4E209C4, 0xD0133, 0x14C0000};
s32 D_80800328_sufreezy[18] = {0x1D075E, 0x161586, 0x2B0133, 0x1990027, 0xC800C8, 0x1900190, 0x2D01F4, 0x258001B,
    0xFC18FCE0, 0x220100, 0x1330080, 0x990015, 204, 0xE001E, 0x320007, 0, 0, 0};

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

    linked = (Actor*)_subaddielink_entrypoint_4(actor_getAdditionalMem(arg0, 1));
    actor_disableCollision(arg0);
    if (linked) {
        linked->unk7A_2 = 0;
        func_80102190(linked, 0);
        actor_enableCollision(linked);
        event_sendToActor(linked, 4, 0);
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

    actor = func_80106790(marker);
    func_800BBCB8(actor->position, actor->position, actor->scale, arg1, D_80800328_sufreezy);
    _subaddieaudioquick_entrypoint_2(actor, NULL, D_80800314_sufreezy);
    func_801094E0(actor->position, actor->scale * 1.4f);
}

void sufreezy_entrypoint_5(Unk80132ED0* marker, Unk80132ED0* other)
{
    actor_disableCollision(func_80106790(marker));
    if (_sueggmisc_entrypoint_0(other)) {
        func_8010114C(other, 5, 0);
    }
}

void sufreezy_entrypoint_6(Unk80132ED0* marker, s32 arg1)
{
    Actor* actor;

    actor = func_80106790(marker);
    actor->unk58 = rand_fBounded(6.0f, 10.0f);
}

void sufreezy_entrypoint_7(Unk80132ED0* marker, s32 arg1)
{
    Actor* actor;
    Actor* linked;
    s32 hit;

    actor = func_80106790(marker);
    linked = (Actor*)_subaddielink_entrypoint_4(actor_getAdditionalMem(actor, 1));
    actor_disableCollision(actor);
    actor_enableCollision(linked);
    func_80102190(linked, 0);
    linked->unk7A_2 = 0;
    event_sendToActor(linked, 4, 0);
    hit = _glhittableDll_entrypoint_4(marker, linked->unk0);
    if (_glhittableDll_entrypoint_2(hit)) {
        func_800EB2DC(linked->unk0, marker, hit);
    } else {
        func_800EB210(linked->unk0, marker, 2);
    }
    _subaddielink_entrypoint_0(actor_getAdditionalMem(actor, 1));
}
