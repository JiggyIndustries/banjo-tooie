#include "ch/jinjo.h"

void func_80800EE4_chjinjo(Actor*);
void func_80800F14_chjinjo(Actor*);
void func_80800F80_chjinjo(Actor*);
s32 func_8080102C_chjinjo(Actor*, u32);
u32 func_80801098_chjinjo(Actor*, s32);
s16 chjinjo_entrypoint_0(s32);
s16 chjinjo_entrypoint_2(MapId);

// Maps a map id to its Jinjo family colour.
typedef struct {
    s16 map_id;
    s16 family;
} JinjoLookup;

void chjinjo_update(Actor* arg0);
void chjinjo_destroy(Actor* arg0);
void chjinjo_init(Actor* arg0);
s32 chjinjo_eventHandler(Actor* arg0, s32 eventId, s32 arg2);

ActorAnimation D_808012B0_chjinjo[10] = {
    {0.0f, 0, 0},
    {1.5f, ASSET_2D_ANIM_JINJO_IDLE, 68},
    {1.5f, ASSET_2D_ANIM_JINJO_IDLE, 66},
    {1.5f, ASSET_2F_ANIM_JINJO_HELP, 66},
    {0.75f, ASSET_31_ANIM_JINJO_JUMP, 66},
    {1.5f, ASSET_2D_ANIM_JINJO_IDLE, 68},
    {0.4f, ASSET_31_ANIM_JINJO_JUMP, 65},
    {1.75f, ASSET_1F_ANIM_JINJO_COLLECT, 66},
    {2.13333f, ASSET_24_ANIM_JINJO_VANISH, 66},
    {0.0f, 0, 0},
};
JinjoLookup D_80801300_chjinjo[9] = {
    {0x145, 4}, {0x146, 8}, {0x147, 2}, {0x148, 6}, {0x14A, 3},
    {0x14B, 1}, {0x14C, 7}, {0x14D, 5}, {0x14E, 0},
};
s16 D_80801324_chjinjo[6] = {19, SFX_3EE_JINJO_COLLECT, 22, 26000, 0, 0};
s16 D_80801330_chjinjo[6] = {19, SFX_41A_JINJO_HI, 22, 22000, 0, 0};
s16 D_8080133C_chjinjo[6] = {19, SFX_40F_JINJO_WHISTLE, 22, 22000, 0, 0};
s16 D_80801348_chjinjo[8] = {19, SFX_43A_BANJO_HUIII, 10, 384, 22, 32767, 0, 0};
s16 D_80801358_chjinjo[8] = {19, SFX_404_BANJO_LANDING_04, 10, 460, 22, 18000, 0, 0};
s16 D_80801368_chjinjo[10] = {ZOOMBOX_SPRITE_72_WHITE_JINJO, ZOOMBOX_SPRITE_15_ORANGE_JINJO, ZOOMBOX_SPRITE_11_YELLOW_JINJO, ZOOMBOX_SPRITE_74_BROWN_JINJO, ZOOMBOX_SPRITE_12_GREEN_JINJO, ZOOMBOX_SPRITE_70_RED_JINJO, ZOOMBOX_SPRITE_13_BLUE_JINJO, ZOOMBOX_SPRITE_14_PURPLE_JINJO, ZOOMBOX_SPRITE_73_BLACK_JINJO, 0};
s16 D_8080137C_chjinjo[10] = {774, 27, 19, SFX_410_BIGBUTT_SLIDE, 1, 500, 2000, 22, 10000, 0};
u16 D_80801390_chjinjo[10] = {ASSET_1525_DIALOG_JINJO_JV_FAMILY_COMPLETE_WHITE, ASSET_1526_DIALOG_JINJO_JV_FAMILY_COMPLETE_ORANGE, ASSET_1527_DIALOG_JINJO_JV_FAMILY_COMPLETE_YELLOW, ASSET_1528_DIALOG_JINJO_JV_FAMILY_COMPLETE_BROWN, ASSET_1529_DIALOG_JINJO_JV_FAMILY_COMPLETE_GREEN, ASSET_152A_DIALOG_JINJO_JV_FAMILY_COMPLETE_RED, ASSET_152B_DIALOG_JINJO_JV_FAMILY_COMPLETE_BLUE, ASSET_152C_DIALOG_JINJO_JV_FAMILY_COMPLETE_PURPLE, ASSET_152D_DIALOG_JINJO_JV_FAMILY_COMPLETE_BLACK, 0};
ActorData D_808013A4_chjinjo = {MARKER_05A_JINJO, PROP_1F4_JINJO_REAL, ASSET_643_MODEL_JINJO, 2, D_808012B0_chjinjo, chjinjo_update, func_80105834, actor_draw,
    0x9C4, 0, 0.8f, 0, 0, {{128, 292}}, chjinjo_destroy, func_80108ED0, 0,
    0, chjinjo_init, actor_new, {{-31728, 24576}}, chjinjo_eventHandler,
    NULL};
