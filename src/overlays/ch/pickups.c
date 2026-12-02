#include "ch/pickups.h"

#define PICKUPS_DATA(arg0) ((PickupsData*)(arg0->actorData))

void func_80800638_chpickups(Actor* arg0);
s32 func_80800084_chpickups(Actor* arg0, s32 arg1, s32 arg2);
void func_80800740_chpickups(Actor *arg0);
void func_80800734_chpickups(Actor* arg0);

ActorData D_80800790_chpickups = {MARKER_1DD_PICKUP_GOLD_RELIC, PROP_1D9_PICKUP_GOLD_RELIC, ASSET_911_MODEL_PRICELESS_RELIC_THINGY, 5, NULL, func_80800638_chpickups, func_80105834, actor_draw,
    0, 0, 0.6f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, NULL, actor_new, {{0,
    0}}, func_80800084_chpickups, NULL};
ActorData D_808007D8_chpickups = {MARKER_1B8_BURGER, PROP_3CA_PICKUP_BURGER, ASSET_7A6_MODEL_BURGER_2, 5, NULL, func_80800638_chpickups, func_80105834, actor_draw,
    0, 0, 0.6f, 0, 0, {{4224, 8196}}, NULL, func_80108ED0, 0, 0, NULL, actor_new,
    {{0, 0}}, func_80800084_chpickups, NULL};
ActorData D_80800820_chpickups = {MARKER_1BA_FRIES, PROP_3CB_PICKUP_FRIES, ASSET_7A4_MODEL_FRIES_2, 5, NULL, func_80800638_chpickups, func_80105834, actor_draw,
    0, 0, 0.6f, 0, 0, {{4224, 8196}}, NULL, func_80108ED0, 0, 0, NULL, actor_new,
    {{0, 0}}, func_80800084_chpickups, NULL};
ActorData D_80800868_chpickups = {MARKER_158_GENERIC, PROP_481_PICKUP_BEANSTALK_SEED, ASSET_8CF_MODEL_BEANSTALK_SEED, 5, NULL, func_80800638_chpickups, func_80105834, actor_draw,
    0, 0, 0.6f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, NULL, actor_new, {{0,
    0}}, func_80800084_chpickups, NULL};
ActorData D_808008B0_chpickups = {MARKER_158_GENERIC, PROP_4E2_PICKUP_BIG_TOP_TICKET, ASSET_7BF_MODEL_BIG_TOP_TICKET, 5, NULL, func_80800638_chpickups, func_80105834, actor_draw,
    0, 0, 1.0f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, NULL, actor_new, {{0,
    0}}, func_80800084_chpickups, NULL};
ActorData D_808008F8_chpickups = {MARKER_158_GENERIC, PROP_4E3_PICKUP_CHEATO_PAGE, ASSET_7F3_MODEL_CHEATO_PAGE, 5, NULL, func_80800638_chpickups, func_80105834, actor_draw,
    0, 0, 0.8f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, NULL, actor_new, {{0,
    0}}, func_80800084_chpickups, NULL};
ActorData D_80800940_chpickups = {MARKER_158_GENERIC, PROP_4E4_PICKUP_DOUBLOON, ASSET_7C0_MODEL_DOUBLOON, 5, NULL, func_80800740_chpickups, func_80105834, _chdoubloon_entrypoint_0,
    0, 0, 1.0f, 0, 0, {{2, 4}}, NULL, func_80108ED0, 0, 0, func_80800734_chpickups,
    actor_new, {{0, 0}}, func_80800084_chpickups, NULL};
ActorData D_80800988_chpickups = {MARKER_067_PICKUP_BOGGY_FISH, PROP_4D7_PICKUP_BOGGY_FISH, ASSET_8FA_MODEL_BOGGY_FISH, 5, NULL, func_80800638_chpickups, func_80105834, actor_draw,
    0, 0, 0.6f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, NULL, actor_new, {{0,
    0}}, func_80800084_chpickups, NULL};
ActorData D_808009D0_chpickups = {MARKER_158_GENERIC, PROP_515_PICKUP_BLUE_EGG, ASSET_975_MODEL_BLUE_EGG, 5, NULL, func_80800638_chpickups, func_80105834, actor_draw,
    0, 0, 0.6f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, NULL, actor_new, {{0,
    0}}, func_80800084_chpickups, NULL};
ActorData D_80800A18_chpickups = {MARKER_158_GENERIC, PROP_516_PICKUP_PINK_EGG, ASSET_974_MODEL_PINK_EGG, 5, NULL, func_80800638_chpickups, func_80105834, actor_draw,
    0, 0, 0.6f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, NULL, actor_new, {{0,
    0}}, func_80800084_chpickups, NULL};
