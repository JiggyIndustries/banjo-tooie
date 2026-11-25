#include "common.h"
#include "core1/1E2B200.h"
#include "core2/1EB2840.h"
#include "core2/1EBA250.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1EDFED0.h"
#include "core2/rand.h"
#include "ch/light/fader.h"
#include "ch/skeletonexplode.h"
#include "core1/1E29B60.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EA1DA0.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDDC40.h"
#include "core2/1EE06E0.h"
#include "core2/1EE1510.h"
#include "core2/1EE5DF0.h"
#include "su/baddieaudioloop.h"
#include "su/baddiejoy.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} LavaGargoyleData;

#define LAVAGARGOYLE_DATA(a) ((LavaGargoyleData *) (a)->actorData)

typedef struct {
    /* 0x00 */ f32 unk0[3];
} LavaGargoyleData2;

#define LAVAGARGOYLE2_DATA(a) ((LavaGargoyleData2 *) (a)->actorData)

s32 func_8010C710_raw();

typedef struct {
    u8 pad[0x48];
    f32 f48;
    u8 pad4C[8];
    f32 f54;
    f32 f58;
    u8 pad5C[8];
    u8 pad64 : 7;
    u8 flag : 1;
} GargS;
typedef struct {
    s32 rgb[3];
} GargoyleLightColor;
typedef union {
    s32 local_0;
    s16 local_1[2];
} GargoyleMessage37;
extern u8 _chlavagargoyle_entrypoint_1[];
typedef struct {
    u8 pad_0[0x64];
    u32 pad_1 : 2;
    u32 unk_0 : 1;
    u32 pad_2 : 29;
    u8 pad_3[0x10];
    u32 pad_4 : 29;
    u32 unk_1 : 1;
    u32 pad_5 : 2;
} Mass63GargoyleFlags;
extern int func_8010D12C(s32, f32[3], f32, s32);
extern int func_800BF340(f32 *, f32 *, f32 *, s32, f32);
int func_80800B8C_chlavagargoyle();
s32 func_8080064C_chlavagargoyle();
void func_8080099C_chlavagargoyle();

void func_80800054_chlavagargoyle(Actor *actor);
void func_80800000_chlavagargoyle(GargS *state);
s32 func_80800394_chlavagargoyle(Actor *actor, s32 msg, s32 arg);
void func_808006EC_chlavagargoyle(Actor *actor);
s32 func_80800A2C_chlavagargoyle(Actor *actor, s32 msg, GargoyleMessage37 arg);

ActorAnimation D_80800CF0_chlavagargoyle[5] = {{0.0f, 0, 0}, {1.0f, 0x434, 68}, {1.0f, 0x434, 10}, {1.0f, 0x434, 68}, {1.0f, 0x434, 68}};
u32 D_80800D18_chlavagargoyle[5] = {0x20000, 0x30000, 0x30003, 0x40000, 0x10000};
s16 D_80800D2C_chlavagargoyle[8] = {19, 1009, 22, 25000, 10, 256, 0, 0};
s16 D_80800D3C_chlavagargoyle[32] = {
    29, 2525, 43, 256, 640, 22, 4096, 34, 384, 512, 1152, 1536, 21, 0, 38, 25, 0, 7, 45, 50, 100,
    32, -30841, -30816, 10, -100, 25, -100, 100, 75, 100, 0
};
ActorData D_80800D7C_chlavagargoyle = {
    269, 1025, 0x900, 1, D_80800CF0_chlavagargoyle, func_80800054_chlavagargoyle, func_80105834,
    func_80101870, 0x1F40, 0, 0.0f, 0, 0, {{128, 544}}, NULL, func_80108ED0, 0, 0,
    func_80800000_chlavagargoyle, func_80107C2C, {{-32734, 17425}}, func_80800394_chlavagargoyle,
    D_80800D18_chlavagargoyle
};
s16 D_80800DC4_chlavagargoyle[6] = {19, 1155, 10, 256, 0, 0};
s16 D_80800DD0_chlavagargoyle[28] = {
    29, 2510, 22, 4608, 50, 2, 21, 0, 153, 34, 409, 512, 307, 409, 43, 166, 166, 27, 300, 300, 24,
    0, 0, 6400, 6400, 23, 128, 0
};
s16 D_80800E08_chlavagargoyle[30] = {
    29, 2506, 22, 4096, 50, 2, 21, 25, 243, 34, 128, 256, 0, 0, 43, 256, 256, 27, 500, 500, 24, 0,
    11, 3840, 3840, 31, -24416, -24576, 0, 0
};
GargoyleLightColor D_80800E44_chlavagargoyle = {0xFF, 0x78, 0x32};
s16 D_80800E50_chlavagargoyle[36] = {
    29, 2192, 7, 2, 4, 128, 22, 5510, 43, 512, 640, 45, 250, 500, 27, -1000, -800, 35, 115, 39,
    -400, -400, 400, 400, 21, 0, 204, 14, 1, 10, 49, -10, 0, 51, 1, 0
};
s16 D_80800E98_chlavagargoyle[32] = {
    29, 2525, 43, 512, 640, 22, 4096, 34, 128, 256, 1152, 1536, 21, 89, 89, 25, 0, 7, 44, -100, 100,
    -100, 100, 200, 100, 32, -28291, 25770, 14, 1, 10, 0
};
s16 D_80800ED8_chlavagargoyle[36] = {
    29, 2510, 22, 4608, 50, 2, 21, 76, 230, 34, 102, 102, 25, 25, 43, 192, 192, 27, 400, 400, 24, 0,
    0, 3840, 3840, 23, 128, 44, 0, 100, 0, 0, 200, 0, 0, 0
};
ActorData D_80800F20_chlavagargoyle = {266, 1026, 0x890, 1, NULL, func_808006EC_chlavagargoyle, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, NULL, func_80107C2C, {{0,
    0}}, func_80800A2C_chlavagargoyle, NULL};

