#include "ch/friesstand.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
} FriesStandData;

#define FRIES_DATA(a) ((FriesStandData*)(a)->actorData)

void func_808005F0_chfriesstand(Actor* arg0);
void func_80800620_chfriesstand(Actor* arg0);
void func_80800904_chfriesstand(Actor* arg0);
void func_808009A4_chfriesstand(Actor* arg0);
void func_808009F0_chfriesstand(Actor* arg0, s32 arg1, s32 arg2);
void func_80800AEC_chfriesstand(Actor* arg0, s32 arg1, s32 arg2);
void func_80800BB0_chfriesstand(Actor* arg0);

extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);
extern ActorAnimation D_8011A270[];

void func_808006D4_chfriesstand(Actor *actor);
void func_808000C4_chfriesstand(Actor* arg0);
void func_80800398_chfriesstand(Actor* arg0);
void func_80800030_chfriesstand(Actor* arg0);
s32 func_808003B8_chfriesstand(Actor* arg0, s32 msg, s32 arg2);
void func_80800C34_chfriesstand(Actor *arg0);
void func_80800C3C_chfriesstand(Actor* arg0);
void func_80800CF0_chfriesstand(Actor *arg0);
s32 func_80800D1C_chfriesstand(Actor* arg0, s32 msg, s32 arg2);

subaddiedialog_UnkStruct1 D_80800E50_chfriesstand[5] = {{1, ASSET_10AD_DIALOG_SALTY_JOE_MEET, 1, 0}, {1, -1, 2, 0}, {0x200, ASSET_1108_DIALOG_SALTY_JOE_MEET_AS_BANJO, 1, 0}, {0x200, -2, 2, 0}, {0xFFFEDFFF, ASSET_1210_DIALOG_NPC_REFUSE_SERVE, 3, 0}};
ActorAnimation D_80800E78_chfriesstand[7] = {
    {0.0f, 0, 0},
    {10.0f, ASSET_D0_ANIM_SALTY_JOE_IDLE, 1},
    {10.0f, ASSET_D1_ANIM_SALTY_JOE_IDLE_2, 2},
    {10.0f, ASSET_D0_ANIM_SALTY_JOE_IDLE, 1},
    {2.25f, ASSET_DA_ANIM_SALTY_JOE_SERVE, 2},
    {10.0f, ASSET_D0_ANIM_SALTY_JOE_IDLE, 2},
    {10.0f, ASSET_D1_ANIM_SALTY_JOE_IDLE_2, 2},
};
ActorAnimation D_80800EB0_chfriesstand[3] = {{0.0f, 0, 0}, {2.25f, ASSET_DB_ANIM_FRIES_SERVE, 68}, {2.25f, ASSET_DB_ANIM_FRIES_SERVE, 2}};
ActorData D_80800EC8_chfriesstand = {
    MARKER_1B9_SALTY_JOE, PROP_32D_SALTY_JOE, ASSET_6AD_MODEL_SALTY_JOE, 1, D_80800E78_chfriesstand, func_808000C4_chfriesstand, func_80105834,
    actor_draw, 0x7D0, 0, 0.0f, 0, 0, {{16384, 352}}, func_80800398_chfriesstand, NULL, 0, 0,
    func_80800030_chfriesstand, actor_new, {{-0x8000, 25618}}, func_808003B8_chfriesstand, NULL
};
ActorData D_80800F10_chfriesstand = {MARKER_1BA_FRIES, PROP_32E_FRIES, ASSET_6B0_MODEL_FRIES_1, 1, D_80800EB0_chfriesstand, func_80102EC0, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_80800C34_chfriesstand, actor_new,
    {{-32752, 10258}}, NULL, NULL};
ActorData D_80800F58_chfriesstand = {MARKER_0AC_DOOR, PROP_331_JOES_FRIES_TOP, ASSET_775_MODEL_JOES_FRIES_TOP, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{16384, 3072}}, NULL, NULL, 0, 0, func_80800C3C_chfriesstand,
    actor_new, {{-32768, 11266}}, _chdoor_eventHandler, NULL};
ActorData D_80800FA0_chfriesstand = {MARKER_343_SWITCH, PROP_332_JOES_FRIES_SWITCH, ASSET_93D_MODEL_WW_FRIES_SWITCH, 1, D_8011A270, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_80800CF0_chfriesstand,
    actor_new, {{-32768, 11282}}, func_80800D1C_chfriesstand, NULL};
