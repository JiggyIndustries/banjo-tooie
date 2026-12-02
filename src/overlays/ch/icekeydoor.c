#include "ch/icekeydoor.h"

typedef struct {
    /* 0x18 */ f32 unk0[3];
    /* 0x24 */ f32 unkC;
    /* 0x28 */ f32 pad10[3];
    /* 0x34 */ f32 unk1C;
} IceKeyDoorData;

#define DOOR_DATA(a) ((IceKeyDoorData*)((a)->actorData))

s32 func_80800640_chicekeydoor(Actor* arg0, Actor* key);

void func_80800000_chicekeydoor(Actor* arg0);
void func_8080057C_chicekeydoor(Actor* arg0, GraphicsBuffers* arg1);
s32 func_80800318_chicekeydoor(Actor* arg0, s32 msg, s32 arg2);

s16 D_80800920_chicekeydoor[8] = {19, SFX_4AD_MOVE_LOOP, 10, 256, 22, 28000, 0, 0};
ActorData D_80800930_chicekeydoor = {MARKER_158_GENERIC, PROP_512_ICE_KEY_DOOR, ASSET_965_MODEL_HFP_ICE_KEY_DOOR, 2, NULL, func_80800000_chicekeydoor, func_80105834, func_8080057C_chicekeydoor,
    0x7D0, 0, 0.0f, 0, 0, {{0, 2113}}, NULL, func_80108ED0, 0, 0, NULL, actor_new,
    {{-32768, 9218}}, func_80800318_chicekeydoor, NULL};
s16 D_80800978_chicekeydoor[44] = {
    29, ASSET_9E0_SPRITE_BLUE_SPARKLE, 27, -800, -600, 45, 200, 350, 14, 0, 80, 22, 4098, 39, 0, 300, 0, 500, 34, 76, 76, 89,
    128, 21, 0, 204, 43, 384, 768, 4, 153, 7, 4, 49, -75, -50, 0, 0, 0, 0, 0, 0, 0, 0
};

void func_80800000_chicekeydoor(Actor* arg0)
{
    s32 pad;
    Actor* key;
    f32 t;

    switch (arg0->unk70_10) {
        case 1:
        case 8:
            break;

        case 2:
            if (func_8010C500(arg0)) {
                func_8008F8B0();
                func_8008F8D8(1);
                func_8008F904(actor_sendGotoDone, arg0->unk0);
                func_8008F938(1);
                func_8008F990(DOOR_DATA(arg0)->unk0, 500.0f);
                func_80101FDC(arg0, 3);
            }
            break;

        case 3:
            inventory_showValue(ITEM_53_ICE_KEY);
            break;

        case 4:
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                actor_queueSpawnCall(arg0, 0);
                arg0->unk58 = 5.0f;
                _capod_entrypoint_13(arg0->unk0, arg0->unk0, 0x1F, 0x10);
                func_800FC660(0xE);
                inventory_decrementValue(ITEM_53_ICE_KEY);
                func_80101FDC(arg0, 5);
            }
            inventory_showValue(ITEM_53_ICE_KEY);
            break;

        case 5:
            if (arg0->unk3C != NULL && func_80800640_chicekeydoor(arg0, actorList_getFromMarker(arg0->unk3C))) {
                sfx_playFadeShorthand(0x7FFB5800 + SFX_56D_DOOR_OPEN, arg0->position, 0x4B000FA);
                arg0->unk58 = 1.0f;
                func_80101FDC(arg0, 6);
            }
            inventory_showValue(ITEM_53_ICE_KEY);
            break;

        case 6:
            if (arg0->unk3C != NULL) {
                key = actorList_getFromMarker(arg0->unk3C);
                if (timer_reachedZero_dupe(&arg0->unk58)) {
                    ml_getdiff_vec3f(DOOR_DATA(key)->pad10, key->position, arg0->position);
                    arg0->unk58 = 4.0f;
                    key->rotation[0] = 90.0f;
                    sfx_playFadeShorthand(0x7FFB5800 + SFX_456_SWITCH_PRESS, arg0->position, 0x4B000FA);
                    func_80101FDC(arg0, 7);
                } else {
                    key->rotation[0] = func_800F12D4(arg0->unk58, 1.0f, 0.0f, 0.0f, 90.0f);
                }
            }
            inventory_showValue(ITEM_53_ICE_KEY);
            break;

        case 7:
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                arg0->rotation[1] = -90.0f;
                func_800F82D4(character_getActiveIndex(), 0);
                flag_setValueTrue(FLAG_3E2_HFP_SNS_ICE_SAFE_OPEN);
                _subaddieaudioloop_entrypoint_2(arg0);
                sfx_playFadeShorthand(0x7FFB5800 + SFX_4C7_HEAVYDOOR_SLAM, arg0->position, 0x4B000FA);
                _subaddieDll_entrypoint_4(arg0, 0);
                func_80101FDC(arg0, 8);
            } else {
                t = func_800F12D4(arg0->unk58, 4.0f, 0.0f, 0.0f, 1.0f);
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800920_chicekeydoor);
                arg0->rotation[1] = t * -90.0f;
            }
            inventory_showValue(ITEM_53_ICE_KEY);
            break;
    }
}

