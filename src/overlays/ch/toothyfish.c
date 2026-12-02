#include "ch/toothyfish.h"

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ f32 unk4;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 velocity[3];
    /* 0x1C */ f32 unk1C;
} ToothyFishData;

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ f32 unk18[5];
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ u8 unk34[5];
    /* 0x39 */ u8 unk39[5];
    /* 0x3E */ u8 unk3E;
} ToothyFishMem;

#define TOOTHYFISH_DATA(a) ((ToothyFishData*)(a)->actorData)

void func_808000E8_chtoothyfish(Actor* arg0, s32 state);
void func_80800188_chtoothyfish(f32 position[3], f32 arg1, f32 scale, f32 yaw);
void func_808002DC_chtoothyfish(Actor* arg0);
void func_80800350_chtoothyfish(Actor* arg0, ToothyFishMem* mem, s32 i);
void func_808003D4_chtoothyfish(Actor* arg0, ToothyFishMem* mem);
void func_8080096C_chtoothyfish(Actor* arg0, Unk80132ED0* marker);
void func_80800EE4_chtoothyfish(Actor* arg0, s32 state);
void func_80800F6C_chtoothyfish(f32 position[3], f32 arg1, f32 scale);
void func_80801588_chtoothyfish(Actor* arg0, s32 i);

typedef struct {
    u8 pad0[0xC];
    f32 unkC[3];
    f32 unk18[5];
    u8 pad2C[4];
    f32 unk30;
    u8 unk34[5];
} ToothyData_808004A4_chtoothyfish;

s32 func_80800908_chtoothyfish(s32 flags);
void func_808004A4_chtoothyfish(Actor *actor);
void func_80800470_chtoothyfish(Actor* arg0);
void func_80800000_chtoothyfish(Actor* arg0);
s32 func_80800B68_chtoothyfish(Actor* arg0, s32 msg, s32 arg2);
void func_8080106C_chtoothyfish(Actor* arg0);
void func_80800EDC_chtoothyfish(Actor *arg0);
void func_80800E04_chtoothyfish(Actor* arg0);

s16 D_80801760_chtoothyfish[12] = {19, SFX_544_BIG_FISH_HIT, 13, 204, 307, 22, 32767, 1, 4000, 7500, 0, 0};
s16 D_80801778_chtoothyfish[10] = {19, SFX_5CE_UNKNOWN, 10, 102, 22, 32767, 1, 4000, 7500, 0};
s16 D_8080178C_chtoothyfish[8] = {19, SFX_3ED_BUBBLE_POP, 13, 64, 76, 22, 18000, 0};
s16 D_8080179C_chtoothyfish[8] = {19, SFX_3ED_BUBBLE_POP, 13, 76, 89, 22, 18000, 0};
s16 D_808017AC_chtoothyfish[12] = {19, SFX_546_BIG_FISH_TOOTH_HIT, 13, 204, 230, 22, 32000, 1, 4000, 7500, 0, 0};
s16 D_808017C4_chtoothyfish[12] = {19, SFX_547_BIG_FISH_TOOTH_KNOCK_OUT, 13, 204, 230, 22, 32000, 1, 4000, 7500, 0, 0};
ActorAnimation D_808017DC_chtoothyfish[7] = {
    {0.0f, 0, 0},
    {2.0f, ASSET_119_ANIM_BIG_FISH_SWIM, 1},
    {1.2f, ASSET_FA_ANIM_BIG_FISH_HIT, 66},
    {1.5f, ASSET_FA_ANIM_BIG_FISH_HIT, 66},
    {2.0f, ASSET_11A_ANIM_BIG_FISH_MOUTH_OPEN, 1},
    {2.0f, ASSET_11A_ANIM_BIG_FISH_MOUTH_OPEN, 1},
    {2.0f, ASSET_11A_ANIM_BIG_FISH_MOUTH_OPEN, 1},
};
s16 D_80801814_chtoothyfish[34] = {
    29, ASSET_9D9_SPRITE_BUBBLE, 22, 4100, 1, 0, 35, 0, 0, 50, 0, 27, 150, 200, 7, 1, 21, 0, 204, 43, 384, 1152, 32,
    -1, -257, 47, 64, 64, 0, 0, 25, 0, 51, 0
};
f32 D_80801858_chtoothyfish[3] = {0.17f, 0.68f, -1.0f};
f32 D_80801864_chtoothyfish[3] = {0.43f, 0.91f, -1.0f};
ActorData D_80801870_chtoothyfish = {MARKER_2D4_BIG_FISH, PROP_30F_BIG_FISH, ASSET_6C5_MODEL_JRL_BIG_FISH, 1, D_808017DC_chtoothyfish, func_808004A4_chtoothyfish, func_808004A4_chtoothyfish,
    actor_drawWithPreDrawEvent, 0x2EE0, 0x2AF8, 0.0f, 0, 0, {{0, 3176}}, func_80800470_chtoothyfish,
    func_80108ED0, 0x40, 0, func_80800000_chtoothyfish, actor_new, {{0, 0}},
    func_80800B68_chtoothyfish, NULL};
