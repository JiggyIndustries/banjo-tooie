#include "ch/burgerstand.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
} BurgerStandData;

#define BURGER_DATA(a) ((BurgerStandData*)(a)->actorData)

void func_808004DC_chburgerstand(Actor* arg0);
void func_808005AC_chburgerstand(Actor* arg0);
void func_808006B4_chburgerstand(Actor* arg0);
void func_80800754_chburgerstand(Actor* arg0);
void func_808007A0_chburgerstand(Actor* arg0, s32 arg1, s32 arg2);
void func_8080087C_chburgerstand(Actor* arg0, s32 arg1, s32 arg2);
void func_80800940_chburgerstand(Actor* arg0);

extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);
extern ActorAnimation D_8011A270[];

void func_808000C4_chburgerstand(Actor* arg0);
void func_80800284_chburgerstand(Actor* arg0);
void func_80800030_chburgerstand(Actor* arg0);
s32 func_808002A4_chburgerstand(Actor* arg0, s32 msg, s32 arg2);
void func_808009C4_chburgerstand(Actor *arg0);
void func_808009CC_chburgerstand(Actor* arg0);
void func_80800A8C_chburgerstand(Actor *arg0);
s32 func_80800AB8_chburgerstand(Actor* arg0, s32 msg, s32 arg2);

subaddiedialog_UnkStruct1 D_80800BC0_chburgerstand[5] = {{1, ASSET_10AA_DIALOG_BIG_AL_MEET, 1, 0}, {1, -1, 2, 0}, {0x200, ASSET_1105_DIALOG_BIG_AL_MEET_AS_BANJO, 1, 0}, {0x200, -2, 2, 0}, {0xFFFEDFFF, ASSET_1210_DIALOG_NPC_REFUSE_SERVE, 3, 0}};
ActorAnimation D_80800BE8_chburgerstand[5] = {{0.0f, 0, 0}, {18.5f, ASSET_DC_ANIM_BIG_AL_IDLE, 1}, {18.5f, ASSET_DC_ANIM_BIG_AL_IDLE, 1}, {1.75f, ASSET_DD_ANIM_BIG_AL_SERVE, 2}, {18.5f, ASSET_DC_ANIM_BIG_AL_IDLE, 1}};
ActorAnimation D_80800C10_chburgerstand[3] = {{0.0f, 0, 0}, {1.75f, ASSET_D9_ANIM_BURGER_SERVE, 68}, {1.75f, ASSET_D9_ANIM_BURGER_SERVE, 2}};
ActorData D_80800C28_chburgerstand = {
    MARKER_1B7_BIG_AL, PROP_32B_BIG_AL, ASSET_6AE_MODEL_BIG_AL, 1, D_80800BE8_chburgerstand, func_808000C4_chburgerstand, func_80105834,
    actor_draw, 0x7D0, 0, 0.0f, 0, 0, {{16384, 352}}, func_80800284_chburgerstand, NULL, 0, 0,
    func_80800030_chburgerstand, actor_new, {{-0x8000, 25618}}, func_808002A4_chburgerstand,
    NULL
};
ActorData D_80800C70_chburgerstand = {MARKER_1B8_BURGER, PROP_32C_BURGER, ASSET_6AF_MODEL_BURGER_1, 1, D_80800C10_chburgerstand, func_80102EC0, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_808009C4_chburgerstand, actor_new,
    {{-32752, 10258}}, NULL, NULL};
ActorData D_80800CB8_chburgerstand = {MARKER_0AC_DOOR, PROP_32F_ALS_BURGERS_TOP, ASSET_774_MODEL_ALS_BURGERS_TOP, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{16384, 3072}}, NULL, NULL, 0, 0, func_808009CC_chburgerstand,
    actor_new, {{-32768, 11266}}, _chdoor_eventHandler, NULL};