s16 D_80800FE8_chfriesstand[4] = {19, SFX_3FF_CLAW_SWIPE, 0, 0};
f32 D_80800FF0_chfriesstand[4] = {235.0f, 1.5e+02f, 1e+02f, 1e+02f};
s16 D_80801000_chfriesstand[6] = {19, SFX_419_BANJO_LANDING_09, 13, 422, 448, 0};
f32 D_8080100C_chfriesstand[4] = {0.23f, 0.31f, 0.35f, -1.0f};
s16 D_8080101C_chfriesstand[8] = {19, SFX_449_BANJO_HEADSCRATCH, 13, 358, 384, 22, 10000, 0};
s16 D_8080102C_chfriesstand[6] = {19, SFX_500_BIG_AL_SERVE_1, 13, 320, 345, 0};
s16 D_80801038_chfriesstand[6] = {19, SFX_502_BIG_AL_SERVE_3, 13, 294, 320, 0};
s16 D_80801044_chfriesstand[6] = {19, SFX_503_BIG_AL_SERVE_4, 13, 294, 320, 0};
s16 D_80801050_chfriesstand[6] = {19, SFX_501_BIG_AL_SERVE_2, 13, 294, 320, 0};
f32 D_8080105C_chfriesstand[4] = {0.81f, 0.84f, 0.865f, -1.0f};
s16 D_8080106C_chfriesstand[14] = {29, ASSET_95C_SPRITE_PARTICLE_UNKNOWN, 34, 2, 5, 7, 12, 21, 0, 153, 43, 128, 204, 0};
subaddiedialog_UnkStruct2 D_80801088_chfriesstand = {FLAG_09E_DIALOG_WW_SALTY_JOE, 0, 300, ZOOMBOX_SPRITE_51_SALTY_JOE, 0, 6, 7, 50, 3};

ActorData* chfriesstand_entrypoint_0(void)
{
    return &D_80800EC8_chfriesstand;
}
ActorData* chfriesstand_entrypoint_1(void)
{
    return &D_80800F10_chfriesstand;
}
ActorData* chfriesstand_entrypoint_2(void)
{
    return &D_80800F58_chfriesstand;
}
ActorData* chfriesstand_entrypoint_3(void)
{
    return &D_80800FA0_chfriesstand;
}
void func_80800030_chfriesstand(Actor* arg0)
{
    Actor* other;

    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 5);
    } else {
        arg0->unk64_16 = flag_getValue(FLAG_0A0_WW_FRIES_STAND_OPEN);
    }
    func_80103110(arg0, arg0->unk64_16);
    other = _subaddiefind_entrypoint_2(PROP_331_JOES_FRIES_TOP, 0);
    if (other) {
        ml_vec3f_copy(FRIES_DATA(arg0)->unk0, other->position);
        FRIES_DATA(arg0)->unk0[1] = arg0->position[1];
    }
}

void func_808000C4_chfriesstand(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
        if (func_801022E4(arg0) != 0xD0 || !func_80102320(arg0, 0.45f, 0.85f)) {
            _suexpression_entrypoint_18(actor_getAdditionalMem(arg0, 1), 1);
        }
    }
    func_800F4EC8(character_getActiveIndex(), FRIES_DATA(arg0)->unk0, 300.0f, -10.0f, 200.0f);
    switch (arg0->unk70_10) {
        case 1:
            func_808005F0_chfriesstand(arg0);
            if (func_80101E14(arg0, 0.999f)) {
                if (arg0->unk6C_0 < 2) {
                    arg0->unk6C_0++;
                } else {
                    func_80102424(arg0, 2);
                }
            }
            func_808009A4_chfriesstand(arg0);
            break;

        case 2:
            func_80800620_chfriesstand(arg0);
            func_808006D4_chfriesstand(arg0);
            if (func_80101DDC(arg0)) {
                arg0->unk6C_0 = 0;
                func_80102424(arg0, 1);
            }
            func_808009A4_chfriesstand(arg0);
            break;

        case 3:
            func_808005F0_chfriesstand(arg0);
            break;

        case 4:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800FE8_chfriesstand, 0.7f);
            if (func_80101E14(arg0, 0.837f)) {
                if (arg0->unk3C != NULL) {
                    func_800FC660(0xE);
                    inventory_addValue(ITEM_4C_FRIES, 5 - inventory_getValue(ITEM_4C_FRIES));
                    actorMarker_mark_delete(arg0->unk3C);
                    arg0->unk3C = NULL;
                }
                _subaddiedialog_entrypoint_11(arg0->unk0, character_includedInTransformMask(character_getActiveIndex(), ALLOW_BANJO) ? ASSET_110B_DIALOG_SALTY_JOE_SIDEKICK_AS_BANJO : ASSET_10FD_DIALOG_SALTY_JOE_OUT_OF_FRIES, 6, arg0->position, ZOOMBOX_SPRITE_51_SALTY_JOE);
            }
            if (func_80101DDC(arg0)) {
                arg0->unk6C_0 = 0;
                func_80102424(arg0, 1);
            }
            break;

        case 5:
            func_808005F0_chfriesstand(arg0);
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 6);
            }
            break;

        case 6:
            func_80800620_chfriesstand(arg0);
            func_808006D4_chfriesstand(arg0);
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 5);
            }
            break;
    }
}

