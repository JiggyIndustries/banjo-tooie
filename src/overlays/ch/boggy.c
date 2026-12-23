#include "ch/boggy.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
} BoggyData;

#define BOGGY_DATA(a) ((BoggyData*)((a)->actorData))

void func_80800554_chboggy(Actor* arg0);

void func_80800220_chboggy(Actor* arg0);
void func_80800504_chboggy(Actor* arg0, GraphicsBuffers *arg1);
void func_80800000_chboggy(Actor* arg0);
s32 func_808000EC_chboggy(Actor* arg0, s32 arg1, s32 arg2);
void func_80800634_chboggy(Actor* arg0);

s16 D_808006A0_chboggy[8] = {19, SFX_49E_LIP_SMACK, 10, 204, 22, 15000, 0, 0};
s16 D_808006B0_chboggy[4] = {19, SFX_4A4_UNKNOWN, 24, 0};
s16 D_808006B8_chboggy[8] = {19, SFX_402_BANJO_LANDING_02, 13, 204, 230, 22, 15000, 0};
s16 D_808006C8_chboggy[8] = {19, SFX_402_BANJO_LANDING_02, 13, 204, 230, 22, 9000, 0};
s16 D_808006D8_chboggy[8] = {19, SFX_49F_YUMYUM_TALKING, 13, 204, 230, 22, 15000, 0};
s16 D_808006E8_chboggy[8] = {19, SFX_430_UNKNOWN, 10, 230, 22, 10000, 0, 0};
s16 D_808006F8_chboggy[6] = {19, SFX_613_BOGGY_IDLE_1, 22, 15000, 0, 0};
s16 D_80800704_chboggy[6] = {19, SFX_5BB_UNKNOWN, 22, 15000, 0, 0};
s16 D_80800710_chboggy[8] = {19, SFX_663_BOGGY_IDLE_2, 10, 204, 22, 9000, 0, 0};
f32 D_80800720_chboggy[4] = {0.1983f, 0.2583f, 0.3183f, -1.0f};
f32 D_80800730_chboggy[4] = {0.1883f, 0.2283f, 0.2683f, -1.0f};
f32 D_80800740_chboggy[3] = {0.24f, 0.35f, -1.0f};
f32 D_8080074C_chboggy[5] = {0.7199f, 0.7899f, 0.8499f, 0.8899f, -1.0f};
f32 D_80800760_chboggy[4] = {0.35f, 0.47f, 0.53f, -1.0f};
ActorAnimation D_80800770_chboggy[4] = {{0.0f, 0, 0}, {9.0f, ASSET_441_ANIM_BOGGY_IDLE, 1}, {9.0f, ASSET_442_ANIM_BOGGY_FED, 2}, {5.4f, ASSET_443_ANIM_BOGGY_FED_IDLE, 1}};
subaddiedialog_UnkStruct1 D_80800790_chboggy[7] = {
    {1, ASSET_12BF_DIALOG_BOGGY_MEET, 1, 0},
    {1, ASSET_12C0_DIALOG_BOGGY_RETURN, 2, 0},
    {512, ASSET_12DC_DIALOG_BOGGY_MEET_AS_BANJO, 1, 0},
    {512, ASSET_12C0_DIALOG_BOGGY_RETURN, 2, 0},
    {0x400, ASSET_12DD_DIALOG_BOGGY_MEET_AS_KAZOOIE, 1, 0},
    {0x400, ASSET_12DE_DIALOG_BOGGY_RETURN_AS_KAZOOIE, 2, 0},
    {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0},
};
subaddiedialog_UnkStruct1 D_808007C8_chboggy[7] = {
    {1, ASSET_12C1_DIALOG_BOGGY_FED, 1, 0},
    {1, ASSET_12C2_DIALOG_BOGGY_FED_RETURN, 2, 0},
    {512, ASSET_12C1_DIALOG_BOGGY_FED, 1, 0},
    {512, ASSET_12C2_DIALOG_BOGGY_FED_RETURN, 2, 0},
    {0x400, ASSET_12C1_DIALOG_BOGGY_FED, 1, 0},
    {0x400, ASSET_12C2_DIALOG_BOGGY_FED_RETURN, 2, 0},
    {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0},
};
subaddiedialog_UnkStruct2 D_80800800_chboggy = {FLAG_437_DIALOG_HFP_BOGGY, 0, 400, ZOOMBOX_SPRITE_47_BOGGY, 0, 12, 3, 100, 0};
subaddiedialog_UnkStruct2 D_80800810_chboggy = {FLAG_439_DIALOG_HFP_BOGGY_FED, 0, 400, ZOOMBOX_SPRITE_47_BOGGY, 0, 12, 3, 100, 0};
s16 D_80800820_chboggy[8] = {19, SFX_430_UNKNOWN, 10, 307, 22, 32700, 0, 0};
s16 D_80800830_chboggy[8] = {774, 19, SFX_666_BOGGY_UNKNOWN, 23, 8000, 9000, 15, 0};
ActorData D_80800840_chboggy = {MARKER_379_BOGGY, PROP_4A5_BOGGY, ASSET_8F1_MODEL_BOGGY, 1, D_80800770_chboggy, func_80800220_chboggy, func_80105834, func_80800504_chboggy,
    0, 0, 0.0f, 0, 0, {{0, 1290}}, NULL, NULL, 0x14, 0, func_80800000_chboggy, actor_new,
    {{-32768, 13318}}, func_808000EC_chboggy, NULL};