ActorData D_808013EC_chjinjo = {MARKER_374_JINJO_IN_HOME, PROP_48F_JINJO_IN_HOME, ASSET_643_MODEL_JINJO, 2, D_808012B0_chjinjo, chjinjo_update, func_80105834, actor_draw,
    0x9C4, 0, 0.8f, 0, 0, {{128, 288}}, NULL, NULL, 0, 0, chjinjo_init,
    actor_new, {{-31728, 25602}}, chjinjo_eventHandler, NULL};

void chjinjo_init(Actor* arg0)
{
    u32 var_v0;

    arg0->unk79_4 = 1;
    if (flag_getValue(FLAG2_653_JINJOS_HIDDEN) != 0)
    {
        actor_mark_delete(arg0);
    }
    if (arg0->unk6C_9 == PROP_48F_JINJO_IN_HOME)
    {
        var_v0 = chjinjo_entrypoint_2(-1);
    }
    else
    {
        var_v0 = collectable_getJinjoColor(arg0->unk6C_0);
    }
    if (arg0->unk6C_9 == PROP_48F_JINJO_IN_HOME && (collectable_getNumJinjoCollectedColor(var_v0) <= arg0->rotation[1]))
    {
        actor_mark_delete(arg0);
    }
    if (arg0->unk64_20)
    {
        func_800FC660(0x10);
    }
}

s32 func_808000DC_chjinjo(Actor* arg0)
{
    return chjinjo_entrypoint_0(collectable_getJinjoColor(arg0->unk6C_0));
}

s16 chjinjo_entrypoint_0(s32 arg0)
{
    return D_80801368_chjinjo[arg0];
}

void chjinjo_destroy(Actor* arg0)
{
    if (arg0->actorData[5] != 0U)
    {
        func_800FC74C(0x1CU);
        arg0->actorData[5] = 0;
    }
    func_8080102C_chjinjo(arg0, 1U);
    _suexpression_entrypoint_8(arg0, 1U);
}

void chjinjo_entrypoint_1(s32 arg0, u32 arg1)
{
    collectable_setJiggySpawnedAndCollected(arg0 + 0x51, TYPE_1_JIGGY, arg1);
}

s16 chjinjo_entrypoint_2(MapId arg0)
{
    s32 index;
    if (arg0 == -1)
    {
        arg0 = map_getCurrent();
    }
    for (index = 0; index < 9; index++)
    {
        if (arg0 == D_80801300_chjinjo[index].map_id)
        {
            return D_80801300_chjinjo[index].family;
        }
    }
    return -1;
}

s16 chjinjo_entrypoint_3(s32 arg0)
{
    s32 index;
    for (index = 0; index < 9; index++)
    {
        if (arg0 == D_80801300_chjinjo[index].family)
        {
            return D_80801300_chjinjo[index].map_id;
        }
    }
    return -1;
}

