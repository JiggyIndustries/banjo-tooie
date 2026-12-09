#include "ch/factory/workerdirty.h"
#include "su/baddielink.h"
#include "su/deflect.h"
#include "su/expression.h"

typedef struct {
    /* 0x00 */ BaddieLink unk0;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 pad11[3];
} FactoryWorkerdirtyMem;

extern void event_setFloat(f32);
s32 func_808009C0_chfactoryworkerdirty(void);
int func_80800A14_chfactoryworkerdirty(Actor *actor);
s32 func_80800A54_chfactoryworkerdirty(void);
int func_80800AB4_chfactoryworkerdirty(Actor *actor);
void func_80800B40_chfactoryworkerdirty(Actor *);
void func_80800C98_chfactoryworkerdirty(Actor *actor);
void func_80800700_chfactoryworkerdirty(Actor *actor);
void func_8080061C_chfactoryworkerdirty(Actor *actor);
void func_80800D48_chfactoryworkerdirty(Actor *actor);

void func_8080000C_chfactoryworkerdirty(Actor* arg0);
s32 func_808009E4_chfactoryworkerdirty(void);
void func_8080002C_chfactoryworkerdirty(Actor *actor);
void func_80800068_chfactoryworkerdirty(FactoryWorkerdirtyMem *clothing, s32 sub_cmd, s32 value);
void func_808000AC_chfactoryworkerdirty(Actor *actor, s32 new_state);
void func_8080025C_chfactoryworkerdirty(Actor *actor);
void func_8080036C_chfactoryworkerdirty(Actor *actor);
void chfactoryworkerdirty_update(Actor *actor);
void func_80800788_chfactoryworkerdirty(Actor *actor, s32 dialog_id, s32 param_2);
int func_80800828_chfactoryworkerdirty(Actor *actor, s32 dialog_id, s32 param_2);
void func_80800864_chfactoryworkerdirty(Actor *actor);
s32 chfactoryworkerdirty_eventHandler(Actor *actor, s32 msg, s32 payload);
void func_80800994_chfactoryworkerdirty(Actor *actor);
s32 func_80800A04_chfactoryworkerdirty(Actor *actor);
void func_80800AF8_chfactoryworkerdirty(Actor *);
void chfactoryworkerdirty_entrypoint_1(Unk80132ED0 *handle, s32 cmd);
void chfactoryworkerdirty_entrypoint_2(Unk80132ED0 *handle, f32 *param_1, f32 param_2);
void chfactoryworkerdirty_entrypoint_3(Unk80132ED0 *handle, f32 param_1);
void func_80800340_chfactoryworkerdirty(Actor* arg0);

ActorAnimation D_80800ED0_chfactoryworkerdirty[5] = {{0.0f, 0, 0}, {5.9f, ASSET_35D_ANIM_SKIVVY_IDLE, 1}, {1.9f, ASSET_123_ANIM_SKIVVY_UNDRESSED, 10}, {0.12f, ASSET_14B_ANIM_SKIVVY_NAKED_IDLE, 1}, {2.7f, ASSET_35E_ANIM_SKIVVY_WASHED_IDLE, 1}};
ActorData D_80800EF8_chfactoryworkerdirty = {MARKER_27E_SKIVVY, PROP_170_SKIVVY_DIRTY, ASSET_802_MODEL_SKIVVY_DIRTY, 1, D_80800ED0_chfactoryworkerdirty, chfactoryworkerdirty_update,
    func_80105834, actor_draw, 0x7D0, 0, 1.0f, 0, 0, {{16384, 288}}, func_80800340_chfactoryworkerdirty,
    NULL, 0x14, 0, func_8080025C_chfactoryworkerdirty, actor_new, {{-32768, 9234}},
    chfactoryworkerdirty_eventHandler, NULL};