void func_80800398_chfriesstand(Actor* arg0)
{
    func_80800970_chfriesstand(arg0);
}

s32 func_808003B8_chfriesstand(Actor* arg0, s32 msg, s32 arg2)
{
    s32 id;

    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_808009F0_chfriesstand(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case EVENT_2F_ACTOR_DIALOG_EVENT:
            func_80800AEC_chfriesstand(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case EVENT_32_PLAYER_GOTO_DONE:
            func_80090734(2, arg0->position);
            break;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80800BB0_chfriesstand(arg0);
            break;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_80800FF0_chfriesstand, arg0->scale);
            break;

        case EVENT_0A_TRIGGER:
            arg0->unk64_16 = TRUE;
            func_80102424(arg0, 3);
            func_80101EE4(arg0, 0.0f);
            func_80103110(arg0, 1);
            if (arg0->unk3C != NULL) {
                actorList_getFromMarker(arg0->unk3C)->unk64_16 = arg0->unk64_16;
            }
            _capod_entrypoint_13(arg0->unk0, NULL, 0x16, 0x30);
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_10E0_DIALOG_SALTY_JOE_STAND_OPENED, 4, arg0->position, ZOOMBOX_SPRITE_51_SALTY_JOE);
            break;

        case EVENT_29_MODEL_LOADED:
            func_80800904_chfriesstand(arg0);
            break;

        case EVENT_2A_MODEL_UNLOADED:
            func_80800970_chfriesstand(arg0);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            if (!inventory_getValue(ITEM_4C_FRIES)) {
                actor_queueSpawnCall(arg0, 0);
            }
            break;

        case EVENT_B8_GET_DIALOG_ID:
            id = arg2 & 0xFFFF;
            switch (id) {
                default:
                    return FALSE;

                case 1:
                    return (arg0->unk3C != NULL) ? 0x10AE : 0x10AF;

                case 2:
                    return (arg0->unk3C != NULL) ? 0x1109 : 0x110A;
            }

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808005F0_chfriesstand(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801000_chfriesstand, D_8080100C_chfriesstand);
}

void func_80800620_chfriesstand(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_8080102C_chfriesstand, 0.08f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801038_chfriesstand, 0.23f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801044_chfriesstand, 0.34f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801050_chfriesstand, 0.42f);
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_8080101C_chfriesstand, D_8080105C_chfriesstand);
}

// Matching: the line breaks in this function are needed for the match.
// Spawns the cooking steam particles.
void func_808006D4_chfriesstand(Actor *actor)
{
    f32 pos[3];
    Emitter *particle;
    f32 angle;
    f32 base_scale;
    if (func_80101E14(actor, 0.345f)) {
        if (!_subaddieskeleton_entrypoint_3(actor->unk0, 4, pos))
            return;
        ml_translateAngleDist(pos, actor->rotation[1], 20.0f);
        particle = func_800B53A4(12); func_800BABB8(particle, pos, 0, actor->scale, D_8080106C_chfriesstand);
        func_800BA610(particle, -100, -100);
        angle = actor->rotation[1];
        base_scale = actor->scale; func_800BA994(particle, 15, (s16) (s32) (angle - 50.0f), (s16) (s32) (base_scale * 300.0f), 20, (s32) (angle + 50.0f), (s32) (base_scale * 450.0f));
        func_800BA22C(particle, 12);
    }
    if (func_80101E14(actor, 0.43f) && _subaddieskeleton_entrypoint_3(actor->unk0, 4, pos)) {
        particle = func_800B53A4(5); func_800BABB8(particle, pos, 0, actor->scale * 1.2f, D_8080106C_chfriesstand);
        func_800BA610(particle, -800, -1000);
        angle = actor->rotation[1] + 90.0f;
        base_scale = actor->scale; func_800BA994(particle, -25, (s16) (s32) (angle - 10.0f), (s16) (s32) (base_scale * 200.0f), -15, (s32) (angle + 10.0f), (s32) (base_scale * 400.0f));
        func_800BA22C(particle, 5);
    }
}

