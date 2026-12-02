#include "ch/bounce.h"

typedef struct {
    /* 0x00 */ u16 flags;
    /* 0x02 */ s16 actorId;
    /* 0x04 */ s16 count;
    /* 0x06 */ s16 sfxId;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 velocityX;
    /* 0x10 */ s16 rangeX;
    /* 0x12 */ s16 velocityY;
    /* 0x14 */ s16 rangeY;
    /* 0x16 */ s16 velocityZ;
    /* 0x18 */ s16 rangeZ;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 yaw;
} BounceConfig;

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 velocity[3];
    /* 0x18 */ f32 yaw;
    /* 0x1C */ f32 yawSpeed;
    /* 0x20 */ f32 timer;
    /* 0x24 */ u32 unk24_31 : 1;
    /* 0x24 */ u32 index : 7;
    /* 0x24 */ u32 unk24_23 : 1;
    /* 0x24 */ u32 unk24_16 : 7;
    /* 0x24 */ u32 state : 3;
    /* 0x24 */ u32 pad24_0 : 13;
    /* 0x28 */ s16 sfxId;
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ s16 bounceCount;
    /* 0x32 */ u16 flags;
} BounceMem;

extern Unk80127188 D_80127188;

void chbounce_entrypoint_6(s32 arg0, f32* arg1);
void func_80800F74_chbounce(Actor* actor);