ActorData D_80800A60_chpickups = {MARKER_158_GENERIC, PROP_4B7_PICKUP_EMPTY_HONEYCOMB, ASSET_612_MODEL_EMPTY_HONEYCOMB, 5, NULL, func_80800638_chpickups, func_80105834, actor_draw,
    0, 0, 0.8f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, NULL, actor_new, {{0,
    0}}, func_80800084_chpickups, NULL};
s16 D_80800AA8_chpickups[8] = {19, SFX_41F_ORANGE_SPLAT, 10, 256, 22, 25000, 0, 0};
s16 D_80800AB8_chpickups[12] = {19, SFX_418_EGG_BOUNCE_1, 10, 194, 22, 25000, 1, 1000, 2000, 0, 0, 0};

ActorData* chpickups_entrypoint_0(void)
{
    return &D_80800790_chpickups;
}

ActorData* chpickups_entrypoint_1(void)
{
    return &D_808007D8_chpickups;
}

ActorData* chpickups_entrypoint_2(void)
{
    return &D_80800820_chpickups;
}

ActorData* chpickups_entrypoint_3(void)
{
    return &D_80800868_chpickups;
}

ActorData* chpickups_entrypoint_4(void)
{
    return &D_808008B0_chpickups;
}

ActorData* chpickups_entrypoint_5(void)
{
    return &D_808008F8_chpickups;
}

ActorData* chpickups_entrypoint_6(void)
{
    return &D_80800940_chpickups;
}

ActorData* chpickups_entrypoint_7(void)
{
    return &D_80800988_chpickups;
}

ActorData* chpickups_entrypoint_8(void)
{
    return &D_808009D0_chpickups;
}

ActorData* chpickups_entrypoint_9(void)
{
    return &D_80800A18_chpickups;
}

ActorData* chpickups_entrypoint_10(void)
{
    return &D_80800A60_chpickups;
}

s32 func_80800084_chpickups(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
        case EVENT_3E_ACTOR_TOUCHED:
            func_80800110_chpickups(arg0);
            return 1;
        case EVENT_95_ACTOR_SPAWNED:
            if (arg0->unk64_23)
            {
                func_800F822C(character_getActiveIndex(), 0, 0);
                func_80101FDC(arg0, 3);
            }

            return 1;
        default:
            return 0;
    }
}

void func_80800110_chpickups(Actor* arg0)
{
    switch (arg0->unk70_10)
    {
    case 1:
    case 2:
        if (arg0->unk6C_9 == PROP_1D9_PICKUP_GOLD_RELIC)
        {
            _fxsparkle_entrypoint_1(arg0->position, 5U);
            comusic_playTrack(0xE);
        }
        character_incrementInventByProp(character_getActiveIndex(), arg0->unk6C_9);
        actor_mark_delete(arg0);
    }
}

void func_808001A0_chpickups(Unk80132ED0* arg0, f32* arg1)
{
    Actor* temp_s0;
    s32 sp50[3];
    f32 temp_f0;

    f32 var_f12;
    f32 var_f16;
    f32 var_f14;

    temp_s0 = actorList_getFromMarker(arg0);
    ml_vec3f_to_vec3i(sp50, arg1);
    switch (temp_s0->unk6C_9)
    {
    default:
        func_800900D0(temp_s0->unk6C_9);
        break;
    case PROP_4E2_PICKUP_BIG_TOP_TICKET:
    case PROP_4B7_PICKUP_EMPTY_HONEYCOMB:
    case PROP_4E3_PICKUP_CHEATO_PAGE:
    case PROP_4E4_PICKUP_DOUBLOON:
    case PROP_515_PICKUP_BLUE_EGG:
    case PROP_516_PICKUP_PINK_EGG:
        break;
    }
    func_80101FDC(temp_s0, 4U);
    ml_vec3f_copy(PICKUPS_DATA(temp_s0)->unk0, arg1);
    PICKUPS_DATA(temp_s0)->unk10[0] = (sp50[0] - temp_s0->position[0]);
    PICKUPS_DATA(temp_s0)->unk10[1] = 28.0f;
    PICKUPS_DATA(temp_s0)->unk10[2] = (sp50[2] - temp_s0->position[2]);
    var_f16 = 0.0f;
    var_f14 = 28.0f;
    var_f12 = temp_s0->position[1];
    while (!(var_f12 < sp50[1] && (var_f14 < 0.0f)))
    {
        temp_f0 = var_f14 - 5.0f;
        var_f14 = temp_f0;
        var_f12 += temp_f0;
        var_f16 += 1.0f;
    }
    PICKUPS_DATA(temp_s0)->unk10[0] = PICKUPS_DATA(temp_s0)->unk10[0] / var_f16;
    PICKUPS_DATA(temp_s0)->unk10[2] = PICKUPS_DATA(temp_s0)->unk10[2] / var_f16;
    ml_vec3f_apply_scale(PICKUPS_DATA(temp_s0)->unk10, 30.0f);
    temp_s0->unk58 = var_f16 * 30.0f;
}

