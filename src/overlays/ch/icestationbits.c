#include "ch/icestationbits.h"

extern ActorAnimation D_8011A248[];

void func_80800018_chicestationbits(Actor* arg0);
s32 func_80800050_chicestationbits(Actor* arg0, s32 msg, s32 arg2);
void func_808000D4_chicestationbits(Actor* arg0);
s32 func_808001E0_chicestationbits(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800280_chicestationbits = {MARKER_343_SWITCH, PROP_41A_HFP_ICY_TRAIN_STATION_SWITCH, ASSET_86D_MODEL_CHUFFY_SWITCH, 1, D_8011A248, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2060}}, NULL, NULL, 0, 0, func_80800018_chicestationbits,
    actor_new, {{-32768, 11266}}, func_80800050_chicestationbits, NULL};
ActorData D_808002C8_chicestationbits = {MARKER_0AC_DOOR, PROP_41B_HFP_ICE_TRAIN_STATION_DOOR, 0xFFFF, 1, NULL, _chdoor_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 3072}}, NULL, NULL, 0, 0, func_808000D4_chicestationbits,
    actor_new, {{-32768, 11266}}, func_808001E0_chicestationbits, NULL};

ActorData* chicestationbits_entrypoint_0(void)
{
    return &D_80800280_chicestationbits;
}
ActorData* chicestationbits_entrypoint_1(void)
{
    return &D_808002C8_chicestationbits;
}

void func_80800018_chicestationbits(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0, FLAG_1CF_HFP_ICY_TRAIN_STATION_UNLOCKED);
    _chswitch_entrypoint_9(arg0);
    _chswitch_entrypoint_8(arg0, 2);
}

s32 func_80800050_chicestationbits(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_07_ACTIVATE:
            _glcutDll_entrypoint_6(MAP_12A_HFP_ICE_TRAIN_STATION, 0x48);
            break;

        case EVENT_91_ACTOR_STOOD_ON:
            if (!func_800F6B94(character_getActiveIndex())) {
                return FALSE;
            }
        default:
            return _chswitch_entrypoint_10(arg0, msg, arg2);
    }
    return TRUE;
}

void func_808000D4_chicestationbits(Actor* arg0)
{
    f32 angle;

    angle = arg0->rotation[1];
    if (arg0->unk74_7 == 0x32) {
        angle += 180.0f;
    }
    ml_vec3f_clear(arg0->position);
    func_80103014(arg0);
    if (_chdoormake_entrypoint_3(arg0, angle, 0.0f, 600.0f, 0x20, FLAG_1CF_HFP_ICY_TRAIN_STATION_UNLOCKED)) {
        _chdoormake_entrypoint_5(arg0, 3.5f);
        _chdoormake_entrypoint_6(arg0, 0.5f);
        _chdoormake_entrypoint_12(arg0, 0, 0x48);
        if (arg0->unk74_7 == 0x32) {
            _chdoormake_entrypoint_8(arg0, 9);
            _chdoormake_entrypoint_9(arg0, 0, 0, 0x900);
        }
    }
    if (flag_getValue(FLAG_1CF_HFP_ICY_TRAIN_STATION_UNLOCKED) && !_glcutDll_entrypoint_19(0x48)) {
        actor_mark_delete(arg0);
    }
}

s32 func_808001E0_chicestationbits(Actor* arg0, s32 msg, s32 arg2)
{
    s32 sfx;

    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            sfx = (arg0->unk74_7 == 0x32) ? ASSET_872_MODEL_HFP_ICE_TRAIN_STATION_DOOR_1 : ASSET_873_MODEL_HFP_ICE_TRAIN_STATION_DOOR_2;
            func_80103140(arg0, (u16)sfx, arg0->unk0->unk16);
            break;

        case EVENT_9D_DOOR_OPENED:
            actor_mark_delete(arg0);
            break;
    }
    return _chdoor_eventHandler(arg0, msg, arg2);
}