BounceConfig D_80800FE0_chbounce[34] = {{0x21, PROP_1F4_JINJO_REAL, 1, SFX_404_BANJO_LANDING_04, 1.8f, 20000, 100, 50, 500, 250, 100, 50, 0.6f, 0.0f}, {0x2D,
    PROP_210_SHOCK_SPRING_PAD, 1, 0, 1.25f, 16000, 0, 0, 200, 0, 0, 0, 0.2f, 315.0f}, {1, PROP_229_HONEYCOMB, 1, SFX_3E9_UNKNOWN,
    1.25f, 18000, 50, 150, 500, 250, 50, 150, 0.6f, 0.0f}, {0x21, PROP_229_HONEYCOMB, 1, SFX_3E9_UNKNOWN, 1.25f,
    18000, 0, 0, 750, 250, 0, 0, 0.6f, 0.0f}, {0x21, PROP_229_HONEYCOMB, 2, SFX_3E9_UNKNOWN, 1.25f, 18000,
    50, 150, 500, 250, 50, 150, 0.6f, 0.0f}, {0x21, PROP_229_HONEYCOMB, 3, SFX_3E9_UNKNOWN, 1.25f, 18000, 50,
    150, 500, 250, 50, 150, 0.6f, 0.0f}, {0x481, PROP_229_HONEYCOMB, 1, SFX_404_BANJO_LANDING_04, 1.2f, 20000, 250,
    0, 200, 0, 0, 0, 0.6f, 0.0f}, {0x481, PROP_229_HONEYCOMB, 1, SFX_404_BANJO_LANDING_04, 1.2f, 20000, 350, 0, 350,
    0, 0, 0, 0.6f, 0.0f}, {0x481, PROP_229_HONEYCOMB, 1, SFX_404_BANJO_LANDING_04, 1.2f, 20000, 450, 0, 400, 0, 0, 0,
    0.6f, 0.0f}, {0x481, PROP_229_HONEYCOMB, 1, SFX_404_BANJO_LANDING_04, 1.2f, 20000, 550, 0, 450, 0, 0, 0, 0.6f, 0.0f},
    {0x481, PROP_229_HONEYCOMB, 1, SFX_404_BANJO_LANDING_04, 1.2f, 20000, 650, 0, 500, 0, 0, 0, 0.6f, 0.0f}, {0x681,
    PROP_229_HONEYCOMB, 1, SFX_404_BANJO_LANDING_04, 1.2f, 20000, 250, 0, 200, 0, 0, 0, 0.0f, 0.0f}, {0x681, PROP_229_HONEYCOMB, 1,
    SFX_404_BANJO_LANDING_04, 1.2f, 20000, 350, 0, 350, 0, 0, 0, 0.0f, 0.0f}, {0x681, PROP_229_HONEYCOMB, 1, SFX_404_BANJO_LANDING_04, 1.2f,
    20000, 450, 0, 400, 0, 0, 0, 0.0f, 0.0f}, {0x681, PROP_229_HONEYCOMB, 1, SFX_404_BANJO_LANDING_04, 1.2f, 20000,
    550, 0, 450, 0, 0, 0, 0.0f, 0.0f}, {0x681, PROP_229_HONEYCOMB, 1, SFX_404_BANJO_LANDING_04, 1.2f, 20000, 650, 0,
    500, 0, 0, 0, 0.0f, 0.0f}, {0x480, PROP_229_HONEYCOMB, 1, SFX_404_BANJO_LANDING_04, 1.2f, 20000, 250, 0, 200, 0,
    0, 0, 0.5f, 0.0f}, {0x480, PROP_229_HONEYCOMB, 1, SFX_404_BANJO_LANDING_04, 1.2f, 20000, 300, 0, 250, 0, 0, 0, 0.5f,
    0.0f}, {0x480, PROP_229_HONEYCOMB, 1, SFX_404_BANJO_LANDING_04, 1.2f, 20000, 400, 0, 325, 0, 0, 0, 0.5f, 0.0f},
    {0x480, PROP_229_HONEYCOMB, 1, SFX_404_BANJO_LANDING_04, 1.2f, 20000, 650, 0, 450, 0, 0, 0, 0.5f, 0.0f}, {0x480,
    PROP_229_HONEYCOMB, 1, SFX_404_BANJO_LANDING_04, 1.2f, 20000, 950, 0, 500, 0, 0, 0, 0.5f, 0.0f}, {0, PROP_1C9_NEST_FIRE_EGGS, 1, SFX_418_EGG_BOUNCE_1,
    1.25f, 16000, 20, 30, 500, 500, 20, 30, 0.6f, 0.0f}, {0, PROP_1CB_NEST_GRENADE_EGGS, 1, SFX_418_EGG_BOUNCE_1, 1.25f,
    16000, 20, 30, 500, 500, 20, 30, 0.6f, 0.0f}, {0, PROP_1CC_NEST_CLOCKWORK_EGGS, 1, SFX_418_EGG_BOUNCE_1, 1.25f, 16000,
    20, 30, 500, 500, 20, 30, 0.6f, 0.0f}, {0x21, PROP_197_SKILL_STOP_HONEYCOMB, 1, SFX_3E9_UNKNOWN, 1.25f, 18000, 0,
    0, 750, 250, 0, 0, 0.6f, 0.0f}, {0x21, PROP_196_RANDOM_STOP_HONEYCOMB, 1, SFX_3E9_UNKNOWN, 1.25f, 18000, 0, 0, 750,
    250, 0, 0, 0.6f, 0.0f}, {0xC80, 0, 1, SFX_404_BANJO_LANDING_04, 1.2f, 20000, 250, 0, 1000, 0, 0,
    0, 0.5f, 0.0f}, {0x2400, 0, 1, SFX_629_GOLD_BULLION_TALKING, 1.0f, 14000, 50, 30, 1000, 50, 50, 30, 0.5f,
    0.0f}, {0x1021, PROP_21F_JIGGY_REAL, 1, SFX_3E9_UNKNOWN, 1.25f, 16000, 0, 0, 500, 250, 100, 50, 0.6f, 0.0f},
    {0x1024, PROP_21F_JIGGY_REAL, 1, SFX_3E9_UNKNOWN, 1.25f, 16000, 0, 0, 500, 250, 0, 0, 0.6f, 0.0f}, {0x1024,
    PROP_21F_JIGGY_REAL, 1, SFX_3E9_UNKNOWN, 1.25f, 16000, 0, 0, 0, 0, 0, 0, 0.6f, 0.0f}, {0x29, PROP_21F_JIGGY_REAL, 1, SFX_3E9_UNKNOWN,
    1.25f, 16000, 300, 0, 500, 250, -300, -100, 0.6f, 1.8e+02f}, {0x29, PROP_21F_JIGGY_REAL, 1, SFX_3E9_UNKNOWN,
    1.25f, 16000, -100, -100, 750, 250, -300, -100, 0.6f, 0.0f}, {0x401, PROP_229_HONEYCOMB, 1,
    SFX_3E9_UNKNOWN, 1.25f, 18000, 300, 100, 600, 250, 300, 100, 0.6f, 0.0f}};
