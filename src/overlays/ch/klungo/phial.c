// Klungo's thrown potion bottle: aimed at the player's predicted position, tumbles, breaks on
// impact with particles and sound. A helper actor 0x423 draws the trail/splash sprites.
#include "common.h"

extern int D_80800C30_chklungophial[];
extern int D_80800C78_chklungophial[];
// Trail/splash sprite record (0x24 bytes) kept by the helper actor 0x423.
typedef struct {
    f32 data[9];
} PhialRecord1826;
typedef struct {
    s32 count;
    PhialRecord1826 entries[1];
} PhialList1826;
extern f32 time_getDelta(void);
extern void *actor_getAdditionalMem(Actor *, u32);
extern void func_800E2588();
extern void func_800E2594();
extern void func_800E2A14();
extern void ml_vec3f_assign_value(f32 *, f32, f32, f32);
extern void func_800E2530(f32);
extern u32 character_getActiveIndex(void);
extern void func_8010D12C(u32, f32 *, f32, s32);
extern s32 rand_percentChance(f32);
extern void func_800C8E54(s32, f32, f32);
extern f32 rand_fBounded(f32, f32);
extern Actor *_subaddiefind_entrypoint_2(s32, s32);
extern Actor *func_80108A30(s32, f32 *, f32, s32);
extern u8 D_80800CC0_chklungophial[];
extern u8 D_80800CCC_chklungophial[];
extern f32 ml_normalizeAngle_f(f32);
extern u8 D_80800CDC_chklungophial[];
extern u8 D_80800D18_chklungophial[];
extern u8 D_80800D28_chklungophial[];
extern u8 D_80800D50_chklungophial[];
extern u8 D_80800D6C_chklungophial[];
extern u8 D_80800D90_chklungophial[];
extern u8 D_80800DCC_chklungophial[];
extern void func_80103DFC(Actor *, f32 *);
extern f32 func_800F1DF4(f32 *, f32 *);
extern void ml_translateAngleDist(f32 *, f32, f32);
extern void func_800BBCB8(f32 *, f32 *, f32, s32, void *);
extern s32 func_800BABB8(s32, f32 *, f32 *, f32, void *);
extern void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
extern void ml_vec3f_add(f32 *, f32 *);
extern s32 _chlightfader_entrypoint_1(s32, f32, s32);
extern f32 mlAbsF(f32);
extern void ml_vec3f_translate_scale(f32 *, f32 *, f32);
typedef struct {
    s32 count;
    f32 entries[50][9];
} PhialParticles26;
void func_808003C8_chklungophial();
s32 func_808006B4_chklungophial();
s32 func_80800AEC_chklungophial(Actor *param_0, f32 *param_1, f32 param_2);

int chklungophial_entrypoint_0()
{
    return (int) &D_80800C30_chklungophial;
}

int chklungophial_entrypoint_1()
{
    return (int) &D_80800C78_chklungophial;
}

// Throw the phial at the player's predicted position and attach a light.
void func_80800018_chklungophial(Actor *actor)
{
    s32 i;
    f32 target[3];
    u8 *data;
    f32 trail_pos[3];

    data = actor_getAdditionalMem(actor, 0);
    func_8010D12C(character_getActiveIndex(), target, actor->unk58, 5);
    for (i = 0; i < 3; i++) {
        ((f32 *) ((u8 *) actor + 0x28))[i] =
            (target[i] - actor->position[i]) / ((f32 *) actor->actorData)[3];
    }
    ((f32 *) actor->actorData)[5] += 400.0f * ((f32 *) actor->actorData)[3];
    actor->unk50 = (rand_percentChance(0.5f) ? -1.0f : 1.0f) * rand_fBounded(250.0f, 350.0f);
    actor->unk54 = (rand_percentChance(0.5f) ? -1.0f : 1.0f) * rand_fBounded(150.0f, 250.0f);
    ml_vec3f_copy((f32 *) data, actor->position);
    *(f32 *) (data + 0x10) = 0.15f;
    *(s32 *) (data + 0xC) = func_800C8A98();
    func_800C8E84(*(s32 *) (data + 0xC), D_80800CC0_chklungophial);
    func_800C8E54(*(s32 *) (data + 0xC), 250.0f, 600.0f);
    func_800C8CB8(*(s32 *) (data + 0xC), actor->position);
    // Spawn the trail actor if none exists yet.
    if (!_subaddiefind_entrypoint_2(0x423, 0)) {
        ml_vec3f_clear(trail_pos);
        func_80108A30(0x423, trail_pos, 0.0f, 0x32);
    }
}

