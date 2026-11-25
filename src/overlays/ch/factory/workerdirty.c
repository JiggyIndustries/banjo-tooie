#include "ch/factory/workerdirty.h"
#include "su/baddielink.h"
#include "su/deflect.h"
#include "su/expression.h"

typedef struct {
    /* 0x00 */ s32 *unk0;
    /* 0x04 */ u8 pad4[4];
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 pad11[3];
} FactoryWorkerdirtyMem;

extern u16 D_80800FD6_chfactoryworkerdirty;
extern void func_8010105C(f32);
typedef union DirtyWorkerEvent {
    u32 local_0;
    s16 local_1[2];
} DirtyWorkerEvent;
s32 func_808009C0_chfactoryworkerdirty();
int func_80800A14_chfactoryworkerdirty();
s32 func_80800A54_chfactoryworkerdirty();
int func_80800AB4_chfactoryworkerdirty();
s32 func_80800B40_chfactoryworkerdirty();
void func_80800C98_chfactoryworkerdirty();
void func_80800700_chfactoryworkerdirty();
void func_8080061C_chfactoryworkerdirty();
s32 func_80800D48_chfactoryworkerdirty();

void func_8080000C_chfactoryworkerdirty(Actor* arg0);
s32 func_808009E4_chfactoryworkerdirty();
void func_8080002C_chfactoryworkerdirty(Actor *actor);
void func_80800068_chfactoryworkerdirty(FactoryWorkerdirtyMem *clothing, s32 sub_cmd, s32 value);
void func_808000AC_chfactoryworkerdirty();
void func_8080025C_chfactoryworkerdirty();
void func_8080036C_chfactoryworkerdirty(Actor *actor);
void func_80800394_chfactoryworkerdirty(Actor *actor);
void func_80800788_chfactoryworkerdirty(Actor *actor, s32 dialog_id, s32 param_2);
int func_80800828_chfactoryworkerdirty(Actor *actor, s32 dialog_id, s32 param_2);
void func_80800864_chfactoryworkerdirty(Actor *actor);
s32 func_808008A4_chfactoryworkerdirty(Actor *actor, s32 msg, DirtyWorkerEvent payload);
int func_80800994_chfactoryworkerdirty(Actor *actor);
s32 func_80800A04_chfactoryworkerdirty();
int func_80800AF8_chfactoryworkerdirty();
void chfactoryworkerdirty_entrypoint_1(s32 handle, s32 cmd);
void chfactoryworkerdirty_entrypoint_2(Unk80132ED0 *handle, f32 *param_1, f32 param_2);
void chfactoryworkerdirty_entrypoint_3(Unk80132ED0 *handle, f32 param_1);
void func_80800340_chfactoryworkerdirty(Actor* arg0);
s32 ml_vec3f_getVecFromYaw_raw();

// TU-NOTE: the .data of this overlay is defined here in C; tables holding function pointers must be
// in the same unit, otherwise IDO's assembler schedules those functions differently.
// D_80800FD6_chfactoryworkerdirty is a label inside D_80800FD4_chfactoryworkerdirty, defined in
// undefined_syms.us.txt. The extern views of D_80800EF8, D_80800F90, D_80800FD4, D_80800FEC and
// D_8080100C are arrays (address-neutral).
ActorAnimation D_80800ED0_chfactoryworkerdirty[5] = {{0.0f, 0, 0}, {5.9f, 861, 1}, {1.9f, 291, 10}, {0.12f, 331, 1}, {2.7f, 862, 1}};
ActorData D_80800EF8_chfactoryworkerdirty = {638, 368, 0x802, 1, D_80800ED0_chfactoryworkerdirty, func_80800394_chfactoryworkerdirty,
    func_80105834, func_80101870, 0x7D0, 0, 1.0f, 0, 0, {{16384, 288}}, func_80800340_chfactoryworkerdirty,
    NULL, 0x14, 0, func_8080025C_chfactoryworkerdirty, func_80107C2C, {{-32768, 9234}},
    func_808008A4_chfactoryworkerdirty, NULL};
