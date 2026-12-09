#include "ch/boggy/boy.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} BoggyBoyData_;

#define BOGGYBOY_DATA(a) ((BoggyBoyData_ *) (a)->actorData)

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} BoggyBoyData;

typedef struct {
    /* 0x00 */ s16 unk0[3];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ RouteResult unk8;
    /* 0x14 */ s16 unk14;
    /* 0x14 */ u32 unk14_15 : 1;
    /* 0x14 */ u32 unk14_14 : 1;
    /* 0x14 */ u32 unk14_13 : 1;
    /* 0x14 */ u32 pad14_0 : 13;
    /* 0x18 */ SuBaddieFx unk18;
    /* 0x20 */ f32 unk20;
} BoggyBoyMem;

#define BOGGY_BOY_DATA(a) ((BoggyBoyData*)((a)->actorData))

void func_808006C4_chboggyboy(Actor* arg0, s32 arg1, s32 arg2);
void func_8080082C_chboggyboy(Actor* arg0);
void func_80800978_chboggyboy(Actor* arg0, s32 arg1);
void func_808009F4_chboggyboy(Actor* arg0);
void func_80800A64_chboggyboy(Actor* arg0);
void func_80800AD0_chboggyboy(Actor* arg0);

void chboggyboy_update(Actor *actor);
void func_8080086C_chboggyboy(Actor* arg0);
void func_808007F4_chboggyboy(Actor* arg0);
void func_8080000C_chboggyboy(Actor* arg0);
s32 chboggyboy_eventHandler(Actor* arg0, s32 msg, s32 arg2);

subaddiedialog_UnkStruct1 D_80800C00_chboggyboy[3] = {{0x601, ASSET_1088_DIALOG_MOGGY_WW_MEET, 1, 0}, {0x601, ASSET_1089_DIALOG_MOGGY_WW_REPEAT, 2, 0}, {0xFFFEDFFF, ASSET_1222_DIALOG_BOGGY_KIDS_WW_REFUSE_TRANSFORMATION, 3, 0}};
s16 D_80800C18_chboggyboy[6] = {19, SFX_524_BOGGY_KID_CRYING, 10, 204, 0, 0};
s16 D_80800C24_chboggyboy[6] = {19, SFX_525_BOGGY_KID_HAPPY, 13, 243, 268, 0};
ActorAnimation D_80800C30_chboggyboy[17] = {
    {0.0f, 0, 0},
    {4.3f, ASSET_242_ANIM_MOGGY_IDLE, 1},
    {0.65f, ASSET_243_ANIM_MOGGY_WALK, 1},
    {0.65f, ASSET_243_ANIM_MOGGY_WALK, 1},
    {4.3f, ASSET_242_ANIM_MOGGY_IDLE, 1},
    {0.65f, ASSET_243_ANIM_MOGGY_WALK, 1},
    {0.65f, ASSET_243_ANIM_MOGGY_WALK, 1},
    {0.65f, ASSET_243_ANIM_MOGGY_WALK, 1},
    {4.3f, ASSET_242_ANIM_MOGGY_IDLE, 1},
    {4.3f, ASSET_242_ANIM_MOGGY_IDLE, 1},
    {4.3f, ASSET_242_ANIM_MOGGY_IDLE, 1},
    {4.3f, ASSET_242_ANIM_MOGGY_IDLE, 1},
    {4.3f, ASSET_242_ANIM_MOGGY_IDLE, 1},
    {4.3f, ASSET_242_ANIM_MOGGY_IDLE, 1},
    {0.8f, ASSET_B7_ANIM_BSMUM_OW, 2},
    {4.3f, ASSET_242_ANIM_MOGGY_IDLE, 1},
    {0.0f, 0, 0},
};
ActorData D_80800CB8_chboggyboy = {MARKER_192_MOGGY, PROP_140_MOGGY, ASSET_759_MODEL_MOGGY, 1, D_80800C30_chboggyboy, chboggyboy_update, func_8080086C_chboggyboy,
    actor_draw, 0x9C4, 0, 1.0f, FLAG_08C_WW_MOGGY_RETURNED, 0, {{16388, 288}}, func_808007F4_chboggyboy,
    func_80108ED0, 0x24, 0, func_8080000C_chboggyboy, actor_new, {{-32752, 20500}},
    chboggyboy_eventHandler, NULL};
subaddiedialog_UnkStruct2 D_80800D00_chboggyboy = {FLAG_0B8_DIALOG_WW_MOGGY, 0, 0x190, ZOOMBOX_SPRITE_3B_MOGGY, 0, 0xE, 0, 0, 4};
f32 D_80800D10_chboggyboy[4] = {1.6e+02f, 1.4e+02f, 1.4e+02f, 7e+01f};
s16 D_80800D20_chboggyboy[8] = {19, SFX_4A4_UNKNOWN, 10, 320, 0, 0, 0, 0};

