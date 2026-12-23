#include "ch/cablecar.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 unk10;
} CablecarData;

typedef struct {
    /* 0x00 */ s16 unk0[3];
    /* 0x06 */ s16 unk6[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ MlWave unk10;
    /* 0x2C */ SubGame unk2C;
} CablecarMem;

#define CABLECAR_DATA(a) ((CablecarData*)(a)->actorData)

void func_808004EC_chcablecar(Actor* arg0);
void func_80800598_chcablecar(Actor* arg0);
void func_808005E0_chcablecar(Actor* arg0);
void func_8080069C_chcablecar(Actor* arg0);
s32 func_8080070C_chcablecar(Actor* arg0, f32 arg1);
void func_808007C8_chcablecar(Actor* arg0, s32 arg1, s32 arg2);
void func_80800914_chcablecar(Actor* arg0);
void func_80800AF4_chcablecar(Actor* arg0, s32 arg1);
void func_80800B74_chcablecar(Actor* arg0, s32 arg1, s32 arg2);
s32 func_80800BD0_chcablecar(Actor* arg0);
void func_80800D14_chcablecar(Actor* arg0, s32 arg1);
void func_80800DC8_chcablecar(Actor* arg0);

extern ActorAnimation D_8011A248[];

void func_80800018_chcablecar(Actor* arg0);
void func_808002E0_chcablecar(Actor* arg0);
s32 func_80800424_chcablecar(Actor* arg0, s32 msg, s32 arg2);
void func_80800E30_chcablecar(Actor* arg0);

ActorData D_80800EB0_chcablecar = {MARKER_2A5_WW_CABLE_CAR, PROP_33E_WW_CABLE_CAR, ASSET_77D_MODEL_WW_CABLE_CAR, 1, NULL, func_80800018_chcablecar, func_80105834, actor_drawWithPreDrawEvent,
    0x9C4, 0, 0.0f, 0, 0, {{0, 19456}}, NULL, NULL, 0x44, 0, func_808002E0_chcablecar,
    actor_new, {{-32768, 17410}}, func_80800424_chcablecar, NULL};
ActorData D_80800EF8_chcablecar = {MARKER_343_SWITCH, PROP_33F_WW_CABLE_CAR_SWITCH, ASSET_77F_MODEL_WW_CABLE_CAR_SWITCH, 1, D_8011A248, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 18444}}, NULL, NULL, 0, 0, func_80800E30_chcablecar, actor_new,
    {{-32768, 10242}}, _chswitch_entrypoint_10, NULL};
f32 D_80800F40_chcablecar[3] = {0.35f, 0.85f, -1.0f};
s16 D_80800F4C_chcablecar[6] = {19, SFX_51B_WHIPCRACK_CREAKING, 13, 217, 294, 0};
s16 D_80800F58_chcablecar[8] = {19, SFX_4A1_GRIMLET_SQUEAK, 22, 18000, 13, 230, 256, 0};
s16 D_80800F68_chcablecar[12] = {19, SFX_4BF_COGS_ROTATING, 10, 230, 1, 1000, 4500, 0, 0, 0, 0, 0};

ActorData* chcablecar_entrypoint_0(void)
{
    return &D_80800EB0_chcablecar;
}
ActorData* chcablecar_entrypoint_1(void)
{
    return &D_80800EF8_chcablecar;
}

