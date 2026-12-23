#include "ch/aliendad.h"
#include "su/baddiefind.h"
#include "su/deflect.h"
#include "su/expression.h"
#include "ch/lifeforcespell.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
} AliendadData;

#define ALIENDAD_DATA(a) ((AliendadData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
} AliendadData2;

#define ALIENDAD2_DATA(a) ((AliendadData2 *) (a)->actorData)

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} AliendadData3;

#define ALIENDAD3_DATA(a) ((AliendadData3 *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
} AliendadUfoMem;

extern ActorMarker *_chlifeforcespell_entrypoint_1(Actor **, f32 *, s32, f32, s32);
typedef struct {
    /* 0x00 */ s16 unk0[3];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u8 unk8[3];
    /* 0x0B */ u8 unkB;
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ s16 unk18;
    /* 0x1A */ u8 pad1A[2];
    /* 0x1C */ f32 local_0;
    /* 0x20 */ f32 local_1;
    /* 0x24 */ f32 local_2;
    /* 0x28 */ ActorMarker *unk28[3];
    /* 0x34 */ ActorMarker *unk34;
    /* 0x38 */ u8 unk38;
    /* 0x39 */ u8 unk39;
    /* 0x3A */ u8 pad3A[2];
} AliendadMem;
void func_80801C9C_chaliendad(Actor *actor, s32 param_1, s32 param_2);
void func_80801D40_chaliendad(Actor *actor, s32 param_1, s32 param_2, ActorMarker *speaker);
int func_80801DD0_chaliendad(void);
void func_80802218_chaliendad(Actor *actor);
void func_80802284_chaliendad(Actor *alien);
void func_80801324_chaliendad(Actor *actor, s32 expression);
void func_8080142C_chaliendad(Actor *actor);
void func_8080152C_chaliendad(Actor *actor);
void func_80801868_chaliendad(Actor *actor);
void func_808022CC_chaliendad(Actor *actor);
void func_808012AC_chaliendad(Actor *actor);
void func_80801E28_chaliendad(Actor *actor);
void func_80801220_chaliendad(Actor *actor, s32 dialog_id, s32 param_2);
void func_80801110_chaliendad(Actor *actor, s32 dialog_id, s32 param_2);
void func_80800F28_chaliendad(Actor *actor);

void func_80801E80_chaliendad(Actor* arg0);
void func_80800024_chaliendad(Actor *actor);
void func_808000AC_chaliendad(Actor *actor);
void func_808008C8_chaliendad(Actor *actor);
void func_80800918_chaliendad(Actor *actor, GraphicsBuffers *param_1);
s32 func_80800A54_chaliendad(Actor *actor, s32 msg, s32 arg);
int func_80801254_chaliendad(Actor *actor, s32 param_1, s32 param_2);
void func_80801B9C_chaliendad(Actor *actor);
void func_80801BD4_chaliendad(Actor *actor);
void func_80801C60_chaliendad(Actor *actor);
void func_80801EB4_chaliendad(Actor *actor);
void func_80801F98_chaliendad(Actor *actor);
void func_80802058_chaliendad(Actor *actor);
void func_80802188_chaliendad(Actor *actor, GraphicsBuffers *param_1);
void func_80802330_chaliendad(Actor *actor);
void func_80802340_chaliendad(Actor *actor);

subaddiedialog_UnkStruct1 D_808025C0_chaliendad[3] = {{0x601, -1, 2, 0}, {0x1000, ASSET_12D5_DIALOG_ALIEN_DAD_RETURN_AS_MUMBO, 2, 0}, {0xFFFEDFFF, ASSET_120F_DIALOG_NPC_REFUSE_STRANGER, 3, 0}};
f32 D_808025D8_chaliendad[3] = {1.5f, 3.0f, 4.5f};
f32 D_808025E4_chaliendad[4] = {270.0f, 200.0f, 180.0f, 80.0f};
ActorAnimation D_808025F4_chaliendad[16] = {
    {0.0f, 0, 0},
    {0.0f, 0, 0},
    {13.0f, ASSET_363_ANIM_ALIEN_DAD_JETPACK, 2},
    {0.58f, ASSET_364_ANIM_ALIEN_DAD_FALL, 1},
    {0.58f, ASSET_364_ANIM_ALIEN_DAD_FALL, 1},
    {5.95f, ASSET_365_ANIM_ALIEN_DAD_LAND, 514},
    {5.95f, ASSET_365_ANIM_ALIEN_DAD_LAND, 132},
    {5.95f, ASSET_365_ANIM_ALIEN_DAD_LAND, 132},
    {6.5f, ASSET_366_ANIM_ALIEN_DAD_REVIVE, 66},
    {2.29f, ASSET_367_ANIM_ALIEN_DAD_IDLE, 1},
    {2.29f, ASSET_367_ANIM_ALIEN_DAD_IDLE, 1},
    {2.0f, ASSET_368_ANIM_ALIEN_DAD_SHOOT_FLARE, 2},
    {2.29f, ASSET_367_ANIM_ALIEN_DAD_IDLE, 1},
    {3.35f, ASSET_328_ANIM_ALIEN_KID_LEAVE, 2},
    {3.35f, ASSET_328_ANIM_ALIEN_KID_LEAVE, 132},
    {0.0f, 0, 0},
};
ActorData D_80802674_chaliendad = {MARKER_158_GENERIC, PROP_45A_ALIEN_DAD, ASSET_807_MODEL_ALIEN_DAD, 9, D_808025F4_chaliendad, func_808000AC_chaliendad, func_80105834,
    func_80800918_chaliendad, 0xBB8, 0, 0.0f, 0, 0, {{4, 96}}, func_808008C8_chaliendad,
    NULL, 0x3C, 0, func_80800024_chaliendad, actor_new, {{-31680, 1042}}, func_80800A54_chaliendad,
    NULL};