ActorData D_80800D00_chburgerstand = {MARKER_343_SWITCH, PROP_330_ALS_BURGERS_SWITCH, ASSET_760_MODEL_ALS_BURGERS_SWITCH, 1, D_8011A270, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_80800A8C_chburgerstand,
    actor_new, {{-32768, 11282}}, func_80800AB8_chburgerstand, NULL};
s16 D_80800D48_chburgerstand[4] = {19, SFX_3FF_CLAW_SWIPE, 0, 0};
f32 D_80800D50_chburgerstand[4] = {235.0f, 1.7e+02f, 1e+02f, 1.1e+02f};
s16 D_80800D60_chburgerstand[6] = {19, SFX_430_UNKNOWN, 13, 153, 179, 0};
s16 D_80800D6C_chburgerstand[8] = {19, SFX_449_BANJO_HEADSCRATCH, 13, 179, 204, 22, 12000, 0};
s16 D_80800D7C_chburgerstand[6] = {19, SFX_500_BIG_AL_SERVE_1, 13, 243, 268, 0};
s16 D_80800D88_chburgerstand[6] = {19, SFX_502_BIG_AL_SERVE_3, 13, 192, 217, 0};
s16 D_80800D94_chburgerstand[6] = {19, SFX_503_BIG_AL_SERVE_4, 13, 217, 243, 0};
s16 D_80800DA0_chburgerstand[6] = {19, SFX_501_BIG_AL_SERVE_2, 13, 243, 268, 0};
f32 D_80800DAC_chburgerstand[3] = {0.62f, 0.65f, -1.0f};
f32 D_80800DB8_chburgerstand[5] = {0.52f, 0.55f, 0.72f, 0.75f, -1.0f};
f32 D_80800DCC_chburgerstand[4] = {0.2f, 0.242f, 0.3f, -1.0f};
f32 D_80800DDC_chburgerstand[4] = {0.12f, 0.62f, 0.65f, -1.0f};
s16 D_80800DEC_chburgerstand[20] = {784, 29, ASSET_9DD_SPRITE_SMOKE_1, 22, 520, 31, 20672, 20480, 34, 51, 76, 204, 256, 21, 0, 153, 43, 256, 307, 0};
subaddiedialog_UnkStruct2 D_80800E14_chburgerstand = {FLAG_09D_DIALOG_WW_BIG_AL, 0, 400, ZOOMBOX_SPRITE_50_BIG_AL, 0, 6, 7, 50, 2};

ActorData* chburgerstand_entrypoint_0(void)
{
    return &D_80800C28_chburgerstand;
}
ActorData* chburgerstand_entrypoint_1(void)
{
    return &D_80800C70_chburgerstand;
}
ActorData* chburgerstand_entrypoint_2(void)
{
    return &D_80800CB8_chburgerstand;
}
ActorData* chburgerstand_entrypoint_3(void)
{
    return &D_80800D00_chburgerstand;
}
void func_80800030_chburgerstand(Actor* arg0)
{
    Actor* other;

    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 4);
    } else {
        arg0->unk64_16 = flag_getValue(FLAG_09F_WW_BURGER_STAND_OPEN);
    }
    func_80103110(arg0, arg0->unk64_16);
    other = _subaddiefind_entrypoint_2(PROP_32F_ALS_BURGERS_TOP, 0);
    if (other) {
        ml_vec3f_copy(BURGER_DATA(arg0)->unk0, other->position);
        BURGER_DATA(arg0)->unk0[1] = arg0->position[1];
    }
}

