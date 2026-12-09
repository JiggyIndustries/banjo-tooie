#include "ch/dino/familymissing.h"

s32 func_80800324_chdinofamilymissing(Actor* arg0, s32 arg1);
void func_80800418_chdinofamilymissing(Actor* arg0);


s32 func_808004A4_chdinofamilymissing(Actor *actor, s32 msg, s32 msg_arg);
void func_80800104_chdinofamilymissing(Actor* arg0);
void func_80800000_chdinofamilymissing(Actor* arg0);

ActorAnimation D_80800660_chdinofamilymissing[8] = {
    {0.0f, 0, 0},
    {0.5f, ASSET_14C_ANIM_STYRACOSAURUS_FAMILY_WALK, 1},
    {0.35f, ASSET_14C_ANIM_STYRACOSAURUS_FAMILY_WALK, 1},
    {2.2f, ASSET_3F8_ANIM_STYRACOSAURUS_KID_IDLE, 1},
    {2.2f, ASSET_3F8_ANIM_STYRACOSAURUS_KID_IDLE, 1},
    {2.2f, ASSET_3F8_ANIM_STYRACOSAURUS_KID_IDLE, 1},
    {2.2f, ASSET_3F8_ANIM_STYRACOSAURUS_KID_IDLE, 1},
    {2.2f, ASSET_3F8_ANIM_STYRACOSAURUS_KID_IDLE, 1},
};
s16 D_808006A0_chdinofamilymissing[6] = {19, SFX_44C_WALKING_NOISE_3, 10, 179, 0, 0};
Vec2f D_808006AC_chdinofamilymissing[4] = {{0.0f, 1.0f}, {0.25f, 0.75f}, {0.5f, 1.0f}, {0.75f, 0.75f}};
f32 D_808006CC_chdinofamilymissing[4] = {2e+02f, 1e+02f, 2e+02f, 1e+02f};
ActorData D_808006DC_chdinofamilymissing = {
    MARKER_12B_TDL_SCRUT, PROP_293_TDL_SCRUT, ASSET_6CC_MODEL_SCRUT, 1, D_80800660_chdinofamilymissing, func_80800104_chdinofamilymissing,
    func_80800104_chdinofamilymissing, actor_drawWithPreDrawEvent, 0x1388, 0, 2.0f, 0, 0, {{132, 256}}, NULL,
    NULL, 0, 0, func_80800000_chdinofamilymissing, actor_new, {{-0x8000, 21510}},
    func_808004A4_chdinofamilymissing, NULL
};

void func_80800000_chdinofamilymissing(Actor* arg0)
{
    switch (map_getCurrent())
    {
    case MAP_114_TDL_TRAIN_STATION:
        if (!_glcutDll_entrypoint_19(0x35))
        {
            actor_mark_delete(arg0);
        }
        break;
    case MAP_118_TDL_STYRACOSAURUS_FAMILY_CAVE:
        if (_glcutDll_entrypoint_20())
        {
            if (func_80105494(arg0))
            {
                actor_mark_delete(arg0);
            }
            else
            {
                func_80102424(arg0, 7);
            }
        }
        else if (!_glcutDll_entrypoint_19(0x35) || !func_80105494(arg0))
        {
            if (flag_getValue(FLAG_08A_TDL_SCRUT_RETURNED) && !func_80105494(arg0))
            {
                func_80102424(arg0, 5);
            }
            else
            {
                actor_mark_delete(arg0);
            }
        }
        break;
    default:
        actor_mark_delete(arg0);
        break;
    }
}