ActorData D_808026BC_chaliendad = {MARKER_158_GENERIC, PROP_467_ALIEN_DAD_FLARE, ASSET_7FB_MODEL_FLARE, 1, NULL, func_80802340_chaliendad, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{2, 4100}}, NULL, NULL, 0, 0, func_80802330_chaliendad, actor_new,
    {{-32768, 1026}}, NULL, NULL};
ActorData D_80802704_chaliendad = {MARKER_158_GENERIC, PROP_45B_ALIEN_DAD_UFO, ASSET_6FC_MODEL_UFO, 1, NULL, func_80802058_chaliendad, func_80801F98_chaliendad, func_80802188_chaliendad,
    0, 0, 0.0f, 0, 0, {{0, 5120}}, NULL, func_80108ED0, 0xC, 0, func_80801EB4_chaliendad,
    actor_new, {{-32768, 1026}}, NULL, NULL};
s16 D_8080274C_chaliendad[12] = {19, SFX_3FF_CLAW_SWIPE, 13, 217, 243, 1, 800, 5000, 22, 8000, 0, 0};
s16 D_80802764_chaliendad[8] = {19, SFX_4B5_MOTOR_RUCKUS, 10, 217, 2, 22, 25000, 0};
s16 D_80802774_chaliendad[8] = {19, SFX_4CE_SLAM, 10, 368, 2, 24, 0, 0};
s16 D_80802784_chaliendad[8] = {19, SFX_446_BANJO_UWAAAAOOH, 10, 409, 2, 24, 0, 0};
s16 D_80802794_chaliendad[8] = {19, SFX_5CC_ALIEN_TALK_2, 10, 307, 2, 24, 0, 0};
s16 D_808027A4_chaliendad[8] = {19, SFX_5CD_ALIEN_TALK_3, 10, 307, 2, 24, 0, 0};
s16 D_808027B4_chaliendad[6] = {19, SFX_5F0_UNKNOWN, 2, 22, 30000, 0};
s16 D_808027C0_chaliendad[6] = {19, SFX_41F_ORANGE_SPLAT, 2, 24, 0, 0};
s16 D_808027CC_chaliendad[4] = {19, SFX_415_HITTING_AN_ENEMY_1, 2, 0};
s16 D_808027D4_chaliendad[20] = {29, ASSET_821_MODEL_PARTICLE_UNKNOWN, 22, 512, 43, 2560, 2560, 34, 204, 204, 896, 896, 21, 0, 192, 30, 4, 4, 0, 0};
s16 D_808027FC_chaliendad[6] = {19, SFX_5F1_ALIEN_LEAVE, 13, 243, 268, 0};
s16 D_80802808_chaliendad[6] = {19, SFX_5F1_ALIEN_LEAVE, 13, 243, 268, 0};
s16 D_80802814_chaliendad[4] = {19, SFX_5EF_ALIEN_LEAVE_LOOP, 2, 0};
s16 D_8080281C_chaliendad[4] = {19, SFX_51C_UNKNOWN, 2, 0};
subaddiedialog_UnkStruct2 D_80802824_chaliendad = {0, 0, 450, ZOOMBOX_SPRITE_62_ALPH, 0, 12, 6, 60, 10};
s16 D_80802834_chaliendad[14] = {19, SFX_4DF_UNKNOWN, 22, 12000, 2, 1, 2000, 8000, 0, 0, 0, 0, 0, 0};

ActorData* chaliendad_entrypoint_0(void) {
    return &D_80802674_chaliendad;
}

ActorData*chaliendad_entrypoint_1(void) {
    return &D_808026BC_chaliendad;
}

ActorData* chaliendad_entrypoint_2(void) {
    return &D_80802704_chaliendad;
}
void func_80800024_chaliendad(Actor *actor)
{
    AliendadMem *state;
    state = actor_getAdditionalMem(actor, 0);
    ml_vec3f_to_vec3s(state->unk0, actor->position);
    ml_vec3f_copy(ALIENDAD_DATA(actor)->unk10, actor->position);
    state->unk6 = actor->rotation[1];
    func_80801324_chaliendad(actor, 0);
    if (func_80801DD0_chaliendad() == 3)
        actor_mark_delete(actor);
}