s16 D_808018B8_chtoothyfish[46] = {
    29, ASSET_9D9_SPRITE_BUBBLE, 22, 4100, 44, 0, 100, 0, 0, 200, 0, 11, 15, 30, 15, 0, 1, 0, 35, 0, 0, 50, 0, 27, 150,
    200, 7, 1, 21, 0, 204, 43, 384, 640, 32, -1, -257, 47, 64, 64, 0, 0, 25, 0, 51, 0
};
ActorData D_80801914_chtoothyfish = {MARKER_2D5_BIG_FISH_TOOTH, PROP_310_BIG_FISH_TOOTH, ASSET_73A_MODEL_JRL_BIG_FISH_TOOTH_1, 1, NULL, func_8080106C_chtoothyfish, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 2048}}, func_80800EDC_chtoothyfish, NULL, 0, 0, func_80800E04_chtoothyfish,
    actor_new, {{-32768, 2}}, NULL, NULL};

void func_80800000_chtoothyfish(Actor* arg0)
{
    ToothyFishMem* mem;
    s32 count;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    count = 0;
    for (i = 0; i < 5; i++) {
        mem->unk34[i] = flag_getValue(FLAG_4F6_JRL_BIG_FISH_TOOTH_1_KNOCKED_OUT + i);
        if (!mem->unk34[i]) {
            count++;
        }
        mem->unk39[i] = 0;
        mem->unk18[i] = 0.0f;
    }
    if (count == 0) {
        func_808000E8_chtoothyfish(arg0, 4);
    }
    mem->unk2C = 0;
    mem->unk30 = 1.0f;
    arg0->unk6C_0 = _subaddiesect_entrypoint_1(arg0);
}

void func_808000E8_chtoothyfish(Actor* arg0, s32 state)
{
    if (state == arg0->unk70_10) {
        return;
    }
    func_80102424(arg0, state);
    switch (state) {
        case 1:
            break;

        case 2:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801760_chtoothyfish);
            func_800FC660(0xE);
            break;

        case 3:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801778_chtoothyfish);
            func_800FC660(0x10);
            break;

        case 4:
            break;
    }
}

void func_80800188_chtoothyfish(f32 position[3], f32 arg1, f32 scale, f32 yaw)
{
    s32 count;
    Emitter *emitter;

    count = rand_iBounded(0, 5);
    emitter = func_800B53A4(count);
    func_800BABB8(emitter, position, NULL, 1.0f, D_80801814_chtoothyfish);
    func_800BA568(emitter, position[1] + arg1);
    func_800BA7C4(emitter, 0.16f * scale, 0.3f * scale);
    func_800BA7FC(emitter, 0.45f * scale, 0.6f * scale);
    func_800BA994(emitter, -0x4B, yaw - 75.0f, 0x4B0, -0xF, yaw + 75.0f, 0x5DC);
    func_800BA22C(emitter, count);
}

void func_808002DC_chtoothyfish(Actor* arg0)
{
    f32 pos[3];

    if (arg0->unk7C_12) {
        _subaddieskeleton_entrypoint_2(arg0->unk0, 0xA, pos);
        _subaddieaudioquick_entrypoint_4(arg0, pos, D_8080178C_chtoothyfish, D_80801858_chtoothyfish);
        _subaddieaudioquick_entrypoint_4(arg0, pos, D_8080179C_chtoothyfish, D_80801864_chtoothyfish);
    }
}