void func_808000C4_chburgerstand(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
        if (func_801022E4(arg0) != 0xDC || !func_80102320(arg0, 0.32f, 0.95f)) {
            _suexpression_entrypoint_18(actor_getAdditionalMem(arg0, 1), 1);
        }
    }
    func_800F4EC8(character_getActiveIndex(), BURGER_DATA(arg0)->unk0, 300.0f, -10.0f, 260.0f);
    switch (arg0->unk70_10) {
        case 1:
            func_808004DC_chburgerstand(arg0);
            func_808005AC_chburgerstand(arg0);
            func_80800754_chburgerstand(arg0);
            break;

        case 2:
            func_808004DC_chburgerstand(arg0);
            func_808005AC_chburgerstand(arg0);
            break;

        case 3:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800D48_chburgerstand, 0.7f);
            if (func_80101DDC(arg0)) {
                inventory_addValue(ITEM_4B_BURGER, 5 - inventory_getValue(ITEM_4B_BURGER));
                func_800FC660(0xE);
                func_80102424(arg0, 1);
                actorMarker_mark_delete(arg0->unk3C);
                arg0->unk3C = NULL;
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_10FE_DIALOG_BIG_AL_OUT_OF_BURGERS, 6, arg0->position, ZOOMBOX_SPRITE_51_SALTY_JOE);
            }
            break;

        case 4:
            func_808004DC_chburgerstand(arg0);
            func_808005AC_chburgerstand(arg0);
            break;
    }
}

void func_80800284_chburgerstand(Actor* arg0)
{
    func_80800720_chburgerstand(arg0);
}

s32 func_808002A4_chburgerstand(Actor* arg0, s32 msg, s32 arg2)
{
    s32 id;

    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_808007A0_chburgerstand(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case EVENT_2F_ACTOR_DIALOG_EVENT:
            func_8080087C_chburgerstand(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case EVENT_32_PLAYER_GOTO_DONE:
            func_80090734(2, arg0->position);
            break;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80800940_chburgerstand(arg0);
            break;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_80800D50_chburgerstand, arg0->scale);
            break;

        case EVENT_0A_TRIGGER:
            arg0->unk64_16 = TRUE;
            func_80102424(arg0, 2);
            func_80101EE4(arg0, 0.0f);
            func_80103110(arg0, 1);
            if (arg0->unk3C != NULL) {
                actorList_getFromMarker(arg0->unk3C)->unk64_16 = arg0->unk64_16;
            }
            _capod_entrypoint_13(arg0->unk0, NULL, 0x11, 0x30);
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_10DF_DIALOG_BIG_AL_STAND_OPENED, 4, arg0->position, ZOOMBOX_SPRITE_50_BIG_AL);
            break;

        case EVENT_29_MODEL_LOADED:
            func_808006B4_chburgerstand(arg0);
            break;

        case EVENT_2A_MODEL_UNLOADED:
            func_80800720_chburgerstand(arg0);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            if (!inventory_getValue(ITEM_4B_BURGER)) {
                actor_queueSpawnCall(arg0, 0);
            }
            break;

        case EVENT_B8_GET_DIALOG_ID:
            id = arg2 & 0xFFFF;
            switch (id) {
                default:
                    return FALSE;

                case 1:
                    return (arg0->unk3C != NULL) ? 0x10AB : 0x10AC;

                case 2:
                    return (arg0->unk3C != NULL) ? 0x1106 : 0x1107;
            }

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808004DC_chburgerstand(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800D7C_chburgerstand, 0.02f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800D88_chburgerstand, 0.04f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800D94_chburgerstand, 0.11f);
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80800D60_chburgerstand, D_80800DAC_chburgerstand);
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80800D6C_chburgerstand, D_80800DB8_chburgerstand);
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80800DA0_chburgerstand, D_80800DCC_chburgerstand);
}

void func_808005AC_chburgerstand(Actor* arg0)
{
    f32 pos[3];
    Emitter *handle;

    if (func_80101E4C(arg0, D_80800DDC_chburgerstand) && _subaddieskeleton_entrypoint_3(arg0->unk0, 4, pos)) {
        pos[1] -= 30.0f;
        handle = func_800BABB8(0, pos, NULL, arg0->scale, D_80800DEC_chburgerstand);
        func_800BA994(handle, 0x2D, arg0->rotation[1] - 50.0f, arg0->scale * 10.0f, 0x3C, arg0->rotation[1] + 50.0f, arg0->scale * 20.0f);
        func_800BA22C(handle, 3);
    }
}