ActorData D_80800888_chboggy = {MARKER_158_GENERIC, PROP_530_BOGGYS_IGLOO_SLED, ASSET_5EE_MODEL_HFP_BOGGYS_IGLOO_SLED, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f,
    0, 0, {{2, 2048}}, NULL, NULL, 0, 0, func_80800634_chboggy, actor_new, {{-32760,
    11266}}, NULL, NULL};

void func_80800000_chboggy(Actor* arg0)
{
    arg0->scale = 0.18f;
    if (flag_getValue(FLAG_439_DIALOG_HFP_BOGGY_FED) || _glcutDll_entrypoint_20())
    {
        func_80101FDC(arg0, 3);
    }
}

void func_80800054_chboggy(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 first;
    s32 second;

    first = _subaddiedialog_entrypoint_9(arg0, arg1, D_80800790_chboggy, 7);
    second = _subaddiedialog_entrypoint_9(arg0, arg1, D_808007C8_chboggy, 7);
    if (first == 1)
    {
        func_80101FDC(arg0, 1);
        flag_setValueTrue(FLAG_447_HFP_BOGGY_ASKED_FOR_FISH);
    }
    else if (second == 1)
    {
        func_800F82D4(character_getActiveIndex(), 0);
    }
}

s32 func_808000EC_chboggy(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        func_80800054_chboggy(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case EVENT_1F_ACTOR_PRE_DRAW:
        func_800DF3E0();
        actor_predrawMethod(arg0);
        modelRender_setAppendageVisibility(3, (arg0->unk70_10 == 1) ? 1 : 2);
        return 1;
    case EVENT_7D_BOGGY_FISH_LANDED:
        func_80101FDC(arg0, 2);
        return 1;
    case EVENT_3D_SPAWN_QUEUE_CALL:
        if (arg2 == 0x22B)
        {
            _subaddieaudioquick_entrypoint_2(arg0, &BOGGY_DATA(arg0)->unk10, D_80800820_chboggy);
            BOGGY_DATA(arg0)->unk0[1] -= 60.0f;
            _chbounce_entrypoint_9(actorList_getFromMarker(func_800D10D4(JIGGY_40_HFP_BOGGY, TYPE_1_JIGGY, BOGGY_DATA(arg0)->unk0, 0, NULL)))[1] = 0.0f;
        }
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800220_chboggy(Actor* arg0)
{
    _sudeflect_entrypoint_0(arg0->position, 175.0f, 175.0f, 0xE);
    func_80800554_chboggy(arg0);
    switch (arg0->unk70_10)
    {
    case 1:
        _subaddieaudioquick_entrypoint_3(arg0, &BOGGY_DATA(arg0)->unk10, D_808006A0_chboggy, 0.1298f);
        _subaddieaudioquick_entrypoint_4(arg0, &BOGGY_DATA(arg0)->unk10, D_80800704_chboggy, D_80800740_chboggy);
        _subaddieaudioquick_entrypoint_3(arg0, &BOGGY_DATA(arg0)->unk10, D_80800710_chboggy, 0.42f);
        _subaddieaudioquick_entrypoint_3(arg0, &BOGGY_DATA(arg0)->unk10, D_808006F8_chboggy, 0.58f);
        _subaddieaudioquick_entrypoint_4(arg0, &BOGGY_DATA(arg0)->unk10, D_808006C8_chboggy, D_8080074C_chboggy);
        if (flag_getValue(FLAG_447_HFP_BOGGY_ASKED_FOR_FISH))
        {
            // 400 horizontally, at any height. From the igloo's lower floor too?
            func_800902E4(arg0->position, 400.0f, PROP_4D7_PICKUP_BOGGY_FISH, &arg0);
            if ((character_getInventByProp(character_getActiveIndex(), PROP_4D7_PICKUP_BOGGY_FISH) || (activePlayer_getHeldProp() == PROP_4D7_PICKUP_BOGGY_FISH)) && func_80090818())
            {
                func_80090768(arg0->actorData);
                inventory_showValue(ITEM_51_BOGGY_FISH);
                func_800F8300(character_getActiveIndex(), 2, arg0->position);
            }
        }
        if (flag_getValue(FLAG_439_DIALOG_HFP_BOGGY_FED))
        {
            flag_setValueTrue(FLAG_437_DIALOG_HFP_BOGGY);
        }
        _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_80800800_chboggy, D_80800790_chboggy, 7);
        break;
    case 2:
        _subaddieaudioquick_entrypoint_3(arg0, &BOGGY_DATA(arg0)->unk10, D_808006B0_chboggy, 0.05f);
        _subaddieaudioquick_entrypoint_4(arg0, &BOGGY_DATA(arg0)->unk10, D_808006E8_chboggy, D_80800760_chboggy);
        _subaddieaudioquick_entrypoint_4(arg0, &BOGGY_DATA(arg0)->unk10, D_808006B8_chboggy, D_80800730_chboggy);
        if (func_80101E14(arg0, 0.6f) && !collectable_isCollected(JIGGY_40_HFP_BOGGY, TYPE_1_JIGGY) && !collectable_isSpawned(JIGGY_40_HFP_BOGGY, TYPE_1_JIGGY))
        {
            actor_queueSpawnCall(arg0, 0x22B);
        }
        if (func_80101E14(arg0, 0.99f))
        {
            func_80101FDC(arg0, 3);
        }
        break;
    case 3:
        _subaddieaudioquick_entrypoint_3(arg0, &BOGGY_DATA(arg0)->unk10, D_808006D8_chboggy, 0.22f);
        _subaddieaudioquick_entrypoint_4(arg0, &BOGGY_DATA(arg0)->unk10, D_808006B8_chboggy, D_80800720_chboggy);
        _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_80800810_chboggy, D_808007C8_chboggy, 7);
        break;
    }
}

