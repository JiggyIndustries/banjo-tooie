#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1EDFED0.h"
#include "core2/rand.h"
#include "su/baddierouteDll.h"
#include "su/coaster.h"
#include "su/coasterdata.h"
#include "ch/baddiesetup.h"
#include "ch/bounce.h"
#include "ch/flamer.h"
#include "core1/1E29B60.h"
#include "core1/1E2F380.h"
#include "core2/1E8F430.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EB2840.h"
#include "core2/1EBAA10.h"
#include "core2/1EC4CC0.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "core2/1EE27C0.h"
#include "core2/1EE7080.h"
#include "gl/hittabledll.h"
#include "su/baddiejoy.h"
#include "su/baddievolume.h"
#include "su/eggmisc.h"
#include "ch/freezy.h"

// The route module's target and flags, then the coaster's own state; the caller's data follows.
typedef struct {
    /* 0x00 */ s16 unk0[3];
    /* 0x06 */ u16 unk6;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ s16 unk10;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 unk16;
    /* 0x17 */ s8 unk17;
    /* 0x18 */ u32 unk18_28 : 4;
    /* 0x18 */ u32 unk18_27 : 1;
    /* 0x18 */ u32 unk18_26 : 1;
    /* 0x18 */ u32 unk18_25 : 1;
    /* 0x18 */ u32 unk18_24 : 1;
    /* 0x18 */ u32 unk18_23 : 1;
    /* 0x18 */ u32 unk18_22 : 1;
    /* 0x18 */ u32 unk18_21 : 1;
    /* 0x18 */ u32 unk18_20 : 1;
    /* 0x18 */ u32 unk18_19 : 1;
    /* 0x18 */ u32 pad18_0 : 19;
} CoasterMem_;

typedef struct {
    /* 0x00 */ s16 sound;
    /* 0x02 */ s16 volume;
    /* 0x04 */ s16 pitch;
    /* 0x06 */ s16 time;
} CoasterKindSound;

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ CoasterKindSound unk4[7];
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ u16 unk4A;
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ s16 unk50;
    /* 0x52 */ s16 unk52;
    /* 0x54 */ s16 unk54;
    /* 0x56 */ s16 unk56;
    /* 0x58 */ s16 unk58;
    /* 0x5A */ u8 pad5A[0x2];
} CoasterKindData;

extern s32 ml_max_i_raw();
s32 func_80800AEC_sucoasterhit(Actor *actor, CoasterMem_ *state);

void func_8080000C_sucoasterhit(Unk80132ED0 *collider, Unk80132ED0 *other);
void func_80800114_sucoasterhit(Unk80132ED0 *collider, Unk80132ED0 *other);
void func_808001C8_sucoasterhit(Unk80132ED0 *collider, Unk80132ED0 *other);
void func_80800294_sucoasterhit(Unk80132ED0 *collider, Unk80132ED0 *other, s32 hit);

// TU-NOTE: the .data of this overlay is defined here in C; its tables hold pointers to functions
// of this file, and IDO's assembler schedules some of them differently otherwise. Values are taken
// from the ROM.
CallbackTable D_80800CB0_sucoasterhit = {
    func_8080000C_sucoasterhit, func_80800114_sucoasterhit,
    func_808001C8_sucoasterhit, func_80800294_sucoasterhit, NULL};
s16 D_80800CC4_sucoasterhit[12] = {19, 1047, 13, 268, 294, 22, 26000, 1, 800, 5000, 0, 0};
s16 D_80800CDC_sucoasterhit[6] = {0x206, 0x1, 0x4E2, 0x9C4, 0x7, 0x0};
s16 D_80800CE8_sucoasterhit[22] = {29, 2509, 21, 0, 76, 34, 25, 38, 76, 89, 22, 4096, 24, 0, 4, 7680, 8960, 43, 64, 89, 0, 0};
s16 D_80800D14_sucoasterhit[14] = {45, 175, 250, 23, 128, 282, 0, 0, 0, 0, 0, 0, 0, 0};

