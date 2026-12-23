#include "ch/pawnbroker.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[0x4];
    /* 0x10 */ u32 unk10;
} PawnbrokerData;

#define PAWNBROKER_DATA(a) ((PawnbrokerData *) (a)->actorData)

void func_80800664_chpawnbroker(Actor*);
void func_80800694_chpawnbroker(Actor*);
void func_808006FC_chpawnbroker(Actor*, PropId);
s32 func_808007BC_chpawnbroker(Actor*, subaddiedialog_UnkStruct2 *, subaddiedialog_UnkStruct1 *, s32, s32);
void func_8080083C_chpawnbroker(Actor*, s32, s32);
s32 func_80800A50_chpawnbroker(Actor*, s32, s32);
void func_80800AA8_chpawnbroker(Actor*);
void func_80800AE4_chpawnbroker(Actor*, s32, s32);
void func_80800B88_chpawnbroker(Actor*, s32, s32);
s32 func_80800C00_chpawnbroker(s32, s32);
void chpawnbroker_glass_init(Actor*);
void func_80800E3C_chpawnbroker(Actor*);

void chpawnbroker_pawno_update(Actor* arg0);
void chpawnbroker_pawno_destroy(Actor* arg0);
void chpawnbroker_pawno_init(Actor* arg0);
s32 chpawnbroker_pawno_eventHandler(Actor* actor, s32 eventType, s32 arg2);
void chpawnbroker_glass_update(Actor* arg0);
s32 chpawnbroker_glass_eventHandler(Actor* arg0, s32 arg1, s32 arg2);
void chpawnbroker_register_update(Actor* arg0);
void chpawnbroker_register_init(Actor *arg0);

subaddiedialog_UnkStruct1 D_80800ED0_chpawnbroker[7] = {
    {1, ASSET_FE3_DIALOG_PAWNO_FIRST_MEET, 1, 0},
    {1, ASSET_FE4_DIALOG_PAWNO_JIGGY_REMINDER, 2, 0},
    {512, ASSET_1057_DIALOG_PAWNO_MEET_AS_BANJO, 1, 0},
    {512, ASSET_FE4_DIALOG_PAWNO_JIGGY_REMINDER, 2, 0},
    {0x400, ASSET_1058_DIALOG_PAWNO_MEET_AS_KAZOOIE, 1, 0},
    {0x400, ASSET_FE4_DIALOG_PAWNO_JIGGY_REMINDER, 2, 0},
    {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0},
};
subaddiedialog_UnkStruct1 D_80800F08_chpawnbroker[7] = {
    {1, ASSET_FE5_DIALOG_PAWNO_CHEATO_PAGE_OFFER, 1, 0},
    {1, ASSET_FE6_DIALOG_PAWNO_CHEATO_PAGE_REMINDER, 2, 0},
    {512, ASSET_1059_DIALOG_PAWNO_CHEATO_PAGE_OFFER_AS_BANJO, 1, 0},
    {512, ASSET_105B_DIALOG_PAWNO_CHEATO_PAGE_REPEAT_AS_BANJO, 2, 0},
    {0x400, ASSET_105A_DIALOG_PAWNO_CHEATO_PAGE_OFFER_AS_KAZOOIE, 1, 0},
    {0x400, ASSET_FE6_DIALOG_PAWNO_CHEATO_PAGE_REMINDER, 2, 0},
    {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0},
};
subaddiedialog_UnkStruct1 D_80800F40_chpawnbroker[4] = {{1, ASSET_FEB_DIALOG_PAWNO_SOLD_OUT, 2, 0}, {512, ASSET_105C_DIALOG_PAWNO_SOLD_OUT_AS_BANJO, 2, 0}, {0x400, ASSET_105D_DIALOG_PAWNO_SOLD_OUT_AS_KAZOOIE, 2, 0}, {0xFFFEDFFF, ASSET_120B_DIALOG_NPC_REFUSE_TRANSFORMATION, 3, 0}};
f32 D_80800F60_chpawnbroker[4] = {2.5e+02f, 1.5e+02f, 1.5e+02f, 1.5e+02f};
ActorAnimation D_80800F70_chpawnbroker[9] = {
    {0.0f, 0, 0},
    {7.85f, ASSET_115_ANIM_PAWNO_IDLE, 1},
    {7.85f, ASSET_115_ANIM_PAWNO_IDLE, 1},
    {7.85f, ASSET_115_ANIM_PAWNO_IDLE, 1},
    {8.83f, ASSET_117_ANIM_PAWNO_SELL, 2},
    {7.85f, ASSET_115_ANIM_PAWNO_IDLE, 1},
    {7.85f, ASSET_115_ANIM_PAWNO_IDLE, 1},
    {8.83f, ASSET_117_ANIM_PAWNO_SELL, 2},
    {7.85f, ASSET_115_ANIM_PAWNO_IDLE, 1},
};
ActorAnimation D_80800FB8_chpawnbroker[3] = {{0.0f, 0, 0}, {8.83f, ASSET_118_ANIM_PAWNOS_REGISTER_SELL, 68}, {8.83f, ASSET_118_ANIM_PAWNOS_REGISTER_SELL, 2}};
ActorData D_80800FD0_chpawnbroker = {MARKER_2B4_PAWNO, PROP_352_PAWNO, ASSET_6C3_MODEL_PAWNO, 2, D_80800F70_chpawnbroker, chpawnbroker_pawno_update, func_80105834,
    actor_draw, 0, 0, 1.4f, 0, 0, {{0, 288}}, chpawnbroker_pawno_destroy, NULL,
    0x14, 0, chpawnbroker_pawno_init, actor_new, {{-32256, 9346}}, chpawnbroker_pawno_eventHandler,
    NULL};
