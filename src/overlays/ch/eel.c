#include "ch/eel.h"
#include "core2/actorrespawn.h"

typedef struct {
    /* 0x00 */ f32 target[3];
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} EelData;

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4[9];
    /* 0x28 */ f32 unk28[9];
    /* 0x4C */ f32 unk4C[9];
    /* 0x70 */ f32 unk70[9];
    /* 0x94 */ f32 unk94[9];
    /* 0xB8 */ f32 unkB8[9];
    /* 0xDC */ s32 unkDC;
} EelMem;

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ u8 padC[2];
    /* 0x0E */ s16 unkE;
    /* 0x10 */ f32 unk10;
} EelArea;

#define EEL_DATA(a) ((EelData*)(a)->actorData)

void func_80800168_cheel(Actor* arg0);
s32 func_8080020C_cheel(Actor* arg0);
s32 func_808002A0_cheel(Actor* arg0);
void func_80800D60_cheel(Actor* arg0);
void func_80801120_cheel(Actor* arg0);
void func_80801200_cheel(Actor* arg0, s32 state);

extern void func_80090460(s32, Unk80132ED0 *);

void func_8080031C_cheel(Actor *param_0);
void func_80800128_cheel(Actor* arg0);
void func_808000B4_cheel(Actor* arg0);
s32 func_80801330_cheel(Actor *param_0, s32 param_1, s32 param_2);

ActorAnimation D_80801560_cheel[13] = {
    {0.0f, 0, 0},
    {0.65f, ASSET_17E_ANIM_EEL_SWIM, 0},
    {0.65f, ASSET_17E_ANIM_EEL_SWIM, 0},
    {0.65f, ASSET_17D_ANIM_EEL_CHASE, 0},
    {0.65f, ASSET_17D_ANIM_EEL_CHASE, 0},
    {0.65f, ASSET_17E_ANIM_EEL_SWIM, 0},
    {0.65f, ASSET_17E_ANIM_EEL_SWIM, 0},
    {0.65f, ASSET_17E_ANIM_EEL_SWIM, 0},
    {0.4f, ASSET_4AB_ANIM_EEL_DIE, 2},
    {0.75f, ASSET_4AC_ANIM_EEL_DEAD, 2},
    {0.75f, ASSET_4AC_ANIM_EEL_DEAD, 132},
    {0.65f, ASSET_17E_ANIM_EEL_SWIM, 0},
    {0.65f, ASSET_17E_ANIM_EEL_SWIM, 0},
};
Unk80107388Entry D_808015C8_cheel[5] = {{1, 0}, {10, 0}, {10, 0}, {11, 0}, {12, 0}};
s16 D_808015DC_cheel[12] = {19, SFX_52E_SPARK_LOOP, 13, 307, 358, 1, 500, 2000, 22, 18000, 0, 0};
s16 D_808015F4_cheel[10] = {19, SFX_5E1_BADDY_DIE, 10, 512, 22, -1, 1, 2500, 5000, 0};
s16 D_80801608_cheel[24] = {
    43, 38, 51, 34, 128, 179, 6, 19, 38, -180, -180, -180, 2180, 180, 180, 44, -300, -300, -300,
    300, 300, 300, 0, 0
};
f32 D_80801638_cheel[3] = {0.0f, 200.0f, 0.0f};
ActorData D_80801644_cheel = {
    MARKER_2E3_EEL, PROP_31E_EEL, ASSET_6CB_MODEL_EEL, 1, D_80801560_cheel, func_8080031C_cheel, func_80105834, actor_drawWithPreDrawEvent, 0x1D4C,
    0, 0.0f, 0, 0, {{1, 105}}, func_80800128_cheel, func_80108ED0, 224, 0, func_808000B4_cheel,
    actor_new, {{-32672, 3}}, func_80801330_cheel, D_808015C8_cheel
};

void func_80800000_cheel(Actor* arg0)
{
    EelMem* mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 9; i++) {
        mem->unk28[i] = 0.0f;
        mem->unk4[i] = 0.0f;
        mem->unk94[i] = 0.0f;
        mem->unk70[i] = 0.0f;
        mem->unk4C[i] = 0.0f;
        mem->unkB8[i] = 0.0f;
    }
}

void func_808000B4_cheel(Actor* arg0)
{
    func_80800000_cheel(arg0);
    EEL_DATA(arg0)->unk1C = 0.0f;
    func_80801200_cheel(arg0, 1);
    ml_vec3f_copy(EEL_DATA(arg0)->unk10, arg0->position);
    arg0->unk70_0 = 1;
    arg0->unk64_25 = 1;
    EEL_DATA(arg0)->speed = arg0->scale * 1000.0f;
}