void func_80800018_chcablecar(Actor* arg0)
{
    CablecarMem* mem;
    f32 dt;
    s32 moving;
    f32 sp30[3];
    f32 sp24[3];

    mem = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    moving = FALSE;
    func_80800598_chcablecar(arg0);
    func_8080069C_chcablecar(arg0);
    switch (arg0->unk70_10) {
        case 1:
            if (flag_getValue(FLAG_0D4_WW_CABLE_CAR_SWITCH_PRESSED)) {
                func_808007C8_chcablecar(arg0, 1, 4);
            }
            func_808005E0_chcablecar(arg0);
            break;

        case 2:
            if (func_80800BD0_chcablecar(arg0)) {
                func_808007C8_chcablecar(arg0, 2, 5);
            }
            func_808005E0_chcablecar(arg0);
            break;

        case 3:
            if (!arg0->unk0->unk28_12) {
                func_8010D254(sp30);
                ml_vec3f_copy(sp24, arg0->position);
                sp24[1] -= 400.0f;
                if (ml_vec3f_distance_sq(sp24, sp30) > 3062500.0f) {
                    flag_setValueFalse(FLAG2_67E_WW_CABLE_CAR_AT_SPACE_ZONE);
                    func_80101FDC(arg0, 6);
                }
            } else if (func_80800BD0_chcablecar(arg0)) {
                func_808007C8_chcablecar(arg0, 4, 4);
            }
            func_808005E0_chcablecar(arg0);
            break;

        case 4:
            moving = TRUE;
            if (func_8080070C_chcablecar(arg0, mem->unkC - dt * 0.045f)) {
                _susubgame_entrypoint_4(arg0, &mem->unk2C);
                flag_setValueFalse(FLAG2_67E_WW_CABLE_CAR_AT_SPACE_ZONE);
                func_80800AF4_chcablecar(arg0, 2);
            }
            break;

        case 5:
            moving = TRUE;
            if (func_8080070C_chcablecar(arg0, mem->unkC + dt * 0.045f)) {
                _susubgame_entrypoint_4(arg0, &mem->unk2C);
                flag_setValueTrue(FLAG2_67E_WW_CABLE_CAR_AT_SPACE_ZONE);
                func_80800AF4_chcablecar(arg0, 3);
                _subaddieDll_entrypoint_4(arg0, 1);
            }
            break;

        case 6:
            moving = TRUE;
            if (func_8080070C_chcablecar(arg0, mem->unkC - dt * 0.045f)) {
                _subaddieDll_entrypoint_4(arg0, 0);
                func_80101FDC(arg0, 2);
            }
            break;

        case 7:
            func_808005E0_chcablecar(arg0);
            break;
    }
    func_80800D14_chcablecar(arg0, moving);
    func_80800914_chcablecar(arg0);
    arg0->unk0->unk28_12 = FALSE;
}

void func_808002E0_chcablecar(Actor* arg0)
{
    CablecarMem* mem;
    s32 flag67E;
    s32 flag0D4;

    mem = actor_getAdditionalMem(arg0, 0);
    _susubgame_entrypoint_0(arg0, &mem->unk2C, 0);
    if (map_getCurrent() == MAP_124_WW_SAUCER_OF_PERIL) {
        func_8010A624(arg0);
        arg0->unk7C_14 = FALSE;
    }
    ml_vec3f_to_vec3s(mem->unk0, arg0->position);
    ml_vec3s_assign_value(mem->unk6, -0x206C, 0xA73, 0);
    CABLECAR_DATA(arg0)->unk10 = 0;
    flag67E = flag_getValue(FLAG2_67E_WW_CABLE_CAR_AT_SPACE_ZONE);
    flag0D4 = flag_getValue(FLAG_0D4_WW_CABLE_CAR_SWITCH_PRESSED);
    if (!flag67E && flag0D4) {
        mem->unkC = 0.0f;
        func_8080070C_chcablecar(arg0, 0.0f);
        func_80101FDC(arg0, 2);
    } else if (flag67E) {
        mem->unkC = 1.0f;
        func_8080070C_chcablecar(arg0, 1.0f);
        func_80101FDC(arg0, 3);
        _subaddieDll_entrypoint_4(arg0, 1);
    } else {
        mem->unkC = 0.1f;
        func_8080070C_chcablecar(arg0, 0.1f);
    }
    _mlwave_entrypoint_0(&mem->unk10, 100.0f, 15.0f);
}

s32 func_80800424_chcablecar(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80800DC8_chcablecar(arg0);
            break;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800B74_chcablecar(arg0, *(s16*)&arg2, *((s16*)&arg2 + 1));
            break;

        case EVENT_1F_ACTOR_PRE_DRAW:
            func_808004EC_chcablecar(arg0);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            if (map_getCurrent() == MAP_D6_WW_WITCHYWORLD) {
                actor_queueSpawnCall(arg0, 0);
            }
            break;

        case EVENT_91_ACTOR_STOOD_ON:
            arg0->unk0->unk28_12 = TRUE;
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808004EC_chcablecar(Actor* arg0)
{
    CablecarMem* mem;
    s32 value;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unkC < 0.4f) {
        value = 0;
    } else if (mem->unkC > 0.6f) {
        value = 0xFF;
    } else {
        value = ml_map_f(mem->unkC, 0.4f, 0.6f, 0.0f, 255.0f);
    }
    actor_predrawMethod(arg0);
    func_800DF6BC(value, 0xFF);
}