void func_808000AC_chaliendad(Actor *actor)
{
    extern s16 D_8080274C_chaliendad[12];
    extern s16 D_80802764_chaliendad[8];
    extern s16 D_80802774_chaliendad[8];
    extern s16 D_80802784_chaliendad[8];
    extern s16 D_80802794_chaliendad[8];
    extern s16 D_808027A4_chaliendad[8];
    extern s16 D_808027B4_chaliendad[6];
    extern s16 D_808027C0_chaliendad[6];
    extern s16 D_808027CC_chaliendad[4];
    extern s16 D_808027D4_chaliendad[20];
    extern s16 D_808027FC_chaliendad[6];
    extern s16 D_80802808_chaliendad[6];
    extern s16 D_80802814_chaliendad[4];

    AliendadMem *state;
    ExpressionState *expression;
    Actor *ufo;
    f32 pos[3];
    s32 unk_4;
    s32 saved_count;
    s32 i;
    s32 timer_done;
    Actor *ufo_data;
    f32 joint_pos[3];
    f32 delta;

    state = actor_getAdditionalMem(actor, 0);
    expression = actor_getAdditionalMem(actor, 1);

    if (expression != NULL) {
        if (func_801022E4(actor) != 0x367) {
            _suexpression_entrypoint_18(expression, 1);
        }

        _suexpression_entrypoint_10(expression, actor->unk0, 0);
    }

    switch (actor->unk70_10) {
        case 2:
            ml_vec3f_copy(ALIENDAD_DATA(actor)->unk10, actor->position);

            if (_subaddieaudioquick_entrypoint_3(actor, actor->position,
                                                 D_80802764_chaliendad, 0.55f)) {
                func_80018820(0, 0.7f, 0.3f);
            }

            if (_subaddieaudioquick_entrypoint_3(actor, actor->position,
                                                 D_80802774_chaliendad, 0.71f)) {
                func_80018820(0, 1.0f, 0.3f);
            }

            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80802784_chaliendad,
                                             0.92f);

            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80802794_chaliendad,
                                             0.56f);

            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_808027A4_chaliendad,
                                             0.75f);

            unk_4 = func_80102320(actor, 0.25f, 0.9f);

            state->unk39 = _subaddieaudioloop_entrypoint_7(
                state->unk39, actor->position, unk_4, D_808027B4_chaliendad,
                actor->unk70_0);

            if (func_80101DDC(actor)) {
                ml_vec3s_to_vec3f(actor->position, state->unk0);

                actor->position[1] += 6500.0f;
                actor->rotation[1] = (f32) state->unk6;

                func_80102424(actor, 3);

                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1288_DIALOG_ALIEN_DAD_JETPACK, 0x44,
                                              actor->position, ZOOMBOX_SPRITE_62_ALPH);

                func_80801D40_chaliendad(actor, 7, 0x31, 0);

                ALIENDAD_DATA(actor)->unkC = 800.0f;

                ufo = _subaddiefind_entrypoint_2(PROP_45B_ALIEN_DAD_UFO, 0);

                func_80102424(ufo, 4);
                ufo->unk64_16 = 1;
            }
            break;

        case 3:
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_8080274C_chaliendad,
                                             0.4f);

            ALIENDAD_DATA(actor)->unkC += time_getDelta() * 600.0f;

            actor->position[1] -=
                time_getDelta() * ALIENDAD_DATA(actor)->unkC;
            break;

        case 4:
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_8080274C_chaliendad,
                                             0.4f);

            ALIENDAD_DATA(actor)->unkC += time_getDelta() * 400.0f;

            actor->position[1] -=
                time_getDelta() * ALIENDAD_DATA(actor)->unkC;
            break;

        case 5:
            if (_subaddieaudioquick_entrypoint_3(actor, actor->position,
                                                 D_808027C0_chaliendad, 0.155f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_808027CC_chaliendad);

                func_80018820(0, 2.0f, 0.3f);

                ml_vec3f_copy(pos, actor->position);

                ml_translateAngleDist(pos, actor->rotation[1], -100.0f);

                func_800BBCB8(pos, 0, 1.2f, 1, D_808027D4_chaliendad);

                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1289_DIALOG_ALIEN_DAD_DEAD, 0x44,
                                              actor->position, ZOOMBOX_SPRITE_62_ALPH);
            }

            if (func_80101E14(actor, 0.9f)) {
                func_80801324_chaliendad(actor, 1);
            }

            if (func_80101DDC(actor)) {
                func_80102424(actor, 6);
                _subaddieDll_entrypoint_4(actor, 0);
            }
            break;

        case 7:
            if (timer_reachedZero(&actor->unk58)) {
                func_80102424(actor, 8);
            }
            break;

        case 8:
            if (func_80101E14(actor, 0.1f)) {
                func_80801324_chaliendad(actor, 3);
            }

            if (func_80101DDC(actor)) {
                flag_setValueTrue(FLAG_376_MUMBO_MAGIC_LIFE_FORCE_ALIEN_ALIVE);

                func_80801C9C_chaliendad(actor, 3, 1);

                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1287_DIALOG_ALIEN_DAD_REVIVED, 0xE,
                                              actor->position, ZOOMBOX_SPRITE_62_ALPH);

                func_80102424(actor, 0xA);
            }
            break;

        case 11:
            if (func_80101E14(actor, 0.2f)) {
                actor_queueSpawnCall(actor, 3);
            }

            if (func_80101DDC(actor) && timer_reachedZero(&actor->unk58)) {
                func_80801C60_chaliendad(actor);

                event_sendToActorByMarker(state->unk28[0], EVENT_4A_ALIEN_KID_APPEAR, 0);

                func_80102424(actor, 9);
            }
            break;

        case 9:
            func_80801B9C_chaliendad(actor);
            break;

        case 12:
            saved_count = 0;
            i = 0;

            while (i < 3) {
                if (timer_reachedZero(&state->unkC[i])) {
                    event_sendToActorByMarker(state->unk28[i], EVENT_4E_ALIEN_KID_BEAM_UP, 0);

                    state->unk8[i] = 1;
                    state->unkB = 1;
                }

                if (state->unk8[i]) {
                    saved_count++;
                }

                i++;
            }

            if (saved_count == 3) {
                func_80801D40_chaliendad(actor, 0x41, 0x30, 0);

                func_80102424(actor, 0xD);
                actor_queueSpawnCall(actor, 2);
                actor->unk58 = 2.0f;
            }
            break;

        case 13:
            if (func_80101DDC(actor) && timer_reachedZero(&actor->unk58)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_808027FC_chaliendad);

                func_80102424(actor, 0xE);

                actor->unk58 = 4.0f;
                ALIENDAD_DATA(actor)->unkC = 50.0f;
                ALIENDAD_DATA(actor)->unk0 = 0.5f;
            }
            break;

        case 14:
            timer_done = timer_reachedZero(&actor->unk58);

            ALIENDAD_DATA(actor)->unkC += time_getDelta() * 100.0f;

            delta = ALIENDAD_DATA(actor)->unkC * time_getDelta();
            actor->position[1] += delta;

            if (timer_reachedZero(&ALIENDAD_DATA(actor)->unk0)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_80802808_chaliendad);
            }

            if (timer_done) {
                ufo_data = _subaddiefind_entrypoint_2(PROP_45B_ALIEN_DAD_UFO, 0);

                event_sendToActorByMarker(actor->unk3C, EVENT_4F_FINISHED, 0);

                actor->unk3C = 0;

                collectable_spawnItem(JIGGY_45_HFP_ALIEN, TYPE_1_JIGGY, actor->position, 0, 0);

                func_80801D40_chaliendad(actor, 0x47, 0x31, ufo_data->unk0);

                func_808022CC_chaliendad(ufo_data);

                actor->unk64_16 = 0;
                func_80102424(actor, 0xF);
            }
    }

    state->unk38 = _subaddieaudioloop_entrypoint_7(
        state->unk38, actor->position, state->unkB,
        D_80802814_chaliendad, actor->unk70_0);

    if (_subaddieskeleton_entrypoint_0(actor, 0x2C, joint_pos)) {
        _sudeflect_entrypoint_0(joint_pos, 0.0f, 125.0f, 2);
    }

    if (_subaddieskeleton_entrypoint_0(actor, 1, joint_pos)) {
        _sudeflect_entrypoint_0(joint_pos, 0.0f, 125.0f, 2);
    }

    func_808012AC_chaliendad(actor);

    if (actor->unk7C_12) {
        _chbadshad_entrypoint_2(actor, 3, actor->scale + actor->scale, 0);
    }
}