ActorData* chboggyboy_entrypoint_0(void)
{
    return &D_80800CB8_chboggyboy;
}
void func_8080000C_chboggyboy(Actor* arg0)
{
    BoggyBoyMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (!_chboggykids_entrypoint_0(arg0)) {
        actor_mark_delete(arg0);
        return;
    }
    BOGGY_BOY_DATA(arg0)->unkC = 300.0f;
    if (!flag_getValue(FLAG_0B8_DIALOG_WW_MOGGY)) {
        actor_disableCollision(arg0);
    } else {
        mem->unk14_14 = TRUE;
    }
    _subaddieDll_entrypoint_1(arg0);
    _subaddierouteDll_entrypoint_3(arg0, &mem->unk8, arg0->position);
    mem->unk14 = 0;
    func_8080082C_chboggyboy(arg0);
}

// Per-frame behaviour: follows the spline path and reacts to the player.
// func_808000B8_chboggyboy
void chboggyboy_update(Actor *actor)
{

    BoggyBoyMem *state;
    s32 timer_done;
    f32 target[3];
    f32 goal[3];
    ExpressionState *expression;

    state = actor_getAdditionalMem(actor, 0);
    timer_done = timer_reachedZero_dupe(&actor->unk58);

    expression = actor_getAdditionalMem(actor, 1);
    if (expression != NULL) {
        expression = actor_getAdditionalMem(actor, 1);
        _suexpression_entrypoint_10(expression, actor->unk0, 0);
    }

    switch (actor->unk70_10) {
        case 1:
            if (!_subaddiedialog_entrypoint_8(actor, actor->position, &D_80800D00_chboggyboy,
                                              D_80800C00_chboggyboy, 3) &&
                flag_getValue(D_80800D00_chboggyboy.DialogFlag) && timer_done) {
                func_80102924(actor,
                              actor->rotation[1] + rand_fBounded(90.0f, 270.0f));

                func_80102424(actor, 3);
                state->unk14 = 0;
            }
            break;

        case 4:
            func_8010CE70(actor, 10, -1);
            break;

        case 3:
            func_80102BF8(actor, 0.2f, 60.0f, 180.0f);

            if (func_80102CF4(actor, 15.0f)) {
                actor->unk58 = rand_fBounded(8.0f, 12.0f);

                func_80102424(actor, 2);
            }

            _subaddiedialog_entrypoint_8(actor, actor->position, &D_80800D00_chboggyboy,
                                         D_80800C00_chboggyboy, 3);
            break;

        case 2:
            func_80105230(actor, 0);

            if (!_subaddiedialog_entrypoint_8(actor, actor->position, &D_80800D00_chboggyboy,
                                              D_80800C00_chboggyboy, 3)) {
                _subaddierouteDll_entrypoint_6(actor, &state->unk8, state->unk14, 7,
                                               0.7f, 8, 12);

                if (_subaddierouteDll_entrypoint_4(actor)) {
                    _subaddierouteDll_entrypoint_7(
                        actor, &state->unk8, actor->rotation[1],
                        actor->unk54, 200.0f, 0x4000);

                    state->unk14 = state->unk8.flags;
                }

                func_80102BF8(actor, 0.2f, 30.0f, 180.0f);

                if (func_8010B990(actor, 0x1305) & 4) {
                    func_80102924(actor, actor->rotation[1] + 180.0f);

                    func_80102424(actor, 3);
                    state->unk14 = 0;
                } else if (timer_done) {
                    func_80102424(actor, 1);
                    actor->unk58 = rand_fBounded(4.0f, 6.0f);
                }
            }
            break;

        case 5: {
            ml_vec3s_to_vec3f(target, state->unk0);

            if (func_801028C4(actor, target, 0.2f, 30.0f, 180.0f) < 40.0f) {
                func_80102424(actor, 6);
            }
        } break;

        case 6: {
            ml_vec3s_to_vec3f(goal, state->unk0);

            actor->unk54 = func_80102D78(actor, goal);

            func_80102BF8(actor, 0.2f, 30.0f, 180.0f);

            func_8010B990(actor, 0x1005);

            if (ml_vec3f_within_horizontal_distance(actor->position, 100.0f, goal)) {
                func_801058C4(actor, state->unk6, BOGGYBOY_DATA(actor)->unkC,
                              1);

                func_80105BAC(actor);
                func_80102424(actor, 7);
            }
        } break;

        case 14:
            _subaddiefx_entrypoint_0(actor, -1, &state->unk18);

            if (func_80101DDC(actor)) {
                _subaddiefx_entrypoint_1(actor, &state->unk18);

                func_80102424(actor, 4);
            }
    }

    if (state->unk14_14) {
        if (func_801022E4(actor) == 0x243) {
            if (timer_reachedZeroRepeating(&state->unk20, 3.0f)) {
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_80800C24_chboggyboy);
            }
        }
    } else if (state->unk14_15) {
        if (timer_reachedZeroRepeating(&state->unk20, 2.5f)) {
            _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80800C18_chboggyboy);
        }
    }

    _sudeflect_entrypoint_0(actor->position, 100.0f, 50.0f, 10);
}