void func_80800128_cheel(Actor* arg0)
{
    EelMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unkDC != 0) {
        func_800C8B84(mem->unkDC);
        mem->unkDC = 0;
    }
}

void func_80800168_cheel(Actor* arg0)
{
    if (arg0->unk64_29) {
        func_80102B6C(arg0, 8.0f);
        func_80102B2C(arg0, 4.0f);
    } else {
        func_80102B6C(arg0, 5.0f);
        func_80102B2C(arg0, 3.0f);
    }
    if ((func_8010B990(arg0, 0x500006) & 0x24) && arg0->unk70_10 != 2) {
        func_80801200_cheel(arg0, 2);
    }
}

s32 func_8080020C_cheel(Actor* arg0)
{
    f32 pos[3];
    s32 index;

    func_800EEC30(pos, arg0->rotation[0], arg0->rotation[1], 200.0f);
    ml_vec3f_add(pos, arg0->position);
    index = func_800CC338(pos, arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    if (index != -1) {
        arg0->unk70_4 = index + 1;
        return TRUE;
    }
    return FALSE;
}

s32 func_808002A0_cheel(Actor* arg0)
{
    f32 diff;

    diff = mlDiffDegF(arg0->rotation[1], arg0->unk54);
    if (diff < 0.0f) {
        diff = -diff;
    }
    if (diff < 30.0f || position_isWithinRangeOf(EEL_DATA(arg0)->target, 200.0f, arg0->position)) {
        return TRUE;
    }
    return FALSE;
}

// Update: body wave on the bones and the movement state machine.
void func_8080031C_cheel(Actor *param_0)
{
    Unkfunc_800E0960_1 *anim;
    s32 i;
    EelMem *state;
    f32 dt;
    state = actor_getAdditionalMem(param_0, 0);
    dt = time_getDelta();

    anim = func_8010262C(param_0->unk0, 0xA);

    if (anim != 0) {
        if (param_0->unk64_20) {
            if (state->unk0 < 1.0f) {
                state->unk0 += dt;
                if (state->unk0 > 1.0f) {
                    state->unk0 = 1.0f;
                }
            }
        } else {
            if (state->unk0 > 0) {
                state->unk0 -= dt;
                if (state->unk0 < 0) {
                    state->unk0 = 0;
                }
            }
        }

        func_800E0AF0(anim, state->unk0);

        for (i = 8; i >= 0; i--) {
            state->unk4[i + 1] +=
                mlDiffDegF(state->unk4[i], state->unk4[i + 1]) *
                0.25f;

            state->unk70[i + 1] +=
                mlDiffDegF(state->unk70[i],
                              state->unk70[i + 1]) *
                0.25f;
        }

        state->unk4[0] = ml_normalizeAngle_f(state->unk4[0]);

        state->unk4[0] += mlDiffDegF(param_0->rotation[1], state->unk4[0]) * 0.25f;

        state->unk28[0] = mlDiffDegF(state->unk4[0], param_0->rotation[1]);

        state->unk70[0] = ml_normalizeAngle_f(state->unk70[0]);

        state->unk70[0] += mlDiffDegF(param_0->rotation[0], state->unk70[0]) * 0.25f;

        state->unk94[0] = -mlDiffDegF(state->unk70[0], param_0->rotation[0]);

        for (i = 1; i < 9; i++) {
            state->unk28[i] =
                mlDiffDegF(state->unk4[i], state->unk4[i - 1]);

            state->unk94[i] = -mlDiffDegF(
                state->unk70[i], state->unk70[i - 1]);
        }

        for (i = 0; i < 9; i++) {
            state->unk4C[i] +=
                mlDiffDegF(state->unk28[i],
                              state->unk4C[i]) *
                0.25f;

            state->unkB8[i] +=
                mlDiffDegF(state->unk94[i],
                              state->unkB8[i]) *
                0.25f;
        }

        func_800E0AFC(anim, 3, -1.0f, 0.0f, 0.0f, 0.0f);

        func_800E0AFC(anim, 0x2A, 1.0f, state->unkB8[0], state->unk4C[0], 0.0f);

        func_800E0AFC(anim, 0x2B, 1.0f, state->unkB8[1], state->unk4C[1], 0.0f);

        func_800E0AFC(anim, 0x2C, 1.0f, state->unkB8[2], state->unk4C[2], 0.0f);

        func_800E0AFC(anim, 0x2D, 1.0f, state->unkB8[3], state->unk4C[3], 0.0f);

        func_800E0AFC(anim, 0x2E, 1.0f, state->unkB8[4], state->unk4C[4], 0.0f);

        func_800E0AFC(anim, 0x2F, 1.0f, state->unkB8[5], state->unk4C[5], 0);

        func_800E0AFC(anim, 0x30, 1.0f, state->unkB8[6], state->unk4C[6], 0.0f);

        func_800E0AFC(anim, 0x31, 1.0f, state->unkB8[7], state->unk4C[7], 0.0f);

        func_800E0AFC(anim, 0x32, 1.0f, state->unkB8[8], state->unk4C[8], 0.0f);
    }

    switch (param_0->unk70_10) {
        case 1:
            func_80800168_cheel(param_0);

            if (!func_8080020C_cheel(param_0)) {
                func_80801200_cheel(param_0, 2);
            } else if (func_8010C500(param_0)) {
                func_80801200_cheel(param_0, 3);
            } else {
                if (EEL_DATA(param_0)->speed > (1000.0f * param_0->scale)) {
                    EEL_DATA(param_0)->speed =
                        EEL_DATA(param_0)->speed - (10.0f * param_0->scale);
                }
            }

            func_80800D60_cheel(param_0);

            if (param_0->unk64_29) {
                EEL_DATA(param_0)->speed =
                    _subaddiejoy_entrypoint_9(param_0, &param_0->unk54, 3) * 1000.0f * param_0->scale;

                if (EEL_DATA(param_0)->speed < 250.0f * param_0->scale) {
                    EEL_DATA(param_0)->speed = 250.0f * param_0->scale;
                }
            }
            break;

        case 2:
            func_80801120_cheel(param_0);

            param_0->unk54 = func_800F1DF4(param_0->position, EEL_DATA(param_0)->target);

            param_0->unk50 = func_800F1828(param_0->position, EEL_DATA(param_0)->target);

            func_80800168_cheel(param_0);

            if (func_808002A0_cheel(param_0)) {
                if (func_8080020C_cheel(param_0)) {
                    func_80801200_cheel(param_0, 1);
                }
            } else {
                if (EEL_DATA(param_0)->speed > (800.0f * param_0->scale)) {
                    EEL_DATA(param_0)->speed =
                        EEL_DATA(param_0)->speed - (30.0f * param_0->scale);
                }
            }

            func_80800D60_cheel(param_0);
            break;

        case 3: {
            f32 angles[2];
            func_8010CE28(param_0, angles);

            param_0->unk50 = -angles[0];

            if (param_0->unk64_29) {
                EEL_DATA(param_0)->speed =
                    _subaddiejoy_entrypoint_9(param_0, &param_0->unk54, 3) * 1000.0f * param_0->scale;
                if (EEL_DATA(param_0)->speed < 250.0f * param_0->scale) {
                    EEL_DATA(param_0)->speed = 250.0f * param_0->scale;
                }
            } else {
                param_0->unk54 = angles[1];

                if (rand_percentChance(0.05f)) {
                    param_0->unk54 += rand_fBounded(-90.0f, 90.0f);
                }
            }

            func_80800168_cheel(param_0);

            if (!func_8010C500(param_0)) {
                func_80801200_cheel(param_0, 1);
            } else if (!func_8080020C_cheel(param_0)) {
                func_80801200_cheel(param_0, 4);
            } else {
                if (EEL_DATA(param_0)->speed < (1600.0f * param_0->scale)) {
                    EEL_DATA(param_0)->speed =
                        EEL_DATA(param_0)->speed + (10.0f * param_0->scale);
                }
            }

            func_80800D60_cheel(param_0);
            break;
        }
        case 4:
            func_80801120_cheel(param_0);

            param_0->unk54 = func_800F1DF4(param_0->position, EEL_DATA(param_0)->target);

            param_0->unk50 = func_800F1828(param_0->position, EEL_DATA(param_0)->target);

            func_80800168_cheel(param_0);

            if (func_808002A0_cheel(param_0)) {
                if (func_8080020C_cheel(param_0)) {
                    func_80801200_cheel(param_0, 1);
                }
            } else {
                if (EEL_DATA(param_0)->speed > (800.0f * param_0->scale)) {
                    EEL_DATA(param_0)->speed =
                        EEL_DATA(param_0)->speed - (30.0f * param_0->scale);
                }
            }

            func_80800D60_cheel(param_0);
            break;

        case 5: {
            f32 angles[2];
            func_8010CE28(param_0, angles);
            param_0->unk50 = angles[0];
            param_0->unk54 = -angles[1];
            func_80800168_cheel(param_0);
            if (!func_8010C500(param_0)) {
                func_80801200_cheel(param_0, 1);
            } else if (!func_8080020C_cheel(param_0)) {
                func_80801200_cheel(param_0, 2);
            } else if (EEL_DATA(param_0)->speed < 1600.0f * param_0->scale) {
                EEL_DATA(param_0)->speed += 10.0f * param_0->scale;
            }
            func_80800D60_cheel(param_0);
            break;
        }
        case 6: {
            f32 angles[2];
            func_8010CE28(param_0, angles);

            param_0->unk50 = angles[0];
            param_0->unk54 = -angles[1];

            func_80800168_cheel(param_0);

            if (param_0->unk58 > 0.0f) {
                param_0->unk58 -= time_getDelta();

                if (!func_8080020C_cheel(param_0)) {
                    func_80801200_cheel(param_0, 7);
                    break;
                }

                if (EEL_DATA(param_0)->speed < (1600.0f * param_0->scale)) {
                    EEL_DATA(param_0)->speed =
                        EEL_DATA(param_0)->speed + (10.0f * param_0->scale);
                }
            } else {
                func_80801200_cheel(param_0, 1);
            }
            break;
        }
        case 7:
            func_80801120_cheel(param_0);

            param_0->unk54 = func_800F1DF4(param_0->position, EEL_DATA(param_0)->target);

            param_0->unk50 = func_800F1828(param_0->position, EEL_DATA(param_0)->target);

            func_80800168_cheel(param_0);

            if (param_0->unk58 > 0.0f) {
                param_0->unk58 -= time_getDelta();
            } else {
                func_80801200_cheel(param_0, 1);
            }

            if (EEL_DATA(param_0)->speed > (800.0f * param_0->scale)) {
                EEL_DATA(param_0)->speed =
                    EEL_DATA(param_0)->speed - (30.0f * param_0->scale);
            }

            if (func_808002A0_cheel(param_0) && func_8080020C_cheel(param_0)) {
                func_80801200_cheel(param_0, 6);
            }
            break;

        case 8:
            if (func_80101DDC(param_0)) {
                func_80801200_cheel(param_0, 2);
            }
            break;

        case 9:
            if (func_80101DDC(param_0)) {
                if (!func_80107070(param_0, 2)) {
                    actor_mark_delete(param_0);
                }
            }
    }
}

void func_80800D60_cheel(Actor* arg0)
{
    EelMem* mem;
    f32 bone[3];
    Emitter *spark1;
    Emitter *spark2;

    mem = actor_getAdditionalMem(arg0, 0);
    if (actor_getCollision(arg0)) {
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808015DC_cheel);
        if (!arg0->unk64_29) {
            if (rand_f() < 0.5f && arg0->unk70_10 != 3) {
                actor_disableCollision(arg0);
                arg0->unk64_19 = 0;
            }
        } else if (!_subaddiejoy_entrypoint_6(arg0, 1)) {
            actor_disableCollision(arg0);
            arg0->unk64_19 = 0;
        }
        if (!actor_getCollision(arg0)) {
            if (mem->unkDC != 0) {
                func_800C8B84(mem->unkDC);
                mem->unkDC = 0;
            }
            return;
        }
        if (rand_f() < 0.5f) {
            arg0->unk64_19 = (s32)arg0->unk64_19 ^ 1;
        }
        if (arg0->unk58 > -0.15f) {
            arg0->unk58 -= time_getDelta();
        } else {
            arg0->unk58 = rand_fBounded(0.15f, 0.5f);
            if (arg0->unk7C_12) {
                spark1 = func_800B53A4(4);
                spark2 = func_800B53A4(4);
                func_800DBEFC(arg0->unk0->unk4, 4, bone);
                func_800DBEFC(arg0->unk0->unk4, 5, EEL_DATA(arg0)->unk10);
                func_800BABB8(spark1, arg0->position, 0, 1.0f, D_80801608_cheel);
                func_800BA3FC(spark1, ASSET_9E7_SPRITE_DARK_BLUE_SPARKLE);
                func_800BA1D0(spark1, arg0->position, EEL_DATA(arg0)->unk10, 4);
                func_800BABB8(spark2, EEL_DATA(arg0)->unk10, 0, 1.0f, D_80801608_cheel);
                func_800BA3FC(spark2, ASSET_9E7_SPRITE_DARK_BLUE_SPARKLE);
                func_800BA1D0(spark2, EEL_DATA(arg0)->unk10, bone, 4);
            }
        }
        if (mem->unkDC != 0) {
            if (arg0->unk64_19) {
                func_800C8FB0(mem->unkDC, 0x60, 0x60, 0x80);
            } else {
                func_800C8FB0(mem->unkDC, 0x40, 0x40, 0x60);
            }
            light_setPosition(mem->unkDC, EEL_DATA(arg0)->unk10);
        }
    } else {
        if (arg0->unk64_29) {
            if (_subaddiejoy_entrypoint_6(arg0, 1)) {
                actor_enableCollision(arg0);
            }
        } else if (rand_f() < 0.5f || (arg0->unk70_10 == 3 && rand_f() < 0.2f)) {
            actor_enableCollision(arg0);
        }
        if (actor_getCollision(arg0) && mem->unkDC == 0) {
            mem->unkDC = light_createNew();
            func_800C8E54(mem->unkDC, 200.0f, 500.0f);
            light_setPosition(mem->unkDC, EEL_DATA(arg0)->unk10);
        }
    }
}