void func_808008C8_chaliendad(Actor *actor)
{
    AliendadMem *state;

    state = actor_getAdditionalMem(actor, 0);
    state->unk38 = _subaddieaudioloop_entrypoint_3(state->unk38);
    state->unk39 = _subaddieaudioloop_entrypoint_3(state->unk39);
    func_80801E80_chaliendad(actor);
}

void func_80800918_chaliendad(Actor *actor, GraphicsBuffers *param_1)
{
    AliendadMem *state;
    f32 angles[3];
    s32 spell_pos[3];
    s32 saved_pos[3];

    state = actor_getAdditionalMem(actor, 0);
    if (actor->unk70_10 == 2) {
        viewport_getPositionAndRotation(actor->position, angles);
        ml_translateAngleDist_3D(actor->position, angles[0], angles[1], -1000.0f);
        actor->rotation[1] = angles[1];
        actor->rotation[0] = angles[0] + 15.0f;
        modelRender_setAppendageVisibility(3, 1);
    } else {
        modelRender_setAppendageVisibility(3, 0);
    }
    modelRender_setAppendageVisibility(1, actor->unk7A_9 + 1);
    modelRender_setAppendageVisibility(2, actor->unk7A_9 + 1);
    if (state->unk34) {
        _subaddiefade_entrypoint_9(actor, saved_pos);
        _chlifeforcespell_entrypoint_2(actor, state->unk34, spell_pos);
        _subaddiefade_entrypoint_11(actor, spell_pos);
        actor_draw(actor, param_1);
        _subaddiefade_entrypoint_11(actor, saved_pos);
    } else {
        actor_draw(actor, param_1);
    }
}