void func_80800204_chklungophial(Actor *actor)
{
    u8 *data;
    f32 dt;
    Actor *trail;
    f32 bone_pos[3];
    data = actor_getAdditionalMem(actor, 0);
    if (timer_reachedZero(data + 0x10))
        _subaddieaudioquick_entrypoint_2(actor, actor->position, D_80800CCC_chklungophial);
    if (actor->unk70_10 == 1) {
        dt = time_getDelta();
        trail = (Actor *) _subaddiefind_entrypoint_2(0x423, 0);
        actor->rotation[1] =
            ml_normalizeAngle_f(dt * *(f32 *) ((u8 *) actor + 0x50) + actor->rotation[1]);
        actor->rotation[0] =
            ml_normalizeAngle_f(dt * *(f32 *) ((u8 *) actor + 0x54) + actor->rotation[0]);
        *(f32 *) ((u8 *) actor + 0x2C) -= 800.0f * dt;
        if (func_8010B990(actor, 0x400007) & 0x20)
            func_808003C8_chklungophial(actor, 1);
        if (rand_percentChance(0.6f) && trail) {
            _subaddieskeleton_entrypoint_3(actor->unk0, 4, bone_pos);
            func_80800AEC_chklungophial(trail, bone_pos, 0.0f);
        }
    }
    // Out of map bounds: delete the stray phial and its light.
    if (!func_800BFA1C(actor->position)) {
        actor_mark_delete(actor);
        if (*(s32 *) (data + 12)) {
            func_800C8B84(*(s32 *) (data + 12));
            *(s32 *) (data + 12) = 0;
        }
    }
    if (*(s32 *) (data + 12))
        func_800C8CB8(*(s32 *) (data + 12), actor->position);
}

int func_8080038C_chklungophial(s32 actor, s32 msg, s32 unused)
{
    if (msg == 0x40) {
        func_808003C8_chklungophial(actor, 0);
    } else {
        return 0;
    }
    return 1;
}

