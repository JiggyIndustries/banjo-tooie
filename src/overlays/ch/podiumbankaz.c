#include "ch/podiumbankaz.h"

void func_80800044_chpodiumbankaz(Actor* arg0);
void func_80800228_chpodiumbankaz(Unk80132ED0* arg0, s32 arg1);
void func_80800318_chpodiumbankaz(Unk80132ED0* arg0, s32 arg1);
void func_808003C4_chpodiumbankaz(Actor* arg0, s32 arg1);

void func_808000B8_chpodiumbankaz(Actor* arg0);
void func_80800000_chpodiumbankaz(Actor* arg0);
s32 func_808003EC_chpodiumbankaz(Actor* arg0, s32 arg1, s32 arg2);
void func_80800170_chpodiumbankaz(Actor* arg0);
s32 func_80800464_chpodiumbankaz(Actor* arg0, s32 arg1, s32 arg2);

ActorData D_80800500_chpodiumbankaz = {MARKER_269_SPLIT_UP_PAD_BANJO, PROP_157_SPLIT_UP_PAD_BANJO, ASSET_7E2_MODEL_SPLIT_UP_PAD_BANJO, 1, NULL, func_808000B8_chpodiumbankaz, func_80105834, actor_draw,
    0x1F4, 0, 0.0f, 0, 0, {{16384, 2068}}, NULL, func_80108ED0, 0, 0, func_80800000_chpodiumbankaz,
    actor_new, {{-32760, 9234}}, func_808003EC_chpodiumbankaz, NULL};
ActorData D_80800548_chpodiumbankaz = {MARKER_268_SPLIT_UP_PAD_KAZOOIE, PROP_156_SPLIT_UP_PAD_KAZOOIE, ASSET_7E1_MODEL_KAZOOIE_SPLIT_UP_PAD, 1, NULL, func_80800170_chpodiumbankaz, func_80105834, actor_draw,
    0x1F4, 0, 0.0f, 0, 0, {{16384, 2068}}, NULL, func_80108ED0, 0, 0, func_80800000_chpodiumbankaz,
    actor_new, {{-32760, 9234}}, func_80800464_chpodiumbankaz, NULL};

void func_80800000_chpodiumbankaz(Actor* arg0)
{
    if (ability_getValue(ABILITY_1C_SPLIT_UP))
    {
        _subaddiefade_entrypoint_1(arg0, 0xFF);
    }
    else
    {
        _subaddiefade_entrypoint_1(arg0, 0x87);
    }
}

void func_80800044_chpodiumbankaz(Actor* arg0)
{
    if (!flag_getValue(FLAG_4F4_DIALOG_SPLIT_UP_PAD)
        && _subaddiedialog_entrypoint_1(arg0->position, 0xFA, 0)
        && _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_D82_DIALOG_SPLIT_UP_PAD_MEET, 0xE, arg0->position, 0))
    {
        flag_setValueTrue(FLAG_4F4_DIALOG_SPLIT_UP_PAD);
    }
}

void func_808000B8_chpodiumbankaz(Actor* arg0)
{
    switch (arg0->unk70_10)
    {
    case 1:
        func_80800044_chpodiumbankaz(arg0);
        break;
    case 2:
        func_80101FDC(arg0, 3);
        break;
    case 3:
        if (!character_existsAtIndex(arg0->unk79_4) || func_800F7B9C(arg0->unk79_4, 4) == 2)
        {
            func_80101FDC(arg0, 1);
        }
        break;
    }
}

void func_80800170_chpodiumbankaz(Actor* arg0)
{
    switch (arg0->unk70_10)
    {
    case 1:
        func_80800044_chpodiumbankaz(arg0);
        break;
    case 2:
        func_80101FDC(arg0, 3);
        break;
    case 3:
        if (!character_existsAtIndex(arg0->unk79_4) || func_800F7B9C(arg0->unk79_4, 5) == 2)
        {
            func_80101FDC(arg0, 1);
        }
        break;
    }
}

void func_80800228_chpodiumbankaz(Unk80132ED0* arg0, s32 arg1)
{
    s32 pad;
    s32 transform;
    f32 coords[3];
    Actor* actor;

    if (ability_getValue(ABILITY_1C_SPLIT_UP))
    {
        transform = character_getTransform(arg1);
        actor = actorList_getFromMarker(arg0);
        if ((transform == 1 || transform == TRANSFORM_A_BANJO)
            && (actor->unk70_10 == 3 || func_800F7D38(arg1, 0x3A, actor->position, actor->rotation[1]) == 2))
        {
            if (transform == TRANSFORM_A_BANJO)
            {
                character_getCoords(arg1, coords);
                _sudeflect_entrypoint_1(coords, 125.0f, 0.0f, 40.0f, 0x1C);
            }
            actor->unk79_4 = arg1;
            func_80101FDC(actor, 2);
        }
    }
}

void func_80800318_chpodiumbankaz(Unk80132ED0* arg0, s32 arg1)
{
    Actor* actor;
    s32 transform;

    if (ability_getValue(ABILITY_1C_SPLIT_UP))
    {
        transform = character_getTransform(arg1);
        actor = actorList_getFromMarker(arg0);
        if (transform == TRANSFORM_B_KAZOOIE
            && (actor->unk70_10 == 3 || func_800F7CF4(arg1, 0x3B, actor->position) == 2))
        {
            actor->unk79_4 = arg1;
            func_80101FDC(actor, 2);
        }
    }
}

void func_808003C4_chpodiumbankaz(Actor* arg0, s32 arg1)
{
    if (arg1 == ABILITY_1C_SPLIT_UP)
    {
        _subaddiefade_entrypoint_1(arg0, 0xFF);
    }
}

s32 func_808003EC_chpodiumbankaz(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case EVENT_1A_ABILITY_LEARNED:
        func_808003C4_chpodiumbankaz(arg0, arg2);
        return 1;
    case EVENT_91_ACTOR_STOOD_ON:
        if (flag_getValue(FLAG3_A84_ANTI_TAMPER_SPLIT_UP_PAD_BANJO))
        {
            func_80800228_chpodiumbankaz(arg0->unk0, arg2);
        }
        return 1;
    }
    return 0;
}

s32 func_80800464_chpodiumbankaz(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case EVENT_1A_ABILITY_LEARNED:
        func_808003C4_chpodiumbankaz(arg0, arg2);
        return 1;
    case EVENT_91_ACTOR_STOOD_ON:
        if (flag_getValue(FLAG3_AC2_ANTI_TAMPER_SPLIT_UP_PAD_KAZOOIE))
        {
            func_80800318_chpodiumbankaz(arg0->unk0, arg2);
        }
        return 1;
    }
    return 0;
}

ActorData* chpodiumbankaz_entrypoint_0(void)
{
    return &D_80800500_chpodiumbankaz;
}
ActorData* chpodiumbankaz_entrypoint_1(void)
{
    return &D_80800548_chpodiumbankaz;
}
