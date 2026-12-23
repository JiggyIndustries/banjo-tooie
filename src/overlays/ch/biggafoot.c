#include "ch/biggafoot.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
} BiggafootData;

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ f32 duration;
    /* 0x10 */ f32 start[3];
} BiggafootChildData;

#define BIGGAFOOT_DATA(a) ((BiggafootData*)(a)->actorData)
#define CHILD_DATA(a) ((BiggafootChildData*)(a)->actorData)

void func_80800840_chbiggafoot(Actor* arg0, s32 arg1, s32 arg2);
void func_808008D4_chbiggafoot(Actor* arg0);
s32 func_808008FC_chbiggafoot(Actor* arg0);
void func_80800980_chbiggafoot(Actor* arg0);
s32 func_808009EC_chbiggafoot(Actor* arg0);
void func_80800A9C_chbiggafoot(Actor* arg0);
void func_80800BA4_chbiggafoot(Actor* arg0);
void func_80800C04_chbiggafoot(Actor* arg0);
void func_80800CDC_chbiggafoot(Actor* arg0);
void func_80800E98_chbiggafoot(Actor* arg0);

void func_80800100_chbiggafoot(Actor* arg0);
void func_808004B0_chbiggafoot(Actor *arg0);
void func_80800018_chbiggafoot(Actor* arg0);
s32 func_808004D4_chbiggafoot(Actor* arg0, s32 arg1, s32 arg2);
void func_80800D5C_chbiggafoot(Actor* arg0);
void func_80800D38_chbiggafoot(Actor* arg0);
s32 func_80800E2C_chbiggafoot(Actor* arg0, s32 arg1, s32 arg2);

s16 D_80801030_chbiggafoot[4] = {128, 129, 130, 131};
u8 D_80801038_chbiggafoot[4] = {0x40, 0x80, 0xC0, 0xFF};
ActorAnimation D_8080103C_chbiggafoot[11] = {
    {0.0f, 0, 0},
    {12.54f, ASSET_389_ANIM_BIGGAFOOT_IDLE, 1},
    {12.54f, ASSET_389_ANIM_BIGGAFOOT_IDLE, 1},
    {1.16f, ASSET_38A_ANIM_BIGGAFOOT_ATTACK, 2},
    {12.54f, ASSET_389_ANIM_BIGGAFOOT_IDLE, 1},
    {3.583f, ASSET_38B_ANIM_BIGGAFOOT_OW, 2},
    {3.583f, ASSET_38B_ANIM_BIGGAFOOT_OW, 2},
    {0.75f, ASSET_38C_ANIM_BIGGAFOOT_DEFEATED, 1},
    {0.75f, ASSET_38C_ANIM_BIGGAFOOT_DEFEATED, 1},
    {0.75f, ASSET_38C_ANIM_BIGGAFOOT_DEFEATED, 1},
    {12.54f, ASSET_389_ANIM_BIGGAFOOT_IDLE, 0x401},
};
ActorData D_80801094_chbiggafoot = {MARKER_0AB_BIGGAFOOT, PROP_3E6_BIGGAFOOT, ASSET_81E_MODEL_BIGGAFOOT, 1, D_8080103C_chbiggafoot, func_80800100_chbiggafoot, func_80105834,
    actor_drawWithPreDrawEvent, 0x7D0, 0, 1.6f, 0, 0, {{388, 288}}, func_808004B0_chbiggafoot,
    func_80108ED0, 0, 0, func_80800018_chbiggafoot, actor_new, {{-32768, 29698}},
    func_808004D4_chbiggafoot, NULL};
ActorData D_808010DC_chbiggafoot = {MARKER_158_GENERIC, PROP_44E_BIGGAFOOT_ICE_ROCK, ASSET_814_MODEL_HFP_ICE_ROCK, 1, NULL, func_80800D5C_chbiggafoot, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_80800D38_chbiggafoot, actor_new,
    {{-32768, 2}}, func_80800E2C_chbiggafoot, NULL};