void func_80800350_chtoothyfish(Actor* arg0, ToothyFishMem* mem, s32 i)
{
    if (mem->unk39[i] >= 0x1E) {
        actor_queueSpawnCall(arg0, i);
        arg0->unk74_29 = TRUE;
    } else {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808017AC_chtoothyfish);
        mem->unk18[i] = 1.0f;
    }
}

void func_808003D4_chtoothyfish(Actor* arg0, ToothyFishMem* mem)
{
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < 5; i++) {
        if (!mem->unk34[i]) {
            count++;
        }
    }
    if (count != mem->unk3E) {
        if (count != 0) {
            func_808000E8_chtoothyfish(arg0, 2);
        } else {
            func_808000E8_chtoothyfish(arg0, 3);
        }
        mem->unk3E = count;
    }
}

void func_80800470_chtoothyfish(Actor* arg0)
{
    if (arg0->unk70_10 == 6) {
        func_808000E8_chtoothyfish(arg0, 5);
    }
}

void func_808004A4_chtoothyfish(Actor *actor)
{
    ToothyData_808004A4_chtoothyfish *data;
    s32 i;
    Unkfunc_800E0960_1 *skeleton;
    f32 mouth_pos[3];
    f32 front_pos[3];
    f32 bone_pos[3];

    data = actor_getAdditionalMem(actor, 0);
    if (actor->unk64_19) {
        func_8010A624(actor);
    } else {
        func_8010A63C(actor);
        if (data->unk30 < 1.0f) {
            data->unk30 += 0.3f * time_getDelta();
        }
    }
    TOOTHYFISH_DATA(actor)->unkC = data->unk30 * 200.0f;
    func_80105A9C(actor, TOOTHYFISH_DATA(actor)->unkC);
    func_80105834(actor);
    actor->rotation[0] = 0.0f;
    actor->rotation[1] += mlDiffDegF(actor->unk54, actor->rotation[1]) * 0.1f;
    skeleton = func_8010262C(actor->unk0, 5);
    if (skeleton) {
        for (i = 0; i < 5; i++) {
            if (0.005f < data->unk18[i] || data->unk18[i] < -0.005f) {
                data->unk18[i] *= -0.9f;
            }
            func_800E0AFC(skeleton, 90 - i, 1.0f, data->unk18[i] * 15.0f,
                          data->unk18[i] * 15.0f, data->unk18[i] * 0);
        }
    }
    if (actor->unk74_29) {
        func_808003D4_chtoothyfish(actor, (ToothyFishMem *) data);
    }
    switch (actor->unk70_10) {
        case 1:
            break;
        case 2:
            if (func_80101E14(actor, 0.999f)) {
                func_808000E8_chtoothyfish(actor, 1);
            }
            break;
        case 3:
            if (func_80101E14(actor, 0.25f)) {
                func_808000E8_chtoothyfish(actor, 4);
            }
            break;
        case 4:
            func_800EEC30(mouth_pos, -actor->rotation[0] - 30.0f, actor->rotation[1],
                          actor->scale * 80.0f);
            ml_vec3f_add(mouth_pos, actor->position);
            _sudeflect_entrypoint_0(mouth_pos, actor->scale * 70.0f, actor->scale * 80.0f, 4);
            if (func_8010CAC0(mouth_pos, actor->scale * 70.0f) && bs_getSplitStatus() != SPLIT_STATE_TALON_TORPEDO) {
                viewport_getPositionAndRotation((f32 *) data, data->unkC);
                _gcgoto_entrypoint_5(0xF8, 1, actor->rotation[1] + 180.0f);
                actor->unk64_20 = 1;
                func_80090358(actor->position, 4.0f, 0, NULL);
                func_808000E8_chtoothyfish(actor, 5);
            }
            break;
        case 6:
            data->unk30 = 0.0f;
            break;
        case 5:
            func_800EEC30(front_pos, -actor->rotation[0] - 20.0f, actor->rotation[1],
                          actor->scale * 80.0f);
            ml_vec3f_add(front_pos, actor->position);
            if (!func_8010CAC0(front_pos, actor->scale * 150.0f)) {
                func_808000E8_chtoothyfish(actor, 4);
            }
    }
    func_808002DC_chtoothyfish(actor);
    if (actor->unk7C_12) {
        if (rand_percentChance(0.03f) || (actor->unk70_10 == 2 && rand_percentChance(0.1f))) {
            _subaddieskeleton_entrypoint_2(actor->unk0, 6, bone_pos);
            func_80800188_chtoothyfish(bone_pos, 1000.0f, actor->scale, actor->rotation[1]);
        }
    }
}

