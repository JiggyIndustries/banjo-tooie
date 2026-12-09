#include "ch/signpost.h"

void func_80800230_chsignpost(Actor*, s16, s16);
void func_80800264_chsignpost(Actor *, s32, s32);
s32 func_80800274_chsignpost(Actor*);

void func_80800058_chsignpost(Actor* arg0);
void func_8080000C_chsignpost(Actor* arg0);
s32 func_8080019C_chsignpost(Actor* arg0, s32 arg1, s32 arg2);

ActorData D_808002E0_chsignpost = {MARKER_22D_SIGNPOST, PROP_198_SIGNPOST, ASSET_7A2_MODEL_MYSTERY_SIGN, 1, NULL, func_80800058_chsignpost, NULL, actor_draw, 0x1C2,
    0, 1.5f, 0, 0, {{16384, 2048}}, NULL, NULL, 0, 0, func_8080000C_chsignpost, actor_new,
    {{-32248, 9298}}, func_8080019C_chsignpost, NULL};
f32 D_80800328_chsignpost[6] = {2.6e+02f, 175.0f, 175.0f, 75.0f, 0.0f, 0.0f};

ActorData* chsignpost_entrypoint_0(void) {
    return &D_808002E0_chsignpost;
}

void func_8080000C_chsignpost(Actor* arg0) 
{
    func_80102FDC(arg0, arg0->scale * 0.75f);
    arg0->actorData[4] = arg0->unk74_7 - 0x32;
}

void func_80800058_chsignpost(Actor* arg0)
{
    s32 var_v1;
    u32 var_a2;

    switch (arg0->unk70_10)
    {
    case 1:
        if (flag_getValue(FLAG_03A_DIALOG_SIGNPOST) == 0)
        {
            if ((func_8010CAC0(arg0->position, 0x15EU) != 0) && (func_8010CD88(arg0, 360.0f, 70.0f) != 0) && (func_800F4B8C(character_getActiveIndex(), -1U, 0) != 0))
            {
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_16C2_DIALOG_SIGNPOST_MEET, 0xEU, arg0->position, ZOOMBOX_SPRITE_28_JAMJARS_SIGNPOST);
                func_80101FDC(arg0, 2U);
                flag_setValueTrue(FLAG_03A_DIALOG_SIGNPOST);
                return;
            }
        }
        else
        {


            if (arg0->unk70_0 != 0)
            {
                var_v1 = 4;
            }
            else
            {
                var_v1 = 0;
            }
            if (arg0->unk70_0 != 0)
            {
                var_a2 = 0x15E;
            }
            else
            {
                var_a2 = 0xFA;
            }
            if (_subaddiedialog_entrypoint_6(arg0->position, (s32)arg0->rotation[1], var_a2, 0x46U, var_v1) != 0)
            {
                arg0->unk70_10 = 2;
                func_80800274_chsignpost(arg0);
            }
    case 2:
        return;
        }
        break;
    }
}

s32 func_8080019C_chsignpost(Actor* arg0, s32 arg1, s32 arg2) {
    switch (arg1)
    {

    case EVENT_2E_ACTOR_DIALOG_ENDED:
        func_80800230_chsignpost(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        break;
    case EVENT_2F_ACTOR_DIALOG_EVENT:
        func_80800264_chsignpost(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        break;
    case EVENT_52_DIALOG_CAMERA_FRAMING:
        _gcdialogcamera_entrypoint_3(D_80800328_chsignpost, arg0->scale);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800230_chsignpost(Actor* arg0, s16 arg1, s16 arg2)
{
    if ((arg0->unk70_10) == 2)
    {
        arg0->unk70_10 = 1;
    }
}

void func_80800264_chsignpost(Actor *arg0, s32 arg1, s32 arg2) {
}

s32 func_80800274_chsignpost(Actor* arg0)
{
    s32 sp20;
    s32 var_a1;

    var_a1 = arg0->actorData[4] + ASSET_1686_DIALOG_SIGNPOST_TIPTOE_HINT;
    if ((var_a1 >= ASSET_16B7_DIALOG_SIGNPOST_MT_JIGGY_SECRETS) && (var_a1 < ASSET_16BF_DIALOG_SIGNPOST_JIGGY_SECRETS_LOCKED))
    {
        sp20 = var_a1;
        if (cheat_isActive(CHEAT_6_GETJIGGY) == 0)
        {
            var_a1 = ASSET_16BF_DIALOG_SIGNPOST_JIGGY_SECRETS_LOCKED;
        }
    }
    _subaddiedialog_entrypoint_11(arg0->unk0, var_a1, 0xFU, arg0->position, ZOOMBOX_SPRITE_28_JAMJARS_SIGNPOST);
    return 1;
}