Vec2f D_80801124_chbiggafoot[3] = {{0.0f, 0.0f}, {0.5f, 1.0f}, {1.0f, 0.0f}};
f32 D_8080113C_chbiggafoot[3] = {-4e+02f, -1e+02f, -2e+02f};
f32 D_80801148_chbiggafoot[3] = {4e+02f, 5e+02f, 3e+02f};
f32 D_80801154_chbiggafoot[2] = {0.04f, 0.2f};
s16 D_8080115C_chbiggafoot[10] = {19, SFX_601_UNKNOWN, 10, 217, 24, 1, 1000, 5000, 0, 0};
s16 D_80801170_chbiggafoot[12] = {19, SFX_417_HITTING_AN_ENEMY_3, 13, 268, 294, 22, 26000, 1, 800, 5000, 0, 0};
f32 D_80801188_chbiggafoot[4] = {143.0f, 163.0f, 163.0f, 81.5f};
subaddiedialog_UnkStruct0 D_80801198_chbiggafoot = {FLAG_1C7_DIALOG_HFP_BIGGAFOOT, 400, ASSET_126F_DIALOG_BIGGAFOOT_MEET, ASSET_1270_DIALOG_BIGGAFOOT_RETURN, 513, ASSET_1208_DIALOG_NPC_REFUSE_ONLY_BANJO, 0, ZOOMBOX_SPRITE_A8_BIGGAFOOT, 0, 12, 6, 60, 2};
s16 D_808011B4_chbiggafoot[8] = {19, SFX_5EC_UNKNOWN, 13, 102, 128, 24, 0, 0};
s16 D_808011C4_chbiggafoot[8] = {19, SFX_49C_CROC_BITE, 13, 243, 268, 22, 12000, 0};
s16 D_808011D4_chbiggafoot[8] = {19, SFX_5BB_UNKNOWN, 13, 243, 268, 22, 28000, 0};
f32 D_808011E4_chbiggafoot[4] = {0.35f, 0.4f, 0.46f, -1.0f};
f32 D_808011F4_chbiggafoot[3] = {0.5f, 0.6f, -1.0f};
s16 D_80801200_chbiggafoot[4] = {19, SFX_4BE_DIGGER_GROUND_ALERT, 0, 0};
s16 D_80801208_chbiggafoot[8] = {19, SFX_61A_BIGGAFOOT_OW, 22, 30000, 10, 204, 0, 0};
s16 D_80801218_chbiggafoot[6] = {19, SFX_5EC_UNKNOWN, 13, 192, 217, 0};
s16 D_80801224_chbiggafoot[10] = {19, SFX_61A_BIGGAFOOT_OW, 262, 24, 10, 204, 3, 2, 0, 0};
s16 D_80801238_chbiggafoot[6] = {19, SFX_48D_GLASS_BREAKING_7, 10, 217, 2, 0};
s16 D_80801244_chbiggafoot[22] = {29, ASSET_9DD_SPRITE_SMOKE_1, 22, 4608, 21, 0, 76, 34, 409, 512, 307, 409, 27, 300, 600, 23, 128, 0, 0, 0, 0, 0};

ActorData* chbiggafoot_entrypoint_0(void)
{
    return &D_80801094_chbiggafoot;
}
ActorData* chbiggafoot_entrypoint_1(void)
{
    return &D_808010DC_chbiggafoot;
}
void func_80800018_chbiggafoot(Actor* arg0)
{
    MarkerRecord record;

    func_80102FDC(arg0, arg0->scale * 1.6f);
    BIGGAFOOT_DATA(arg0)->unk14 = 0.0f;
    BIGGAFOOT_DATA(arg0)->unk10 = 0.0f;
    BIGGAFOOT_DATA(arg0)->unk18 = 0.0f;
    arg0->unk50 = arg0->rotation[1];
    if (demo_isActive()) {
        flag_setValueTrue(FLAG_1C7_DIALOG_HFP_BIGGAFOOT);
        flag_setValueFalse(FLAG_1CC_HFP_BIGGAFOOT_DEFEATED);
    }
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 0xA);
    } else {
        if (flag_getValue(FLAG_1CC_HFP_BIGGAFOOT_DEFEATED)) {
            actor_mark_delete(arg0);
            return;
        }
        _subaddiemarker_entrypoint_1(arg0, PROP_320_POINT_B_UNKNOWN, 0x32, &record, 1);
        ml_vec3f_copy(BIGGAFOOT_DATA(arg0)->unk0, record.position);
    }
    BIGGAFOOT_DATA(arg0)->unk1C = 3.0f;
}