s16 D_80800F40_chfactoryworkerdirty[32] = {
    29, ASSET_9EA_SPRITE_DARK_ORANGE_SPARKLE, 21, 51, 128, 11, 50, 60, 120, 0, 44, -40, 80, -40, 40, 120, 40, 39, 0, 200, 0, 250,
    36, 35, 35, 37, 10, 10, 43, 76, 76, 0
};
s16 D_80800F80_chfactoryworkerdirty[8] = {19, SFX_4A2_SHWOOP, 22, 28000, 10, 384, 0, 0};
s16 D_80800F90_chfactoryworkerdirty[8] = {19, SFX_5CA_UNKNOWN, 22, 22000, 13, 217, 243, 0};
s16 D_80800FA0_chfactoryworkerdirty[8] = {19, SFX_55E_UNKNOWN, 13, 332, 332, 22, 18000, 0};
s16 D_80800FB0_chfactoryworkerdirty[8] = {19, SFX_4E4_UNKNOWN, 22, 22000, 13, 345, 358, 0};
s16 D_80800FC0_chfactoryworkerdirty[8] = {19, SFX_4E5_UNKNOWN, 22, 22000, 13, 345, 358, 0};
subaddiedialog_UnkStruct0 D_80800FD0_chfactoryworkerdirty= {0, 0xE6, ASSET_134C_DIALOG_SKIVVY_MEET_AS_WASHING_MACHINE, ASSET_134D_DIALOG_SKIVVY_REPEAT_AS_WASHING_MACHINE, 0x40, 0, 0, ZOOMBOX_SPRITE_8F_SKIVVY, 0, 6, 0x47, 0x32, 0};
subaddiedialog_UnkStruct0 D_80800FEC_chfactoryworkerdirty = {FLAG_42C_DIALOG_GI_SKIVVY, 230, ASSET_134A_DIALOG_SKIVVY_FIRST_MEET, ASSET_134B_DIALOG_SKIVVY_REPEAT, 0xFFFFFFFF, 0, 0, ZOOMBOX_SPRITE_8F_SKIVVY, 0, 6, 7, 50, 0};
subaddiedialog_UnkStruct0 D_80801008_chfactoryworkerdirty = {0, 0xE6, 0, ASSET_1351_DIALOG_SKIVVY_WASHED_REPEAT, 0x40, ASSET_1351_DIALOG_SKIVVY_WASHED_REPEAT, 0, ZOOMBOX_SPRITE_8E_SKIVVY_WASHED, 0, 6, 0x47, 0x32, 0};
// A field of D_80801008_chfactoryworkerdirty that the match needs as a linker symbol (undefined_syms.us.txt).
#ifdef NON_MATCHING
#define D_8080100C_chfactoryworkerdirty (D_80801008_chfactoryworkerdirty.unk4)
#else
extern u16 D_8080100C_chfactoryworkerdirty;
#endif
f32 D_80801024_chfactoryworkerdirty[4] = {1.8e+02f, 1e+02f, 1e+02f, 3e+01f};
f32 D_80801034_chfactoryworkerdirty[7] = {1.5e+02f, 1e+02f, 1e+02f, 3e+01f, 0.0f, 0.0f, 0.0f};

ActorData* chfactoryworkerdirty_entrypoint_0(void)
{
    return &D_80800EF8_chfactoryworkerdirty;
}
void func_8080000C_chfactoryworkerdirty(Actor* arg0)
{
    actor_queueSpawnCall(arg0,1);
}

void func_8080002C_chfactoryworkerdirty(Actor *actor)
{
    FactoryWorkerdirtyMem *state = actor_getAdditionalMem(actor, 0);
    event_sendToActorByMarker(state->unk0.marker, EVENT_2C_REMOVE, 0);
    state->unk0.marker = NULL;
}

// Sends message 0x21 to the linked clothing actor, if any.
void func_80800068_chfactoryworkerdirty(FactoryWorkerdirtyMem *clothing, s32 sub_cmd, s32 value)
{
    s16 packed[2];

    if (clothing->unk0.marker != NULL) {
        packed[0] = sub_cmd;
        packed[1] = value;
        event_sendToActorByMarker(clothing->unk0.marker, EVENT_21_UNKNOWN, *(s32 *) packed);
    }
}