f32 D_808014A8_chbounce = 4e+02f;
s16 D_808014AC_chbounce[10] = {33, 29, 30, 1, 200, 3000, 0, 0, 0, 0};

void chbounce_entrypoint_0(void)
{
    D_80127188.yaw = 0;
    D_80127188.velocityScale = 1.0f;
    D_80127188.unk8 = 0.0f;
}

void chbounce_entrypoint_1(void) {
}

void chbounce_entrypoint_2(f32 arg0)
{
    D_80127188.yaw = arg0;
}

void chbounce_entrypoint_3(f32 arg0)
{
    D_80127188.unk8 = arg0;
}

void chbounce_entrypoint_4(s32 arg0, s32 arg1[3])
{
    f32 position[3];

    ml_vec3i_to_vec3f(position, arg1);
    chbounce_entrypoint_6(arg0, position);
}

s32 func_80800078_chbounce(void)
{
    f32 rand;
    s32 sp20;
    s32 sp1C;

    rand = rand_f();
    sp20 = _gclevel_entrypoint_3(0x10);
    sp1C = _gclevel_entrypoint_3(0x12);
    if (cheat_isActive(CHEAT_9_HONEYKING)) {
        return PROP_229_HONEYCOMB;
    }
    if (func_800EA068(0x8000)) {
        return PROP_229_HONEYCOMB;
    }
    if (!sp20 && !sp1C) {
        return PROP_229_HONEYCOMB;
    }
    if (sp20) {
        if (!flag_getAndSetValue(FLAG_031_SKILL_STOP_HONEYCOMB_SEEN, 1)) {
            return PROP_197_SKILL_STOP_HONEYCOMB;
        }
        if (rand < 0.04998779297f) {
            return PROP_197_SKILL_STOP_HONEYCOMB;
        }
    }
    if (sp1C) {
        if (!flag_getAndSetValue(FLAG_030_RANDOM_STOP_HONEYCOMB_SEEN, 1)) {
            return PROP_196_RANDOM_STOP_HONEYCOMB;
        }
        if (rand < 0.04998779297f) {
            return PROP_196_RANDOM_STOP_HONEYCOMB;
        }
    }
    return PROP_229_HONEYCOMB;
}