s32 func_80800908_chtoothyfish(s32 flags)
{
    flags &= 0x78000000;
    switch (flags) {
        case 0x28000000:
            return 0;
        case 0x08000000:
            return 1;
        case 0x10000000:
            return 2;
        case 0x18000000:
            return 3;
        case 0x20000000:
            return 4;
        default:
            return -1;
    }
}

void func_8080096C_chtoothyfish(Actor* arg0, Unk80132ED0* marker)
{
    ToothyFishMem* mem;
    s32 valid;
    s32 damage;
    s32 i;
    s32 j;

    mem = actor_getAdditionalMem(arg0, 0);
    valid = TRUE;
    damage = 0;
    if (arg0->unk7C_12 && marker != NULL) {
        switch (marker->unk24_22) {
            case MARKER_26C_NORMAL_EGG:
                damage = 10;
                break;

            case MARKER_26D_FIRE_EGG:
                damage = 20;
                break;

            case MARKER_26F_GRENADE_EGG:
                damage = 30;
                break;

            case MARKER_26E_ICE_EGG:
                damage = 20;
                break;

            default:
                valid = FALSE;
                break;
        }
        if (damage != 0 && valid) {
            if (_sueggmove_entrypoint_1(marker) == arg0->unk0) {
                i = func_80800908_chtoothyfish(_sueggmove_entrypoint_2(marker));
                if (i >= 0) {
                    mem->unk39[i] += damage;
                    if (damage == 30) {
                        j = i - 1;
                        if (i > 0 && !mem->unk34[i - 1]) {
                            mem->unk39[j] += 10;
                            mem->unk18[j] = 0.5f;
                            if (mem->unk39[j] >= 0x1E) {
                                actor_queueSpawnCall(arg0, j);
                            }
                        }
                        j = i + 1;
                        if (i < 4 && !mem->unk34[i + 1]) {
                            mem->unk39[j] += 10;
                            mem->unk18[j] = 0.5f;
                            if (mem->unk39[j] >= 0x1E) {
                                actor_queueSpawnCall(arg0, j);
                            }
                        }
                    }
                    if (!mem->unk34[i]) {
                        func_80800350_chtoothyfish(arg0, mem, i);
                    }
                }
            }
        }
    }
}