s32 func_80800318_chicekeydoor(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];
    Prop* prop;
    f32 splinePos[3];
    Actor* key;

    switch (msg) {
        case EVENT_32_PLAYER_GOTO_DONE:
            character_getCoords(character_getActiveIndex(), pos);
            ml_translateAngleDist(pos, DOOR_DATA(arg0)->unkC, 200.0f);
            func_800F8300(character_getActiveIndex(), 2, pos);
            func_80101FDC(arg0, 4);
            arg0->unk58 = 1.0f;
            _subaddieDll_entrypoint_4(arg0, 1);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            if (flag_getValue(FLAG_3E2_HFP_SNS_ICE_SAFE_OPEN)) {
                arg0->rotation[1] = -90.0f;
                actor_queueSpawnCall(arg0, 1);
                func_80101FDC(arg0, 8);
            } else if (inventory_getValue(ITEM_53_ICE_KEY)) {
                prop = _gccubesearch_entrypoint_0(PROP_299_POINT_D_UNKNOWN, arg0);
                _gspropctrl_entrypoint_11(prop, DOOR_DATA(arg0)->unk0);
                DOOR_DATA(arg0)->unkC = _gspropctrl_entrypoint_12(prop);
                _gspropctrl_entrypoint_11(_gccubesearch_entrypoint_0(PROP_511_POINT_E_UNKNOWN, arg0), splinePos);
                DOOR_DATA(arg0)->unk1C = _glsplinefind_entrypoint_3(splinePos);
                func_80101FDC(arg0, 2);
            } else {
                func_80103110(arg0, 0);
                func_80101FDC(arg0, 1);
            }
            break;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            key = func_80108528(PROP_513_ICE_KEY, arg0->position, 0, &arg0);
            key->unk3C = arg0->unk0;
            arg0->unk3C = key->unk0;
            switch (arg2) {
                case 0:
                    func_800C7A68(func_800D7520((s32)DOOR_DATA(arg0)->unk1C), 0.0f, key->position);
                    key->scale = 0.1f;
                    break;

                case 1:
                    key->scale = 1.0f;
                    break;
            }
            actor_disableCollision(key);
            key->unk64_16 = 0;
            return TRUE;
    }
    return FALSE;
}

void func_8080057C_chicekeydoor(Actor* arg0, GraphicsBuffers* arg1)
{
    Actor* key;

    actor_draw(arg0, arg1);
    if (arg0->unk3C != NULL && arg0->unk7C_12) {
        key = actorList_getFromMarker(arg0->unk3C);
        key->unk64_16 = 1;
        if ((s32)arg0->unk70_10 >= 6) {
            _subaddieskeleton_entrypoint_1(arg0, 4, key->position);
            key->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1] - 180.0f);
        }
        actor_draw(key, arg1);
        key->unk64_16 = 0;
    }
}

ActorData* chicekeydoor_entrypoint_0(void)
{
    return &D_80800930_chicekeydoor;
}
s32 func_80800640_chicekeydoor(Actor* arg0, Actor* key)
{
    f32 t;
    f32 prevAngle;
    s32 done;

    prevAngle = key->rotation[1];
    done = timer_reachedZero_dupe(&arg0->unk58);
    t = ml_map_f(arg0->unk58, 5.0f, 0.0f, 0.0f, 1.0f);
    func_800C7A68(func_800D7520((s32)DOOR_DATA(arg0)->unk1C), t, key->position);
    key->rotation[0] = 0.0f;
    if (t < 0.9f) {
        func_800BBCB8(key->position, key->position, 1.0f, 1, D_80800978_chicekeydoor);
        key->rotation[1] = ml_normalizeAngle_f(func_800F12D4(t, 0.0f, 0.9f, 0.0f, 1260.0f));
    } else {
        key->rotation[1] = 180.0f;
    }
    if (t < 0.5f) {
        key->scale = func_800F12D4(t, 0.0f, 0.5f, 0.1f, 1.0f);
    } else {
        key->scale = 1.0f;
    }
    if ((prevAngle < 160.0f && key->rotation[1] >= 160.0f) || (prevAngle < 340.0f && key->rotation[1] >= 340.0f)) {
        sfx_playFadeShorthand((((u16)(u32)(ml_sin_deg(t * 180.0f) * 0.4f + 1227.6001f)) << 21) + 0x1B5800 + SFX_664_SPIN, key->position, 0x4B000FA);
    }
    return done;
}