void func_80800100_chbiggafoot(Actor* arg0)
{
    f32 pos[3];
    f32 rot[3];
    s32 state;

    timer_reachedZero(&arg0->unk58);
    switch (arg0->unk70_10) {
        case 1:
            func_80800980_chbiggafoot(arg0);
            if (func_808009EC_chbiggafoot(arg0)) {
                func_800F7F98(character_getActiveIndex(), 1);
                func_80102424(arg0, 4);
                actor_queueSpawnCall(arg0, 0);
                _subaddieDll_entrypoint_4(arg0, 1);
            } else if (func_808008FC_chbiggafoot(arg0)) {
                arg0->unk64_20 = 0;
                func_80102424(arg0, 3);
            } else {
                func_808008D4_chbiggafoot(arg0);
            }
            break;
        case 2:
            func_80800980_chbiggafoot(arg0);
            break;
        case 3:
            if (!arg0->unk64_20 && func_80101F24(arg0) > 0.35f) {
                actor_enableCollision(arg0);
            }
            func_80800980_chbiggafoot(arg0);
            if (func_80101DDC(arg0)) {
                actor_disableCollision(arg0);
                func_80101FDC(arg0, 1);
            }
            break;
        case 4:
            arg0->unk54 = arg0->unk50;
            func_80102BF8(arg0, 0.15f, 5.0f, 120.0f);
            break;
        case 5:
            if (func_80101E14(arg0, 0.9f)) {
                func_80800BA4_chbiggafoot(arg0);
            }
            break;
        case 6:
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 7);
            }
            func_80800C04_chbiggafoot(arg0);
            break;
        case 7:
            func_80800C04_chbiggafoot(arg0);
            break;
        case 9:
            arg0->unk54 = func_80102D78(arg0, BIGGAFOOT_DATA(arg0)->unk0);
            BIGGAFOOT_DATA(arg0)->unkC = func_800F3780(func_80101F24(arg0), D_80801124_chbiggafoot, 3) * 400.0f;
            func_80102B2C(arg0, time_getDelta() * 100.0f);
            func_8010B990(arg0, 0x1005);
            break;
    }
    state = arg0->unk70_10;
    if (state >= 5 && state < 10) {
        BIGGAFOOT_DATA(arg0)->unk18 += time_getDelta() * 400.0f;
        BIGGAFOOT_DATA(arg0)->unk14 = ml_map_f(ml_sin_deg(BIGGAFOOT_DATA(arg0)->unk18), -1.0f, 1.0f, -0.2f, 0.0f);
        BIGGAFOOT_DATA(arg0)->unk10 = func_800F15F8(BIGGAFOOT_DATA(arg0)->unk10, 1.0f, time_getDelta());
    }
    ml_vec3f_copy(pos, arg0->position);
    if (_sudeflect_entrypoint_0(arg0->position, 140.0f, 160.0f, 10) & 2) {
        _sudeflect_entrypoint_4(9, arg0->position);
    }
    ml_translateAngleDist(pos, arg0->unk50, -250.0f);
    ml_vec3f_assign_value(rot, 0.0f, arg0->unk50, 0.0f);
    _sudeflect_entrypoint_3(pos, rot, D_8080113C_chbiggafoot, D_80801148_chbiggafoot, 2);
    func_80800A9C_chbiggafoot(arg0);
}

void func_808004B0_chbiggafoot(Actor *arg0)
{
    flag_setValueFalse(FLAG2_6CD_HFP_PLAYER_NEAR_BIGGAFOOT);
}