// Spawns the bouncing actors of table entry type_idx and gives them a random initial velocity.
Actor* func_80800190_chbounce(s32 type_idx, f32* pos, Actor* parent)
{
    BounceConfig* entry_dup;
    Actor* actor;
    BounceConfig* entry;
    f32 value;
    f32* vel;
    s32 i;
    Unk80132ED0* first;
    BounceMem* bounce;
    Unk80105494* extra;
    f32 x_val;
    f32 rand_x;
    f32 spin;

    entry = &D_80800FE0_chbounce[type_idx];
    // Matching: the extra copy of entry is needed for the match.
    entry_dup = entry;
    actor = NULL;
    if (parent != NULL) {
        first = parent->unk0;
    } else {
        first = NULL;
    }
    for (i = 0; i < entry_dup->count; i++) {
        D_80127188.yaw += 360.0f / (f32) entry->count;
        while (360.0f <= D_80127188.yaw) {
            D_80127188.yaw = D_80127188.yaw - 360.0f;
        }
        if (i == 0 && first != NULL) {
            actor = actorList_getFromMarker(first);
        } else if (entry->actorId != PROP_229_HONEYCOMB) {
            actor = actor_spawnWithYaw_f32(entry->actorId, pos, 0);
        } else {
            actor = actor_spawnWithYaw_f32(func_80800078_chbounce(), pos, 0);
            // Matching: the empty tests steer IDO's block structure and register allocation.
            if (first) {
            }
            if (pos) {
            }
        }
        if (actor != NULL) {
            actor_reallocAdditionalMem(actor, 2, 0x34);
            bounce = actor_getAdditionalMem(actor, 2);
            actor->unk7A_3 = TRUE;
            bounce->index = type_idx;
            bounce->state = 1;
            bounce->unk24_16 = 1;
            bounce->sfxId = entry->sfxId;
            bounce->unk2C = entry->unk8;
            bounce->unk2A = entry->unkC;
            ml_vec3f_copy(bounce->position, actor->position);
            ml_vec3f_copy(actor->position, bounce->position);
            if (D_80127188.velocityScale != 1.0f) {
                vel = bounce->velocity;
                ml_vec3f_assign_value(vel,
                              D_80127188.velocityScale * (f32) entry->velocityX,
                              rand_fBounded(0.0f, (f32) entry->rangeY) + (f32) entry->velocityY,
                              D_80127188.velocityScale * (f32) entry->velocityZ);
                D_80127188.velocityScale = 1.0f;
            } else {
                vel = bounce->velocity;
                rand_x = rand_fBounded(0.0f, (f32) entry->rangeX);
                value = rand_fBounded(0.0f, (f32) entry->rangeY);
                ml_vec3f_assign_value(vel, (f32) rand_x + entry->velocityX, (f32) value + entry->velocityY,
                              rand_fBounded(0.0f, (f32) entry->rangeZ) + (f32) entry->velocityZ);
            }
            if (entry->flags & 0x400) {
                x_val = rand_fBounded(0.0f, (f32) entry->rangeX) + (f32) entry->velocityX;
                ml_vec3f_getVecFromYaw(vel, D_80127188.unk8, x_val);
                bounce->velocity[1] = rand_fBounded(0.0f, (f32) entry->rangeY) + (f32) entry->velocityY;
            } else {
                spin = D_808014A8_chbounce;
                spin = spin * -1.0f;
                bounce->yawSpeed = spin;
                D_808014A8_chbounce = spin;
                if (entry->flags & 0x20) {
                    value = entry->yaw;
                } else {
                    value = rand_fBounded(0.0f, 360.0f);
                }
                bounce->yaw = value;
                actor->rotation[1] = value;
                ml_vec3f_yaw_rotate_copy(vel, vel, D_80127188.yaw + actor->rotation[1]);
            }
            bounce->timer = 0.0f;
            bounce->unk24_31 = FALSE;
            bounce->unk24_23 = TRUE;
            bounce->flags = entry->flags;
            if (entry->flags & 0x200) {
                extra = func_80105494(actor);
                if (extra != NULL) {
                    extra->anim_duration = bounce->position[1];
                }
            }
        }
    }
    return actor;
}

Actor* chbounce_entrypoint_5(s32 arg0, Actor* arg1)
{
    D_80800FE0_chbounce[arg0].yaw = arg1->rotation[1];
    return func_80800190_chbounce(arg0, arg1->position, arg1);
}

void chbounce_entrypoint_6(s32 arg0, f32* arg1)
{
    func_80800190_chbounce(arg0, arg1, NULL);
}