void func_80800904_chfriesstand(Actor* arg0)
{
    if (!actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_7(arg0, 1, 0x51);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 50.0f, 20.0f);
        _suexpression_entrypoint_17(actor_getAdditionalMem(arg0, 1), 1000);
    }
}

void func_80800970_chfriesstand(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
void func_808009A4_chfriesstand(Actor* arg0)
{
    if (_subaddiedialog_entrypoint_8(arg0, arg0->position, &D_80801088_chfriesstand, D_80800E50_chfriesstand, 5)) {
        func_80090734(1, arg0->position);
    }
}

void func_808009F0_chfriesstand(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case ASSET_10E0_DIALOG_SALTY_JOE_STAND_OPENED:
            _capod_entrypoint_14();
            arg0->unk6C_0 = 0;
            func_80102424(arg0, 1);
            break;

        case ASSET_10FD_DIALOG_SALTY_JOE_OUT_OF_FRIES:
        case ASSET_110B_DIALOG_SALTY_JOE_SIDEKICK_AS_BANJO:
            func_8008FC9C(0);
            func_80102424(arg0, 1);
            break;

        default:
            if (arg0->unk3C != NULL && _subaddiedialog_entrypoint_9(arg0, arg1, D_80800E50_chfriesstand, 5) == 2) {
                func_80102424(arg0, 4);
                func_80102424(actorList_getFromMarker(arg0->unk3C), 2);
            } else {
                arg0->unk6C_0 = 0;
                func_80102424(arg0, 1);
                func_80090708(0);
            }
            break;
    }
}

void func_80800AEC_chfriesstand(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 target[3];
    f32 playerPos[3];
    s32 pad[2];

    if (arg0->unk3C != NULL && _subaddiedialog_entrypoint_9(arg0, arg1, D_80800E50_chfriesstand, 5) == 2) {
        func_8010D254(playerPos);
        ml_vec3f_copy(target, arg0->position);
        ml_translateAngleDist(target, arg0->rotation[1], 255.0f);
        if (ml_vec3f_distance(playerPos, target) > 50.0f) {
            func_80090708(0);
            func_8008F8B0();
            func_8008F904(actor_sendGotoDone, arg0->unk0);
            func_8008F990(target, 170.0f);
        }
    }
}

void func_80800BB0_chfriesstand(Actor* arg0)
{
    Actor* other;
    s32 color[3];

    other = spawn_child_actor(PROP_32E_FRIES, &arg0);
    func_80102FDC(other, arg0->scale);
    _subaddiefade_entrypoint_9(arg0, color);
    _subaddiefade_entrypoint_11(other, color);
    arg0->unk3C = other->unk0;
    other->unk64_16 = arg0->unk64_16;
}

void func_80800C34_chfriesstand(Actor *arg0) 
{
}
void func_80800C3C_chfriesstand(Actor* arg0)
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
        flag = FLAG_0A0_WW_FRIES_STAND_OPEN;
    }
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 225.0f, 0x20, flag)) {
        _chdoormake_entrypoint_5(arg0, 2.0f);
        _chdoormake_entrypoint_8(arg0, 3);
    }
}

void func_80800CF0_chfriesstand(Actor *arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_0A0_WW_FRIES_STAND_OPEN);
    _chswitch_entrypoint_9(arg0);
}

s32 func_80800D1C_chfriesstand(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_07_ACTIVATE:
            event_sendToActorsOfType(PROP_331_JOES_FRIES_TOP, EVENT_07_ACTIVATE, 0);
            event_sendToActorsOfType(PROP_32D_SALTY_JOE, EVENT_0A_TRIGGER, 0);
            break;

        default:
            return _chswitch_entrypoint_10(arg0, msg, arg2);
    }
    return TRUE;
}
