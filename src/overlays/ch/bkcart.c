#include "ch/bkcart.h"

void func_80800130_chbkcart(Actor* arg0);
void func_80800000_chbkcart(Actor* arg0);
s32 func_808004DC_chbkcart(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_80800800_chbkcart[5] = {{0.0f, 0, 0}, {1.0f, ASSET_49F_ANIM_BK_CART_IDLE, 68}, {0.75f, ASSET_49E_ANIM_BK_CART_WALK, 0}, {1.5f, ASSET_49F_ANIM_BK_CART_IDLE, 74}, {1.5f, ASSET_49F_ANIM_BK_CART_IDLE, 74}};
Vec2f D_80800828_chbkcart[6] = {{0.0f, 0.2f}, {0.15f, 1.0f}, {0.35f, 0.8f}, {0.5f, 0.2f}, {0.65f, 1.0f}, {0.85f, 0.8f}};
f32 D_80800858_chbkcart[3] = {0.0f, 0.5f, -1.0f};
Vec3f D_80800864_chbkcart = {{1.5f, -0.00235f, 0.3f}};
f32 D_80800870_chbkcart[4] = {1e+02f, 1e+02f, 5e+01f, 5e+01f};
ActorData D_80800880_chbkcart = {MARKER_357_BK_CART, PROP_51A_BK_CART, ASSET_910_MODEL_BK_N64_CARTRIDGE, 2, D_80800800_chbkcart, func_80800130_chbkcart, func_80105834,
    actor_draw, 0x1388, 0, 0.6f, 0, 0, {{773, 801}}, NULL, func_80108ED0, 0xC,
    0, func_80800000_chbkcart, actor_new, {{-32766, 5140}}, func_808004DC_chbkcart,
    NULL};

void func_80800000_chbkcart(Actor* arg0)
{
    switch (arg0->unk74_7 - 0x32) {
        case 0:
            if (inventory_getValue(ITEM_53_ICE_KEY) || flag_getValue(FLAG_3E2_HFP_SNS_ICE_SAFE_OPEN)) {
                actorMarker_mark_delete(arg0->unk0);
                return;
            }
            break;

        case 1:
            if (flag_getValue(FLAG_3E3_SNS_BLUE_EGG_ACQUIRED) || flag_getValue(FLAG_3E4_SNS_BLUE_EGG_HATCHED)) {
                actorMarker_mark_delete(arg0->unk0);
                return;
            }
            break;

        case 2:
            if (flag_getValue(FLAG_3E5_SNS_PINK_EGG_ACQUIRED) || flag_getValue(FLAG_3E6_SNS_PINK_EGG_HATCHED)) {
                actorMarker_mark_delete(arg0->unk0);
                return;
            }
            break;
    }
    _subaddierouteDll_entrypoint_3(arg0, actor_getAdditionalMem(arg0, 0), arg0->position);
    if (!flag_getValue(FLAG_342_DIALOG_BK_CART)) {
        func_80102424(arg0, 1);
    } else {
        func_80102424(arg0, 2);
    }
}

void func_80800130_chbkcart(Actor* arg0)
{
    RouteResult* route;

    route = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
        case 1:
            if (func_8010CA74(arg0->position, 600) && !arg0->unk74_30) {
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_154B_DIALOG_JAMJARS_GAME_PAK_MEET, 0xF, arg0->position, ZOOMBOX_SPRITE_6F_JAMJARS);
                arg0->unk74_30 = TRUE;
            }
            func_8010CEAC(arg0);
            if (flag_getValue(FLAG_342_DIALOG_BK_CART)) {
                func_80102424(arg0, 2);
            }
            break;

        case 2:
            if (arg0->unk78_2) {
                return;
            }
            if (_subaddierouteDll_entrypoint_4(arg0)) {
                if (func_8010C500(arg0) || func_8010C710(arg0) < 1000000.0f) {
                    arg0->unk54 = func_8010CD50(arg0, character_getActiveIndex()) - 180.0f;
                } else {
                    _subaddierouteDll_entrypoint_6(arg0, route, (s32)BKCART_DATA(arg0)->routeIndex, 0x3F, 0.4f, 0x14, 0x28);
                }
                _subaddierouteDll_entrypoint_7(arg0, route, arg0->rotation[1], arg0->unk54, 200.0f, 0x4803);
                BKCART_DATA(arg0)->routeIndex = route->flags;
            }
            _subaddierouteDll_entrypoint_5(arg0, route, (s32)BKCART_DATA(arg0)->routeIndex, 0.15f, 8.0f, 200.0f);
            if (func_8010CB84(arg0->position, 1500)) {
                BKCART_DATA(arg0)->targetSpeed = 400.0f;
            } else {
                BKCART_DATA(arg0)->targetSpeed = 150.0f;
            }
            BKCART_DATA(arg0)->speed = func_800F15F8(BKCART_DATA(arg0)->speed, BKCART_DATA(arg0)->targetSpeed, time_getDelta() * 300.0f);
            func_801026CC(arg0, D_80800864_chbkcart, BKCART_DATA(arg0)->speed);
            func_8010C3A8(arg0, 0x305425, func_800F3780(func_80101F24(arg0), D_80800828_chbkcart, 6));
            if (func_80101E4C(arg0, D_80800858_chbkcart)) {
                sfx_playFadeShorthand(0xBFCFA000 + SFX_447_BEEHIVE_CLONK, arg0->position, 0x4B000FA);
            }
            break;

        case 3:
            if (func_80101E14(arg0, 0.58f)) {
                sfx_playFadeShorthand(0xBFD77000 + SFX_447_BEEHIVE_CLONK, arg0->position, 0x4B000FA);
            } else if (func_80101DDC(arg0)) {
                func_80102424(arg0, 2);
            }
            break;

        case 4:
            if (func_80101E14(arg0, 0.58f)) {
                sfx_playFadeShorthand(0xBFD77000 + SFX_447_BEEHIVE_CLONK, arg0->position, 0x4B000FA);
            } else if (func_80101DDC(arg0)) {
                _subaddiefade_entrypoint_3(arg0);
            }
            break;
    }
}