void chjinjo_update(Actor* arg0)
{
    f32 sp74[3];
    f32 sp68[3];
    f32 sp64;
    s32 sp60;
    f32 sp5C;
    s32 sp58;
    f32 sp54;
    f32 sp48[3];
    s32 var_a1;
    s32 temp_v0_4;

    sp64 = time_getDelta();
    if (arg0->unk70_3 == 0)
    {
        return;
    }

    _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1U), arg0->unk0, 0U);
    if (arg0->unk74_29)
    {
        viewport_getPosition_vec3f(sp74);
    }
    else
    {
        func_8010D254(sp74);
    }
    if (arg0->unk6C_9 == PROP_48F_JINJO_IN_HOME)
    {
        func_8010C908(arg0, arg0->position);
    }
    func_800F1E6C(arg0->position, sp74, &sp5C);
    sp54 = mlDiffDegF(arg0->rotation[1], sp5C);
    switch (arg0->unk70_10)
    {
    case 1:
        if (rand_f() < 0.015f)
        {
            if (func_800901CC(arg0->position, 55.0f) != 0)
            {
                func_80102424(arg0, 3);
            }
            else
            {
                func_80102424(arg0, 2);
            }
        }
        break;
    case 2:
        func_80800F14_chjinjo(arg0);
        if (func_80101E14(arg0, 0.999f) != 0)
        {
            func_80102424(arg0, 1);
        }
        break;
    case 3:
        func_80800F80_chjinjo(arg0);
        if (func_80101E14(arg0, 0.999f) != 0)
        {
            func_80102424(arg0, 1);
        }
        break;
    case 4:
        func_80800EE4_chjinjo(arg0);
        if (func_80101E14(arg0, 0.999f) != 0)
        {
            func_80102424(arg0, 1);
        }
        else if (sp54 >= 0.0f)
        {
            arg0->rotation[1] -= 80.0f * sp64;
        }
        else
        {
            arg0->rotation[1] += 80.0f * sp64;
        }
        break;
    case 6:
        func_80800EE4_chjinjo(arg0);
        if (sp54 >= 0.0f)
        {
            arg0->rotation[1] -= 120.0f * sp64;
        }
        else
        {
            arg0->rotation[1] += 120.0f * sp64;
        }
        if (func_80101E14(arg0, 0.0f) != 0)
        {
            arg0->unk79_4--;
            if (arg0->unk79_4 == 0)
            {
                func_80102424(arg0, 7);
                func_80102FE8(arg0, 0);
                coMusicPlayer_playMusic(2U, 0x6D60U);
            }
        }
        break;
    case 7:
    case 8:
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1U), 0.0f, 0.0f);
        sp58 = arg0->unk70_10 == 7;
        if (((sp58 == 0) || (func_80101F24(arg0) > 0.1f)) && ((activePlayer_get_velocity_vec3f(sp68), ml_vec3f_apply_scale(sp68, sp64 * 6.0f), ml_vec3f_add(sp68, sp74), ml_vec3f_subtract(sp68, arg0->position), ml_vec3f_apply_scale(sp68, sp64 * 3.0f), ml_vec3f_add(arg0->position, sp68), (sp58 != 0)) || (func_80101F24(arg0) < 0.8f))) 
        {
            for (sp60 = 0; sp60 < 4; sp60++) 
            {
                if (rand_f() < 0.3f) 
                {
                    _subaddieskeleton_entrypoint_0(arg0, 3, sp48);
                    ml_translateAngleDist_3D(sp48, rand_fBounded(0.0f, 360.0f), rand_fBounded(0.0f, 360.0f), 15.0f);
                    _fxtwinkle_entrypoint_0(sp48);
                }
            }
        }
        if (sp58 != 0)
        {
            if (func_80101F24(arg0) < 0.2f)
            {
                if (sp54 >= 0.0f)
                {
                    arg0->rotation[1] -= 120.0f * sp64;
                }
                else
                {
                    arg0->rotation[1] += 120.0f * sp64;
                }
            }
            if (func_80101E14(arg0, 0.1f) != 0)
            {
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1U, D_8080137C_chjinjo);
                arg0->actorData[5] = 1;
                coMusicPlayer_playMusic(0x1CU, 0x7FFFU);
                func_800FCA90(0x1CU);
                func_800C4244(SFX_4A2_SHWOOP, 0.8f, 0x7FFFU, arg0->position, 300.0f, 2000.0f);
            }
            else if ((func_80101E14(arg0, 0.434f) != 0) || (func_80101E14(arg0, 0.811f) != 0))
            {
                func_800C4244(SFX_4A2_SHWOOP, 0.9f, 0x7FFFU, arg0->position, 300.0f, 2000.0f);
            }
        }
        else
        {
            if (func_80101E14(arg0, 0.214f) != 0)
            {
                func_800C4244(SFX_4A2_SHWOOP, 1.1f, 0x7FFFU, arg0->position, 300.0f, 2000.0f);
            }
            else if (func_80101E14(arg0, 0.55f) != 0)
            {
                func_800C4244(SFX_43A_BANJO_HUIII, 1.5f, 0x7FFFU, arg0->position, 300.0f, 2000.0f);
            }
            else if (func_80101E14(arg0, 0.75f) != 0)
            {
                if (comusic_isTrackQueued(2) != 0)
                {
                    func_800FCAE0(2U, 0U, 0xFA0U);
                    func_800FCA90(2U);
                }
            }
            else if (func_80101E14(arg0, 0.85f) != 0)
            {
                _subaddieaudioloop_entrypoint_2(arg0);
                func_800C3EB8(SFX_411_BANJO_LANDING_08);
                func_800FC74C(0x1CU);
                arg0->actorData[5] = 0;
            }
            if (func_80101F24(arg0) > 0.75f)
            {
                var_a1 = _subaddiefade_entrypoint_0(arg0);
                if (var_a1 >= 7)
                {
                    var_a1 -= 7;
                }
                if (func_80101F24(arg0) > 0.9f)
                {
                    if (var_a1 >= 0x15)
                    {
                        var_a1 -= 0x15;
                    }
                    else
                    {
                        var_a1 = 0;
                    }
                }
                _subaddiefade_entrypoint_1(arg0, var_a1);
            }
            if (func_80101E14(arg0, 0.999f) != 0)
            {
                func_80102424(arg0, 9);
                arg0->unk74_20 = 0;
                arg0->unk64_16 = arg0->unk74_20;
            }
        }
        if ((sp58 != 0) && ((func_80101E14(arg0, 0.96f) != 0) || (func_80101E14(arg0, 0.999f) != 0)))
        {
            func_80102424(arg0, 8);
        }
        break;
    case 9:
        if (arg0->unk74_30)
        {
            temp_v0_4 = collectable_getJinjoColor(arg0->unk6C_0);
            if (arg0->unk64_19)
            {
                func_800F82D4(arg0->actorData[4], 0);
                flag_setMultipleValue(FLAG2_6D0_RESCUED_JINJO_COLOR, temp_v0_4, 4);
                _glcutDll_entrypoint_6(0x142U, 0x84U);
            }
            else
            {
                func_8080102C_chjinjo(arg0, 0U);
            }
            arg0->unk74_30 = 0;
            arg0->unk64_19 = 0;
        }
        actor_mark_delete(arg0);
    }
    if (((s32)arg0->unk70_10 < 4) && ((sp54 > 45.0f) || (sp54 < -45.0f)))
    {
        func_80102424(arg0, 4);
    }
}