ActorData D_80801018_chpawnbroker = {MARKER_2B5_PAWNOS_GLASS_CABINET, PROP_353_PAWNOS_GLASS_CABINET, ASSET_757_MODEL_JRL_PAWNOS_GLASS_CABINET, 1, NULL, chpawnbroker_glass_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{2, 2052}}, NULL, NULL, 0, 0, chpawnbroker_glass_init,
    actor_new, {{-32768, 9346}}, chpawnbroker_glass_eventHandler, NULL};
ActorData D_80801060_chpawnbroker = {MARKER_2B6_PAWNOS_REGISTER, PROP_354_PAWNOS_REGISTER, ASSET_6C4_MODEL_PAWNOS_REGISTER, 1, D_80800FB8_chpawnbroker, chpawnbroker_register_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 2052}}, NULL, NULL, 0, 0, chpawnbroker_register_init,
    actor_new, {{-32768, 8194}}, NULL, NULL};
subaddiedialog_UnkStruct2 D_808010A8_chpawnbroker = {0, 0, 480, ZOOMBOX_SPRITE_53_PAWNO, 0, 12, 38, 50, 1};
f32 D_808010B8_chpawnbroker[3] = {461.0f, 95.0f, -100.0f};
s16 D_808010C4_chpawnbroker[4] = {19, SFX_532_PAWNO_SELL, 0, 0};
s16 D_808010CC_chpawnbroker[6] = {19, SFX_533_UNKNOWN, 13, 320, 345, 0};
s16 D_808010D8_chpawnbroker[6] = {19, SFX_564_UNKNOWN, 13, 243, 268, 0};
s16 D_808010E4_chpawnbroker[6] = {19, SFX_565_PAWNO_IDLE, 13, 243, 268, 0};
f32 D_808010F0_chpawnbroker[4] = {0.18f, 0.28f, 0.36f, -1.0f};
s16 D_80801100_chpawnbroker[26] = {
    29, ASSET_758_MODEL_JRL_PAWNOS_GLASS_CABINET_SHARD, 20, 43, 204, 307, 45, 500, 600, 27, -1000, -800, 34, 307, 358, 153, 204, 30, 30, 40, 14,
    50, 60, 5, 0, 0
};
s16 D_80801134_chpawnbroker[8] = {19, SFX_48D_GLASS_BREAKING_7, 24, 1, 1250, 2500, 0, 0};
s16 D_80801144_chpawnbroker[4] = {19, SFX_520_UNKNOWN, 0, 0};
s16 D_8080114C_chpawnbroker[4] = {19, SFX_521_PAWNOS_REGISTER_SELL, 0, 0};
f32 D_80801154_chpawnbroker[3] = {0.23f, 0.32f, -1.0f};

//Pawno
ActorData* chpawnbroker_entrypoint_0(void)
{
    return &D_80800FD0_chpawnbroker;
}

//Glass Cabinet
ActorData* chpawnbroker_entrypoint_1(void) {
    return &D_80801018_chpawnbroker;
}

//Cash Register
ActorData* chpawnbroker_entrypoint_2(void) {
    return &D_80801060_chpawnbroker;
}