s32 func_808004D4_chbiggafoot(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 i;
    Actor* other;
    f32 weights[2];
    Actor* child;
    f32 target[3];
    ModelBin* model;

    switch (arg1) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800840_chbiggafoot(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg2 == 0x50) {
                flag_setValueTrue(FLAG_1CC_HFP_BIGGAFOOT_DEFEATED);
                actor_mark_delete(arg0);
                _capod_entrypoint_3(0);
                return 4;
            }
            return 3;
        case EVENT_0E_CAMERA_UPDATE:
            if (arg2 == 0x5A) {
                other = actorList_getFromMarker(arg0->unk3C);
                for (i = 0; i < 2; i++) {
                    if (_capod_entrypoint_17(D_80801154_chbiggafoot[i])) {
                        func_8010D930(4, other->unk70_0, other->position, D_8080115C_chbiggafoot);
                        return 3;
                    }
                }
            }
            return 3;
        case EVENT_3F_ACTOR_HIT:
            actor_disableCollision(arg0);
            arg0->unk64_20 = 1;
            func_8010D930(1, arg0->unk70_0, arg0->position, D_80801170_chbiggafoot);
            if (!arg0->unk64_19) {
                arg0->unk64_19 = 1;
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_12B1_DIALOG_BIGGAFOOT_HITS_PLAYER, 0xE, arg0->position, ZOOMBOX_SPRITE_A8_BIGGAFOOT);
            }
            break;
        case EVENT_1F_ACTOR_PRE_DRAW:
            model = *(ModelBin**)&arg2;
            weights[0] = weights[1] = ml_clamp_f(BIGGAFOOT_DATA(arg0)->unk14 + BIGGAFOOT_DATA(arg0)->unk10, 0.0f, 1.0f);
            _dbmorph_entrypoint_3(modelbin_getMorph(model), func_80103CB8(arg0, model), modelbin_getVtxList(model), 1, weights);
            actor_predrawMethod(arg0);
            break;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_80801188_chbiggafoot, arg0->scale);
            break;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_800F7F98(character_getActiveIndex(), 0);
            ml_vec3f_copy(target, arg0->position);
            ml_translateAngleDist(target, arg0->unk50 - 40.0f, 100.0f);
            target[1] += 60.0f;
            child = func_80108528(PROP_44E_BIGGAFOOT_ICE_ROCK, BIGGAFOOT_DATA(arg0)->unk0, func_800F1DF4(BIGGAFOOT_DATA(arg0)->unk0, target), &arg0);
            child->unk3C = arg0->unk0;
            arg0->unk3C = child->unk0;
            ml_vec3f_copy(CHILD_DATA(child)->target, target);
            ml_vec3f_copy(CHILD_DATA(child)->start, BIGGAFOOT_DATA(arg0)->unk0);
            child->unk58 = CHILD_DATA(child)->duration = ml_vec3f_distance(BIGGAFOOT_DATA(arg0)->unk0, target) / 1600.0f;
            _capod_entrypoint_2(arg0->unk0, 0x23, 0);
            _capod_entrypoint_6(child->unk0, 0x5A, 0x30);
            break;
        case EVENT_0A_TRIGGER:
            func_80102424(arg0, 5);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80800840_chbiggafoot(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 pad;

    arg0->unk58 = 1.5f;
    if (arg1 == ASSET_12B1_DIALOG_BIGGAFOOT_HITS_PLAYER) {
        return;
    }
    if (arg1 == ASSET_12B2_DIALOG_BIGGAFOOT_DEFEAT) {
        ml_vec3f_copy(BIGGAFOOT_DATA(arg0)->unk0, arg0->position);
        ml_translateAngleDist(BIGGAFOOT_DATA(arg0)->unk0, arg0->unk50, 1000.0f);
        func_80102424(arg0, 9);
        _capod_entrypoint_6(arg0->unk0, 0x50, 0x2010);
    } else {
        func_80102424(arg0, 1);
    }
}

void func_808008D4_chbiggafoot(Actor* arg0)
{
    _subaddiedialog_entrypoint_7(arg0, arg0->position, &D_80801198_chbiggafoot);
}

s32 func_808008FC_chbiggafoot(Actor* arg0)
{
    f32 pos[3];
    f32 angle;
    s32 player;

    if (arg0->unk58 > 0.0f) {
        return FALSE;
    }
    player = character_getActiveIndex();
    if (!func_800F6478(player)) {
        return FALSE;
    }
    angle = func_800F5BF0(player, pos);
    return func_800F0008(pos, angle, arg0->position, 180.0f);
}

void func_80800980_chbiggafoot(Actor* arg0)
{
    f32 pos[3];

    if (func_800F6438(character_getActiveIndex())) {
        character_getCoords(character_getActiveIndex(), pos);
        arg0->unk54 = func_80102D78(arg0, pos);
        func_80102BF8(arg0, 0.15f, 5.0f, 120.0f);
    }
}