s32 func_80800A54_chaliendad(Actor *actor, s32 msg, s32 arg)
{
    AliendadMem *state;
    f32 spell_pos[3];
    f32 ufo_pos[3];
    s16 *unpacked_a;
    f32 joint_pos[3];
    Actor *spawned;
    f32 angles[3];

    state = actor_getAdditionalMem(actor, 0);
    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            func_80800F28_chaliendad(actor);
            return 1;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            unpacked_a = (s16 *) &arg;
            func_80801110_chaliendad(actor, unpacked_a[0], unpacked_a[1]);
            return 1;
        case EVENT_2F_ACTOR_DIALOG_EVENT:
            unpacked_a = (s16 *) &arg;
            func_80801220_chaliendad(actor, unpacked_a[0], unpacked_a[1]);
            return 1;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            switch (arg) {
                case 0:
                    ml_vec3f_copy(spell_pos, actor->position);
                    spell_pos[1] += 60.0f;
                    state->unk34 =
                        _chlifeforcespell_entrypoint_1(&actor, spell_pos, 150, 3.2f, 0x12);
                    break;
                case 1:
                    ml_vec3f_copy(ufo_pos, actor->position);
                    ufo_pos[1] += 2000.0f;
                    func_80108528(PROP_45B_ALIEN_DAD_UFO, ufo_pos, 0, &actor);
                    return 1;
                case 2:
                    actor->unk3C = func_80108528(PROP_466_ALIEN_BEAM, actor->position, 0, &actor)->unk0;
                    break;
                case 3:
                    if (_subaddieskeleton_entrypoint_2(actor->unk0, 4, joint_pos)) {
                        spawned = func_80108528(PROP_467_ALIEN_DAD_FLARE, joint_pos, 0, &actor);
                        spawned->unk3C = actor->unk0;
                    }
            }
            break;
        case EVENT_4B_MUMBO_MAGIC:
            actor_queueSpawnCall(actor, 0);
            func_80801D40_chaliendad(actor, 0x15, 0x30, 0);
            func_80102424(actor, 7);
            actor->unk58 = 6.0f;
            break;
        case EVENT_4C_SPELL_EFFECT_ENDED:
            state->unk34 = NULL;
            break;
        case EVENT_0B_CAMERA_PATH_ENDED:
            switch (arg) {
                case 7:
                    ml_vec3s_to_vec3f(actor->position, state->unk0);
                    actor->position[1] += 6500.0f;
                    func_80102424(actor, 4);
                    func_80801D40_chaliendad(actor, 0x2D, 0x31, 0);
                    ALIENDAD_DATA(actor)->unkC = 800.0f;
                    return 4;
                case 0x2D:
                    ml_vec3s_to_vec3f(actor->position, state->unk0);
                    func_80801D40_chaliendad(actor, 0x27, 0x30, 0);
                    func_80102424(actor, 5);
                    return 4;
                case 0x27:
                    func_80801C60_chaliendad(actor);
                    if (_glcutDll_entrypoint_19(0x4A)) {
                        _glcutDll_entrypoint_17();
                    }
                    flag_setValueTrue(FLAG_375_HFP_UFO_LANDED);
                    return 4;
            }
            return 3;
        case EVENT_0E_CAMERA_UPDATE:
            if (actor->unk70_10 == 2) {
                viewport_getPositionAndRotation(actor->position, angles);
                ml_translateAngleDist_3D(actor->position, angles[0], angles[1], -1000.0f);
                actor->rotation[1] = angles[1];
                actor->rotation[0] = angles[0] + 15.0f;
            }
            return 3;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_808025E4_chaliendad, actor->scale);
            return 1;
        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return func_80801254_chaliendad(actor, arg & 0xFFFF,
                                            (arg & 0xFFFF0000) >> 16);
        case EVENT_31_RETURNED:
            if (arg == 0x45B) {
                func_80801D40_chaliendad(actor, 0x1A, 0x30, 0);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_12AA_DIALOG_ALIEN_DAD_COMPLETE, 7, actor->position, ZOOMBOX_SPRITE_62_ALPH);
                func_80102424(actor, 10);
                return 1;
            }
            if (func_80801DD0_chaliendad() == 3) {
                actor_queueSpawnCall(actor, 1);
                func_80801D40_chaliendad(actor, 0x45, 0x2030, 0);
            }
            break;
        case EVENT_29_MODEL_LOADED:
            func_80801E28_chaliendad(actor);
            return 1;
        case EVENT_2A_MODEL_UNLOADED:
            func_80801E80_chaliendad(actor);
            return 1;
        case EVENT_2C_REMOVE:
            func_80801C60_chaliendad(actor);
            actor_mark_delete(actor);
            return 1;
        case EVENT_B8_GET_DIALOG_ID:
            return 0x12A9 - func_80801DD0_chaliendad();
        default:
            return 0;
    }
    return 1;
}

void func_80800F28_chaliendad(Actor *actor)
{
    AliendadMem *state;
    Actor *ufo;
    s32 pad[2];
    s32 cutscene_active;
    s32 unk_3;
    s32 dialog_flags;
    s32 unk_5;
    Actor *kid;
    s32 unk_8;

    state = actor_getAdditionalMem(actor, 0);
    ufo = _subaddiefind_entrypoint_2(PROP_45B_ALIEN_DAD_UFO, 0);
    actor->unk64_20 = 0;
    if (!flag_getValue(FLAG_375_HFP_UFO_LANDED)) {
        cutscene_active = _glcutDll_entrypoint_19(0x4A);
        unk_3 = 0;
        dialog_flags = 0x30;
        if (!cutscene_active && !func_800DB9B0()) {
            if (flag_getValue(FLAG_0B6_JRL_UFO_LEFT_JRL)) {
                unk_5 = map_getCurrentExit();
                unk_8 = unk_5 != 10;
                if (unk_8) {
                    unk_8 = unk_5 != 6;
                }
                if (unk_8) {
                    unk_3 = 1;
                }
            }
        } else {
            dialog_flags = 0x2830;
        }
        if (cutscene_active || unk_3) {
            actor->unk64_20 = 1;
            func_80102424(actor, 1);
            func_80101FDC(ufo, 2);
            actor->unk64_16 = 0;
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_12A0_DIALOG_ALIEN_DAD_KIDS_LOCATED, 0x44, actor->position, ZOOMBOX_SPRITE_62_ALPH);
            func_80801D40_chaliendad(actor, 0x2A, dialog_flags, ufo->unk0);
        }
    }
    for (unk_3 = 0; unk_3 < 3; unk_3++) {
        kid = _subaddiefind_entrypoint_2(unk_3 + 0x456, 0);
        state->unk28[unk_3] = kid ? kid->unk0 : NULL;
    }
    if (!actor->unk64_20) {
        actor_mark_delete(ufo);
        if (!flag_getValue(FLAG_375_HFP_UFO_LANDED)) {
            actor_mark_delete(actor);
            return;
        }
        if (!flag_getValue(FLAG_376_MUMBO_MAGIC_LIFE_FORCE_ALIEN_ALIVE)) {
            func_80801324_chaliendad(actor, 2);
            func_80102424(actor, 6);
        }
    }
}