//Pawno Update
void chpawnbroker_pawno_update(Actor* arg0)
{
    ExpressionState *sp3C;
    f32 temp[3];
    sp3C = actor_getAdditionalMem(arg0, 1U);
    inventory_showValue(ITEM_4E_DOUBLOON);
    _sudeflect_entrypoint_1(D_808010B8_chpawnbroker, 60.0f, 0.0f, 60.0f, 2);
    _sudeflect_entrypoint_1(arg0->position, 250.0f, 0.0f, 100.0f, 0xA);
    _suexpression_entrypoint_10(sp3C, arg0->unk0, 0U);
    if ((func_801022E4(arg0) != 0x115) || (func_80102320(arg0, 0.55f, 0.99f) == 0))
    {
        _suexpression_entrypoint_18(sp3C, 1);
    }
    switch (arg0->unk70_10)
    {
        //Exit Dialog
        case 2:
            func_80800694_chpawnbroker(arg0);
            if (func_808007BC_chpawnbroker(arg0, &D_808010A8_chpawnbroker, D_80800ED0_chpawnbroker, 7, 0x6A5) != 0)
            {
                func_80800AE4_chpawnbroker(arg0, 3, 0);
                return;
            }
            return;
        //Second Item Available Idle
        case 6:
            func_80800694_chpawnbroker(arg0);
            if (func_808007BC_chpawnbroker(arg0, &D_808010A8_chpawnbroker, D_80800F08_chpawnbroker, 7, 0x6A6) != 0)
            {
                func_80800AE4_chpawnbroker(arg0, 3, 0);
                return;
            }
            break;
        //Just Sold First Item
        case 5:
            func_80800694_chpawnbroker(arg0);
            if (func_808007BC_chpawnbroker(arg0, &D_808010A8_chpawnbroker, D_80800F40_chpawnbroker, 4, 0) != 0)
            {
                func_80800AE4_chpawnbroker(arg0, 5, 1);
                return;
            }
            break;
        //Everything has been sold
        case 8:
            func_80800694_chpawnbroker(arg0);
            if (func_808007BC_chpawnbroker(arg0, &D_808010A8_chpawnbroker, D_80800F40_chpawnbroker, 4, 0) != 0)
            {
                func_80800AE4_chpawnbroker(arg0, 5, 1);
                return;
            }
            break;
        //Purchasing First Item
        case 4:
            func_80800664_chpawnbroker(arg0);
            if (func_80101DDC(arg0) != 0)
            {
                func_80102424(arg0, 5);
                //Explode the glass cage
                event_sendToActorsOfType(PROP_353_PAWNOS_GLASS_CABINET, EVENT_05_EXPLODE, 0);
                flag_setValueTrue(FLAG_0B4_JRL_PAWNOS_JIGGY_PURCHASED);
                return;
            }
            break;
        //Throwing the gold to Pawno
        case 3:
            func_80800694_chpawnbroker(arg0);
            func_80103DFC(arg0, temp);
            if (_subaddieitem_entrypoint_3(arg0, temp, actor_getAdditionalMem(arg0, 0U)) != 0)
            {
                //Start Sale Complete Dialog
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_FE8_DIALOG_PAWNO_PURCHASE_COMPLETE, 0xEU, arg0->position, ZOOMBOX_SPRITE_53_PAWNO);
                func_80102424(arg0, 1);
                return;
            }
            break;
        //Purchasing Second Item
        case 7:
            func_80800664_chpawnbroker(arg0);
            if (func_80101DDC(arg0) != 0)
            {
                func_80102424(arg0, 8);
                //Explode the glass cage
                event_sendToActorsOfType(PROP_353_PAWNOS_GLASS_CABINET, EVENT_05_EXPLODE, 0);
                flag_setValueTrue(FLAG_0B5_JRL_PAWNOS_CHEATO_PAGE_PURCHASED);
                return;
            }
            break;
        default:
            func_80800694_chpawnbroker(arg0);
            break;
    }
}