CallbackTable *sucoasterhit_entrypoint_0()
{
    return &D_80800CB0_sucoasterhit;
}

void func_8080000C_sucoasterhit(Unk80132ED0 *collider, Unk80132ED0 *other)
{
    Actor *actor;
    CoasterMem_ *state;

    actor = func_80106790(collider);
    state = actor_getAdditionalMem(actor, 0);
    if (!actor->unk78_2 && !actor->unk74_24) {
        actor->unk6C_0 = func_800D9058(2.0f);
        if (actor->unk70_10 != 2 && actor->unk70_10 != 9 && actor->unk70_10 != 0xE &&
            !actor->unk64_29) {
            if (_sucoaster_entrypoint_9(actor, 3, 3) && !other->unk24_22) {
                _subaddierouteDll_entrypoint_6(actor, state, state->unk16, 0, 1.0f, 0x46,
                                               0x78);
            }
        }
    }
}

void func_80800114_sucoasterhit(Unk80132ED0 *collider, Unk80132ED0 *other)
{
    Actor *actor;
    CoasterMem_ *state;

    actor = func_80106790(collider);
    if (!actor->unk78_2) {
        state = actor_getAdditionalMem(actor, 0);
        if (other->unk24_22 == 0x27D) {
            if (actor->unk70_10 != 0xF)
                _sucoaster_entrypoint_9(actor, 0xF, 4);
            state->unk18_27 = 1;
        } else if (func_801021BC(actor, 0xB)) {
            _sucoaster_entrypoint_9(actor, 0xB, 4);
        }
    }
}

void func_808001C8_sucoasterhit(Unk80132ED0 *collider, Unk80132ED0 *other)
{
    Actor *actor = func_80106790(collider);
    if (!actor->unk78_2) {
        _sucoaster_entrypoint_9(actor, 0xC, 5);
    }
}

// Returns 7 and doubles the damage for actor 0x27D.
s32 func_80800208_sucoasterhit(Actor *actor, Unk80132ED0 *other, s32 *unk_2, s32 *damage,
                               s32 *unk_4)
{
    s32 normal = other->unk24_22 != 0x27D;
    s32 unk_1 = other->unk24_22 == 0;

    if (!normal) {
        *damage *= 2;
        return 7;
    }
    if (*unk_4 == 0) {
        if (*damage != 0 || unk_1) {
            *damage = ml_max_i_raw(1, *damage, unk_1);
        } else {
            *damage = 0;
        }
    }
    return 0;
}