void chjinjo_entrypoint_4(ActorMarker *arg0, s32 arg1, s32 arg2)
{
    _glcutDll_entrypoint_6(0x142U, 0x84U);
}

s32 chjinjo_eventHandler(Actor* arg0, s32 eventId, s32 arg2)
{
    ActorMarker* pad;
    s32 sp40;
    s32 var_v0;

    // FAKE
    if (&arg2) {}

    if (eventId >= 0x7F)
    {
        if (eventId != EVENT_95_ACTOR_SPAWNED)
        {
            return 0;
        }
        goto dummy;
    }
    if (eventId >= 0x3F)
    {
        if (eventId != EVENT_7E_JINJO_FAMILY_INCOMPLETE)
        {
            return 0;
        }
        goto dummy2;
    }
    switch (eventId)
    {
    case EVENT_29_MODEL_LOADED:
        _suexpression_entrypoint_7(arg0, 1U, func_808000DC_chjinjo(arg0));
        _suexpression_entrypoint_12(_suexpression_entrypoint_20(arg0), 65.0f, 30.0f);
        return 1;
    case EVENT_2A_MODEL_UNLOADED:
        _suexpression_entrypoint_8(arg0, 1U);
        break;
    case EVENT_3E_ACTOR_TOUCHED:
        pad = (ActorMarker *) arg2;
        if ((s32)arg0->unk70_10 < 5)
        {
            if (func_8010A6B0(arg0, pad->unk18_5))
            {
                sp40 = collectable_getJinjoColor(arg0->unk6C_0);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801324_chjinjo);
                func_80102424(arg0, 6);
                _subaddieDll_entrypoint_4(arg0, 1U);
                actor_disableCollision(arg0);
                if (flag_getAndSetValue(FLAG_035_DIALOG_JINJO, 1) == 0)
                {
                    gcdialog_showDialog(ASSET_CDA_DIALOG_JINJO_MEET, 0xC, NULL, NULL, _chjinjo_entrypoint_4, 0, func_808000DC_chjinjo(arg0));
                }
                collectable_collectItem(arg0->unk6C_0, TYPE_0_JINJO);
                func_800D24E8(sp40 + 0xE1, collectable_getNumJinjoCollectedColor(sp40), collectable_getNumJinjoOfColor(sp40));
                func_80801098_chjinjo(arg0, pad->unk18_5);
            }
        }
        break;
    case EVENT_13_SET_ITEM_FLAG:
        arg0->unk6C_0 = arg2;
        if ((arg0->unk6C_0) == 0x1E)
        {
            arg0->unk74_29 = 1;
        }
        break;
    dummy2:
        if (arg0->rotation[1] == 0.0f)
        {
            func_80108A30(0x4D6, arg0->position, 0, 0x32);
        }
        break;
    case EVENT_14_PLAY_APPEAR_JINGLE:
        arg0->unk64_20 = 1;
        break;
    dummy:
        if (arg0->unk6C_9 == PROP_48F_JINJO_IN_HOME)
        {
            var_v0 = chjinjo_entrypoint_2(-1);
        }
        else
        {
            var_v0 = collectable_getJinjoColor(arg0->unk6C_0);
        }
        func_80103140(arg0, ASSET_643_MODEL_JINJO, var_v0 + 0xC31);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800EE4_chjinjo(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801358_chjinjo, 0.6f);
}

