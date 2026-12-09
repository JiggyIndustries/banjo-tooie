#include "ch/foodwarn.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
} FoodWarnData;

#define FOODWARN_DATA(a) ((FoodWarnData*)(a)->actorData)

void func_808000D4_chfoodwarn(Actor* arg0);
void func_8080003C_chfoodwarn(Actor* arg0);
s32 func_808001F4_chfoodwarn(Actor* arg0, s32 msg, s32 arg2);

subaddiedialog_UnkStruct0 D_80800270_chfoodwarn = {0, 0x5DC, ASSET_10E9_DIALOG_GRUNTY_WW_NO_FOOD_SIGN, ASSET_10EA_DIALOG_GRUNTY_WW_NO_FOOD_SIGN_REPEAT, 1, ASSET_10EA_DIALOG_GRUNTY_WW_NO_FOOD_SIGN_REPEAT, 0, ZOOMBOX_SPRITE_22_GRUNTY, 0, 12, 1, 250, 0};
subaddiedialog_UnkStruct0 D_8080028C_chfoodwarn = {0, 0x5DC, 0, ASSET_10EA_DIALOG_GRUNTY_WW_NO_FOOD_SIGN_REPEAT, 1, ASSET_10EA_DIALOG_GRUNTY_WW_NO_FOOD_SIGN_REPEAT, 0, ZOOMBOX_SPRITE_22_GRUNTY, 0, 12, 0, 250, 0};
ActorData D_808002A8_chfoodwarn = {MARKER_158_GENERIC, PROP_4BF_FOOD_WARN, ASSET_8DC_MODEL_NO_FOOD_SIGN, 1, NULL, func_808000D4_chfoodwarn, func_80105834, actor_draw,
    0x7D0, 0, 0.0f, 0, 0, {{0, 2049}}, NULL, NULL, 0, 0, func_8080003C_chfoodwarn,
    actor_new, {{-32768, 9234}}, func_808001F4_chfoodwarn, NULL};

void func_80800000_chfoodwarn(Actor* arg0, s32 arg1, f32* arg2)
{
    _gspropctrl_entrypoint_11(_gccubesearch_entrypoint_1(arg1 + 0x521, arg0->position), arg2);
}

void func_8080003C_chfoodwarn(Actor* arg0)
{
    func_80800000_chfoodwarn(arg0, 0, FOODWARN_DATA(arg0)->unk10);
    func_80800000_chfoodwarn(arg0, 1, FOODWARN_DATA(arg0)->unk0);
}

s32 func_80800074_chfoodwarn(Actor* arg0, f32* arg1)
{
    f32 dist;

    dist = ml_vec3f_horizontal_distance_squared_zero_likely(arg1, FOODWARN_DATA(arg0)->unk10);
    if (dist < ml_vec3f_horizontal_distance_squared_zero_likely(arg1, FOODWARN_DATA(arg0)->unk0)) {
        return TRUE;
    }
    return FALSE;
}

void func_808000D4_chfoodwarn(Actor* arg0)
{
    f32 playerPos[3];
    s32 sp30;
    s32 hasFood;

    hasFood = inventory_getValue(ITEM_4B_BURGER) || inventory_getValue(ITEM_4C_FRIES);
    func_8010D254(playerPos);
    sp30 = func_8010C500(arg0);
    if (sp30 && arg0->unk6C_0 == 0) {
        arg0->unk64_20 = func_80800074_chfoodwarn(arg0, playerPos);
    }
    if (sp30) {
        if (arg0->unk64_20 && arg0->unk6C_0 == 0 && hasFood) {
            D_80800270_chfoodwarn.unk0 = arg0->unk74_7 + 0x541;
            _subaddiedialog_entrypoint_7(arg0, arg0->position, &D_80800270_chfoodwarn);
        } else {
            _subaddiedialog_entrypoint_7(arg0, arg0->position, &D_8080028C_chfoodwarn);
        }
    }
    arg0->unk6C_0 = sp30;
}

s32 func_808001F4_chfoodwarn(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            break;

        case EVENT_95_ACTOR_SPAWNED:
            func_80105010(arg0);
            arg0->unk6C_0 = func_8010C500(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chfoodwarn_entrypoint_0(void)
{
    return &D_808002A8_chfoodwarn;
}