// Break the phial: particles, sounds, light fade, then remove it.
// impact == 1: hit by locomotion (splash and trail sprites); otherwise a small puff.
void func_808003C8_chklungophial(actor, impact) Actor *actor;
s32 impact;
{
    Vec3f pos;
    Vec3f unk_0;
    Actor *trail;
    s32 *data;
    Vec3f rot;
    s32 particle;
    s32 i;
    f32 delay;
    f32 angle;
    Vec3f splash_pos;
    f32 radius;
    f32 delay_step;

    data = actor_getAdditionalMem(actor, 0);
    func_80103DFC(actor, pos.f);
    ml_vec3f_copy(unk_0.f, pos.f);
    ml_translateAngleDist(unk_0.f, func_800F1DF4(actor->position, (f32 *) data),
                  actor->scale * 60.0f);
    unk_0.pos.y -= actor->scale * 40.0f;
    func_800BBCB8(pos.f, unk_0.f, actor->scale, 10, D_80800CDC_chklungophial);
    _subaddieaudioquick_entrypoint_2(actor, pos.f, D_80800D18_chklungophial);
    _subaddieaudioquick_entrypoint_2(actor, pos.f, D_80800D50_chklungophial);
    if (impact == 1) {
        trail = _subaddiefind_entrypoint_2(0x423, 0);
        if (func_808006B4_chklungophial(actor, pos.f, rot.f)) {
            particle =
                func_800BABB8(0, pos.f, NULL, actor->scale * 0.25f, D_80800D6C_chklungophial);
            func_800BA77C(particle, (s16) rot.pos.x, (s16) rot.pos.y, (s16) rot.pos.z);
            func_800BA22C(particle, 1);
        }
        func_800BABB8(0, pos.f, NULL, actor->scale, D_80800D90_chklungophial);
        _subaddieaudioquick_entrypoint_2(actor, pos.f, D_80800DCC_chklungophial);
        if (trail != NULL) {
            delay = 0.35f;
            for (i = 0; i < 6; i++) {
                angle = rand_fBounded(0.0f, 359.0f);
                radius = rand_fBounded(5.0f, 80.0f);
                ml_vec3f_getVecFromYaw(splash_pos.f, angle, radius);
                ml_vec3f_add(splash_pos.f, pos.f);
                func_80800AEC_chklungophial(trail, splash_pos.f, delay);
                delay_step = rand_fBounded(0.1f, 0.2f);
                delay += delay_step;
            }
        }
    } else {
        func_800BBCB8(pos.f, pos.f, 1.0f, 2, D_80800D28_chklungophial);
    }
    if (data[3] != 0) {
        data[3] = _chlightfader_entrypoint_1(data[3], 1.5f, 2);
    }
    actor_mark_delete(actor);
    actor_disableCollision(actor);
}

// Trace from behind to ahead of the phial; on a hit fill out_pos and out_rot.
s32 func_808006B4_chklungophial(actor, out_pos, out_rot)
Actor *actor;
f32 *out_pos;
f32 *out_rot;
{
    f32 from[3];
    f32 to[3];
    f32 normal[3];
    f32 step;
    f32 *pos;
    pos = actor->position;
    ml_vec3f_copy(from, pos);
    step = time_getDelta() * -6.0f;
    ml_vec3f_translate_scale(from, (f32 *) ((u8 *) actor + 0x28), step);
    ml_vec3f_copy(to, pos);
    step = time_getDelta() * 3.0f;
    ml_vec3f_translate_scale(to, (f32 *) ((u8 *) actor + 0x28), step);
    if (func_800C6A7C(from, to, normal, *(s32 *) ((u8 *) actor + 0x14))) {
        if (func_800F1988(normal, out_rot, out_rot + 1)) {
            out_rot[2] = 0.0f;
            ml_vec3f_copy(out_pos, to);
            return 1;
        }
        if (mlAbsF(normal[0]) < 0.0001f && mlAbsF(normal[2]) < 0.0001f &&
            mlAbsF(normal[1]) > 0.9999f) {
            ml_vec3f_clear(out_rot);
            ml_vec3f_copy(out_pos, to);
            return 1;
        }
    }
    return 0;
}

void func_80800820_chklungophial(s32 unused)
{
}

// Trail actor: ages the sprite records and removes finished ones.
void func_80800828_chklungophial(Actor *actor)
{
    s32 count;
    f32 dt = time_getDelta();
    PhialList1826 *list = (PhialList1826 *) actor_getAdditionalMem(actor, 0);
    PhialRecord1826 *entry = list->entries;
    s32 i = 0;

    while (i < list->count) {
        if (timer_reachedZero_dupe(&entry->data[5])) {
            if (timer_reachedZero_dupe(&entry->data[3]))
                entry->data[4] += dt * 15.0f;
            if (entry->data[4] > 11.0f) {
                // Remove by copying the last record over this one.
                rare_memcpy(entry, &list->entries[list->count - 1], 0x24);
                list->count--;
                continue;
            }
            entry->data[1] += dt * entry->data[7];
        }
        entry++;
        i++;
    }
    if (actor->unk70_10 == 2) {
        count = list->count;
        switch (count) {
            case 0:
                actor_mark_delete(actor);
        }
    }
}