void func_80801110_chaliendad(Actor *actor, s32 dialog_id, s32 param_2)
{
    AliendadMem *data;
    s32 i;

    data = actor_getAdditionalMem(actor, 0);
    switch (dialog_id) {
        case ASSET_1287_DIALOG_ALIEN_DAD_REVIVED:
            func_80102424(actor, 0xB);
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_12B4_DIALOG_ALIEN_DAD_KIDS_HIDING, 0x144, actor->position, ZOOMBOX_SPRITE_62_ALPH);
            func_80801D40_chaliendad(actor, 0x37, 0x30, NULL);
            actor->unk58 = 1.5f;
            break;
        case ASSET_12AA_DIALOG_ALIEN_DAD_COMPLETE:
            func_80801D40_chaliendad(actor, 0x49, 0x30, NULL);
            func_80102424(actor, 0xC);
            for (i = 0; i < 3; i++) {
                data->unkC[i] = D_808025D8_chaliendad[i];
            }
            break;
        default:
            if (_subaddiedialog_entrypoint_9(actor, dialog_id, D_808025C0_chaliendad, 3)) {
                func_80102424(actor, 9);
            }
    }
}

void func_80801220_chaliendad(Actor *actor, s32 dialog_id, s32 param_2)
{
    if (dialog_id == ASSET_12A0_DIALOG_ALIEN_DAD_KIDS_LOCATED) {
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_8080281C_chaliendad);
    }
}