void func_80800104_chdinofamilymissing(Actor* arg0)
{
    _sudeflect_entrypoint_1(arg0->position, func_80103EF4(arg0), 0.0f, func_80103EAC(arg0), 0xA);
    switch (arg0->unk70_10)
    {
    case 1:
        func_80800418_chdinofamilymissing(arg0);
        func_80105834(arg0);
        if (func_80105998(arg0, 0.15f))
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_17CD_DIALOG_SCRUT_RETURNING_HOME, 0xF, arg0->position, ZOOMBOX_SPRITE_39_SCRUT);
        }
        if (func_80105A5C(arg0))
        {
            _glcutDll_entrypoint_24(MAP_118_TDL_STYRACOSAURUS_FAMILY_CAVE, -1, 0x35);
            actor_mark_delete(arg0);
        }
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808006A0_chdinofamilymissing, 0.47f);
        break;
    case 2:
        if (func_80105A5C(arg0))
        {
            flag_setValueFalse(FLAG_588_WW_SCRUT_ON_CHUFFY);
            func_80102424(arg0, 3);
            arg0->unk74_0 = 0;
        }
        else
        {
            func_80800418_chdinofamilymissing(arg0);
            func_80105834(arg0);
        }
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808006A0_chdinofamilymissing, 0.47f);
        break;
    case 3:
        if (func_80105A5C(arg0))
        {
            flag_setValueTrue(FLAG_08A_TDL_SCRUT_RETURNED);
            event_sendToActorsOfType(PROP_290_SCROTTY, EVENT_33_STYRACOSAURUS_KID_HELPED, 2);
            func_80102424(arg0, 4);
        }
        break;
    case 4:
        break;
    case 5:
        _sudeflect_entrypoint_1(arg0->position, arg0->scale * 235.0f, 0.0f, arg0->scale * 179.0f, 0x1E);
        if (_subaddiedialog_entrypoint_4(arg0->position, 600, 0))
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_17CE_DIALOG_SCRUT_HOME, 0xF, arg0->position, ZOOMBOX_SPRITE_39_SCRUT);
        }
        break;
    }
    _chdinofamilyfx_entrypoint_0(arg0);
}

s32 func_80800324_chdinofamilymissing(Actor* arg0, s32 arg1)
{
    switch (map_getCurrent())
    {
    case MAP_114_TDL_TRAIN_STATION:
        if (_glcutDll_entrypoint_19(0x35))
        {
            func_80102424(arg0, 1);
            _capod_entrypoint_13(arg0->unk0, NULL, 5, 0x2831);
            return TRUE;
        }
        break;
    case MAP_118_TDL_STYRACOSAURUS_FAMILY_CAVE:
        if (_glcutDll_entrypoint_19(0x35) && func_80105494(arg0))
        {
            func_80102424(arg0, 2);
            _capod_entrypoint_13(arg0->unk0, NULL, 0xC, 0x2831);
            return TRUE;
        }
        if (_glcutDll_entrypoint_19(0x38) && func_80105494(arg0))
        {
            actor_mark_delete(arg0);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

void func_80800418_chdinofamilymissing(Actor* arg0)
{
    f32 temp;

    temp = func_800F3780(func_80101F24(arg0), D_808006AC_chdinofamilymissing, 4);
    func_80105A9C(arg0, ((arg0->unk70_10 == 1) ? 0.75f : 1.0f) * (temp * 1200.0f));
}

s32 func_808004A4_chdinofamilymissing(Actor *actor, s32 msg, s32 msg_arg)
{
    switch (msg) {
        case EVENT_49_MAP_LOADED:
            return func_80800324_chdinofamilymissing(actor, msg_arg);
        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(actor);
            if (D_80800660_chdinofamilymissing[actor->unk70_10].anim_index == ASSET_14D_ANIM_STYRACOSAURUS_FAMILY_IDLE) {
                modelRender_setAppendageVisibility(3, 1);
                return 1;
            }
            modelRender_setAppendageVisibility(1, 0);
            modelRender_setAppendageVisibility(2, 1);
            modelRender_setAppendageVisibility(3, 2);
            return 1;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_4(actor->position);
            _gcdialogcamera_entrypoint_3(D_808006CC_chdinofamilymissing, actor->scale);
            return 3;
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (msg_arg == 12 && _glcutDll_entrypoint_19(0x35)) {
                if (flag_getValue(FLAG_189_TDL_SCRAT_ON_CHUFFY) && flag_getValue(FLAG_15E_MUMBO_MAGIC_HEAL_SCRAT)) {
                    _glcutDll_entrypoint_24(0x114, -1, 0x38);
                    return 3;
                }
                if (!flag_getValue(FLAG_15E_MUMBO_MAGIC_HEAL_SCRAT) || flag_getValue(FLAG_189_TDL_SCRAT_ON_CHUFFY) || !flag_getValue(FLAG_15F_MUMBO_MAGIC_ENLARGE_SCRIT))
                    _glcutDll_entrypoint_17();
            }
            return 3;
        default:
            return 0;
    }
}

ActorData* chdinofamilymissing_entrypoint_0(void)
{
    return &D_808006DC_chdinofamilymissing;
}