s32 func_80800980_chklungophial(Actor *actor, s32 msg, s32 unused)
{
    Actor *actor_copy;
    if (msg == 0x4f) {
        // Matching: extra temporary needed for the match.
        actor_copy = actor;
        func_80101FDC(actor_copy, 2);
    } else {
        return 0;
    }
    return 1;
}

void func_808009BC_chklungophial(Actor *actor, s32 gfx)
{
    s32 *data;
    s32 i;
    u8 *entry;
    s32 sprite;
    f32 scale[3];
    s32 unk_0;

    data = actor_getAdditionalMem(actor, 0);
    entry = (u8 *) data + 4;
    actor->unk7C_12 = 1;
    if (*data) {
        sprite = asset_load(0x9CF);
        func_800E2588(1);
        func_800E2594(gfx, sprite);
        func_800E24D8(1);
        for (i = 0; i < *data; i++, entry += 0x24) {
            if (*(f32 *) (entry + 0x14) == 0.0f) {
                ml_vec3f_assign_value(scale, *(f32 *) (entry + 0x18), *(f32 *) (entry + 0x18),
                              *(f32 *) (entry + 0x18));
                func_800E2530(*(f32 *) (entry + 0x20));
                func_800E2720(gfx, (s32) *(f32 *) (entry + 0x10), 0, entry, scale, 255);
            }
        }
        func_800E2A14(gfx);
    }
}

// Add a sprite record at pos with the given start delay; 0 when the list is full.
s32 func_80800AEC_chklungophial(Actor *actor, f32 *pos, f32 delay)
{
    f32 *entry;
    PhialParticles26 *list;

    list = actor_getAdditionalMem(actor, 0);
    if (list->count == 50) {
        return 0;
    }
    entry = list->entries[list->count];
    bzero(entry, 0x24);
    ml_vec3f_copy(entry, pos);
    entry[3] = rand_fBounded(0.55f, 1.25f);
    entry[4] = 0.0f;
    entry[5] = delay;
    entry[6] = rand_fBounded(0.85f, 1.15f);
    entry[7] = rand_fBounded(40.0f, 80.0f);
    entry[8] = rand_fBounded(0.0f, 359.0f);
    list->count++;
    return 1;
}

extern void func_80105834();
extern void func_80101870();
extern void func_80108ED0();
extern void func_80107C2C();
int D_80800C30_chklungophial[18] = {0x3320422,
                                    0x7080001,
                                    0x0,
                                    (u32) func_80800204_chklungophial,
                                    (u32) func_80105834,
                                    (u32) func_80101870,
                                    0x0,
                                    0x3F800000,
                                    0x0,
                                    0x44,
                                    0x0,
                                    (u32) func_80108ED0,
                                    0x140000,
                                    (u32) func_80800018_chklungophial,
                                    (u32) func_80107C2C,
                                    0x0,
                                    (u32) func_8080038C_chklungophial,
                                    0x0};
int D_80800C78_chklungophial[18] = {0x3330423,
                                    -0xFFFF,
                                    0x0,
                                    (u32) func_80800828_chklungophial,
                                    (u32) func_80105834,
                                    (u32) func_808009BC_chklungophial,
                                    0x0,
                                    0x0,
                                    0x0,
                                    0x20404,
                                    0x0,
                                    0x0,
                                    0x70C0000,
                                    (u32) func_80800820_chklungophial,
                                    (u32) func_80107C2C,
                                    -0x7FFFDFFE,
                                    (u32) func_80800980_chklungophial,
                                    0x0};
u8 D_80800CC0_chklungophial[12] = {0x0, 0x0, 0x0, 0xFF, 0x0, 0x0, 0x0, 0xFF, 0x0, 0x0, 0x0, 0x80};
u8 D_80800CCC_chklungophial[16] = {0x0, 0x13, 0x6, 0x1, 0x0, 0xD, 0x0, 0xF3,
                                   0x1, 0xC,  0x0, 0x2, 0x0, 0x0, 0x0, 0x0};