void func_808000AC_chfactoryworkerdirty(Actor *actor, s32 new_state)
{
    FactoryWorkerdirtyMem *state;
    state = actor_getAdditionalMem(actor, 0);
    switch (new_state) {
        case 3:
            func_8080000C_chfactoryworkerdirty(actor);
            func_801032B0(actor, ASSET_83B_MODEL_SKIVVY_NAKED, actor->unk0->unk16);
            func_80102424(actor, 2);
            _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                             D_80800F80_chfactoryworkerdirty);
            break;
        case 4:
            func_80800068_chfactoryworkerdirty(state, 1, 1);
            break;
        case 5:
            func_80800068_chfactoryworkerdirty(state, 1, 2);
            break;
        case 6:
            func_80800068_chfactoryworkerdirty(state, 1, 3);
            break;
        case 7:
        case 8:
            func_80102424(actor, 4);
            func_801032B0(actor, ASSET_803_MODEL_SKIVVY_CLEAN, actor->unk0->unk16);
            switch (state->unk10) {
                case 6:
                    func_8080002C_chfactoryworkerdirty(actor);
                    state->unk8 = 8.0f;
                    state->unkC = 0.0f;
                    func_80800AF8_chfactoryworkerdirty(actor);
                    actor->unk74_30 = 0;
                    break;
                case 1:
                    if (_glcutDll_entrypoint_20()) {
                        state->unk8 = 8.0f;
                        state->unkC = 0.0f;
                    } else {
                        state->unk8 = 0.0f;
                    }
                    actor->unk74_30 = 1;
                    func_801032B0(actor, ASSET_803_MODEL_SKIVVY_CLEAN, actor->unk0->unk16);
            }
    }
    state->unk10 = new_state;
}

void func_8080025C_chfactoryworkerdirty(Actor *actor)
{
    FactoryWorkerdirtyMem *state;
    f32 pos[3];
    state = actor_getAdditionalMem(actor, 0);
    state->unk10 = 1;
    state->unk0.marker = NULL;
    if (func_808009E4_chfactoryworkerdirty() && func_80800A14_chfactoryworkerdirty(actor) &&
        _glcutDll_entrypoint_20() == 0 && collectable_isCollected(JIGGY_36_GI_LAUNDRY, TYPE_1_JIGGY) == 0) {
        ml_vec3f_getVecFromYaw(pos, actor->rotation[1], 100.0f);
        ml_vec3f_add(pos, actor->position);
        collectable_spawnItem(JIGGY_36_GI_LAUNDRY, TYPE_1_JIGGY, pos, 3, 0);
    }
    if (_glcutDll_entrypoint_20()) {
        func_808000AC_chfactoryworkerdirty(actor, 8);
    } else {
        if (func_80800AB4_chfactoryworkerdirty(actor)) {
            func_808000AC_chfactoryworkerdirty(actor, 7);
        }
    }
    actor->unk54 = actor->rotation[1];
}

void func_80800340_chfactoryworkerdirty(Actor* arg0)
{
    actor_getAdditionalMem(arg0,0);
    func_80800DB4_chfactoryworkerdirty(arg0);
}

void func_8080036C_chfactoryworkerdirty(Actor *actor)
{
    _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80800F90_chfactoryworkerdirty);
}