void func_80800344_chpickups(Actor *arg0)
{
    func_80101FDC(arg0, 0x2);
}

void func_80800364_chpickups(Actor* arg0)
{
    f32 var_f12;
    f32 temp_f0;

    temp_f0 = time_getDelta();
    var_f12 = PICKUPS_DATA(arg0)->unk0[1];
    PICKUPS_DATA(arg0)->unk10[1] -= 150.0f * (30.0f * temp_f0);
    arg0->position[0] += PICKUPS_DATA(arg0)->unk10[0] * temp_f0;
    arg0->position[1] += PICKUPS_DATA(arg0)->unk10[1] * temp_f0;
    arg0->position[2] += PICKUPS_DATA(arg0)->unk10[2] * temp_f0;
    if ((arg0->position[1] < var_f12) && (PICKUPS_DATA(arg0)->unk10[1] < 0.0f))
    {
        switch (arg0->unk6C_9)
        {
        case PROP_3CA_PICKUP_BURGER:
        case PROP_3CB_PICKUP_FRIES:
        case PROP_4B7_PICKUP_EMPTY_HONEYCOMB:
        case PROP_4D7_PICKUP_BOGGY_FISH:
        case PROP_4E2_PICKUP_BIG_TOP_TICKET:
        case PROP_4E3_PICKUP_CHEATO_PAGE:
        case PROP_4E4_PICKUP_DOUBLOON:
            break;
        case PROP_481_PICKUP_BEANSTALK_SEED:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800AA8_chpickups);
            break;
        default:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800AB8_chpickups);
            break;
        }
        arg0->position[1] = var_f12;
        if (arg0->unk70_10 == 4)
        {
            if ((arg0->unk0->unk24_22 != MARKER_037_UNKNOWN) && (arg0->unk0->unk24_22 == MARKER_067_PICKUP_BOGGY_FISH))
            {
                event_sendToActorsOfType(PROP_4A5_BOGGY, EVENT_7D_BOGGY_FISH_LANDED, 0);
                actor_mark_delete(arg0);
            }
        }
        arg0->unk64_22 = 0;
        arg0->unk64_23 = arg0->unk64_22;
        func_80101FDC(arg0, 2U);
    }
}

void func_80800528_chpickups(Actor* arg0)
{
    s32 pad;
    f32 sp28[3];
    if (activePlayer_getHeldMarker() != arg0->unk0)
    {
        character_showInventByProp(character_getActiveIndex(), arg0->unk6C_9);
        actor_mark_delete(arg0);
        return;
    }
    if (arg0->unk64_22)
    {
        func_800F5D44(character_getActiveIndex(), sp28);
        func_808001A0_chpickups(arg0->unk0, sp28);
    }
}

void func_808005B8_chpickups(Actor* arg0, s32 arg1)
{
    s32 var_v0;

    actor_setCollision(arg0, arg1);
    if ((arg0->unk70_10) == 2)
    {
        var_v0 = 8;
        if (arg1 == 0)
        {
            var_v0 = 0xA;
        }
        _sudeflect_entrypoint_1(arg0->position, func_80103EF4(arg0), 0, func_80103EAC(arg0), var_v0);
    }
}

void func_80800638_chpickups(Actor* arg0)
{

    if (!(arg0->unk64_17))
    {
        switch (arg0->unk70_10)
        {
        case 2:
            break;
        case 5:
            func_80800344_chpickups(arg0);
            break;
        case 1:
            func_80800364_chpickups(arg0);
            break;
        case 3:
            func_80800528_chpickups(arg0);
            break;
        case 4:
            func_80800364_chpickups(arg0);
            break;
        }
        if (arg0->unk0->unk24_22 == MARKER_1DD_PICKUP_GOLD_RELIC)
        {
            if (flag_getValue(FLAG_05A_MT_GOLD_RELIC_RETURNED) != 0)
            {
                func_808005B8_chpickups(arg0, 0);
                return;
            }
            if (activePlayer_includedInTransformMask(ALLOW_BK | ALLOW_BANJO) != 0)
            {
                func_808005B8_chpickups(arg0, 1);
                return;
            }
            func_808005B8_chpickups(arg0, 0);
        }
    }
}

void func_80800734_chpickups(Actor* arg0)
{
    arg0->rotation[0] = 0.0f;
}

void func_80800740_chpickups(Actor *arg0)
{
    func_80800638_chpickups(arg0);
    _chdoubloon_entrypoint_1(arg0);
}