// func_80800570_chboggyboy
s32 chboggyboy_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    s32 pad;

    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_808006C4_chboggyboy(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case EVENT_40_ACTOR_KILLED:
            func_80800978_chboggyboy(arg0, *(s32*)&arg2);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            _subaddierouteDll_entrypoint_1(arg0);
            break;

        case EVENT_29_MODEL_LOADED:
            func_80800A64_chboggyboy(arg0);
            break;

        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_80800D10_chboggyboy, arg0->scale);
            break;

        case EVENT_2D_ITEM_RECEIVED:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800D20_chboggyboy);
            timed_playSfxAtPosition(1.0f, SFX_525_BOGGY_KID_HAPPY, 1.05f, 0x55F0, arg0->position, 200.0f, 3000.0f);
            break;

        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            return 3 - flag_countTrue(FLAG_08C_WW_MOGGY_RETURNED, 3);

        case EVENT_2A_MODEL_UNLOADED:
            func_80800AD0_chboggyboy(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808006C4_chboggyboy(Actor* arg0, s32 arg1, s32 arg2)
{
    BoggyBoyMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case ASSET_108A_DIALOG_MOGGY_WW_HIT:
            flag_setValueTrue(FLAG_08C_WW_MOGGY_RETURNED);
            event_sendToActorsOfType(PROP_13F_MRS_BOGGY, EVENT_23_UNKNOWN, 0);
            func_80102424(arg0, 5);
            _subaddieDll_entrypoint_4(arg0, 1);
            func_808009F4_chboggyboy(arg0);
            break;

        case ASSET_1098_DIALOG_MRS_BOGGY_WW_KID_RETURNED:
        case ASSET_1099_DIALOG_MRS_BOGGY_WW_LAST_KID_RETURNED:
            mem->unk14_13 = FALSE;
            break;

        default:
            switch (_subaddiedialog_entrypoint_9(arg0, arg1, D_80800C00_chboggyboy, 3)) {
                case 1:
                    actor_enableCollision(arg0);
                    mem->unk14_14 = TRUE;
                case 2:
                    func_80102924(arg0, arg0->rotation[1] + 180.0f);
                    func_80102424(arg0, 3);
                    mem->unk14 = 0;
                    break;

                default:
                    func_80102424(arg0, 1);
                    break;
            }
            break;
    }
}

void func_808007F4_chboggyboy(Actor* arg0)
{
    _subaddiefx_entrypoint_1(arg0, &((BoggyBoyMem*)actor_getAdditionalMem(arg0, 0))->unk18);
    func_80800AD0_chboggyboy(arg0);
}

void func_8080082C_chboggyboy(Actor* arg0)
{
    BoggyBoyMem* mem;
    f32 pos[3];

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk6 = _glsplinefind_entrypoint_0(PROP_3A1_LEAVE_PATH_START, pos);
    ml_vec3f_to_vec3s(mem->unk0, pos);
}

void func_8080086C_chboggyboy(Actor* arg0)
{
    BoggyBoyMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk14_15 && timer_reachedZeroRepeating(&mem->unk20, 1.6f)) {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800C18_chboggyboy);
    }
    if (arg0->unk70_10 == 0x10) {
        if (!mem->unk14_13) {
            actor_mark_delete(arg0);
        }
    } else {
        func_80105834(arg0);
        _sudeflect_entrypoint_0(arg0->position, 100.0f, 50.0f, 0xA);
        func_80105230(arg0, NULL);
        if (func_80105A5C(arg0)) {
            if (mem->unk14_13) {
                func_80102424(arg0, 0x10);
                arg0->unk64_16 = FALSE;
            } else {
                actor_mark_delete(arg0);
            }
        }
    }
}

void func_80800978_chboggyboy(Actor* arg0, s32 arg1)
{
    BoggyBoyMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_108A_DIALOG_MOGGY_WW_HIT, 0xE, arg0->position, ZOOMBOX_SPRITE_3B_MOGGY);
    func_80102424(arg0, 0xE);
    actor_disableCollision(arg0);
    mem->unk14_15 = TRUE;
    mem->unk14_14 = FALSE;
}

void func_808009F4_chboggyboy(Actor* arg0)
{
    _subaddiedialog_entrypoint_11(arg0->unk0, (flag_countTrue(FLAG_08C_WW_MOGGY_RETURNED, 3) == 3) ? ASSET_1099_DIALOG_MRS_BOGGY_WW_LAST_KID_RETURNED : ASSET_1098_DIALOG_MRS_BOGGY_WW_KID_RETURNED, 0xF, arg0->position, ZOOMBOX_SPRITE_3B_MOGGY);
    ((BoggyBoyMem*)actor_getAdditionalMem(arg0, 0))->unk14_13 = TRUE;
}

void func_80800A64_chboggyboy(Actor* arg0)
{
    if (!actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_7(arg0, 1, 0x3B);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 20.0f);
        _suexpression_entrypoint_17(actor_getAdditionalMem(arg0, 1), 1000);
    }
}

void func_80800AD0_chboggyboy(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 1) != 0) {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