// func_80800394_chfactoryworkerdirty
void chfactoryworkerdirty_update(Actor *actor)
{
    FactoryWorkerdirtyMem *state;
    s32 whole_steps;
    f32 **pos_ref;
    f32 *pos;

    state = actor_getAdditionalMem(actor, 0);
    func_80800C98_chfactoryworkerdirty(actor);
    if (actor->unk70_10 == 2) {
        _subaddieaudioquick_entrypoint_3(actor, actor->position,
                                         D_80800FA0_chfactoryworkerdirty, 0.5f);
        if (func_80101DDC(actor) != 0) {
            func_80102424(actor, 3);
        }
    }
    switch (state->unk10) {
        case 1:
            pos = actor->position;
            if (gcdialog_hasCurrentTextId() == 0) {
                if (func_80101E14(actor, 0.13f) != 0 || func_80101E14(actor, 0.215f) != 0 ||
                    func_80101E14(actor, 0.27f) != 0 || func_80101E14(actor, 0.34f) != 0) {
                    func_8080036C_chfactoryworkerdirty(actor);
                }
                _subaddieaudioquick_entrypoint_3(actor, pos, D_80800FB0_chfactoryworkerdirty,
                                                 0.4f);
            }
            _sudeflect_entrypoint_1(pos, 120.0f, 0.0f, 70.0f, 0xA);
            func_8080061C_chfactoryworkerdirty(actor);
            return;

        case 2:
            _sudeflect_entrypoint_1(actor->position, 120.0f, 0.0f, 70.0f, 0xA);
            return;

        case 3:
            func_808000AC_chfactoryworkerdirty(actor, 4);
            return;

        case 7:
        case 8:
            pos = actor->position;
            // Matching: extra pointer to pos needed for the match.
            pos_ref = &pos;
            if (gcdialog_hasCurrentTextId() == 0 && func_80101E14(actor, 0.46f) != 0) {
                _subaddieaudioquick_entrypoint_2(actor, *pos_ref,
                                                 D_80800FC0_chfactoryworkerdirty);
            }
            if (state->unk8 > 0) {
                state->unkC += ml_map_f(state->unk8, 0, 8.0f, 0, 5.0f);
                whole_steps = (s32) state->unkC;
                func_800BBCB8(*pos_ref, 0, 1.0f, whole_steps, D_80800F40_chfactoryworkerdirty);
                state->unkC = state->unkC - (f32) whole_steps;
                timer_reachedZero(&state->unk8);
            }
            _sudeflect_entrypoint_1(*pos_ref, 120.0f, 0.0f, 70.0f, 0xA);
            func_80800994_chfactoryworkerdirty(actor);
            func_80800700_chfactoryworkerdirty(actor);
    }
}

void func_8080061C_chfactoryworkerdirty(Actor *actor)
{
    subaddiedialog_UnkStruct0 *dialog;

    if (activePlayer_includedInTransformMask(0x40) != 0) {
        dialog = &D_80800FD0_chfactoryworkerdirty;
        if (func_808009C0_chfactoryworkerdirty() != 0) {
            dialog->unk4 = dialog->unk6;
        }
        actor->unk74_30 = 0;
    } else {
        dialog = &D_80800FEC_chfactoryworkerdirty;
    }
    switch (_subaddiedialog_entrypoint_7(actor, actor->position, dialog)) {
        case 0x134C:
            func_80090734(1, actor->position);
            func_808000AC_chfactoryworkerdirty(actor, 2);
            return;
        case 0x134D:
            func_80090734(1, actor->position);
            func_808000AC_chfactoryworkerdirty(actor, 2);
            return;
        default:
            func_80090734(1, actor->position);
        case 0x0:
            return;
    }
}

void func_80800700_chfactoryworkerdirty(Actor *actor)
{
    if (func_808009E4_chfactoryworkerdirty())
        D_8080100C_chfactoryworkerdirty = 0x1350;
    else if (func_80800A54_chfactoryworkerdirty() == 1)
        D_8080100C_chfactoryworkerdirty = 0x134F;
    else
        D_8080100C_chfactoryworkerdirty = 0x134E;
    if (_subaddiedialog_entrypoint_7(actor, actor->position, &D_80801008_chfactoryworkerdirty)) {
        func_80090734(1, actor->position);
    }
}