u8 D_80800CDC_chklungophial[60] = {
    0x0,  0x1D, 0x7,  0xB0, 0x0,  0x16, 0x5,  0x86, 0x0,  0x2B, 0x1,  0x33, 0x1,  0x99, 0x0,
    0x27, 0x0,  0xC8, 0x0,  0xC8, 0x1,  0x90, 0x1,  0x90, 0x0,  0x2D, 0x1,  0xF4, 0x2,  0x58,
    0x0,  0x1B, 0xFC, 0x18, 0xFC, 0xE0, 0x0,  0x22, 0x1,  0x0,  0x1,  0x33, 0x0,  0x80, 0x0,
    0x99, 0x0,  0x15, 0x0,  0x0,  0x0,  0xCC, 0x0,  0xE,  0x0,  0x1E, 0x0,  0x32, 0x0,  0x0};
u8 D_80800D18_chklungophial[16] = {0x0, 0x13, 0x4, 0x8D, 0x0, 0x18, 0x0, 0xD,
                                   0x1, 0x59, 0x1, 0x73, 0x0, 0x0,  0x0, 0x0};
u8 D_80800D28_chklungophial[40] = {0x0, 0x1D, 0x9, 0xDD, 0x0,  0x22, 0x1,  0x80, 0x2, 0x0,
                                   0x2, 0x0,  0x2, 0x80, 0x0,  0x15, 0x0,  0x0,  0x0, 0x99,
                                   0x0, 0x19, 0x0, 0x0,  0x0,  0x7,  0x0,  0x2B, 0x1, 0x33,
                                   0x1, 0x66, 0x0, 0x20, 0xFF, 0xFF, 0x40, 0xE0, 0x0, 0x0};
u8 D_80800D50_chklungophial[28] = {0x0, 0x13, 0x4, 0xDC, 0x0, 0xD,  0x1, 0x0,  0x1, 0x19,
                                   0x0, 0x15, 0x0, 0x26, 0x0, 0x80, 0x0, 0x66, 0x0, 0x1,
                                   0x3, 0x20, 0xD, 0xAC, 0x0, 0x0,  0x0, 0x0};
u8 D_80800D6C_chklungophial[36] = {0x1, 0x10, 0x0, 0x1D, 0x8, 0x21, 0x0, 0x2B, 0x2, 0x0, 0x2, 0x80,
                                   0x0, 0x22, 0x1, 0x80, 0x2, 0x0,  0x4, 0x80, 0x5, 0x0, 0x0, 0x15,
                                   0x0, 0x0,  0x0, 0x80, 0x0, 0x33, 0x0, 0x3,  0x0, 0x0, 0x0, 0x0};
u8 D_80800D90_chklungophial[60] = {
    0x4,  0x10, 0x0,  0x1D, 0x9, 0xDD, 0x0, 0x1B, 0x0,  0x96, 0x0,  0xAF, 0x0,  0xB,  0x0,
    0x14, 0x0,  0x28, 0x0,  0x0, 0x0,  0x0, 0x0,  0x20, 0xFF, 0xFF, 0xC0, 0x60, 0x0,  0x22,
    0x0,  0x66, 0x0,  0x80, 0x0, 0x99, 0x0, 0xB3, 0x0,  0x15, 0x0,  0x0,  0x0,  0x99, 0x0,
    0x2A, 0x0,  0x0,  0x0,  0xA, 0x1,  0x0, 0x1,  0x80, 0x0,  0xF,  0x0,  0x0,  0x0,  0x0};
u8 D_80800DCC_chklungophial[20] = {0x0, 0x13, 0x4, 0x1F, 0x0, 0x18, 0x0, 0xD, 0x0, 0xA6,
                                   0x0, 0xC0, 0x0, 0x0,  0x0, 0x0,  0x0, 0x0, 0x0, 0x0};