s32 func_80800B68_chtoothyfish(Actor* arg0, s32 msg, s32 arg2)
{
    ToothyFishMem* mem;
    f32 pos[3];
    f32 rot[3];
    s32 player;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (msg) {
        case EVENT_49_MAP_LOADED:
            if (arg0->unk64_20) {
                player = character_getActiveIndex();
                func_8010573C(arg0, 0.73f);
                func_80103014(arg0);
                func_800EEC30(pos, -arg0->rotation[0], arg0->rotation[1], arg0->scale * 150.0f);
                ml_vec3f_add(pos, arg0->position);
                ml_vec3f_assign_value(rot, 0.0f, arg0->rotation[1], 0.0f);
                func_800F8294(player, pos);
                character_setRotation(player, rot);
                func_800F608C(player, 5);
                func_800F497C(player);
                func_800F4A2C(player, pos);
                func_800F49A8(player, 1);
                func_800F4A00(player, 1);
                func_800F49D4(player, actor_sendGotoDone, arg0->unk0);
                func_800EEC30(pos, -arg0->rotation[0], arg0->rotation[1], arg0->scale * 350.0f);
                ml_vec3f_add(pos, arg0->position);
                func_800F4A8C(player, pos, 2.0f);
                mem->unk30 = 0.0f;
                arg0->unk79_4 = 0xF;
                arg0->unk64_20 = FALSE;
                arg0->unk64_19 = TRUE;
                arg0->unk58 = 5.0f;
                _capod_entrypoint_13(arg0->unk0, NULL, 0x2E, 0xA4C);
            }
            break;

        case EVENT_32_PLAYER_GOTO_DONE:
            arg0->unk64_19 = FALSE;
            break;

        case EVENT_3E_ACTOR_TOUCHED:
            func_8080096C_chtoothyfish(arg0, (Unk80132ED0 *) arg2);
            return TRUE;

        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80801588_chtoothyfish(arg0, arg2);
            return TRUE;

        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(arg0);
            for (i = 0; i < 5; i++) {
                if (mem->unk34[i]) {
                    modelRender_setAppendageVisibility(i + 3, 0);
                } else {
                    modelRender_setAppendageVisibility(i + 3, 1);
                }
            }
            return TRUE;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chtoothyfish_entrypoint_0(void)
{
    return &D_80801870_chtoothyfish;
}
void func_80800E04_chtoothyfish(Actor* arg0)
{
    Actor* parent;

    parent = actorList_getFromMarker(arg0->unk3C);
    _subaddieskeleton_entrypoint_2(arg0->unk3C, arg0->unk6C_0 + 4, arg0->position);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808017C4_chtoothyfish);
    arg0->scale = parent->scale;
    arg0->rotation[2] = parent->rotation[2];
    arg0->rotation[0] = parent->rotation[0];
    func_800EFCD8(TOOTHYFISH_DATA(arg0)->velocity, func_800F1DF4(parent->position, arg0->position), 3000.0f);
    TOOTHYFISH_DATA(arg0)->velocity[1] = 200.0f;
    TOOTHYFISH_DATA(arg0)->unk1C = -1000.0f;
    func_80103140(arg0, arg0->unk6C_0 + 0x73A, arg0->unk0->unk16);
}

void func_80800EDC_chtoothyfish(Actor *arg0) 
{
}
void func_80800EE4_chtoothyfish(Actor* arg0, s32 state)
{
    func_80101FDC(arg0, state);
    switch (state) {
        case 2:
            arg0->unk50 = rand_fBounded(165.0f, 195.0f);
            break;

        case 4:
            arg0->unk50 = rand_fBounded(45.0f, 135.0f);
            break;
    }
}

void func_80800F6C_chtoothyfish(f32 position[3], f32 arg1, f32 scale)
{
    s32 count;
    Emitter *emitter;

    count = rand_iBounded(0, 5);
    emitter = func_800B53A4(count);
    func_800BABB8(emitter, position, NULL, 1.0f, D_808018B8_chtoothyfish);
    func_800BA568(emitter, position[1] + arg1);
    func_800BA7C4(emitter, 0.08f * scale, 0.15f * scale);
    func_800BA7FC(emitter, 0.09f * scale, 0.18f * scale);
    func_800BA22C(emitter, count);
}

void func_8080106C_chtoothyfish(Actor* arg0)
{
    f32 delta[3];
    f32 dt;

    dt = time_getDelta();
    ml_getScaledVec3f(delta, TOOTHYFISH_DATA(arg0)->velocity, dt);
    switch (arg0->unk70_10) {
        case 1:
            ml_vec3f_add(arg0->position, delta);
            TOOTHYFISH_DATA(arg0)->velocity[0] *= 0.7f;
            TOOTHYFISH_DATA(arg0)->velocity[2] *= 0.7f;
            TOOTHYFISH_DATA(arg0)->velocity[1] += TOOTHYFISH_DATA(arg0)->unk1C * dt;
            if (TOOTHYFISH_DATA(arg0)->velocity[1] < -50.0f) {
                func_80800EE4_chtoothyfish(arg0, 2);
            }
            arg0->rotation[0] += 400.0f * dt;
            arg0->rotation[1] += 200.0f * dt;
            if (rand_percentChance(0.2f)) {
                func_80800F6C_chtoothyfish(arg0->position, 200.0f, arg0->scale);
            }
            break;

        case 2:
            ml_vec3f_add(arg0->position, delta);
            TOOTHYFISH_DATA(arg0)->velocity[0] *= 0.7f;
            TOOTHYFISH_DATA(arg0)->velocity[2] *= 0.7f;
            TOOTHYFISH_DATA(arg0)->velocity[1] += TOOTHYFISH_DATA(arg0)->unk1C * dt;
            if (_subaddie3d_entrypoint_0(arg0->position, 0.0f, arg0->scale * -200.0f, &TOOTHYFISH_DATA(arg0)->unk4)) {
                if (TOOTHYFISH_DATA(arg0)->unk4 + 20.0f * arg0->scale < delta[1] + arg0->position[1]) {
                    arg0->position[1] = arg0->position[1] + delta[1];
                } else {
                    func_80800EE4_chtoothyfish(arg0, 4);
                }
            } else if (func_80102D4C(arg0, 4.0f)) {
                func_80800EE4_chtoothyfish(arg0, 3);
            } else {
                func_80102B6C(arg0, 4.0f);
            }
            if (rand_percentChance(0.2f)) {
                func_80800F6C_chtoothyfish(arg0->position, 200.0f, arg0->scale);
            }
            break;

        case 3:
            TOOTHYFISH_DATA(arg0)->velocity[0] *= 0.7f;
            TOOTHYFISH_DATA(arg0)->velocity[2] *= 0.7f;
            TOOTHYFISH_DATA(arg0)->velocity[1] += TOOTHYFISH_DATA(arg0)->unk1C * dt;
            arg0->position[0] += TOOTHYFISH_DATA(arg0)->velocity[0];
            arg0->position[2] += TOOTHYFISH_DATA(arg0)->velocity[2];
            if (_subaddie3d_entrypoint_0(arg0->position, 0.0f, arg0->scale * -200.0f, &TOOTHYFISH_DATA(arg0)->unk4)) {
                if (TOOTHYFISH_DATA(arg0)->unk4 + 50.0f * arg0->scale < delta[1] + arg0->position[1]) {
                    arg0->position[1] = arg0->position[1] + delta[1];
                } else {
                    func_80800EE4_chtoothyfish(arg0, 4);
                }
            } else {
                arg0->position[1] += delta[1];
            }
            if (!func_80102D4C(arg0, 3.0f)) {
                func_80102B6C(arg0, 3.0f);
            }
            if (!func_80102CF4(arg0, 3.0f)) {
                func_80102B2C(arg0, 3.0f);
            }
            if (rand_percentChance(0.1f)) {
                arg0->unk50 = rand_fBounded(140.0f, 220.0f);
            }
            if (rand_percentChance(0.1f)) {
                arg0->unk54 = arg0->rotation[1] + rand_fBounded(-90.0f, 90.0f);
            }
            if (rand_percentChance(0.2f)) {
                func_80800F6C_chtoothyfish(arg0->position, 200.0f, arg0->scale);
            }
            break;

        case 4:
            if (TOOTHYFISH_DATA(arg0)->unk4 + 10.0f * arg0->scale < arg0->position[1]) {
                arg0->position[1] += TOOTHYFISH_DATA(arg0)->velocity[1] * dt;
            } else if (arg0->position[1] < TOOTHYFISH_DATA(arg0)->unk4) {
                arg0->position[1] += 4.0f;
            }
            if (!func_80102D4C(arg0, 8.0f)) {
                func_80102B6C(arg0, 8.0f);
            } else {
                func_80800EE4_chtoothyfish(arg0, 5);
            }
            break;

        case 5:
            if (TOOTHYFISH_DATA(arg0)->unk4 + 10.0f * arg0->scale < arg0->position[1]) {
                arg0->position[1] += TOOTHYFISH_DATA(arg0)->velocity[1] * dt;
            } else if (arg0->position[1] < TOOTHYFISH_DATA(arg0)->unk4 + 5.0f * arg0->scale) {
                arg0->position[1] += 4.0f;
            } else {
                arg0->unk7C_14 = FALSE;
            }
            break;
    }
}

void func_80801588_chtoothyfish(Actor* arg0, s32 i)
{
    Actor* spawned;
    ToothyFishMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    spawned = spawn_child_actor(PROP_310_BIG_FISH_TOOTH, &arg0);
    flag_setValueTrue(FLAG_4F6_JRL_BIG_FISH_TOOTH_1_KNOCKED_OUT + i);
    mem->unk34[i] = TRUE;
    spawned->unk3C = arg0->unk0;
    spawned->unk6C_0 = i;
}

ActorData* chtoothyfish_entrypoint_1(void)
{
    return &D_80801914_chtoothyfish;
}