s32 func_808009EC_chbiggafoot(Actor* arg0)
{
    s32 near;

    near = func_8010C9B0(arg0->position, 800);
    flag_setValue(FLAG2_6CD_HFP_PLAYER_NEAR_BIGGAFOOT, near);
    if (!near) {
        BIGGAFOOT_DATA(arg0)->unk1C = 3.0f;
        return FALSE;
    }
    if (!func_800F6478(character_getActiveIndex())) {
        return FALSE;
    }
    if (flag_getValue(FLAG3_9FB_HFP_DRAGON_BROTHERS_STORM_ACTIVE) && flag_getValue(FLAG_1C7_DIALOG_HFP_BIGGAFOOT)) {
        return timer_reachedZero(&BIGGAFOOT_DATA(arg0)->unk1C);
    }
    return FALSE;
}

void func_80800A9C_chbiggafoot(Actor* arg0)
{
    switch (func_801022E4(arg0)) {
        case 0x389:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808011B4_chbiggafoot, 0.75f);
            _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808011D4_chbiggafoot, D_808011F4_chbiggafoot);
            _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808011C4_chbiggafoot, D_808011E4_chbiggafoot);
            break;
        case 0x38B:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801200_chbiggafoot, 0.12f);
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801208_chbiggafoot, 0.62f);
            break;
        case 0x38A:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801218_chbiggafoot, 0.35f);
            break;
    }
}

void func_80800BA4_chbiggafoot(Actor* arg0)
{
    func_80102424(arg0, 6);
    arg0->unk3C = NULL;
    arg0->unk6C_0 = 0;
    BIGGAFOOT_DATA(arg0)->unkC = 1.0f;
    _capod_entrypoint_20(arg0->unk0, D_80801030_chbiggafoot[0], 0x10);
    func_80800CDC_chbiggafoot(arg0);
}

void func_80800C04_chbiggafoot(Actor* arg0)
{
    if (timer_reachedZero(&BIGGAFOOT_DATA(arg0)->unkC)) {
        arg0->unk6C_0++;
        if (arg0->unk6C_0 == 4) {
            _capod_entrypoint_20(arg0->unk0, 0x7F, 0x10);
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_12B2_DIALOG_BIGGAFOOT_DEFEAT, 6, arg0->position, ZOOMBOX_SPRITE_A8_BIGGAFOOT);
            func_80102424(arg0, 8);
        } else {
            _capod_entrypoint_20(arg0->unk0, D_80801030_chbiggafoot[arg0->unk6C_0], 0x10);
            func_80800CDC_chbiggafoot(arg0);
            BIGGAFOOT_DATA(arg0)->unkC = 1.0f;
        }
    }
}

void func_80800CDC_chbiggafoot(Actor* arg0)
{
    u8 id;

    id = sfxsource_runCommandList(0, NULL, D_80801224_chbiggafoot);
    func_800C32C4(id, D_80801038_chbiggafoot[arg0->unk6C_0]);
    func_800C3BDC(id);
}

void func_80800D38_chbiggafoot(Actor* arg0)
{
    func_80102FDC(arg0, 1.4f);
}

void func_80800D5C_chbiggafoot(Actor* arg0)
{
    s32 done;
    f32 t;
    f32 pos[3];

    done = timer_reachedZero(&arg0->unk58);
    t = ml_map_f(arg0->unk58, 0.0f, CHILD_DATA(arg0)->duration, 1.0f, 0.0f);
    ml_vec3f_interpolate(arg0->position, CHILD_DATA(arg0)->start, CHILD_DATA(arg0)->target, t);
    func_80800E98_chbiggafoot(arg0);
    if (arg0->unk70_10 == 1 && done) {
        ml_vec3f_copy(pos, arg0->position);
        _chexploder_entrypoint_3(arg0, pos, 0xB);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801238_chbiggafoot);
        func_80101FDC(arg0, 2);
        event_sendToActorByMarker(arg0->unk3C, EVENT_0A_TRIGGER, 0);
    }
}

s32 func_80800E2C_chbiggafoot(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* other;

    switch (arg1) {
        case EVENT_90_EXPLODER_CREATED:
            other = actorList_getFromMarker(event_getPointer());
            _chexploder_entrypoint_9(other, 1, 2);
            _chexploder_entrypoint_6(other, 400.0f, 500.0f);
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800E98_chbiggafoot(Actor* arg0)
{
    func_800BBCB8(arg0->position, NULL, arg0->scale, 1, D_80801244_chbiggafoot);
}