s16 D_80800F40_chfactoryworkerdirty[32] = {
    29, 2538, 21, 51, 128, 11, 50, 60, 120, 0, 44, -40, 80, -40, 40, 120, 40, 39, 0, 200, 0, 250,
    36, 35, 35, 37, 10, 10, 43, 76, 76, 0
};
s16 D_80800F80_chfactoryworkerdirty[8] = {19, 1186, 22, 28000, 10, 384, 0, 0};
s16 D_80800F90_chfactoryworkerdirty[8] = {19, 1482, 22, 22000, 13, 217, 243, 0};
s16 D_80800FA0_chfactoryworkerdirty[8] = {19, 1374, 13, 332, 332, 22, 18000, 0};
s16 D_80800FB0_chfactoryworkerdirty[8] = {19, 1252, 22, 22000, 13, 345, 358, 0};
s16 D_80800FC0_chfactoryworkerdirty[8] = {19, 1253, 22, 22000, 13, 345, 358, 0};
s32 D_80800FD0_chfactoryworkerdirty = 0xE6;
u16 D_80800FD4_chfactoryworkerdirty[12] = {0x134C, 0x134D, 0x0, 0x40,   0x0, 0x0,
                                           0x8F,   0x0,    0x6, 0x4732, 0x0, 0x0};
s32 D_80800FEC_chfactoryworkerdirty[7] = {0x42C00E6, 0x134A134B, -0x1, 0x0, 0x8F0000, 0x60732, 0x0};
u8 D_80801008_chfactoryworkerdirty[4] = {0x0, 0x0, 0x0, 0xE6};
s16 D_8080100C_chfactoryworkerdirty[12] = {0x0,  0x1351, 0x0, 0x40,   0x1351, 0x0,
                                           0x8E, 0x0,    0x6, 0x4732, 0x0,    0x0};
f32 D_80801024_chfactoryworkerdirty[4] = {1.8e+02f, 1e+02f, 1e+02f, 3e+01f};
f32 D_80801034_chfactoryworkerdirty[7] = {1.5e+02f, 1e+02f, 1e+02f, 3e+01f, 0.0f, 0.0f, 0.0f};

ActorData* chfactoryworkerdirty_entrypoint_0()
{
    return &D_80800EF8_chfactoryworkerdirty;
}
void func_8080000C_chfactoryworkerdirty(Actor* arg0)
{
    func_80108B04(arg0,1);
}

void func_8080002C_chfactoryworkerdirty(Actor *actor)
{
    FactoryWorkerdirtyMem *state = actor_getAdditionalMem(actor, 0);
    func_8010114C(state->unk0, 0x2C, 0);
    state->unk0 = 0;
}

// Sends message 0x21 to the linked clothing actor, if any.
void func_80800068_chfactoryworkerdirty(FactoryWorkerdirtyMem *clothing, s32 sub_cmd, s32 value)
{
    s16 packed_value;
    s16 packed_cmd;

    if (clothing->unk0 != 0) {
        packed_cmd = sub_cmd;
        packed_value = value;
        func_8010114C(clothing->unk0, 0x21, *(s32 *) &packed_cmd);
    }
}

void func_808000AC_chfactoryworkerdirty(actor, new_state) Actor *actor;
s32 new_state;
{
    FactoryWorkerdirtyMem *state;
    state = actor_getAdditionalMem(actor, 0);
    switch (new_state) {
        case 3:
            func_8080000C_chfactoryworkerdirty(actor);
            func_801032B0(actor, 0x83B, actor->unk0->unk16);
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
            func_801032B0(actor, 0x803, actor->unk0->unk16);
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
                    func_801032B0(actor, 0x803, actor->unk0->unk16);
            }
    }
    state->unk10 = new_state;
}