void func_80800598_chcablecar(Actor* arg0)
{
    CablecarMem* mem;
    MlWave* wave;

    mem = actor_getAdditionalMem(arg0, 0);
    wave = &mem->unk10;
    _mlwave_entrypoint_1(wave);
    arg0->rotation[0] = _mlwave_entrypoint_5(wave, -5.0f, 5.0f);
}

void func_808005E0_chcablecar(Actor* arg0) {
    MlWave *temp_a0;
    CablecarMem* temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    temp_a0 = &temp_v0->unk10;
    if (temp_v0->unkC < 0.5f) {
        if ((_mlwave_entrypoint_9(temp_a0, D_80800F40_chcablecar) != 0) && (rand_percentChance(0.8f) != 0)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800F4C_chcablecar);
        }
    } else if ((_mlwave_entrypoint_9(temp_a0, D_80800F40_chcablecar) != 0) && (rand_percentChance(0.8f) != 0)) {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800F58_chcablecar);
    }
}

void func_8080069C_chcablecar(Actor* arg0)
{
    s32 moving;

    switch (arg0->unk70_10) {
        case 4:
        case 5:
        case 6:
            moving = TRUE;
            break;

        default:
            moving = FALSE;
            break;
    }
    if (moving || (!moving && arg0->unk5F)) {
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, moving, D_80800F68_chcablecar);
    }
}

s32 func_8080070C_chcablecar(Actor* arg0, f32 arg1)
{
    CablecarMem* mem;
    s32 clamped;
    f32 sp2C[3];
    f32 sp20[3];

    mem = actor_getAdditionalMem(arg0, 0);
    clamped = FALSE;
    if (arg1 < 0.0f) {
        arg1 = 0.0f;
        clamped = TRUE;
    } else if (arg1 > 1.0f) {
        arg1 = 1.0f;
        clamped = TRUE;
    }
    ml_vec3s_to_vec3f(sp2C, mem->unk6);
    ml_vec3s_to_vec3f(sp20, mem->unk0);
    ml_vec3f_interpolate(arg0->position, sp20, sp2C, arg1);
    mem->unkC = arg1;
    return clamped;
}

void func_808007C8_chcablecar(Actor* arg0, s32 arg1, s32 arg2)
{
    CablecarMem* mem;
    s32 id;

    mem = actor_getAdditionalMem(arg0, 0);
    _subaddieDll_entrypoint_4(arg0, 1);
    actor_getModel(arg0->unk0);
    func_80103D48(arg0);
    switch (arg1) {
        case 2:
            if (flag_getAndSetValue(FLAG_0BF_DIALOG_WW_CABLE_CAR, 1)) {
                arg1 = 3;
            }
            break;
    }
    switch (arg1) {
        case 3:
            _susubgame_entrypoint_8(arg0, &mem->unk2C, 0x2F, 0x10010, NULL);
            break;

        case 4:
            _susubgame_entrypoint_8(arg0, &mem->unk2C, 0x2E, 0x10010, NULL);
            break;

        default:
            id = (arg1 == 1) ? 0x1D : 0x21;
            viMgr_setRetracesPerFrame(3);
            arg0->unk0->unk28_13 = TRUE;
            _susubgame_entrypoint_6(arg0, &mem->unk2C, id, 0x10070, NULL);
            break;
    }
    CABLECAR_DATA(arg0)->unk10 = arg1;
    func_80101FDC(arg0, arg2);
}

void func_80800914_chcablecar(Actor* arg0)
{
    CablecarMem* mem;
    s32 player;
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];

    mem = actor_getAdditionalMem(arg0, 0);
    player = character_getActiveIndex();
    switch (CABLECAR_DATA(arg0)->unk10) {
        case 3:
            if (mem->unkC > 0.15f && !arg0->unk64_19) {
                func_8080070C_chcablecar(arg0, 0.85f);
                arg0->unk64_19 = TRUE;
                _susubgame_entrypoint_8(arg0, &mem->unk2C, 0x2E, 0x12010, NULL);
                ml_vec3f_assign_value(sp54, -80.0f, -425.0f, 0.0f);
                ml_vec3f_add(sp54, arg0->position);
                func_800F8294(player, sp54);
                ml_vec3f_assign_value(sp48, 0.0f, 270.0f, 0.0f);
                character_setIdealRotation(player, sp48);
            }
            break;

        case 4:
            if (mem->unkC < 0.85f && !arg0->unk64_19) {
                func_8080070C_chcablecar(arg0, 0.15f);
                arg0->unk64_19 = TRUE;
                _susubgame_entrypoint_8(arg0, &mem->unk2C, 0x2F, 0x12010, NULL);
                ml_vec3f_assign_value(sp3C, 60.0f, -425.0f, 0.0f);
                ml_vec3f_add(sp3C, arg0->position);
                func_800F8294(player, sp3C);
                ml_vec3f_assign_value(sp30, 0.0f, 90.0f, 0.0f);
                character_setIdealRotation(player, sp30);
            }
            break;
    }
}