int func_80801254_chaliendad(Actor *actor, s32 param_1, s32 param_2)
{
    if (_gcdialogcamera_entrypoint_0(param_1, param_2)) {
        if (ALIENDAD_DATA(actor)->unk4 != 2) {
            func_80801C9C_chaliendad(actor, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_808012AC_chaliendad(Actor *actor)
{
    AliendadMem *state;

    state = actor_getAdditionalMem(actor, 0);
    switch (state->unk18) {
        case 0:
            func_8080142C_chaliendad(actor);
            break;
        case 1:
            func_8080152C_chaliendad(actor);
            break;
        case 3:
            func_80801868_chaliendad(actor);
    }
}

void func_80801324_chaliendad(Actor *actor, s32 expression)
{
    AliendadMem *data;

    data = actor_getAdditionalMem(actor, 0);
    data->unk18 = expression;
    switch (expression) {
        case 0:
            actor->unk7A_12 = 0;
            actor->unk7A_9 = 0;
            break;
        case 1:
            actor->unk7A_12 = 0;
            actor->unk7A_9 = 0;
            data->local_1 = data->local_2 = 0.8f;
            data->local_0 = 6.0f;
            break;
        case 2:
            actor->unk7A_9 = 3;
            data->local_1 = data->local_2 = 0.4f;
            break;
        case 3:
            actor->unk7A_12 = 2;
            actor->unk7A_9 = 3;
            data->local_1 = data->local_2 = 0.3f;
            data->local_0 = 5.0f;
    }
}

void func_8080142C_chaliendad(Actor *actor)
{
    switch (actor->unk7A_12) {
        case 0:
            if (rand_f() < 0.03f)
                actor->unk7A_12 = 1;
            break;
        case 1:
            if (actor->unk7A_9 == 3)
                actor->unk7A_12 = 3;
            else
                actor->unk7A_9++;
            break;
        case 3:
            actor->unk7A_9--;
            if (!actor->unk7A_9)
                actor->unk7A_12 = 0;
    }
}

void func_8080152C_chaliendad(Actor *actor)
{
    AliendadMem *data;
    f32 progress;
    f32 phase_t;
    s32 done;

    data = actor_getAdditionalMem(actor, 0);
    timer_reachedZero_dupe(&data->local_0);
    done = timer_reachedZero_dupe(&data->local_1);
    progress = ml_map_f(data->local_0, 0.0f, 6.0f, 1.0f, 0.0f);
    phase_t = ml_map_f(data->local_1, 0.0f, data->local_2, 1.0f, 0.0f);
    switch (actor->unk7A_12) {
        case 0:
            if (timer_reachedZero_dupe(&data->local_1)) {
                f32 target;
                actor->unk7A_12 = 1;
                target = ml_map_f(progress, 0.0f, 1.0f, 0.1f, 0.8f);
                data->local_2 = target;
                data->local_1 = target;
            }
            break;
        case 1:
            if (actor->unk7A_9 == 3) {
                if (timer_reachedZero_dupe(&data->local_1)) {
                    f32 target;
                    actor->unk7A_12 = 2;
                    target = ml_map_f(progress, 0.0f, 1.0f, 0.0f, 0.8f);
                    data->local_2 = target;
                    data->local_1 = target;
                }
            } else {
                actor->unk7A_9++;
            }
            break;
        case 2:
            if (timer_reachedZero_dupe(&data->local_1)) {
                f32 target;
                actor->unk7A_12 = 3;
                target = ml_map_f(progress, 0.0f, 1.0f, 0.1f, 0.8f);
                data->local_2 = target;
                data->local_1 = target;
            }
            break;
        case 3: {
            s32 frame;

            frame = (s32) ml_map_f(progress, 0.0f, 1.0f, 0.f, 2.0f);
            actor->unk7A_9 =
                (u32) ml_map_f(phase_t, 0.0f, 1.0f, (f32) frame, 3.0f);
            if (done) {
                f32 target;
                actor->unk7A_9 = frame;
                actor->unk7A_12 = 0;
                target = ml_map_f(progress, 0.0f, 1.0f, 0.8f, 0.01f);
                data->local_2 = target;
                data->local_1 = target;
                if (progress == 1.0f) {
                    func_80801324_chaliendad(actor, 2);
                }
            }
            break;
        }
    }
}

void func_80801868_chaliendad(Actor *actor)
{
    AliendadMem *data;
    f32 progress;
    f32 phase_t;
    s32 done;

    data = actor_getAdditionalMem(actor, 0);
    timer_reachedZero_dupe(&data->local_0);
    done = timer_reachedZero_dupe(&data->local_1);
    progress = ml_map_f(data->local_0, 0, 6.0f, 1.0f, 0);
    phase_t = ml_map_f(data->local_1, 0, data->local_2, 1.0f, 0);
    switch (actor->unk7A_12) {
        case 0:
            if (timer_reachedZero_dupe(&data->local_1)) {
                f32 target;
                actor->unk7A_12 = 1;
                target = ml_map_f(progress, 0, 1.0f, 0.8f, 0.1f);
                data->local_2 = target;
                data->local_1 = target;
            }
            break;
        case 1:
            if (actor->unk7A_9 == 3) {
                if (timer_reachedZero_dupe(&data->local_1)) {
                    f32 target;
                    actor->unk7A_12 = 2;
                    target = ml_map_f(progress, 0, 1.0f, 0.8f, 0);
                    data->local_2 = target;
                    data->local_1 = target;
                }
            } else {
                actor->unk7A_9++;
            }
            break;
        case 2:
            if (timer_reachedZero_dupe(&data->local_1)) {
                f32 target;
                actor->unk7A_12 = 3;
                target = ml_map_f(progress, 0, 1.0f, 0.8f, 0.1f);
                data->local_2 = target;
                data->local_1 = target;
            }
            break;
        case 3: {
            s32 frame;

            frame = ml_map_f(progress, 0, 1.0f, 2.0f, 0.f);
            actor->unk7A_9 =
                (u32) ml_map_f(phase_t, 0, 1.0f, (f32) frame, 3.0f);
            if (done) {
                f32 target;
                actor->unk7A_9 = frame;
                actor->unk7A_12 = 0;
                target = ml_map_f(progress, 0, 1.0f, 0.01f, 0.08f);
                data->local_2 = target;
                data->local_1 = target;
                if (progress == 1.0f) {
                    func_80801324_chaliendad(actor, 0);
                }
            }
            break;
        }
    }
}

void func_80801B9C_chaliendad(Actor *actor)
{
    _subaddiedialog_entrypoint_8(actor, actor->position, &D_80802824_chaliendad,
                                 D_808025C0_chaliendad, 3);
}

void func_80801BD4_chaliendad(Actor *actor)
{
    Actor *raw;
    actor->unk64_16 = 1;
    _subaddieDll_entrypoint_4(actor, 1);
    func_80102424(actor, 2);
    _subaddiedialog_entrypoint_11(actor->unk0, ASSET_12B3_DIALOG_ALIEN_DAD_UFO_LANDING, 0x44, actor->position,
                                  ZOOMBOX_SPRITE_62_ALPH);
    func_80801D40_chaliendad(actor, 0x22, 0x30, 0);
    raw = _subaddiefind_entrypoint_2(PROP_45B_ALIEN_DAD_UFO, 0);
    raw->unk64_16 = 0;
}

void func_80801C60_chaliendad(Actor *actor)
{
    if (ALIENDAD_DATA(actor)->unk4 != 0) {
        _capod_entrypoint_3(0);
        ALIENDAD_DATA(actor)->unk4 = 0;
    }
}

void func_80801C9C_chaliendad(Actor *actor, s32 param_1, s32 param_2)
{
    s32 state;

    state = ALIENDAD_DATA(actor)->unk4;
    switch (state) {
        case 0:
            _capod_entrypoint_2(actor->unk0, 0xD, 0);

        case 1:
            _capod_entrypoint_8(1);
            ALIENDAD_DATA(actor)->unk4 = 2;
            _gcdialogcamera_entrypoint_3(D_808025E4_chaliendad, actor->scale);
            _gcdialogcamera_entrypoint_4(actor->position);
            _gcdialogcamera_entrypoint_5(actor->rotation);
            _gcdialogcamera_entrypoint_8();

        case 2:
            _capod_entrypoint_7(param_1, param_2);
    }
}

void func_80801D40_chaliendad(Actor *actor, s32 param_1, s32 param_2, ActorMarker *speaker)
{
    if (speaker == NULL) {
        speaker = actor->unk0;
    }
    switch (ALIENDAD_DATA(actor)->unk4) {
        case 0:
            _capod_entrypoint_2(actor->unk0, 13, param_2);
        case 2:
            ALIENDAD_DATA(actor)->unk4 = 1;
        case 1:
            _capod_entrypoint_6(speaker, param_1, param_2);
    }
}

// Counts the saved kids (flags 0x372..0x374).
int func_80801DD0_chaliendad(void)
{
    s32 i;
    s32 count = 0;
    for (i = 0; i < 3; i++) {
        if (flag_getValue(i + FLAG_372_HFP_ALIEN_KID_1_SAVED)) {
            count++;
        }
    }

    return count;
}

void func_80801E28_chaliendad(Actor *actor)
{
    ExpressionState *expression;

    if (!actor_getAdditionalMem(actor, 1)) {
        expression = _suexpression_entrypoint_7(actor, 1, 0x62);
        _suexpression_entrypoint_12(expression, 60.0f, 15.0f);
        _suexpression_entrypoint_17(expression, 0x3E8);
    }
}

void func_80801E80_chaliendad(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
void func_80801EB4_chaliendad(Actor *actor)
{
    AliendadUfoMem *data;

    data = actor_getAdditionalMem(actor, 0);
    data->unk8 = actor->rotation[1];
    if (func_80105494(actor)) {
        data->unk0 = 100.0f;
        data->unk4 = 100.0f;
        func_80105A9C(actor, 1200.0f);
        if (func_80801DD0_chaliendad() == 3) {
            actor_mark_delete(actor);
        }
    } else {
        data->unk4 = 100.0f;
        data->unk0 = 10.0f;
        ml_vec3f_copy(ALIENDAD2_DATA(actor)->unk10, actor->position);
        ml_vec3f_copy(ALIENDAD2_DATA(actor)->unk0, actor->position);
        ALIENDAD2_DATA(actor)->unk0[1] = 1000.0f;
        func_80101FDC(actor, 5);
        actor->unk58 = 6.0f;
    }
}

void func_80801F98_chaliendad(Actor *actor)
{
    func_80802218_chaliendad(actor);
    switch (actor->unk70_10) {
        case 3:
            break;
        case 2:
            func_80105834(actor);
            if (func_80105998(actor, 0.8f) != 0) {
                func_80102424(actor, 3);
                func_80801BD4_chaliendad(_subaddiefind_entrypoint_2(PROP_45A_ALIEN_DAD, 0));
            }
            break;
        case 4:
            func_80105834(actor);
            if (func_80105A5C(actor) != 0) {
                actor_mark_delete(actor);
            }
            break;
    }
    func_80802284_chaliendad(actor);
}

void func_80802058_chaliendad(Actor *actor)
{
    s32 timer_done;
    f32 blend;
    s32 takeoff_done;

    func_80802218_chaliendad(actor);
    switch (actor->unk70_10) {
        case 6:
            break;
        case 5:
            timer_done = timer_reachedZero(&actor->unk58);
            blend = func_800F12D4(actor->unk58, 0.0f, 6.0f, 1.0f, 0.0f);
            ml_vec3f_interpolate(actor->position, ALIENDAD2_DATA(actor)->unk10,
                          ALIENDAD2_DATA(actor)->unk0, blend);
            if (timer_done) {
                event_sendToActorsOfType(PROP_45A_ALIEN_DAD, EVENT_31_RETURNED, actor->unk6C_9);
                func_80102424(actor, 6);
            }
            break;
        case 7:
            takeoff_done = timer_reachedZero(&actor->unk58);
            ALIENDAD2_DATA(actor)->unkC += time_getDelta() * 300.0f;
            actor->position[1] += ALIENDAD2_DATA(actor)->unkC * time_getDelta();
            if (takeoff_done) {
                event_sendToActorsOfType(PROP_45A_ALIEN_DAD, EVENT_2C_REMOVE, 0);
                actor_mark_delete(actor);
            }
    }
    func_80802284_chaliendad(actor);
}

void func_80802188_chaliendad(Actor *actor, GraphicsBuffers *param_1)
{
    f32 rot[3];
    AliendadUfoMem *data;
    data = actor_getAdditionalMem(actor, 0);
    func_80101970(actor);
    ml_vec3f_assign_value(rot, actor->rotation[0], data->unk8, actor->rotation[2]);
    modelRender_setPreDrawCallback((void (*)(void *)) actor_predrawMethod, actor);
    func_800DE448(actor->position, rot, actor->scale, func_801018D8(actor),
                  func_8010347C(actor->unk0));
}

void func_80802218_chaliendad(Actor *actor)
{
    AliendadUfoMem *data;
    f32 dt;
    data = actor_getAdditionalMem(actor, 0);
    dt = time_getDelta();
    data->unk4 = func_800F15F8(data->unk4, data->unk0, dt * 15.0f);
    data->unk8 += data->unk4 * dt;
}

void func_80802284_chaliendad(Actor *alien)
{
    f32 pos[3];
    func_80103DFC(alien, pos);
    _subaddieaudioloop_entrypoint_4(alien, pos, alien->unk70_10 != 1, D_80802834_chaliendad);
}

void func_808022CC_chaliendad(Actor *actor)
{
    AliendadUfoMem *glow;

    glow = actor_getAdditionalMem(actor, 0);
    func_80102424(actor, 7);
    ALIENDAD2_DATA(actor)->unkC = 100.0f;
    actor->unk58 = 5.0f;
    glow->unk0 = 100.0f;
    glow->unk4 = 10.0f;
}

void func_80802330_chaliendad(Actor *actor)
{
    actor->unk58 = 0.85f;
}

void func_80802340_chaliendad(Actor *actor)
{
    s32 timer_done;

    _subaddieskeleton_entrypoint_2(actor->unk3C, 4, actor->position);

    switch (actor->unk70_10) {
        case 1:
            timer_done = timer_reachedZero(&actor->unk58);
            func_80102FDC(actor, func_800F12D4(actor->unk58, 0.0f, 0.85f, 0.2f, 0.08f));
            if (timer_done) {
                func_80102424(actor, 2);
                actor->unk58 = 2.5f;
            }
            break;
        case 2:
            ALIENDAD3_DATA(actor)->unkC += time_getDelta() * 800.0f;
            func_80102FDC(actor,
                          ml_cos_deg(ALIENDAD3_DATA(actor)->unkC) * 0.080000006f + 0.2f);
            if (timer_reachedZero(&actor->unk58)) {
                func_80102424(actor, 3);
                _subaddiefade_entrypoint_3(actor);
            }
        case 3:
            break;
    }
}