Actor* chbounce_entrypoint_7(s32 arg0, f32* arg1, PropId arg2)
{
    Actor* actor;
    BounceMem* mem;

    D_80800FE0_chbounce[arg0].actorId = arg2;
    actor = func_80800190_chbounce(arg0, arg1, NULL);
    mem = actor_getAdditionalMem(actor, 2);
    switch (arg2) {
        case PROP_1C9_NEST_FIRE_EGGS:
        case PROP_1CA_NEST_ICE_EGGS:
        case PROP_1CB_NEST_GRENADE_EGGS:
        case PROP_1CC_NEST_CLOCKWORK_EGGS:
        case PROP_1F4_JINJO_REAL:
            mem->sfxId = SFX_404_BANJO_LANDING_04;
            mem->unk2C = 1.8f;
            mem->unk2A = 20000;
            break;
        case PROP_136_CHEATO_PAGE_REAL:
        case PROP_3C6_BIG_TOP_TICKET_REAL:
            mem->sfxId = SFX_404_BANJO_LANDING_04;
            mem->unk2C = 1.8f;
            mem->unk2A = 20000;
            break;
        case PROP_513_ICE_KEY:
            mem->sfxId = SFX_3E9_UNKNOWN;
            mem->unk2C = 1.0f;
            mem->unk2A = 16000;
            break;
        case PROP_517_SECRET_EGGS:
            mem->sfxId = SFX_53D_SECRET_EGG_BOUNCE;
            mem->unk2C = 1.6f;
            mem->unk2A = 16000;
            break;
        case PROP_21F_JIGGY_REAL:
            break;
    }
    return actor;
}

s32 func_808007B8_chbounce(Actor* actor, f32 arg1[3], f32 arg2[3], f32 arg3[3], s32 arg4)
{
    CollisionTri *hit;
    f32 radius;
    BounceMem* mem;
    s32 ret;
    u32 prev;

    mem = actor_getAdditionalMem(actor, 2);
    if (mem->flags & 0x80) {
        if (actor->unk70_25 != 0) {
            ret = func_800CC338(arg2, actor->unk70_25 - 1, actor->unk70_4 - 1);
            if (ret == -1) {
                ml_getdiff_vec3f(arg3, arg2, arg1);
                ml_vec3f_normalizeMagnitude(arg3);
                ml_vec3f_copy(arg2, arg1);
                return TRUE;
            }
            actor->unk70_4 = ret + 1;
        }
    }
    radius = func_800EC708(actor->unk0) * 0.6666667f;
    arg1[1] += radius;
    arg2[1] += radius;
    if (arg4) {
        hit = mapModel_intersectMovingSphere(arg1, arg2, radius, arg3, 3, actor->unk14);
        if (!hit) {
            hit = mapModel_intersectLine(arg1, arg2, arg3, actor->unk14);
            if (hit) {
                ml_vec3f_add(arg2, arg3);
            }
        }
    } else {
        prev = func_8010A698(actor);
        func_8010A654(actor, 0);
        hit = func_800C6B78(arg1, arg2, radius, arg3, 3, actor->unk14);
        func_8010A654(actor, prev);
        if (!hit) {
            hit = func_800C6A7C(arg1, arg2, arg3, actor->unk14);
            if (hit) {
                ml_vec3f_add(arg2, arg3);
            }
        }
    }
    arg1[1] -= radius;
    arg2[1] -= radius;
#ifdef NON_MATCHING
    return hit != NULL;
#else
    return (intptr_t) hit;
#endif
}