void func_80800000_chlavagargoyle(GargS *state)
{
    state->flag = 1;
    state->f58 = rand_fBounded(5.0f, 8.0f);
    func_80105010(state);
    state->f54 = state->f48;
}

void func_80800054_chlavagargoyle(Actor *actor)
{
    Unkfunc_800E0960_1 *head_bone;
    f32 anim_progress;
    f32 player_pos[3];
    func_8010C908(actor, actor->position);
    if (!((Mass63GargoyleFlags *) actor)->unk_1) {
        switch (actor->unk70_10) {
            case 1:
                if (((Mass63GargoyleFlags *) actor)->unk_0) {
                    if (func_8080064C_chlavagargoyle(actor) &&
                        _subaddiejoy_entrypoint_6(actor, 1)) {
                        func_80102424(actor, 2);
                    }
                } else if (timer_reachedZero_dupe(&actor->unk58) &&
                           func_8080064C_chlavagargoyle(actor)) {
                    func_80102424(actor, 2);
                }
                break;
            case 2:
                anim_progress = func_80101F24(actor);
                if (func_80101DDC(actor)) {
                    if (((Mass63GargoyleFlags *) actor)->unk_0) {
                        actor->unk58 = 4.0f;
                    } else {
                        actor->unk58 = rand_fBounded(5.0f, 8.0f);
                    }
                    func_80102424(actor, 1);
                    _subaddieaudioloop_entrypoint_2(actor);
                } else if (anim_progress <= 0.35f) {
                    _subaddieaudioloop_entrypoint_5(actor, actor->position, 1, 2500,
                                                    D_80800D2C_chlavagargoyle);
                    _subaddieaudioloop_entrypoint_0(
                        actor, ml_map_f(anim_progress, 0.0f, 0.35f, 0.8f, 0.9f));
                } else if (anim_progress >= 0.65f) {
                    _subaddieaudioloop_entrypoint_5(actor, actor->position, 1, 2500,
                                                    D_80800D2C_chlavagargoyle);
                    _subaddieaudioloop_entrypoint_0(
                        actor, ml_map_f(anim_progress, 0.65f, 1.0f, 0.9f, 0.8f));
                } else {
                    _subaddieaudioloop_entrypoint_2(actor);
                }
                if (func_80101E14(actor, 0.18f) && func_8080064C_chlavagargoyle(actor)) {
                    func_80108B04(actor, 0);
                    func_800C4140(0xA63B5DD1, actor->position, 0xFA000FA);
                }
            case 3:
                break;
        }
    }
    head_bone = func_8010262C(actor->unk0, 2);
    // Turn the head bone toward the player.
    if (head_bone) {
        character_getCoords(character_getActiveIndex(), player_pos);
        actor->unk54 =
            ml_absNormalizeAngle_f(func_800F1DF4(actor->position, player_pos) - actor->rotation[1]);
        actor->unk54 = ml_normalizeAngle_f(
            ml_clamp_f(actor->unk54, ml_absNormalizeAngle_f(-75.0f), ml_absNormalizeAngle_f(75.0f)));
        actor->unk50 = func_800F1FF0(actor->unk50, actor->unk54, 0.5f, 1.0f, 7.0f);
        func_800E0AFC(head_bone, 0x12, -1.0f, 0.0f, actor->unk50, 0.0f);
    }
}