void func_80800AF4_chcablecar(Actor* arg0, s32 arg1)
{
    _subaddieDll_entrypoint_4(arg0, 0);
    func_80103D70(arg0);
    func_80101FDC(arg0, arg1);
    if (arg0->unk0->unk28_13) {
        viMgr_setRetracesPerFrame(2);
        arg0->unk0->unk28_13 = FALSE;
    }
    CABLECAR_DATA(arg0)->unk10 = 0;
    arg0->unk64_19 = FALSE;
}

void func_80800B74_chcablecar(Actor* arg0, s32 arg1, s32 arg2)
{
    if (!flag_getValue(FLAG2_67E_WW_CABLE_CAR_AT_SPACE_ZONE)) {
        func_80101FDC(arg0, 2);
    } else {
        func_80101FDC(arg0, 3);
        _subaddieDll_entrypoint_4(arg0, 1);
    }
}

s32 func_80800BD0_chcablecar(Actor* arg0)
{
    s32 player;

    player = character_getActiveIndex();
    if (!func_800F6438(player) || !arg0->unk0->unk28_12 || !character_isStable(player)) {
        return FALSE;
    }
    if (!flag_getValue(FLAG2_67F_DIALOG_WW_GRUNTY_CABLE_CAR_INSTRUCTIONS)) {
        _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_10BA_DIALOG_GRUNTY_WW_CABLE_CAR_INSTRUCTIONS, 0xE, NULL, ZOOMBOX_SPRITE_22_GRUNTY);
        func_80101FDC(arg0, 7);
        flag_setValueTrue(FLAG2_67F_DIALOG_WW_GRUNTY_CABLE_CAR_INSTRUCTIONS);
        return FALSE;
    }
    if (controller_getHeldFrames(0, 1) != 1) {
        return FALSE;
    }
    if (func_800F6B40(player)) {
        return FALSE;
    }
    if (!func_800F4BB8(player, -1, 0)) {
        return FALSE;
    }
    if (character_getTransform(player) != TRANSFORM_1_BK) {
        _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_10B9_DIALOG_GRUNTY_WW_CABLE_CAR_NEED_TWO_RIDERS, 0xF, NULL, ZOOMBOX_SPRITE_22_GRUNTY);
        func_80101FDC(arg0, 7);
        return FALSE;
    }
    return TRUE;
}

void func_80800D14_chcablecar(Actor* arg0, s32 arg1)
{
    Actor* child;
    s32 player;

    if (arg0->unk3C != NULL) {
        player = character_getActiveIndex();
        child = actorList_getFromMarker(arg0->unk3C);
        child->rotation[0] = arg0->rotation[0];
        ml_vec3f_copy(child->position, arg0->position);
        func_80103014(child);
        _subaddieDll_entrypoint_4(child, arg0->unk7C);
        if (character_inLedgeState(player) && func_800F4F34(player, child->position, 0.0f, 80.0f) && arg1) {
            func_800F76B0(player, 0xA, child->unk0);
        }
    }
}

void func_80800DC8_chcablecar(Actor* arg0)
{
    Actor* child;

    child = spawn_child_actor(PROP_33F_WW_CABLE_CAR_SWITCH, &arg0);
    func_80102FDC(child, arg0->scale);
    _subaddieDll_entrypoint_4(child, arg0->unk7C);
    child->rotation[0] = arg0->rotation[0];
    arg0->unk3C = child->unk0;
}

void func_80800E30_chcablecar(Actor* arg0)
{
    _chswitch_entrypoint_7(arg0, FLAG_0D4_WW_CABLE_CAR_SWITCH_PRESSED);
    _chswitch_entrypoint_9(arg0);
}