void func_8080025C_chfactoryworkerdirty(actor) Actor *actor;
{
    FactoryWorkerdirtyMem *state;
    f32 pos[3];
    state = actor_getAdditionalMem(actor, 0);
    state->unk10 = 1;
    state->unk0 = 0;
    if (func_808009E4_chfactoryworkerdirty() && func_80800A14_chfactoryworkerdirty(actor) &&
        _glcutDll_entrypoint_20() == 0 && collectable_isCollected(0x36, 1) == 0) {
        ml_vec3f_getVecFromYaw_raw(&pos, *(f32 **) &actor->rotation[1], 0x42C80000);
        ml_vec3f_add(&pos, actor->position);
        collectable_spawnItem(0x36, 1, &pos, 3, 0);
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
    _subaddieaudioquick_entrypoint_2(actor, (s32) actor + 4, &D_80800F90_chfactoryworkerdirty);
}

void func_80800394_chfactoryworkerdirty(Actor *actor)
{
    FactoryWorkerdirtyMem *state;
    s32 whole_steps;
    u8 **pos_ref;
    u8 *pos;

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
            pos = (u8 *) actor + 4;
            if (func_800C0638() == 0) {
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
            _sudeflect_entrypoint_1((u8 *) actor + 4, 120.0f, 0.0f, 70.0f, 0xA);
            return;

        case 3:
            func_808000AC_chfactoryworkerdirty(actor, 4);
            return;

        case 7:
        case 8:
            pos = (u8 *) actor + 4;
            // Matching: extra pointer to pos needed for the match.
            pos_ref = &pos;
            if (func_800C0638() == 0 && func_80101E14(actor, 0.46f) != 0) {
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
    s32 *dialog;

    if (activePlayer_includedInTransformMask(0x40) != 0) {
        dialog = &D_80800FD0_chfactoryworkerdirty;
        if (func_808009C0_chfactoryworkerdirty() != 0) {
            D_80800FD4_chfactoryworkerdirty[0] = D_80800FD6_chfactoryworkerdirty;
        }
        actor->unk74_30 = 0;
    } else {
        dialog = &D_80800FEC_chfactoryworkerdirty;
    }
    switch (_subaddiedialog_entrypoint_7(actor, actor->position, dialog)) {
        case 0x134C:
            func_80090734(1, (u8 *) actor + 4);
            func_808000AC_chfactoryworkerdirty(actor, 2);
            return;
        case 0x134D:
            func_80090734(1, (u8 *) actor + 4);
            func_808000AC_chfactoryworkerdirty(actor, 2);
            return;
        default:
            func_80090734(1, (u8 *) actor + 4);
        case 0x0:
            return;
    }
}

void func_80800700_chfactoryworkerdirty(Actor *actor)
{
    if (func_808009E4_chfactoryworkerdirty())
        D_8080100C_chfactoryworkerdirty[0] = 0x1350;
    else if (func_80800A54_chfactoryworkerdirty() == 1)
        D_8080100C_chfactoryworkerdirty[0] = 0x134F;
    else
        D_8080100C_chfactoryworkerdirty[0] = 0x134E;
    if (_subaddiedialog_entrypoint_7(actor, actor->position, D_80801008_chfactoryworkerdirty)) {
        func_80090734(1, actor->position);
    }
}

void func_80800788_chfactoryworkerdirty(Actor *actor, s32 dialog_id, s32 param_2)
{
    switch (dialog_id) {
        // Matching: stray empty statement after the case label.
        case 0x134C:;
        case 0x134D:
            func_80090708(0);
            func_800904F4(0x65, actor->unk0);
            return;
        case 0x1350:
            func_80800B40_chfactoryworkerdirty(actor);
            func_80090708(0);
            collectable_spawnItem(0x36, 1, actor->position, 0, 0);
            return;
        default:
            func_80090708(0);
    }
}

int func_80800828_chfactoryworkerdirty(Actor *actor, s32 dialog_id, s32 param_2)
{
    if (dialog_id == 0x134E) {
        return func_80800A54_chfactoryworkerdirty();
    }
    return 0;
}

void func_80800864_chfactoryworkerdirty(Actor *actor)
{
    FactoryWorkerdirtyMem *state;
    state = actor_getAdditionalMem(actor, 0);
    _subaddielink_entrypoint_1(state, func_801084B0(0x239, &actor)->unk0);
}

// Actor message handler.
s32 func_808008A4_chfactoryworkerdirty(Actor *actor, s32 msg, DirtyWorkerEvent payload)
{
    switch (msg) {
        case 0x3D:
            func_80800864_chfactoryworkerdirty(actor);
            return 0;
        case 0x52:
            if (func_801022E4(actor) == 0x35E) {
                _gcdialogcamera_entrypoint_3(D_80801024_chfactoryworkerdirty, actor->scale);
            } else {
                _gcdialogcamera_entrypoint_3(D_80801034_chfactoryworkerdirty, actor->scale);
            }
            return 1;
        case 0x2E:
            func_80800788_chfactoryworkerdirty(actor, payload.local_1[0], payload.local_1[1]);
            return 1;
        case 0x30:
            return func_80800828_chfactoryworkerdirty(actor, payload.local_1[0],
                                                      payload.local_1[1]);
        case 0x29:
            func_80800D48_chfactoryworkerdirty(actor);
            return 1;
        case 0x2A:
            func_80800DB4_chfactoryworkerdirty(actor);
            return 1;
    }
    return 0;
}

int func_80800994_chfactoryworkerdirty(Actor *actor)
{
    func_80102BF8(actor, 0.3f, 3.0f, 300.0f);
}

s32 func_808009C0_chfactoryworkerdirty(void)
{
    flag_getMultipleValue(0x42D, 6);
}

s32 func_808009E4_chfactoryworkerdirty()
{
    return flag_getValue(FLAG_433_UNK);
}

s32 func_80800A04_chfactoryworkerdirty(actor)
Actor *actor;
{
    return actor->unk74_7 - 0x32;
}

int func_80800A14_chfactoryworkerdirty(actor)
Actor *actor;
{
    s32 washed_count;
    s32 is_next;
    washed_count = flag_getMultipleValue(0x42D, 6);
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
    i = 0;
    do {
        if (flag_getValue(i + 0x42D) == 0) {
            is_unwashed = 1;
        } else {
            is_unwashed = 0;
        }
        unwashed_count += is_unwashed;
        i++;
    } while (i != 6);
    return unwashed_count;
}

int func_80800AB4_chfactoryworkerdirty(actor)
Actor *actor;
{
    return func_808009E4_chfactoryworkerdirty() != 0 ||
           flag_getValue(func_80800A04_chfactoryworkerdirty(actor) + 0x42D) != 0;
}

int func_80800AF8_chfactoryworkerdirty()
{
    s32 index;
    index = func_80800A04_chfactoryworkerdirty();
    flag_setValueTrue(index + 0x42D);

if (flag_getMultipleValue(0x42D, 6) == 0x3F) {
    flag_setValueTrue(0x433);
}

}

s32 func_80800B40_chfactoryworkerdirty(void)
{
    s32 index = func_80800A04_chfactoryworkerdirty();
    flag_setMultipleValue(0x42D, index + 1, 6);
}

void chfactoryworkerdirty_entrypoint_1(s32 handle, s32 cmd)
{
    Actor *actor;

    actor = func_80106790(handle);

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
    Actor *actor = func_80106790(handle);
    FactoryWorkerdirtyMem *state = actor_getAdditionalMem(actor, 0);
    func_80101010(param_1);
    func_8010105C(param_2);
    func_80800068_chfactoryworkerdirty(state, 3, 0);
}

void chfactoryworkerdirty_entrypoint_3(Unk80132ED0 *handle, f32 param_1)
{
    Actor *actor = func_80106790(handle);
    FactoryWorkerdirtyMem *state = actor_getAdditionalMem(actor, 0);
    func_8010105C(param_1);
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

s32 func_80800D48_chfactoryworkerdirty(Actor *actor)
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