void chbounce_entrypoint_8(Actor* actor)
{
    f32 dt;
    BounceMem* mem;
    BounceConfig* config;
    f32 prevPosition[3];
    f32 step[3];
    f32 normal[3];
    Unk80105494* record;
    f32 speed;
    f32 scale;

    func_80104580(actor);
    dt = time_getDelta();
    mem = actor_getAdditionalMem(actor, 2);
    config = &D_80800FE0_chbounce[mem->index];
    switch (mem->state) {
        case 1:
            mem->timer += dt;
            ml_vec3f_copy(prevPosition, mem->position);
            ml_getScaledVec3f(step, mem->velocity, dt);
            ml_vec3f_add(mem->position, step);
            if (1.2f < mem->timer) {
                mem->unk24_31 = TRUE;
            }
            if (!((config->flags & 0x40) && (mem->timer < 1.2f))
                && (func_808007B8_chbounce(actor, prevPosition, mem->position, normal, config->flags & 8)
                    || ((config->flags & 0x200) && (mem->velocity[1] < -(config->rangeY / 2 + config->velocityY))))) {
                if (config->flags & 0x204) {
                    ml_vec3f_assign_value(normal, 0.0f, 1.0f, 0.0f);
                }
                ml_vec3f_apply_scale(mem->velocity, -1.0f);
                ml_vec3f_apply_scale(normal, 2.0f * ml_vec3f_dot_product(mem->velocity, normal));
                ml_getdiff_vec3f(mem->velocity, normal, mem->velocity);
                mem->bounceCount++;
                if (mem->sfxId != 0) {
                    scale = (mem->flags & 0x2000) ? ml_map_f(mem->bounceCount, 1.0f, 4.0f, 1, 0.65f) : 1.0f;
                    func_800C4B64(mem->unk2C * scale);
                    func_800C4B70(mem->unk2A * scale);
                    func_800C4B7C(mem->sfxId);
                    func_8010D930(3, actor->unk70_0, mem->position, D_808014AC_chbounce);
                }
                ml_vec3f_apply_scale(mem->velocity, config->unk1C);
                speed = ml_vec3f_magnitude(mem->velocity);
                if (800.0f < speed) {
                    speed = 800.0f;
                    ml_vec3f_set_length(mem->velocity, speed);
                }
                if ((speed < 200.0f && 0.75f < normal[1]) || speed < 10.0f) {
                    mem->state = 2;
                    mem->unk24_31 = TRUE;
                    if (config->flags & 0x10) {
                        func_8010A63C(actor);
                    }
                }
                if (config->flags & 0x200) {
                    record = func_80105494(actor);
                    if (record != NULL) {
                        mem->position[1] = record->anim_duration;
                    }
                }
            } else if (config->flags & 0x100) {
                mem->velocity[1] -= 4000.0f * dt;
            } else if (config->flags & 0x800) {
                mem->velocity[1] -= 750.0f * dt;
            } else {
                mem->velocity[1] -= 1500.0f * dt;
            }
            ml_vec3f_copy(actor->position, mem->position);
            break;
        case 2:
            if (config->flags & 2) {
                mem->yaw += mem->yawSpeed * dt;
                while (mem->yaw >= 360.0f) {
                    mem->yaw -= 360.0f;
                }
                while (mem->yaw < 0.0f) {
                    mem->yaw += 360.0f;
                }
                actor->rotation[1] = mem->yaw;
            }
            if (mlAbsF(mem->yawSpeed) < 0.1f || !(config->flags & 2)) {
                func_80800F74_chbounce(actor);
            }
            break;
    }
    if (actor->position[1] < mapModel_getMinY() - 1000.0f) {
        if (event_sendToActor(actor, EVENT_4D_FELL_OUT_OF_MAP, 0) > 0) {
            func_80800F74_chbounce(actor);
        } else {
            actor_mark_delete(actor);
        }
    }
}

f32* chbounce_entrypoint_9(Actor* actor)
{
    return ((BounceMem*)actor_getAdditionalMem(actor, 2))->velocity;
}

s32 chbounce_entrypoint_10(Actor* actor)
{
    return ((BounceMem*)actor_getAdditionalMem(actor, 2))->unk24_31 < 1U;
}

void func_80800F74_chbounce(Actor* actor)
{
    actor->unk7A_3 = FALSE;
    actor_reallocAdditionalMem(actor, 2, 0);
}
