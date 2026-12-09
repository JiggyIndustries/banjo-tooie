#include "ch/jiggypost.h"

void func_80800068_chjiggypost(Actor* arg0);
void func_8080000C_chjiggypost(Actor *arg0);
s32 func_808002DC_chjiggypost(Actor* arg0, s32 arg1, s32 arg2);

ActorData D_80800380_chjiggypost = {MARKER_158_GENERIC, PROP_4AF_JIGGY_POST, ASSET_977_MODEL_JIGGY_COST_SIGN, 1, NULL, func_80800068_chjiggypost, func_80102EC0, actor_draw,
    0xFA, 0, 0.0f, 0, 0, {{16384, 2048}}, NULL, NULL, 0, 0, func_8080000C_chjiggypost,
    actor_new, {{-32760, 9298}}, func_808002DC_chjiggypost, NULL};
f32 D_808003C8_chjiggypost[6] = {260.0f, 175.0f, 175.0f, 75.0f, 0.0f, 0.0f};

ActorData* chjiggypost_entrypoint_0(void)
{
    return &D_80800380_chjiggypost;
}

void func_8080000C_chjiggypost(Actor *arg0) 
{

}

void func_80800014_chjiggypost(Actor* arg0, s32 arg1)
{
    u8 var_a2;

    if (arg1 == ASSET_1515_DIALOG_JIGGYWIGGY_ALTAR_ENOUGH_JIGGIES)
    {
        var_a2 = 0x4E;
    }
    else
    {
        var_a2 = 0xF;
    }
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, var_a2, arg0->position, ZOOMBOX_SPRITE_97_JIGGYWIGGY);
    func_80101FDC(arg0, 2);
}

void func_80800068_chjiggypost(Actor* arg0)
{

    s32 temp_a0;
    s32 temp;

    if (gcdialog_hasCurrentTextId() == 0)
    {
        func_800D2498(0x10EU, collectable_getCollectedTotal(TYPE_1_JIGGY), 0U);
        temp = _sujiggy_entrypoint_0();
        temp_a0 = (arg0->unk74_7) - 0x33;
        if (temp <= temp_a0)
        {
            temp = _sujiggy_entrypoint_2(temp_a0) - collectable_getCollectedTotal(TYPE_1_JIGGY);
            if (temp > 0)
            {
                func_800D2498(0x106U, temp, 0U);
            }
        }
    }
    if ((arg0->unk70_10) == 1)
    {
        if (flag_getValue(FLAG_4E8_DIALOG_ALTAR_OF_KNOWLEDGE) == 0)
        {
            func_80800014_chjiggypost(arg0, ASSET_1512_DIALOG_JIGGYWIGGY_ALTAR_OF_KNOWLEDGE_INTRO);
            return;
        }
        if (_subaddiedialog_entrypoint_5(arg0->position, 0xFAU, 0x3CU, 0U) != 0)
        {
            if ((((s32)arg0->unk74_7) - 0x33) < _sujiggy_entrypoint_0())
            {
                temp = ASSET_1517_DIALOG_JIGGYWIGGY_ALTAR_DOOR_ALREADY_OPEN;
            }
            else if (cheat_isActive(0xB) != 0)
            {
                temp = ASSET_155A_DIALOG_JIGGYWIGGY_ALTAR_DOOR_OPENED_BY_CHEAT;
            }
            else
            {

                if (_sujiggy_entrypoint_2(arg0->unk74_7 - 0x33) == 1)
                {
                    temp = ASSET_1513_DIALOG_JIGGYWIGGY_ALTAR_DOOR_NEEDS_1_JIGGY;
                }
                else
                {
                    temp = ASSET_1514_DIALOG_JIGGYWIGGY_ALTAR_DOOR_NEEDS_JIGGIES;
                }
            }
            func_80800014_chjiggypost(arg0, temp);
        }
    }
}

void func_808001C4_chjiggypost(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 var_a1;

    switch (arg1)
    {
    case 0x1513:
    case 0x1514:
        if (flag_getValue(FLAG_35B_JIGGYWIGGY_CUTSCENE) != 0)
        {
            if (collectable_getCollectedTotal(TYPE_1_JIGGY) >= _sujiggy_entrypoint_2(arg0->unk74_7 - 0x33))
            {
                if (activePlayer_getTransformation() == TRANSFORM_1_BK)
                {
                    var_a1 = ASSET_1515_DIALOG_JIGGYWIGGY_ALTAR_ENOUGH_JIGGIES;
                }
                else {
                    var_a1 = ASSET_152E_DIALOG_JIGGYWIGGY_ALTAR_NEED_BEAR_AND_BIRD;
                }
            }
            else
            {
                var_a1 = ASSET_1516_DIALOG_JIGGYWIGGY_ALTAR_NOT_ENOUGH_JIGGIES;
            }
            func_80800014_chjiggypost(arg0, var_a1);
        }
        else
        {
            func_800C0850();
            func_800C01A8(0x64, 0);
            func_80101FDC(arg0, 1U);
        }
        break;

    case 0x1512:
        flag_setValueTrue(FLAG_4E8_DIALOG_ALTAR_OF_KNOWLEDGE);
    default:
        func_80101FDC(arg0, 1U);
        break;
    }
    if ((arg1 == 0x1515) && (arg2 == 1))
    {
        _gcgoto_entrypoint_1(MAP_151_IOH_JIGGYWIGGY_TEMPLE, 4);
    }

}

s32 func_808002DC_chjiggypost(Actor* arg0, s32 arg1, s32 arg2)
{
    splitS32* split = (splitS32*)&arg2;
    switch (arg1)
    {
        //Finished a dialog
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_808001C4_chjiggypost(arg0, split->upper, split->lower);
        case EVENT_95_ACTOR_SPAWNED:
            break;
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            return _sujiggy_entrypoint_2(arg0->unk74_7 - 0x33);
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_808003C8_chjiggypost, arg0->scale);
            break;
        default:
            return 0;
    }
    return 1;
}