//Pawno
void chpawnbroker_pawno_init(Actor* arg0)
{
    u32 sp44;
    Prop* temp_a1;
    f32 sp34[3];
    s32 sp30;

    temp_a1 = _gccubesearch_entrypoint_0(PROP_154_POINT_A_UNKNOWN, arg0);
    ml_vec3s_to_vec3f(PAWNBROKER_DATA(arg0)->unk0, temp_a1->position);
    if ((collectable_isCollected(0x27U, TYPE_1_JIGGY) != 0) && (collectable_isCollected(0xAU, TYPE_4_CHEATO) != 0))
    {
        sp44 = 8;
    }
    else if (collectable_isCollected(0x27U, TYPE_1_JIGGY) != 0)
    {
        sp30 = 1;
        if ((_plsu_entrypoint_0(sp34, PAWNBROKER_DATA(arg0)->unk0) != -1) && (ml_vec3f_distance(sp34, PAWNBROKER_DATA(arg0)->unk0) < 250.0f))
        {
            sp30 = 0;
        }
        if (flag_getValue(FLAG_0B5_JRL_PAWNOS_CHEATO_PAGE_PURCHASED) != 0)
        {
            if (collectable_isSpawned(0xAU, TYPE_4_CHEATO) == 0)
            {
                collectable_spawnItem(0xAU, TYPE_4_CHEATO, PAWNBROKER_DATA(arg0)->unk0, 3U, NULL);
            }
            sp44 = 8;
        }
        else if (sp30 != 0)
        {
            if (collectable_isSpawned(0xAU, TYPE_4_CHEATO) == 0)
            {
                collectable_spawnItem(0xAU, TYPE_4_CHEATO, PAWNBROKER_DATA(arg0)->unk0, 3U, NULL);
            }
            sp44 = 6;
        }
        else
        {
            sp44 = 5;
        }
    }
    else if (flag_getValue(FLAG_0B4_JRL_PAWNOS_JIGGY_PURCHASED) != 0)
    {
        sp44 = 5;
    }
    else
    {
        sp44 = 2;
    }
    if ((sp44 != 5) && (sp44 != 8))
    {
        actor_queueSpawnCall(arg0, PROP_353_PAWNOS_GLASS_CABINET);
    }
    _subaddieitem_entrypoint_0(actor_getAdditionalMem(arg0, 0U), PROP_4E4_PICKUP_DOUBLOON, -1, 3);
    _subaddieitem_entrypoint_1(actor_getAdditionalMem(arg0, 0U), flag_getValue(FLAG_0B4_JRL_PAWNOS_JIGGY_PURCHASED) != 0 ? 5 : 0x14);
    func_80101FDC(arg0, sp44);
    func_8010A3E8(arg0, 0.8f);
}

//Pawno
void chpawnbroker_pawno_destroy(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}

//Pawno Event Handler
s32 chpawnbroker_pawno_eventHandler(Actor* actor, s32 eventType, s32 arg2)
{
    ExpressionState *sp1C;
    s16* temp = (s16*)&arg2;

    switch (eventType)
    {
        //Just Finished a dialog
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_8080083C_chpawnbroker(actor, temp[0], temp[1]);
            break;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_808006FC_chpawnbroker(actor, arg2);
            break;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_80800F60_chpawnbroker, actor->scale);
            break;
        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return func_80800A50_chpawnbroker(actor, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 0x10);
        case EVENT_0B_CAMERA_PATH_ENDED:
            func_80800AA8_chpawnbroker(actor);
            return 4;
        case EVENT_95_ACTOR_SPAWNED:
            sp1C = _suexpression_entrypoint_7(actor, 1U, 0x53U);
            _suexpression_entrypoint_12(sp1C, 70.0f, 30.0f);
            _suexpression_entrypoint_17(sp1C, 0x3E8);
            actor_queueSpawnCall(actor, 0x354U);
            break;
        default:
            return 0;
    }

    return 1;
}

void func_80800664_chpawnbroker(Actor* arg0) 
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808010C4_chpawnbroker, 0.52f);
}

void func_80800694_chpawnbroker(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808010D8_chpawnbroker, D_808010F0_chpawnbroker);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808010CC_chpawnbroker, 0.0f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808010E4_chpawnbroker, 0.0f);
}

void func_808006FC_chpawnbroker(Actor* arg0, PropId arg1)
{
    Actor* temp_v0;

    switch (arg1)
    {
        case PROP_136_CHEATO_PAGE_REAL:
            func_80108528(arg1, PAWNBROKER_DATA(arg0)->unk0, 0xA, &arg0);
            return;
        case PROP_353_PAWNOS_GLASS_CABINET:
            func_80108528(arg1, PAWNBROKER_DATA(arg0)->unk0, 0, &arg0);
            return;
        case PROP_354_PAWNOS_REGISTER:
            temp_v0 = spawn_child_actor(arg1, &arg0);
            func_80102FDC(temp_v0, arg0->scale);
            func_80108944(temp_v0, arg0);
            arg0->unk3C = temp_v0->unk0;
            return;
    }
}