void func_80800294_sucoasterhit(Unk80132ED0 *collider, Unk80132ED0 *other, s32 hit)
{
    Actor *actor;
    s32 unk_1;
    s32 knockback;
    s32 damage;
    s32 hit_type;
    s32 flags;
    s32 unk_6;
    s32 unk_7;
    s32 health_loss;
    s32 unk_9;
    CoasterMem_ *state;
    u32 unk_11;
    f32 knock_angle;
    f32 src_pos[3];
    f32 src_vel[3];
    f32 vel_angle;
    f32 pos_angle;
    Actor *other_actor;
    u8 *entry;
    s16 hit_pos[3];
    f32 spawn_yaw;
    f32 spawn_y;

    actor = func_80106790(collider);
    unk_1 = _glhittableDll_entrypoint_10(hit);
    knockback = _glhittableDll_entrypoint_7(hit);
    damage = _glhittableDll_entrypoint_9(hit);
    hit_type = _glhittableDll_entrypoint_6(hit);
    unk_9 = other->unk24_22 == 0;
    state = actor_getAdditionalMem(actor, 0);
    if (unk_9 == 0 ||
        ((unk_11 = other->unk18_5, func_800F70EC(unk_11) != 0) &&
         func_800F6C1C(unk_11) != 0) ||
        _glhittableDll_entrypoint_8(hit) == 0) {
        flags = func_80800208_sucoasterhit(actor, other, &knockback, &damage, &hit_type);
        if (damage != 0) {
            // Matching: empty block needed for the match.
            if (1) {
            }
            if (flags & 1)
                health_loss = damage;
            else
                health_loss = 100 / damage;
            actor->unk5C[hit_type] = ml_max_i(0, actor->unk5C[hit_type] - health_loss);
            entry = &actor->unk5C[hit_type];
            if (*entry != 0 && !(flags & 1) && damage >= 2) {
                knockback = knockback / 2;
            }
            unk_6 = hit_type == 2 && *entry == 0;
            if ((flags & 4) && unk_6 == 0) {
                knockback = 0;
            }
            if (knockback != 0) {
                if (_sueggmisc_entrypoint_0(other) != 0) {
                    other_actor = func_80106790(other);
                    _suegg_entrypoint_18(other_actor, src_pos);
                    _suegg_entrypoint_19(other_actor, src_vel);
                } else if (unk_9 != 0) {
                    func_800F57F0(other->unk18_5, src_pos);
                    func_800F5D70(other->unk18_5, src_vel);
                    if (ml_vec3f_magnitude_sq(src_vel) < 100.0f) {
                        ml_vec3f_getVecFromYaw(src_vel, func_800F5F24(other->unk18_5),
                                      200.0f);
                    }
                } else {
                    func_800EC398(other, src_pos);
                    ml_vec3f_clear(src_vel);
                }
                pos_angle = func_800F1DF4(src_pos, actor->position);
                if (func_800F1EA4(src_vel, &vel_angle) == 0) {
                    vel_angle = pos_angle;
                }
                vel_angle += rand_fBounded(-30.0f, 30.0f);
                knock_angle = ml_normalizeAngle_f(vel_angle);
                _chbounce_entrypoint_3(knock_angle);
                _chbounce_entrypoint_2(knock_angle);
                _chbounce_entrypoint_5(knockback + 0xF, actor);
                actor->unk54 = ml_normalizeAngle_f(knock_angle + 180.0f);
                actor->rotation[1] = actor->unk54;
            }
            unk_7 = (flags & 2) == 0 || unk_6 != 0;
            if (unk_7 != 0) {
                switch (hit_type) {
                    case 2:
                        func_80109600(actor, other);
                        if (other->unk24_22 == 0x26D) {
                            // Matching: another empty block.
                            if (1) {
                            }
                            _chflamer_entrypoint_1(actor, other);
                        }
                        break;
                    case 1:
                        func_80109600(actor, other);
                        if (other->unk24_22 == 0x26E) {
                            // Matching: empty block, same trick as above.
                            if (1) {
                            }
                            func_800EC370(other, hit_pos);
                            _chfreezy_entrypoint_1(actor, hit_pos);
                        }
                }
            }
            if (damage != 0 && actor->unk70_10 == 9 &&
                actor->unk0->unk18_17 == 1) {
                func_8010965C(actor);
                state->unk18_21 = 1;
            }
            if (actor->unk5C[hit_type] == 0 || hit_type != 0) {
                if (actor->unk5C[hit_type] != 0) {
                    hit_type -= 1;
                }
                if (hit_type != 2) {
                    actor->unk5C[hit_type] = 0x63;
                }
                if (hit_type == 2 && unk_1 != 0 && func_8010A430(actor) != 0) {
                    spawn_yaw = func_800F5F24(character_getActiveIndex());
                    func_800EB860(func_80108EF4, actor);
                    spawn_y = actor->position[1] + func_800EC708(collider);
                    _chbaddiesetup_entrypoint_5(_chbaddiesetup_entrypoint_10, unk_1 + 2,
                                                *(s32 *) &actor->position[0], *(s32 *) &spawn_y,
                                                *(s32 *) &actor->position[2], *(s32 *) &spawn_yaw);
                    func_800EB874();
                }
                switch (hit_type) {
                    case 0:
                        func_8080000C_sucoasterhit(actor->unk0, other);
                        break;
                    case 1:
                        func_80800114_sucoasterhit(actor->unk0, other);
                        break;
                    case 2:
                        func_808001C8_sucoasterhit(actor->unk0, other);
                }
            }
            if (unk_7 != 0) {
                func_8010D930(1, actor->unk70_0, actor->position, D_80800CC4_sucoasterhit);
                _subaddiejoy_entrypoint_10(actor, 1.0f, 0.25f);
            }
        }
    }
}