void func_80800F14_chjinjo(Actor* arg0)
{
    if (func_80101E14(arg0, 0.2f) != 0)
    {
        if (arg0->unk6C_9 == PROP_48F_JINJO_IN_HOME)
        {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801348_chjinjo);
            return;
        }
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_8080133C_chjinjo);
    }
}

void func_80800F80_chjinjo(Actor* arg0)
{
    if (arg0->unk6C_9 != PROP_48F_JINJO_IN_HOME)
    {
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801330_chjinjo, 0.2f);
    }
}

void func_80800FC4_chjinjo(Actor* arg0)
{
    s32 sp2C;

    sp2C = collectable_getJinjoColor(arg0->unk6C_0);
    gcdialog_showDialog(D_80801390_chjinjo[sp2C], 0x44, NULL, NULL, 0, 0, func_808000DC_chjinjo(arg0));
}

s32 func_8080102C_chjinjo(Actor* arg0, u32 arg1)
{
    if (arg0->unk74_30)
    {
        chjinjo_entrypoint_1(collectable_getJinjoColor(arg0->unk6C_0), arg1);
        arg0->unk74_30 = 0;
        return 1;
    }
    return 0;
}

u32 func_80801098_chjinjo(Actor* arg0, s32 arg1)
{
    s32 sp2C;
    s32 pad;
    s32 temp_v0;

    temp_v0 = collectable_getJinjoColor(arg0->unk6C_0);
    arg0->unk64_19 = 0;
    arg0->unk74_30 = 0;
    arg0->actorData[4] = arg1;
    sp2C = collectable_getNumJinjoCollectedColor(temp_v0) == collectable_getNumJinjoOfColor(temp_v0);
    if (collectable_getCollectedTotal(TYPE_0_JINJO) == 1)
    {
        flag_setMultipleValue(FLAG2_6D0_RESCUED_JINJO_COLOR, collectable_getJinjoColor(arg0->unk6C_0), 4);
    }
    else if (sp2C != 0)
    {
        arg0->unk74_30 = 1;
        if (flag_getValue(FLAG_43D_DIALOG_COMPLETE_JINJO_FAMILY) == 0)
        {
            arg0->unk64_19 = 1;
            func_800F82D4(arg0->actorData[4], 2);
        }
        else
        {
            func_80800FC4_chjinjo(arg0);
        }
    }
    return arg0->unk74_30;
}


ActorData* chjinjo_entrypoint_5(void)
{
    return &D_808013A4_chjinjo;
}
ActorData* chjinjo_entrypoint_6(void)
{
    return &D_808013EC_chjinjo;
}