void func_808006B4_chburgerstand(Actor* arg0)
{
    if (!actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_7(arg0, 1, 0x50);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 50.0f, 20.0f);
        _suexpression_entrypoint_17(actor_getAdditionalMem(arg0, 1), 1000);
    }
}

void func_80800720_chburgerstand(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
void func_80800754_chburgerstand(Actor* arg0)
{
    if (_subaddiedialog_entrypoint_8(arg0, arg0->position, &D_80800E14_chburgerstand, D_80800BC0_chburgerstand, 5)) {
        func_80090734(1, arg0->position);
    }
}

void func_808007A0_chburgerstand(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case ASSET_10DF_DIALOG_BIG_AL_STAND_OPENED:
            _capod_entrypoint_14();
            func_80102424(arg0, 1);
            break;

        case ASSET_10FE_DIALOG_BIG_AL_OUT_OF_BURGERS:
            func_8008FC9C(0);
            func_80102424(arg0, 1);
            break;

        default:
            if (arg0->unk3C != NULL && _subaddiedialog_entrypoint_9(arg0, arg1, D_80800BC0_chburgerstand, 5) == 2) {
                func_80102424(arg0, 3);
                func_80102424(actorList_getFromMarker(arg0->unk3C), 2);
            } else {
                func_80102424(arg0, 1);
                func_80090708(0);
            }
            break;
    }
}

void func_8080087C_chburgerstand(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 target[3];
    f32 playerPos[3];
    s32 pad[2];

    if (arg0->unk3C != NULL && _subaddiedialog_entrypoint_9(arg0, arg1, D_80800BC0_chburgerstand, 5) == 2) {
        func_8010D254(playerPos);
        ml_vec3f_copy(target, arg0->position);
        ml_translateAngleDist(target, arg0->rotation[1], 340.0f);
        if (ml_vec3f_distance(playerPos, target) > 50.0f) {
            func_80090708(0);
            func_8008F8B0();
            func_8008F904(actor_sendGotoDone, arg0->unk0);
            func_8008F990(target, 170.0f);
        }
    }
}

void func_80800940_chburgerstand(Actor* arg0)
{
    Actor* other;
    s32 color[3];

    other = spawn_child_actor(PROP_32C_BURGER, &arg0);
    func_80102FDC(other, arg0->scale);
    _subaddiefade_entrypoint_9(arg0, color);
    _subaddiefade_entrypoint_11(other, color);
    arg0->unk3C = other->unk0;
    other->unk64_16 = arg0->unk64_16;
}

void func_808009C4_chburgerstand(Actor *arg0) 
{
}
void func_808009CC_chburgerstand(Actor* arg0)
{
    s32 flag;

    if (map_getCurrent() == MAP_124_WW_SAUCER_OF_PERIL) {
        func_8010A624(arg0);
    }
    arg0->position[1] -= 225.0f;
    if (_glcutDll_entrypoint_20()) {
        flag = -1;
        func_80101FDC(arg0, 4);
    } else {
        flag = FLAG_09F_WW_BURGER_STAND_OPEN;
    }
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 225.0f, 0x20, flag)) {
        _chdoormake_entrypoint_5(arg0, 2.0f);
        _chdoormake_entrypoint_5(arg0, 2.0f);
        _chdoormake_entrypoint_8(arg0, 3);
    }
}

void func_80800A8C_chburgerstand(Actor *arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_09F_WW_BURGER_STAND_OPEN);
    _chswitch_entrypoint_9(arg0);
}

s32 func_80800AB8_chburgerstand(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_07_ACTIVATE:
            event_sendToActorsOfType(PROP_32F_ALS_BURGERS_TOP, EVENT_07_ACTIVATE, 0);
            event_sendToActorsOfType(PROP_32B_BIG_AL, EVENT_0A_TRIGGER, 0);
            break;

        default:
            return _chswitch_entrypoint_10(arg0, msg, arg2);
    }
    return TRUE;
}