void func_80800870_sucoasterhit(Actor *actor, CoasterMem_ *state, s32 sound_idx, s32 play)
{
    CoasterKindData *table;
    f32 pitch;

    table = _sucoasterdata_entrypoint_1(state->unk18_28);
    if (table->unk4[sound_idx].sound) {
        if (play) {
            if (!actor->unk5F) {
                actor->unk5F =
                    func_800C4350(actor->unk5F, actor->position, D_80800CDC_sucoasterhit);
                pitch = rand_fBounded(-0.05f, 0.05f);
                pitch += (f32) table->unk4[sound_idx].pitch * 0.00390625f;
                func_800C301C(actor->unk5F, table->unk4[sound_idx].sound);
                func_800C3058(actor->unk5F, table->unk4[sound_idx].volume);
                func_800C31DC(actor->unk5F, pitch);
            }
            if (actor->unk5F) {
                func_800C4350(actor->unk5F, actor->position, 0);
                func_800C3BDC(actor->unk5F);
            }
        } else if (actor->unk5F) {
            func_800C2FDC(actor->unk5F);
            actor->unk5F = 0;
        }
    }
}

// Update of the stunned (dizzy) state.
s32 sucoasterhit_entrypoint_1(Actor *actor)
{
    CoasterMem_ *state;
    s32 stunned;
    s32 stunned_copy;
    s32 dizzy;
    u32 stun_bit;
    state = actor_getAdditionalMem(actor, 0);
    stun_bit = state->unk18_27;
    stunned = stun_bit != 0;
    // Matching: extra copies of the flag needed for the match.
    stunned_copy = stunned;
    dizzy = stunned;
    if (!stunned) {
        dizzy = 0;
        if (actor->unk58 > 0.0f)
            dizzy = 1;
    }
    if (stunned_copy)
        actor->unk58 = 0.7f;
    state->unk18_27 = 0;
    func_80800870_sucoasterhit(actor, state, 4, dizzy);
    if (!dizzy) {
        func_80102190(actor, 0);
        _sucoaster_entrypoint_9(actor, 3, 9);
        return 1;
    }
    actor->position[0] += func_8001210C(1) ? -10.0f : 10.0f;
    actor->position[2] += func_8001210C(1) ? 10.0f : -10.0f;
    _sucoaster_entrypoint_22(actor);
    func_80800AEC_sucoasterhit(actor, state);
    return 0;
}

// Spawns a particle ring around the baddie volume.
s32 func_80800AEC_sucoasterhit(Actor *actor, CoasterMem_ *state)
{
    f32 points[20][3];
    f32 center[3];
    s32 count;
    s32 i;
    Emitter *particle;
    s32 unk_5;
    unk_5 = state->unk14;
    count = _subaddievolume_entrypoint_0(actor, points, 1, 5, &unk_5);
    state->unk14 = unk_5;
    if (count > 0) {
        func_80103F38(actor, center);
        particle = func_800B5BE4(0x12);
        func_800BABB8(particle, 0, 0, 1.0f, D_80800CE8_sucoasterhit);
    }
    for (i = 0; i < count; i++)
        func_800BABB8(particle, points[i], center, 1.0f, D_80800D14_sucoasterhit);
    return count >= 0;
}

// Heavy stomp: camera shake, rumble and message 0xB6.
void sucoasterhit_entrypoint_2(Actor *actor)
{
    if (((CoasterKindData *) _sucoasterdata_entrypoint_1(
             ((CoasterMem_ *) actor_getAdditionalMem(actor, 0))->unk18_28))->unk44 & 2) {
        func_800E1610(0, 12.0f, 0.85f, actor->position);
        func_80018820(0, 1.5f, 0.4f);
        _subaddiejoy_entrypoint_10(actor, 1.5f, 0.6f);
        event_sendToActor(actor, 0xB6, 0);
    }
}