s32 func_80800394_chlavagargoyle(Actor *actor, s32 msg, s32 arg)
{
    Actor *fireball;
    f32 dir[2];
    f32 player_pos[3];
    f32 *fireball_pos;
    f32 offset[3];
    f32 push[3];
    f32 len;

    switch (msg) {
        // Fire: spawn the fireball (actor 0x402) aimed at the player.
        case 0x3D:
            fireball = func_80108528(0x402, actor->position, 0, &actor);
            character_getCoords(character_getActiveIndex(), player_pos);
            fireball_pos = fireball->position;
            fireball->unk58 = ml_vec3f_distance(fireball_pos, player_pos) / 1100.0f;
            func_8010D12C(character_getActiveIndex(), player_pos, fireball->unk58, 0);
            len = ml_vec3f_distance(fireball_pos, player_pos);
            fireball->unk58 = len / 1100.0f;
            LAVAGARGOYLE_DATA(fireball)->unk1C =
                ml_map_f(len, 300.0f, 3000.0f, 100.0f, 600.0f);
            func_800F18FC(fireball_pos, player_pos, dir);
            func_800EEBF0(LAVAGARGOYLE_DATA(fireball)->unk10, dir, 1100.0f);
            return 1;
        // Hit by egg: gargoyle is destroyed via skeletonexplode.
        case 0x40:
            ml_vec3f_getVecFromYaw(offset, actor->rotation[1] - 180.0f, 400.0f);
            ml_vec3f_add(offset, actor->position);
            _chskeletonexplode_entrypoint_6(actor, offset, 0x902, actor->unk0->unk16);
            func_80107070(actor, 2);
            func_80102424(actor, 3);
            return 1;
        case 1:
            actor->unk58 = 4.0f;
            func_80102424(actor, 1);
            return 1;
        case 2:
            func_80102424(actor, 1);
            return 1;
        case 0x97:
            len = func_80103EAC(actor);
            ml_vec3f_getVecFromYaw(push, actor->rotation[1], len);
            push[1] += 2.0f * len;
            func_80101010(push);
            return 1;
        case 0xF:
            _chskeletonexplode_entrypoint_4(func_80106790(func_80101080()), 2);
            func_800BBCB8(actor->position, LAVAGARGOYLE2_DATA(actor)->unk0, 1.0f, 2,
                          D_80800D3C_chlavagargoyle);
            func_800C4140(0x7FFB5C13, actor->position, 0x04B000FA);
            func_800C4140(0x7FFB5C17, actor->position, 0x04B000FA);
            return 1;
        default:
            return 0;
    }
}

// Returns nonzero when the player is in firing range.
s32 func_8080064C_chlavagargoyle(actor)
Actor *actor;
{
    f32 range;

    range = (f32) func_8010C710_raw();

if (func_8010CD88(actor, 45.0f, 75.0f) == 0) {
    return 0;
}

if (range >= 9000000.0f || range < 90000.0f) {
    return 0;
}

return func_800F6478(character_getActiveIndex());
}

ActorData* chlavagargoyle_entrypoint_0()
{
    return &D_80800D7C_chlavagargoyle;
}
void func_808006EC_chlavagargoyle(Actor *actor)
{
    s32 dist;
    f32 prev_pos[3];
    f32 hit_normal[3];

    dist = func_8010C754();

if (timer_reachedValueInc(&LAVAGARGOYLE_DATA(actor)->unkC, 3.0f)) {
    func_80800B8C_chlavagargoyle(actor, actor->position, actor->position);
    return;
}

ml_vec3f_copy(prev_pos, actor->position);

if (LAVAGARGOYLE_DATA(actor)->unkC <= actor->unk58) {
    ml_vec3f_translate_scale(LAVAGARGOYLE_DATA(actor)->unk0, LAVAGARGOYLE_DATA(actor)->unk10, time_getDelta());
    ml_vec3f_assign_value(actor->position, LAVAGARGOYLE_DATA(actor)->unk0[0],
                  LAVAGARGOYLE_DATA(actor)->unk0[1] +
                      LAVAGARGOYLE_DATA(actor)->unk1C *
                          func_80013970(ml_map_f(LAVAGARGOYLE_DATA(actor)->unkC, 0.0f,
                                                      actor->unk58, 0.0f, 180.0f)),
                  LAVAGARGOYLE_DATA(actor)->unk0[2]);
} else {

LAVAGARGOYLE_DATA(actor)->unk10[1] += -2000.0f * time_getDelta();
ml_vec3f_translate_scale(actor->position, LAVAGARGOYLE_DATA(actor)->unk10, time_getDelta());
}
func_8080099C_chlavagargoyle(actor, actor->position);
_subaddieaudioloop_entrypoint_4(actor, actor->position, dist < 1000,
                                D_80800DC4_chlavagargoyle);
_subaddieaudioloop_entrypoint_0(actor, ml_map_f((f32) dist, 1000.0f, 0.0f, 0.8f, 1.1f));
if (func_8001210C(1)) {
    func_800BBCB8(actor->position, NULL, actor->scale, 1, D_80800DD0_chlavagargoyle);
    func_800BBCB8(actor->position, NULL, actor->scale, 1, D_80800E08_chlavagargoyle);
}
if (func_800BF340(prev_pos, actor->position, hit_normal, 0x20020, func_80103EAC(actor))) {
    ml_vec3f_assign_value(LAVAGARGOYLE_DATA(actor)->unk0, actor->position[0], actor->position[1] + 50.0f,
                  actor->position[2]);
    func_800C8CB8(actor->unk14, LAVAGARGOYLE_DATA(actor)->unk0);
    ml_getdiff_vec3f(LAVAGARGOYLE_DATA(actor)->unk0, actor->position, prev_pos);
    func_800EFDE8(LAVAGARGOYLE_DATA(actor)->unk0, LAVAGARGOYLE_DATA(actor)->unk0, hit_normal);
    ml_getdiff_vec3f(LAVAGARGOYLE_DATA(actor)->unk0, actor->position, LAVAGARGOYLE_DATA(actor)->unk0);
    func_80800B8C_chlavagargoyle(actor, actor->position,
                                 LAVAGARGOYLE_DATA(actor)->unk0);
}
actor->rotation[1] += actor->unk54 * time_getDelta();
actor->rotation[0] += actor->unk50 * time_getDelta();
}