void func_80801120_cheel(Actor* arg0)
{
    EelArea* area;

    area = func_800CC63C(arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    if (area->position[1] + area->unkE <= arg0->position[1] || arg0->position[1] <= area->position[1] - area->unkE) {
        EEL_DATA(arg0)->target[1] = area->position[1];
    }
    if ((ml_vec3f_distance_sq(arg0->position, area->position) == 0.0f) < area->unk10) {
        EEL_DATA(arg0)->target[0] = area->position[0];
        EEL_DATA(arg0)->target[2] = area->position[2];
    }
}

void func_80801200_cheel(Actor* arg0, s32 state)
{
    arg0->unk64_20 = 1;
    func_80102424(arg0, state);
    switch (state) {
        case 1:
            arg0->unk54 = arg0->rotation[1] + rand_fBounded(-90.0f, 90.0f);
            arg0->unk50 = arg0->rotation[0] + rand_fBounded(-90.0f, 90.0f);
            break;
        case 2:
            func_80801120_cheel(arg0);
            break;
        case 3:
            if (activePlayer_getTransformation() == TRANSFORM_C_SUB) {
                arg0->unk70_10 = 5;
            }
            break;
        case 4:
            func_80801120_cheel(arg0);
            break;
        case 8:
            actor_disableCollision(arg0);
            break;
        case 6:
            actor_disableCollision(arg0);
            arg0->unk64_19 = 0;
            break;
        case 9:
        case 10:
        case 11:
        case 12:
            actor_disableCollision(arg0);
            arg0->unk64_20 = 0;
            break;
    }
}

s32 func_80801330_cheel(Actor *param_0, s32 param_1, s32 param_2)
{
    switch (param_1) {
        case EVENT_97_EVIL_SPIRIT_ATTACH_POINT:
            // Matching: empty block steers IDO.
            if (1) {
            }
            event_setVec3(D_80801638_cheel);
            break;
        case EVENT_1F_ACTOR_PRE_DRAW:
            modelRender_setAppendageVisibility(3, param_0->unk64_19);
            if (param_0->unk64_19) {
                modelRender_setEnvColor(0xFF, 0xFF, 0xFF, 0xFF);
            } else {
                modelRender_setEnvColor(0x60, 0x60, 0x60, 0xFF);
            }
            actor_predrawMethod(param_0);
            break;
        case EVENT_3F_ACTOR_HIT:
            if (((Unk80132ED0 *) param_2)->unk24_22 == MARKER_26E_ICE_EGG) {
                func_80801200_cheel(param_0, 6);
                param_0->unk58 = 10.0f;
            } else {
                func_80801200_cheel(param_0, 8);
            }
            break;
        case EVENT_3E_ACTOR_TOUCHED:
            if (((Unk80132ED0 *) param_2)->unk24_22 == 0) {
                if (activePlayer_getTransformation() == TRANSFORM_C_SUB) {
                    func_800904C8(0x54);
                } else {
                    func_80090460(0xF, param_0->unk0);
                }
            }
            break;
        case EVENT_40_ACTOR_KILLED:
            _subaddieaudioquick_entrypoint_2(param_0, param_0->position, D_808015F4_cheel);
            func_80801200_cheel(param_0, 9);
            break;
        case EVENT_8F_RESPAWN_STATE:
            if (param_2 == 4) {
                func_80800000_cheel(param_0);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* cheel_entrypoint_0(void)
{
    return &D_80801644_cheel;
}