s32 func_808004DC_chbkcart(Actor* arg0, s32 msg, s32 arg2)
{
    Actor* bounce;

    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            if (!arg0->unk78_2) {
                func_80102424(arg0, 4);
                _chbounce_entrypoint_3(func_8010CD50(arg0, character_getActiveIndex()) + 210.0f);
                arg0 = _chbounce_entrypoint_5(0x13, arg0);
                actor_queueSpawnCall(arg0, 0);
                actor_disableCollision(arg0);
                sfx_playFadeShorthand(0x7FFB5800 + SFX_416_HITTING_AN_ENEMY_2, arg0->position, 0x4B000FA);
            }
            return TRUE;

        case EVENT_3F_ACTOR_HIT:
            if (!arg0->unk78_2) {
                func_80102424(arg0, 3);
                sfx_playFadeShorthand(0x7FFB5800 + SFX_416_HITTING_AN_ENEMY_2, arg0->position, 0x4B000FA);
            }
            return TRUE;

        case EVENT_95_ACTOR_SPAWNED:
            _subaddierouteDll_entrypoint_1(arg0);
            return TRUE;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            _chbounce_entrypoint_3(func_8010CD50(arg0, character_getActiveIndex()) + 150.0f);
            switch (arg0->unk74_7 - 0x32) {
                case 0:
                    bounce = _chbounce_entrypoint_7(0x14, arg0->position, PROP_513_ICE_KEY);
                    bounce->rotation[0] = 90.0f;
                    bounce->scale = 0.5f;
                    break;

                case 1:
                    bounce = _chbounce_entrypoint_7(0x12, arg0->position, PROP_517_SECRET_EGGS);
                    func_80103140(bounce, ASSET_975_MODEL_BLUE_EGG, arg0->unk0->unk16);
                    func_80102424(bounce, 1);
                    break;

                case 2:
                    bounce = _chbounce_entrypoint_7(0x12, arg0->position, PROP_517_SECRET_EGGS);
                    func_80103140(bounce, ASSET_974_MODEL_PINK_EGG, arg0->unk0->unk16);
                    func_80102424(bounce, 1);
                    break;
            }
            actor_enableCollision(bounce);
            return TRUE;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            flag_setValueTrue(FLAG_342_DIALOG_BK_CART);
            func_80102424(arg0, 2);
            return TRUE;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_4(arg0->position);
            _gcdialogcamera_entrypoint_3(D_80800870_chbkcart, arg0->scale);
            return 3;
    }
    return FALSE;
}

ActorData* chbkcart_entrypoint_0(void)
{
    return &D_80800880_chbkcart;
}