void func_80800504_chboggy(Actor* arg0, GraphicsBuffers *arg1)
{
    actor_drawWithPreDrawEvent(arg0, arg1);
    if (arg0->unk7C_12)
    {
        func_800DBEFC(func_80104130(), 4, BOGGY_DATA(arg0)->unk0);
    }
}

void func_80800554_chboggy(Actor* arg0)
{
    s32 frame;
    IdGlowa* glow;
    u8 id;

    glow = _idworld_entrypoint_0(0x35C);
    if (glow != NULL)
    {
        frame = _idglowa_entrypoint_1(glow) * 32.0f;
        if (frame == 0x13)
        {
            flag_setValueTrue(FLAG3_A2E_HFP_BOGGY_SFX_PENDING);
        }
        if ((frame == 0x12) && flag_getValue(FLAG3_A2E_HFP_BOGGY_SFX_PENDING))
        {
            id = sfxsource_runCommandList(0, NULL, D_80800830_chboggy);
            func_800C36F4(id, 1);
            func_800C3A40(id, 1.0f, 1.4f, 1.0f);
            func_800C3BDC(id);
            flag_setValueFalse(FLAG3_A2E_HFP_BOGGY_SFX_PENDING);
        }
    }
}

ActorData* chboggy_entrypoint_0(void)
{
    return &D_80800840_chboggy;
}
void func_80800634_chboggy(Actor* arg0)
{
    arg0->rotation[0] = arg0->unk74_7;
    arg0->rotation[2] = arg0->scale * 100.0f;
    arg0->scale = 2.0f;
}

ActorData* chboggy_entrypoint_1(void)
{
    return &D_80800888_chboggy;
}