void func_8080099C_chlavagargoyle(Actor *actor, f32 *pos)
{
    s32 flicker;
    GargoyleLightColor color = D_80800E44_chlavagargoyle;
    flicker = rand_iBounded(0, 10);
    func_800C8CB8(actor->unk14, pos);
    color.rgb[0] -= flicker;
    color.rgb[1] -= flicker;
    func_800C8E84(actor->unk14, color.rgb);
}

s32 func_80800A2C_chlavagargoyle(Actor *actor, s32 msg, GargoyleMessage37 arg)
{
    f32 light_size[2];
    f32 *pos;

    switch (msg) {
        case 0x3E:
            pos = LAVAGARGOYLE_DATA(actor)->unk0;
            character_getCoords(character_getActiveIndex(), pos);
            func_80800B8C_chlavagargoyle(actor, actor->position, pos);
            return 1;
        case 0x40:
            func_80800B8C_chlavagargoyle(actor, actor->position, LAVAGARGOYLE_DATA(actor)->unk0);
            return 1;
        case 0x95:
            actor->scale = 0.5f;
            actor->unk54 = rand_fBounded(180.0f, 360.0f);
            actor->unk50 = rand_fBounded(180.0f, 360.0f);
            pos = actor->position;
            ml_vec3f_copy(LAVAGARGOYLE_DATA(actor)->unk0, pos);
            LAVAGARGOYLE_DATA(actor)->unkC = 0.0f;
            light_size[0] = func_80103EAC(actor) * 10.0f;
            light_size[1] = func_80103EAC(actor) * 15.0f;
            actor->unk14 = func_800C8A98();
            func_800C8F64(actor->unk14, 3);
            func_800C8D4C(actor->unk14, light_size);
            func_800C8FE0(actor->unk14, 1);
            func_800C8CB8(actor->unk14, pos);
            return 1;
    }
    return 0;
}

int func_80800B8C_chlavagargoyle(actor, pos, target)
Actor *actor;
f32 *pos;
f32 *target;
{
    Emitter *emitter;

    emitter = func_800B53A4(6);
    func_800BA544(emitter, &_chlavagargoyle_entrypoint_1);
    func_800BABB8(emitter, pos, pos, actor->scale,
                  D_80800E50_chlavagargoyle);
    func_800BA22C(emitter, 6);
    func_800BBCB8(pos, pos, actor->scale, 2,
                  D_80800E98_chlavagargoyle);
    func_800C4140(0x7FFB5C13, actor->position, 0x04B000FA);
    func_800C4140(0x7FFB5C17, actor->position, 0x04B000FA);
    _subaddieaudioloop_entrypoint_2(actor);
    _chlightfader_entrypoint_1(actor->unk14, 1.5f, 5);
    func_800FFA88(actor->unk0);
}

void chlavagargoyle_entrypoint_1(s32 unk_0, s32 pos)
{
    func_800BBCB8(pos, 0, 1.0f, 1, &D_80800ED8_chlavagargoyle);
}

ActorData* chlavagargoyle_entrypoint_2()
{
    return &D_80800F20_chlavagargoyle;
}