void func_80800788_chfactoryworkerdirty(Actor *actor, s32 dialog_id, s32 param_2)
{
    switch (dialog_id) {
        // Matching: stray empty statement after the case label.
        case ASSET_134C_DIALOG_SKIVVY_MEET_AS_WASHING_MACHINE:;
        case ASSET_134D_DIALOG_SKIVVY_REPEAT_AS_WASHING_MACHINE:
            func_80090708(0);
            func_800904F4(0x65, actor->unk0);
            return;
        case ASSET_1350_DIALOG_SKIVVY_WASHED_COMPLETE:
            func_80800B40_chfactoryworkerdirty(actor);
            func_80090708(0);
            collectable_spawnItem(JIGGY_36_GI_LAUNDRY, TYPE_1_JIGGY, actor->position, 0, 0);
            return;
        default:
            func_80090708(0);
    }
}

int func_80800828_chfactoryworkerdirty(Actor *actor, s32 dialog_id, s32 param_2)
{
    if (dialog_id == ASSET_134E_DIALOG_SKIVVY_WASHED) {
        return func_80800A54_chfactoryworkerdirty();
    }
    return 0;
}

void func_80800864_chfactoryworkerdirty(Actor *actor)
{
    FactoryWorkerdirtyMem *state;
    state = actor_getAdditionalMem(actor, 0);
    _subaddielink_entrypoint_1(&state->unk0, spawn_child_actor(PROP_239_SKIVVY_WEAR, &actor)->unk0);
}

// Actor message handler.
// func_808008A4_chfactoryworkerdirty
s32 chfactoryworkerdirty_eventHandler(Actor *actor, s32 msg, s32 payload)
{
    switch (msg) {
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80800864_chfactoryworkerdirty(actor);
            return 0;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            if (func_801022E4(actor) == 0x35E) {
                _gcdialogcamera_entrypoint_3(D_80801024_chfactoryworkerdirty, actor->scale);
            } else {
                _gcdialogcamera_entrypoint_3(D_80801034_chfactoryworkerdirty, actor->scale);
            }
            return 1;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800788_chfactoryworkerdirty(actor, ((s16 *) &payload)[0], ((s16 *) &payload)[1]);
            return 1;
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            return func_80800828_chfactoryworkerdirty(actor, ((s16 *) &payload)[0],
                                                      ((s16 *) &payload)[1]);
        case EVENT_29_MODEL_LOADED:
            func_80800D48_chfactoryworkerdirty(actor);
            return 1;
        case EVENT_2A_MODEL_UNLOADED:
            func_80800DB4_chfactoryworkerdirty(actor);
            return 1;
    }
    return 0;
}

void func_80800994_chfactoryworkerdirty(Actor *actor)
{
    func_80102BF8(actor, 0.3f, 3.0f, 300.0f);
}

s32 func_808009C0_chfactoryworkerdirty(void)
{
    return flag_getMultipleValue(FLAG_42D_GI_SKIVVY_WASHED_OUTSIDE, 6);
}

s32 func_808009E4_chfactoryworkerdirty(void)
{
    return flag_getValue(FLAG_433_GI_SKIVVY_ALL_WASHED);
}

s32 func_80800A04_chfactoryworkerdirty(Actor *actor)
{
    return actor->unk74_7 - 0x32;
}

int func_80800A14_chfactoryworkerdirty(Actor *actor)
{
    s32 washed_count;
    s32 is_next;
    washed_count = flag_getMultipleValue(FLAG_42D_GI_SKIVVY_WASHED_OUTSIDE, 6);
    is_next = func_80800A04_chfactoryworkerdirty(actor) + 1 == washed_count;
    return is_next;
}

// Counts the skivvies that are not washed yet.
s32 func_80800A54_chfactoryworkerdirty(void)
{
    s32 i;
    s32 unwashed_count;
    s32 is_unwashed;

    unwashed_count = 0;
    for (i = 0; i < 6; i++) {
        if (flag_getValue(i + FLAG_42D_GI_SKIVVY_WASHED_OUTSIDE) == 0) {
            is_unwashed = 1;
        } else {
            is_unwashed = 0;
        }
        unwashed_count += is_unwashed;
    }
    return unwashed_count;
}