s32 func_808007BC_chpawnbroker(Actor* arg0, subaddiedialog_UnkStruct2 *arg1, subaddiedialog_UnkStruct1 *arg2, s32 arg3, s32 arg4)
{
    s32 temp_v0;

    arg1->DialogFlag = arg4;
    temp_v0 = _subaddiedialog_entrypoint_8(arg0, arg0->position, arg1, arg2, arg3);
    if (temp_v0 == 0)
    {
        return 0;
    }
    if (_subaddiedialog_entrypoint_9(arg0, temp_v0, arg2, arg3) != 3)
    {
        return 1;
    }
    return 0;
}

//Returned from a dialog
void func_8080083C_chpawnbroker(Actor* arg0, s32 dialogEnded, s32 choiceResult)
{
    s32 SecondSaleResponse;
    s32 FirstSaleResponse;
    s32 NextState;

    switch (dialogEnded)
    {
        case ASSET_FE4_DIALOG_PAWNO_JIGGY_REMINDER:
        case ASSET_FE6_DIALOG_PAWNO_CHEATO_PAGE_REMINDER:
        case ASSET_105B_DIALOG_PAWNO_CHEATO_PAGE_REPEAT_AS_BANJO:
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_FEA_DIALOG_PAWNO_PURCHASE_QUESTION, 0x4EU, arg0->position, ZOOMBOX_SPRITE_53_PAWNO);
            return;
        case ASSET_FEA_DIALOG_PAWNO_PURCHASE_QUESTION:
            if (flag_getValue(FLAG_0B4_JRL_PAWNOS_JIGGY_PURCHASED) != 0)
            {
                SecondSaleResponse = func_80800C00_chpawnbroker(5, choiceResult);
                _subaddiedialog_entrypoint_11(arg0->unk0, SecondSaleResponse, 0xEU, arg0->position, ZOOMBOX_SPRITE_53_PAWNO);
                //If we are going through with the sale
                if (SecondSaleResponse == ASSET_1040_DIALOG_PAWNO_PAY)
                {
                    arg0->unk64_20 = 0;
                }
            }
            else
            {
                FirstSaleResponse = func_80800C00_chpawnbroker(20, choiceResult);
                _subaddiedialog_entrypoint_11(arg0->unk0, FirstSaleResponse, 0xEU, arg0->position, ZOOMBOX_SPRITE_53_PAWNO);
                //If we are going through with the sale
                if (FirstSaleResponse == ASSET_1040_DIALOG_PAWNO_PAY)
                {
                    arg0->unk64_20 = 1;
                }
            }
            return;
        //Let's see some gold
        case ASSET_1040_DIALOG_PAWNO_PAY:
            _subaddieitem_entrypoint_2(actor_getAdditionalMem(arg0, 0U));
            func_80102424(arg0, 3);
            return;
        //Pleasure doing business
        case ASSET_FE8_DIALOG_PAWNO_PURCHASE_COMPLETE:
            if (arg0->unk64_20 != 0)
            {
                //Sell First Item
                NextState = 4;
            }
            else
            {
                //Sell Second Item
                NextState = 7;
            }
            func_80102424(arg0, NextState);
            func_80102424(actorList_getFromMarker(arg0->unk3C), 2);
            func_80800B88_chpawnbroker(arg0, 3, 0x30);
            return;
    }
    if (flag_getValue(FLAG_0B5_JRL_PAWNOS_CHEATO_PAGE_PURCHASED) != 0)
    {
        //Already sold everything state
        NextState = 8;
    }
    else
    {
        if (flag_getValue(FLAG_0B4_JRL_PAWNOS_JIGGY_PURCHASED) != 0)
        {
            //If we have collected the jiggy and have spawned the second item
            if ((collectable_isCollected(0x27U, TYPE_1_JIGGY) != 0) && (collectable_isSpawned(0xAU, TYPE_4_CHEATO) != 0))
            {
                //Go Collect item 2
                NextState = 6;
            }
            else
            {
                //Go Collect item 1
                NextState = 5;
            }
        }
        else
        {
            //End Dialog
            NextState = 2;
        }
    }
    func_80800AA8_chpawnbroker(arg0);
    func_80102424(arg0, NextState);
}