int func_80800AB4_chfactoryworkerdirty(Actor *actor)
{
    return func_808009E4_chfactoryworkerdirty() != 0 ||
           flag_getValue(func_80800A04_chfactoryworkerdirty(actor) + FLAG_42D_GI_SKIVVY_WASHED_OUTSIDE) != 0;
}

void func_80800AF8_chfactoryworkerdirty(Actor *actor)
{
    s32 index;
    index = func_80800A04_chfactoryworkerdirty(actor);
    flag_setValueTrue(index + FLAG_42D_GI_SKIVVY_WASHED_OUTSIDE);

    if (flag_getMultipleValue(FLAG_42D_GI_SKIVVY_WASHED_OUTSIDE, 6) == 0x3F) {
        flag_setValueTrue(FLAG_433_GI_SKIVVY_ALL_WASHED);
    }
}

void func_80800B40_chfactoryworkerdirty(Actor *actor)
{
    s32 index = func_80800A04_chfactoryworkerdirty(actor);
    flag_setMultipleValue(FLAG_42D_GI_SKIVVY_WASHED_OUTSIDE, index + 1, 6);
}

void chfactoryworkerdirty_entrypoint_1(Unk80132ED0 *handle, s32 cmd)
{
    Actor *actor;

    actor = actorList_getFromMarker(handle);

    switch (cmd) {
        case 1:
            func_808000AC_chfactoryworkerdirty(actor, 3);
            return;
        case 2:
            func_808000AC_chfactoryworkerdirty(actor, 5);
            return;
        case 3:
            func_808000AC_chfactoryworkerdirty(actor, 6);
            return;
        case 4:
            func_808000AC_chfactoryworkerdirty(actor, 7);
    }
}

void chfactoryworkerdirty_entrypoint_2(Unk80132ED0 *handle, f32 *param_1, f32 param_2)
{
    Actor *actor = actorList_getFromMarker(handle);
    FactoryWorkerdirtyMem *state = actor_getAdditionalMem(actor, 0);
    event_setVec3(param_1);
    event_setFloat(param_2);
    func_80800068_chfactoryworkerdirty(state, 3, 0);
}

void chfactoryworkerdirty_entrypoint_3(Unk80132ED0 *handle, f32 param_1)
{
    Actor *actor = actorList_getFromMarker(handle);
    FactoryWorkerdirtyMem *state = actor_getAdditionalMem(actor, 0);
    event_setFloat(param_1);
    func_80800068_chfactoryworkerdirty(state, 2, 0);

}

void func_80800C98_chfactoryworkerdirty(Actor *actor)
{
    if (actor_getAdditionalMem(actor, 1) != 0) {
        if (func_801022E4(actor) == 0x35D) {
            if (func_80102320(actor, 0.4f, 0.75f) != 0) {
                _suexpression_entrypoint_18(actor_getAdditionalMem(actor, 1), 1);
            }
        } else {
            _suexpression_entrypoint_18(actor_getAdditionalMem(actor, 1), 1);
        }
        _suexpression_entrypoint_10(actor_getAdditionalMem(actor, 1), actor->unk0, 0);
    }

}

void func_80800D48_chfactoryworkerdirty(Actor *actor)
{
    if (!actor_getAdditionalMem(actor, 1)) {
        _suexpression_entrypoint_7(actor, 1, 0x8F);
        _suexpression_entrypoint_12(actor_getAdditionalMem(actor, 1), 60.0f, 15.0f);
        _suexpression_entrypoint_17(actor_getAdditionalMem(actor, 1), 0x4B0);
    }

}

void func_80800DB4_chfactoryworkerdirty(Actor *actor)
{
    if (actor_getAdditionalMem(actor, 1)) {
        _suexpression_entrypoint_8(actor, 1);
    }

}