s32 func_80800A50_chpawnbroker(Actor* arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_entrypoint_0(arg1, arg2) != 0)
    {
        if (PAWNBROKER_DATA(arg0)->unk10 != 2)
        {
            func_80800AE4_chpawnbroker(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_80800AA8_chpawnbroker(Actor* arg0)
{
    if (PAWNBROKER_DATA(arg0)->unk10 != 0)
    {
        _capod_entrypoint_3(0U);
        PAWNBROKER_DATA(arg0)->unk10 = 0;
    }
}

void func_80800AE4_chpawnbroker(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (PAWNBROKER_DATA(arg0)->unk10)
    {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x11U, 0);
    case 1:
        _capod_entrypoint_8(1);
        PAWNBROKER_DATA(arg0)->unk10 = 2;
        _gcdialogcamera_entrypoint_3(D_80800F60_chpawnbroker, arg0->scale);
        _gcdialogcamera_entrypoint_4(arg0->position);
        _gcdialogcamera_entrypoint_5(arg0->rotation);
        _gcdialogcamera_entrypoint_8();
    case 2:
        _capod_entrypoint_7(arg1, arg2);
        return;
    }
}

void func_80800B88_chpawnbroker(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (PAWNBROKER_DATA(arg0)->unk10)
    {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x11U, arg2);
    case 2:
        PAWNBROKER_DATA(arg0)->unk10 = 1;
    case 1:
        _capod_entrypoint_6(arg0->unk0, arg1, arg2);
        return;
    }
}

//Get the Dialog Response for trying to pay for an item
s32 func_80800C00_chpawnbroker(s32 NumDoubloons, s32 SaleConfirmation)
{
    if (SaleConfirmation > 0)
    {
        //Check if we have enough doubloons
        if (inventory_getValue(ITEM_4E_DOUBLOON) >= NumDoubloons)
        {
            //Check the current player's transformation if valid
            if (character_includedInTransformMask(character_getActiveIndex(), ALLOW_BANJO | ALLOW_BK) != 0)
            {
                //Sure
                return ASSET_1040_DIALOG_PAWNO_PAY;
            }
            //Not Correct Transformation
            return ASSET_1225_DIALOG_NPC_JRL_REFUSE_PAY_WITH_EGGS;
        }
        //Cannot Afford it
        return ASSET_FE9_DIALOG_PAWNO_NOT_ENOUGH_DOUBLOONS;
    }
    //Player Declined to sell
    return ASSET_FE7_DIALOG_PAWNO_PURCHASE_DECLINED;
}

//Glass Cabinet Update
void chpawnbroker_glass_update(Actor* arg0)
{
    switch (arg0->unk70_10)
    {
        case 1:
            chpawnbroker_glass_init(arg0);
        case 2:
            return;
    }
}

//Glass Cabinet
void chpawnbroker_glass_init(Actor* arg0)
{
    Actor* ItemForSale;

    arg0->position[1] -= 40.0f;
    //Have we collected the jiggy
    if (collectable_isCollected(JIGGY_27_JRL_PAWNOS, TYPE_1_JIGGY) == 0)
    {
        ItemForSale = actorList_getFromMarker(collectable_getMarkerForJiggy(JIGGY_27_JRL_PAWNOS, TYPE_1_JIGGY));
    }
    //Have we collected the Cheato page
    else if (collectable_isCollected(0xAU, TYPE_4_CHEATO) == 0)
    {
        ItemForSale = _subaddiefind_entrypoint_0(arg0->position, PROP_136_CHEATO_PAGE_REAL, -1, 0);
    }
#ifdef AVOID_UB
    else {
        return;
    }
#endif

    arg0->unk3C = ItemForSale->unk0;
    //Disable Collision
    actor_disableCollision(ItemForSale);
    func_80102424(arg0, 2);
}

//Glass Cabinet Event Handler
s32 chpawnbroker_glass_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == EVENT_05_EXPLODE)
    {
        func_800BBCB8(arg0->position, arg0->position, arg0->scale, 0x28, D_80801100_chpawnbroker);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801134_chpawnbroker);
        actor_enableCollision(actorList_getFromMarker(arg0->unk3C));
        actor_mark_delete(arg0);
        return 1;
    }
    return 0;
}

//Cash Register Update
void chpawnbroker_register_update(Actor* arg0)
{
    if (arg0->unk70_10 == 2)
    {
        func_80800E3C_chpawnbroker(arg0);
        if (func_80101DDC(arg0) != 0)
        {
            func_80102424(arg0, 1);
        }
    }
}

//Cash Register
void chpawnbroker_register_init(Actor *arg0) 
{
}

//Cash Register
void func_80800E3C_chpawnbroker(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801144_chpawnbroker, D_80801154_chpawnbroker);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_8080114C_chpawnbroker, 0.5f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_8080114C_chpawnbroker, 0.87f);
}
