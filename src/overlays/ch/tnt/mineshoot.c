#include "common.h"
#include "ca/pod.h"
#include "core1/init.h"
#include "core1/trig.h"
#include "core1/bamotor.h"
#include "ba/activeplayer.h"
#include "core2/gameloop.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/abilityprogress.h"
#include "core2/vtx/gclights.h"
#include "core2/hudtimer.h"
#include "core2/collectable.h"
#include "core2/minigamerecords.h"
#include "core2/huditem.h"
#include "core2/gamestate.h"
#include "core2/asset.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/vec3farray.h"
#include "core2/model/modelRender.h"
#include "core2/nc/camera_motor2.h"
#include "core2/sprite/render.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlgeom.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/character.h"
#include "core2/collision.h"
#include "core2/musicplayer.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/actormodel.h"
#include "core2/baddiemem.h"
#include "core2/actorlist.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "core2/actormove.h"
#include "core2/actorplayer.h"
#include "core2/rand.h"
#include "gc/cubesearch.h"
#include "gc/frontend.h"
#include "gc/goto.h"
#include "gl/cutDll.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddierouteDll.h"
#include "su/baddieskeleton.h"
#include "su/subgame.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} TntMineshootData;

#define TNTMINESHOOT_DATA(a) ((TntMineshootData *) (a)->actorData)

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} TntMineshootData2;

#define TNTMINESHOOT2_DATA(a) ((TntMineshootData2 *) (a)->actorData)

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 state;
    /* 0x02 */ u8 pad2[2];
    /* 0x04 */ u8 mode;
    /* 0x05 */ u8 pad5[3];
    /* 0x08 */ f32 time;
    /* 0x0C */ u8 padC[8];
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 pad15[3];
    /* 0x18 */ RouteResult unk18;
} MineShootState;
typedef struct MineEntry {
    s32 f00;
    s16 f04;
    s16 f06;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
} MineEntry;
extern void func_800FE820(f32);
// The additional memory of actor 700.
typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 padD[3];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ f32 unk14;
} TntMineshootMem;
extern f32 func_800CEA60(s32);
int func_80801974_chtntmineshoot(Actor *actor, s32 dialog_id);
void func_80800440_chtntmineshoot(Actor *actor, s32 mode);
void func_80800BCC_chtntmineshoot(Actor *actor);
void func_80800BF4_chtntmineshoot(Actor *actor, s32 state);
void func_80800C90_chtntmineshoot(Actor *actor);
int func_80801A18_chtntmineshoot(Actor *actor, s32 dialog_id, s32 param_2);
void func_80801F90_chtntmineshoot(Actor **actor, s32 kind);
s32 func_808021C4_chtntmineshoot(Actor *actor);
void func_808022A8_chtntmineshoot(Actor *actor, s32 hit);
void func_80802320_chtntmineshoot(Actor *actor);
void func_80800830_chtntmineshoot(Actor *actor, s32 state);
void func_80801318_chtntmineshoot(Actor *actor);
void func_8080146C_chtntmineshoot(Actor *actor);
void func_80801A54_chtntmineshoot(Actor *actor, s32 dialog_id, s32 answer);
s32 func_80800AD0_chtntmineshoot(Actor *actor);
s32 func_808004BC_chtntmineshoot(Actor *actor, s32 state);

void func_80800280_chtntmineshoot(Actor *actor);
void func_808006D0_chtntmineshoot(Actor *actor, GraphicsBuffers *param_1);
void func_80800228_chtntmineshoot(Actor *actor);
s32 func_808005AC_chtntmineshoot(Actor *actor, s32 event, s32 event_arg);
void func_808011D4_chtntmineshoot(Actor *actor);
void func_80801604_chtntmineshoot(Actor *actor);
void func_80800E10_chtntmineshoot(Actor *actor);
s32 func_80801714_chtntmineshoot(Actor *actor, s32 event, s32 event_arg);
void func_80801D6C_chtntmineshoot(Actor *actor);
void func_80801C18_chtntmineshoot(Actor *arg0);
void func_80801C10_chtntmineshoot(Actor *arg0);
s32 func_80801DEC_chtntmineshoot(Actor *actor, s32 event, s32 event_arg);
void func_80802198_chtntmineshoot(Actor *actor);
void func_80802148_chtntmineshoot(Actor *actor, GraphicsBuffers *param_1);
void func_80802140_chtntmineshoot(Actor *arg0);

ActorAnimation D_80802550_chtntmineshoot[6] = {
    {0.0f, 0, 0},
    {1.0f, ASSET_41D_ANIM_DYNAMITE_WALK, 10},
    {1.0f, ASSET_41D_ANIM_DYNAMITE_WALK, 74},
    {1.0f, ASSET_41D_ANIM_DYNAMITE_WALK, 10},
    {1.0f, ASSET_41D_ANIM_DYNAMITE_WALK, 0},
    {1.0f, ASSET_41D_ANIM_DYNAMITE_WALK, 0},
};
s16 D_80802580_chtntmineshoot[8] = {19, SFX_4D5_UNKNOWN, 22, 14000, 1, 300, 2000, 0};
s16 D_80802590_chtntmineshoot[6] = {19, SFX_416_HITTING_AN_ENEMY_2, 1, 300, 2000, 0};
s16 D_8080259C_chtntmineshoot[6] = {19, SFX_4A2_SHWOOP, 1, 300, 2000, 0};
s16 D_808025A8_chtntmineshoot[18] = {12, 80, 35, 960, 43, 480, 528, 21, 179, 204, 29, ASSET_9BB_SPRITE_PROP_UNKNOWN, 24, 0, 9, 3072, 3072, 0};
s16 D_808025CC_chtntmineshoot[8] = {0x13, SFX_413_EXPLOSION_1, 0x18, 0x1, 0x12C, 0xBB8, 0x0, 0x0};
s16 D_808025DC_chtntmineshoot[14] = {2, 774, 519, 22, 32000, 21, 25, 640, 256, 19, SFX_4A9_UNKNOWN, 10, 256, 0};
s16 D_808025F8_chtntmineshoot[38] = {
    29, ASSET_9CA_SPRITE_SMOKE_3, 24, 0, 10, 3200, 5120, 44, 0, 0, 0, 0, 30, 0, 10, -200, 0, -200, 200, 0, 200, 22, 16,
    34, 256, 640, 512, 1280, 21, 25, 230, 30, 50, 50, 43, 768, 768, 0
};
s16 D_80802644_chtntmineshoot[38] = {
    29, ASSET_9BB_SPRITE_PROP_UNKNOWN, 24, 0, 9, 3072, 3072, 44, 0, 0, 0, 0, 30, 0, 10, -200, 0, -200, 200, 0, 200, 22, 16,
    34, 256, 640, 512, 1280, 21, 25, 230, 30, 50, 50, 43, 768, 768, 0
};
ActorData D_80802690_chtntmineshoot = {MARKER_16B_GGM_DYNAMITE, PROP_2BE_GGM_DYNAMITE, ASSET_8FC_MODEL_DYNAMITE, 1, D_80802550_chtntmineshoot, func_80800280_chtntmineshoot, func_80105834,
    func_808006D0_chtntmineshoot, 0x7D0, 0, 1.0f, 0, 0, {{4, 35}}, NULL, func_80108ED0,
    0x24, 0, func_80800228_chtntmineshoot, actor_new, {{-32768, 1028}}, func_808005AC_chtntmineshoot,
    NULL};
ActorData D_808026D8_chtntmineshoot = {MARKER_158_GENERIC, PROP_2BC_GGM_ORDNANCE_STORAGE_CONTROLLER, 0, 1, NULL, func_808011D4_chtntmineshoot, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 0}}, func_80801604_chtntmineshoot, NULL, 0x18, 0, func_80800E10_chtntmineshoot,
    actor_new, {{-32768, 1538}}, func_80801714_chtntmineshoot, NULL};
extern s16 D_8080272C_chtntmineshoot[36];

void func_80800000_chtntmineshoot(Actor *actor)
{
    sfx_playCommandList(actor->position, D_80802590_chtntmineshoot);
    sfx_playCommandList(actor->position, D_8080259C_chtntmineshoot);
}

void func_8080003C_chtntmineshoot(Actor *actor)
{
    func_800BBCB8(actor->position, 0, 1.0f, 4, D_808025A8_chtntmineshoot);
}

void func_80800078_chtntmineshoot(f32 *pos, f32 param_1)
{
    f32 player_pos[3];

    if (pos != NULL) {
        sfx_playCommandList(pos, D_808025CC_chtntmineshoot);
        if (param_1 != 0.0f)
            func_800E1610(0, 50.0f, param_1, pos);
    } else {
        character_getCoords(character_getActiveIndex(), player_pos);
        sfx_playCommandList(player_pos, D_808025CC_chtntmineshoot);
        if (param_1 != 0.0f)
            func_800E1610(0, 50.0f, param_1, player_pos);
    }
    func_800187B4(0, 0.5f, 2.0f, 0.5f);
}

void func_80800150_chtntmineshoot(Actor *actor)
{
    _subaddieaudioloop_entrypoint_4(actor, actor->position, 1, D_808025DC_chtntmineshoot);
    actor->unk5F = 0;
}

void func_80800188_chtntmineshoot(f32 *pos)
{
    f32 center[3];
    u32 player;
    if (pos) {
        ml_vec3f_copy(center, pos);
    } else {
        player = character_getActiveIndex();
        character_getCoords(player, center);
        ml_translateAngleDist(center, character_getYaw(player), 200.0f);
    }
    func_800BBCB8(center, 0, 1.0f, 1, D_808025F8_chtntmineshoot);
    func_800BBCB8(center, 0, 1.0f, 1, D_80802644_chtntmineshoot);
}

void func_80800228_chtntmineshoot(Actor *actor)
{
    MineShootState *route = actor_getAdditionalMem(actor, 0);
    func_80800BCC_chtntmineshoot(actor);
    func_80800440_chtntmineshoot(actor, 0);
    _subaddierouteDll_entrypoint_3(actor, &route->unk18, actor->position);
}

// Walking TNT: per-frame behaviour.
void func_80800280_chtntmineshoot(Actor *actor)
{
    MineShootState *route;
    s32 hit_flags;

    route = actor_getAdditionalMem(actor, 0);
    hit_flags = func_80800AD0_chtntmineshoot(actor);
    switch (actor->unk70_10) {
        case 1:
            if (func_8010D248()) {
                func_808004BC_chtntmineshoot(actor, 2);
            }
            actor->unk54 = func_8010CD28(actor);
            func_80102BF8(actor, 0.1f, 4.0f, 360.0f);
            break;
        case 2:
            hit_flags &= 4;
            if (hit_flags) {
                TNTMINESHOOT_DATA(actor)->unkC = 0.0f;
            }
            if (route->unk14 == 4) {
                if (hit_flags) {
                    actor->unk54 =
                        ml_normalizeAngle_f(actor->rotation[1] + rand_fBounded(140.0f, 220.0f));
                    func_808004BC_chtntmineshoot(actor, 3);
                } else {
                    func_808004BC_chtntmineshoot(actor, 1);
                }
            }
            break;
        case 3:
            func_80102BF8(actor, 0.75f, 4.0f, 360.0f);
            if (actor->unk54 == actor->rotation[1]) {
                func_808004BC_chtntmineshoot(actor, 1);
            }
            break;
        case 4:
            func_80800000_chtntmineshoot(actor);
            actor_queueSpawnCall(actor, 4);
            break;
        case 5:
            func_8080003C_chtntmineshoot(actor);
            actor_queueSpawnCall(actor, 5);
    }
    func_8008FB10(actor->position, func_80103EF4(actor), 0.0f, func_80103EAC(actor));
}

void func_80800440_chtntmineshoot(Actor *actor, s32 mode)
{
    MineShootState *data_tmp;

    data_tmp = actor_getAdditionalMem(actor, 0);
    if (data_tmp->unk0 != 2) {
        if (mode != 0) {
            if ((mode == 1) || (mode == 2)) {
                _subaddieDll_entrypoint_4(actor, 1);
            }
        } else {
            _subaddieDll_entrypoint_4(actor, 0);
        }
        data_tmp->unk0 = (u8) mode;
    }
}

s32 func_808004BC_chtntmineshoot(Actor *actor, s32 state)
{
    switch (state) {
        case 2:
            func_80102424(actor, state);
            func_80800830_chtntmineshoot(actor, 1);
            break;
        case 4:
            func_80102424(actor, 4);
            func_80800830_chtntmineshoot(actor, 2);
            actor_disableCollision(actor);
            func_80800440_chtntmineshoot(actor, 2);
            break;
        case 5:
            func_80102424(actor, 5);
            func_80800830_chtntmineshoot(actor, 2);
            actor_disableCollision(actor);
            func_80800440_chtntmineshoot(actor, 2);
            func_800187B4(0, 0.5f, 2.0f, 0.75f);
        default:
            func_80102424(actor, state);
    }
    return 1;
}

s32 func_808005AC_chtntmineshoot(Actor *actor, s32 event, s32 event_arg)
{
    switch (event) {
        case EVENT_95_ACTOR_SPAWNED:
            _subaddierouteDll_entrypoint_1(actor);
            break;
        case EVENT_0A_TRIGGER:
            func_80800BF4_chtntmineshoot(actor, 1);
            break;
        case EVENT_05_EXPLODE:
            func_808004BC_chtntmineshoot(actor, 5);
            break;
        case EVENT_40_ACTOR_KILLED:
            event_sendToActorsOfType(PROP_2BC_GGM_ORDNANCE_STORAGE_CONTROLLER, EVENT_05_EXPLODE, 0);
            func_808004BC_chtntmineshoot(actor, 5);
            func_80800078_chtntmineshoot(actor->position, 0.95f);
            break;
        case EVENT_3F_ACTOR_HIT:
            event_sendToActorsOfType(PROP_2BC_GGM_ORDNANCE_STORAGE_CONTROLLER, EVENT_4F_FINISHED, 0);
            func_808004BC_chtntmineshoot(actor, 4);
            func_80800BF4_chtntmineshoot(actor, 2);
            break;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            if (actor->unk7C_12)
                func_80801F90_chtntmineshoot(&actor, event_arg);
            actor_mark_delete(actor);
        default:
            return 0;
    }
    return 1;
}

void func_808006D0_chtntmineshoot(Actor *actor, GraphicsBuffers *param_1)
{
    MineShootState *data = actor_getAdditionalMem(actor, 0);
    ImageStruct *unk_0;
    f32 color[3];

    modelRender_setAppendageVisibility(3, data->state != 2);
    if (data->mode)
        modelRender_setEnvColor(actor->unk98, actor->unk99, actor->unk9A,
                      actor->alpha);
    actor_draw(actor, param_1);
    if (actor->unk7C_12) {
        func_80800C90_chtntmineshoot(actor);
        if (data->state == 1) {
            actor->unk50 += 1.0f;
            if (actor->unk50 >= 16.0f)
                actor->unk50 = 0.0f;
            func_800DBEFC(func_80104130(), 4, TNTMINESHOOT_DATA(actor)->unk0);
            unk_0 = asset_load(ASSET_9C6_SPRITE_GI_UNKNOWN);
            ml_vec3f_assign_value(color, 0.5f, 0.5f, 0.5f);
            func_800E2588(1);
            func_800E24D8(1);
            func_800E2AA4(param_1, unk_0, (s32) actor->unk50, 0, TNTMINESHOOT_DATA(actor)->unk0, color);
        }
    }
}

void func_80800830_chtntmineshoot(Actor *actor, s32 state)
{
    MineShootState *data;
    f32 duration;
    f32 jump_speed;
    f32 dist_factor;
    f32 player_pos[3];

    data = actor_getAdditionalMem(actor, 0);
    switch (state) {
        case 1:
            character_getCoords(character_getActiveIndex(), player_pos);
            dist_factor = ml_min_f(ml_vec3f_distance(player_pos, actor->position), 2000.0f) * 0.0005f;
            TNTMINESHOOT_DATA(actor)->unkC = actor->scale * (1.0f - dist_factor) * 500.0f;
            duration = dist_factor * 0.6699999571f + 0.33f;
            jump_speed = (dist_factor * 200.0f + 200.0f) * actor->scale;
            ml_vec3f_assign_value(TNTMINESHOOT_DATA(actor)->unk10, 0.0f, jump_speed, 0.0f);
            TNTMINESHOOT_DATA(actor)->unk1C = (-jump_speed - jump_speed) / duration;
            duration += dist_factor * 0.5f;
            func_80101CDC(actor, duration);
            sfx_playCommandList(actor->position, D_80802580_chtntmineshoot);
            func_80800440_chtntmineshoot(actor, 1);
            break;
        case 2:
            if (TNTMINESHOOT_DATA(actor)->unk10[1] > 0.0f) {
                TNTMINESHOOT_DATA(actor)->unk10[1] = 0.0f;
            }
            break;
        case 3:
            ml_vec3f_clear(TNTMINESHOOT_DATA(actor)->unk10);
            TNTMINESHOOT_DATA(actor)->unk1C = 0.0f;
            break;
        case 4:
            ml_vec3f_clear(TNTMINESHOOT_DATA(actor)->unk10);
            TNTMINESHOOT_DATA(actor)->unk1C = 0.0f;
            TNTMINESHOOT_DATA(actor)->unkC = 0.0f;
            func_80800440_chtntmineshoot(actor, 0);
    }
    data->unk14 = state;
}

s32 func_80800A1C_chtntmineshoot(Actor *actor)
{
    s32 hit_flags;
    MineShootState *route;

    route = actor_getAdditionalMem(actor, 0);
    actor->unk54 = ml_normalizeAngle_f(func_8010CD28(actor) + 180.0f);
    _subaddierouteDll_entrypoint_7(actor, &route->unk18, actor->rotation[1], actor->unk54,
                                   200.0f, 0x4000);
    func_80102BF8(actor, 0.1f, 4.0f, 100.0f);
    hit_flags = func_8010B990(actor, 0x325);
    hit_flags |= func_8010B990(actor, 0x4004);
    return hit_flags;
}

s32 func_80800AD0_chtntmineshoot(Actor *actor)
{
    // Matching: _pad and speed only exist for the match.
    s32 _pad;

    s32 hit_flags;
    f32 *speed;
    s32 flags_a;
    s32 flags_b;
    int state;
    MineShootState *data;
    data = actor_getAdditionalMem(actor, 0);
    hit_flags = 0;
    speed = &TNTMINESHOOT_DATA(actor)->unkC;
    state = data->unk14;
    switch (state) {
        case 4:
            break;

        case 1:
            flags_a = func_80800A1C_chtntmineshoot(actor);
            hit_flags = flags_a;
            if (flags_a & 8) {
                func_80800830_chtntmineshoot(actor, 3);
            }
            break;

        case 2:
            TNTMINESHOOT_DATA(actor)->unkC = *speed * 0.5f;
            flags_b = func_80800A1C_chtntmineshoot(actor);
            hit_flags = flags_b;
            if (flags_b & 8) {
                func_80800830_chtntmineshoot(actor, 4);
            }
            break;

        case 3:
            TNTMINESHOOT_DATA(actor)->unkC = TNTMINESHOOT_DATA(actor)->unkC * 0.5f;
            hit_flags = func_80800A1C_chtntmineshoot(actor);
            if (func_80101DDC(actor) != 0) {
                func_80800830_chtntmineshoot(actor, 4);
            }
    }

    return hit_flags;
}

void func_80800BCC_chtntmineshoot(Actor *actor)
{
    MineShootState *data;
    data = actor_getAdditionalMem(actor, 0);
    data->state = 0;
    data->mode = 0;
}

void func_80800BF4_chtntmineshoot(Actor *actor, s32 state)
{
    MineShootState *data;
    data = actor_getAdditionalMem(actor, 0);
    data->state = state;
    switch (state) {
        case 0:
            data->mode = 0;
            break;
        case 1:
            if (rand_i() & 1)
                data->mode = 1;
            else
                data->mode = 2;
            data->time = rand_f();
            break;
        case 2:
            data->mode = 3;
    }
}

// Warning flash: fades the actor color.
void func_80800C90_chtntmineshoot(Actor *actor)
{
    MineShootState *data;
    f32 dt;
    f32 level;
    data = actor_getAdditionalMem(actor, 0);
    dt = time_getDelta();
    switch (data->mode) {
        case 2:
            data->time -= dt * 4.0f;
            if (data->time < 0.0f) {
                data->time = 0.0f;
                data->mode = 1;
            }
            break;
        case 1:
            data->time += dt * 4.0f;
            if (data->time > 1.0f) {
                data->time = 1.0f;
                data->mode = 2;
            }
            break;
        case 3:
            data->time += dt * 4.0f;
            if (data->time > 1.0f) {
                data->time = 1.0f;
                data->mode = 0;
            }
    }
    level = data->time * 224.0f;
    actor->unk98 = 255 - (s32) (level * 0.5f);
    actor->unk9A = actor->unk99 = (s32) level + 31;
    actor->alpha = 255;
}

ActorData* chtntmineshoot_entrypoint_0(void)
{
    return &D_80802690_chtntmineshoot;
}
void func_80800E10_chtntmineshoot(Actor *actor)
{
    TntMineshootMem *data = actor_getAdditionalMem(actor, 0);
    data->unkC = sfxsource_createSfxsourceAndReturnIndex();
    sfxSource_setunk43_7ByIndex(data->unkC, 3);
    func_800C431C(data->unkC, 0);
    _susubgame_entrypoint_11(0);
}

// Controller state change.
void func_80800E64_chtntmineshoot(Actor *actor, s32 state)
{
    TntMineshootMem *data;
    s32 player;
    s32 pad[2];
    s32 dialog_id;

    data = actor_getAdditionalMem(actor, 0);
    if (state != actor->unk70_10) {
        switch (state) {
            case 2:
                data->unk4 = 0;
                func_800D2498(0x102, data->unk0, 0);
                break;
            case 3:
                _gcfrontend_entrypoint_9(0x63);
                func_800CE8D8(0, actor->unk74_7, actor->unk74_7);
                func_800CE88C(0, 1);
                event_sendToActorsOfType(PROP_2BE_GGM_DYNAMITE, EVENT_0A_TRIGGER, 0);
                break;
            case 4:
                func_800FE820(1.0f);
                data->unk4 = 1;
                _susubgame_entrypoint_11(0);
                func_80801974_chtntmineshoot(actor, ASSET_FA2_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_COMPLETE);
                break;
            case 5:
                data->unk4 = 2;
                data->unk10 = 0;
                _susubgame_entrypoint_11(0);
                break;
            case 7:
                _susubgame_entrypoint_11(0);
                func_800D284C(0xCC);
                func_800D284C(0x102);
                break;
            case 8:
                player = character_getActiveIndex();
                func_800F49D4(player, 0, 0);
                func_800F7B9C(player, 0x8F);
                func_800F7B9C(player, 0x62);
                func_800F7C58(player, 0x61, 0);
                func_80801974_chtntmineshoot(actor, minigameRecords_get(RECORD_95_ORDNANCE_STORAGE_TIME) ? ASSET_FB3_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_BEST_TIME : ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN);
                func_800F7F98(character_getActiveIndex(), 1);
                break;
            case 9:
                data->unk4 = 0;
                data->unk8 = 0.0f;
                func_800D2498(0xCC, (s32) data->unk8, 0);
                func_800D2498(0x102, data->unk0, 0);
                event_sendToActorsOfType(PROP_2BE_GGM_DYNAMITE, EVENT_0A_TRIGGER, 0);
                break;
            case 11:
                switch (minigameRecords_submit(1, RECORD_95_ORDNANCE_STORAGE_TIME, (s32) data->unk8)) {
                    case -1:
                        dialog_id = ASSET_FB6_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_NO_NEW_RECORD;
                        break;
                    case 0:
                        dialog_id = ASSET_FB5_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_RECORD_EQUALED;
                        break;
                    case 1:
                        dialog_id = ASSET_FB4_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_NEW_RECORD;
                        break;
                }
                func_80801974_chtntmineshoot(actor, dialog_id);
                break;
            case 10:
                data->unk10 = 0;
                break;
            case 12:
                func_80801974_chtntmineshoot(actor, ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN);
        }
        func_80101FDC(actor, state);
    }
}

void func_80801128_chtntmineshoot(Actor *actor)
{
    f32 time_left;
    f32 value;

    time_left = func_800CEA60(0);
    if (time_left > 10.0f) {
        value = ml_map_f(time_left, actor->unk74_7, 0.0f, 1.0f, 1.4f);
    } else {
        value = ml_map_f(time_left, 10.0f, 0.0f, 1.4f, 1.55f);
    }
    func_800FE820(value);
}

void func_808011D4_chtntmineshoot(Actor *actor)
{
    TntMineshootMem *data;

    data = actor_getAdditionalMem(actor, 0);
    switch (actor->unk70_10) {
        case 2:
            func_800D24E8(0x102, data->unk0, 0);
            break;
        case 3:
            func_800D24E8(0x102, data->unk0, 0);
            func_80801128_chtntmineshoot(actor);
            if (func_800CEAD0(0))
                func_80800E64_chtntmineshoot(actor, 5);
            break;
        case 5:
            func_80801318_chtntmineshoot(actor);
            break;
        case 9:
            data->unk8 =
                ml_min_f(data->unk8 + time_getDelta(), 999.0f);
            func_800D2498(0x102, data->unk0, 0);
            func_800D2498(0xCC, (s32) data->unk8, 0);
            break;
        case 11:
            func_800D2498(0xCC, (s32) data->unk8, 0);
            break;
        case 10:
            func_8080146C_chtntmineshoot(actor);
    }
}

void func_80801318_chtntmineshoot(Actor *actor)
{
    TntMineshootMem *data;
    f32 player_pos[3];

    data = actor_getAdditionalMem(actor, 0);
    character_getCoords(character_getActiveIndex(), player_pos);
    switch (data->unk10) {
        case 0:
            sfxsource_set_position(data->unkC, actor->position);
            sfxsource_setSfxId(data->unkC, SFX_414_ALARMCLOCK);
            sfxsource_setVolume(data->unkC, 0x7FFF);
            func_800C3BDC(data->unkC);
            actor->unk58 = 1.0f;
            data->unk10 = 1;
            break;
        case 1:
            if (timer_reachedZero(&actor->unk58)) {
                sfxSource_triggerCallbackByIndex(data->unkC);
                event_sendToActorsOfType(PROP_2BE_GGM_DYNAMITE, EVENT_05_EXPLODE, 0);
                func_80801974_chtntmineshoot(actor, ASSET_FA3_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_LOSE);
                data->unk10 = 2;
            }
            break;
        case 2:
            func_80800078_chtntmineshoot(NULL, 0.95f);
            func_80800188_chtntmineshoot(NULL);
            actor->unk58 = rand_fBounded(0.67f, 1.0f);
            data->unk10 = 3;
            break;
        case 3:
            if (timer_reachedZero(&actor->unk58))
                data->unk10 = 2;
    }
}

void func_8080146C_chtntmineshoot(Actor *actor)
{
    TntMineshootMem *data;
    f32 player_pos[3];
    data = actor_getAdditionalMem(actor, 0);
    character_getCoords(character_getActiveIndex(), player_pos);
    switch (data->unk10) {
        case 0:
            sfxsource_set_position(data->unkC, actor->position);
            sfxsource_setSfxId(data->unkC, SFX_414_ALARMCLOCK);
            sfxsource_setVolume(data->unkC, 0x7FFF);
            func_800C3BDC(data->unkC);
            actor->unk58 = 1.0f;
            data->unk10 = 1;
            data->unk14 = 5.0f;
            break;
        case 1:
            if (timer_reachedZero(&actor->unk58)) {
                sfxSource_triggerCallbackByIndex(data->unkC);
                event_sendToActorsOfType(PROP_2BE_GGM_DYNAMITE, EVENT_05_EXPLODE, 0);
                data->unk10 = 2;
            }
            break;
        case 2:
            func_80800078_chtntmineshoot(0, 0.95f);
            func_80800188_chtntmineshoot(0);
            actor->unk58 = rand_fBounded(0.67f, 1.0f);
            data->unk10 = 3;
            break;
        case 3:
            if (timer_reachedZero(&data->unk14)) {
                func_80800078_chtntmineshoot(0, 0.95f);
                func_80800150_chtntmineshoot(actor);
                data->unk10 = 4;
                actor->unk58 = 1.0f;
            } else if (timer_reachedZero(&actor->unk58)) {
                data->unk10 = 2;
            }
            break;
        case 4:
            if (timer_reachedZero(&actor->unk58)) {
                func_80800E64_chtntmineshoot(actor, 0xC);
            }
    }
}

void func_80801604_chtntmineshoot(Actor *actor)
{
    TntMineshootMem *data;
    data = actor_getAdditionalMem(actor, 0);
    _susubgame_entrypoint_11(0);
    func_800D284C(0x102);
    if (data->unkC != 0) {
        sfxsource_freeSfxsourceByIndex(data->unkC);
        data->unkC = 0;
    }
}

s32 func_80801658_chtntmineshoot(Actor **actor_ref)
{
    Actor *actor;
    Unk80132ED0 *unk_0;
    Prop *found[20];
    s32 count;
    s32 i;

    actor = *actor_ref;
    unk_0 = actor->unk0;
    if (!collectable_isSpawned(JIGGY_F_GGM_ORDNANCE_STORAGE, TYPE_1_JIGGY) || game_isReplayMinigame()) {
        count = _gccubesearch_entrypoint_9(PROP_2BA_FIRST_PERSON_SPAWN_POINT, found, 20);
    } else {
        count = 0;
    }
    for (i = 0; i < count; i++) {
        func_801085CC(PROP_2BE_GGM_DYNAMITE, found[i]->position, found[i]->FlagOrRotation);
    }
    *actor_ref = actorList_getFromMarker(unk_0);
    return count;
}

s32 func_80801714_chtntmineshoot(Actor *actor, s32 event, s32 event_arg)
{
    TntMineshootMem *remaining;
    s32 count_a;
    s32 count_b;
    s32 skip_state;
    s32 end_state;
    s32 player;

    remaining = actor_getAdditionalMem(actor, 0);
    switch (event) {
        case EVENT_49_MAP_LOADED:
            if (game_isReplayMinigame()) {
                count_a = func_80801658_chtntmineshoot(&actor);
                ((TntMineshootMem *) actor_getAdditionalMem(actor, 0))->unk0 = count_a;
                func_80800E64_chtntmineshoot(actor, 8);
            } else if (!collectable_isSpawned(JIGGY_F_GGM_ORDNANCE_STORAGE, TYPE_1_JIGGY)) {
                count_b = func_80801658_chtntmineshoot(&actor);
                ((TntMineshootMem *) actor_getAdditionalMem(actor, 0))->unk0 = count_b;
                func_80800E64_chtntmineshoot(actor, 2);
            } else {
                remaining->unk0 = 0;
            }
            break;
        case EVENT_05_EXPLODE:
            skip_state = game_isReplayMinigame() ? 0xA : 5;
            func_80800E64_chtntmineshoot(actor, skip_state);
            player = character_getActiveIndex();
            func_800F7F98(player, 1);
            break;
        case EVENT_4F_FINISHED:
            if (--remaining->unk0) {
                if (!game_isReplayMinigame() && actor->unk70_10 == 2)
                    func_80800E64_chtntmineshoot(actor, 3);
                if (actor->unk70_10 == 3)
                    func_800FC660(0xE);
            } else {
                end_state = game_isReplayMinigame() ? 0xB : 4;
                func_800FC660(0x10);
                func_80800E64_chtntmineshoot(actor, end_state);
            }
            break;
        case EVENT_30_ACTOR_DIALOG_GET_VALUE:
            return func_80801A18_chtntmineshoot(actor, ((s16 *) &event_arg)[0],
                                                ((s16 *) &event_arg)[1]);
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80801A54_chtntmineshoot(actor, ((s16 *) &event_arg)[0], ((s16 *) &event_arg)[1]);
            break;
        case EVENT_9F_PLAYER_DIED:
            func_80800E64_chtntmineshoot(actor, 7);
            break;
        case EVENT_96_PLAYER_RESPAWN:
            if (!game_isReplayMinigame())
                return 0;
            func_80800E64_chtntmineshoot(actor, 0xC);
            break;
        default:
            return 0;
    }
    return 1;
}

int func_80801974_chtntmineshoot(Actor *actor, s32 dialog_id)
{
    s32 unk_0;

    unk_0 = 7;
    switch (dialog_id) {
        case ASSET_FA2_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_COMPLETE:
        case ASSET_FA3_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_LOSE:
        default:
            func_800F7F98(character_getActiveIndex(), 1);
            break;
        case ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN:
        case ASSET_FB3_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_BEST_TIME:
            unk_0 = 0x23;
            break;
        case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
            unk_0 = 0x144;
        case ASSET_FA4_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_RETRY:
            break;
    }
    _subaddiedialog_entrypoint_11(actor->unk0, dialog_id, unk_0, 0, ZOOMBOX_SPRITE_3F_BULLION_BILL);
    return 1;
}

int func_80801A18_chtntmineshoot(Actor *actor, s32 dialog_id, s32 param_2)
{
    if (dialog_id == ASSET_FB3_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_BEST_TIME) {
        return minigameRecords_get(RECORD_95_ORDNANCE_STORAGE_TIME);
    }
    return 0;
}

void func_80801A54_chtntmineshoot(Actor *actor, s32 dialog_id, s32 answer)
{
    switch (dialog_id) {
        case ASSET_FA3_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_LOSE:
            func_80800078_chtntmineshoot(0, 0.95f);
            func_80800150_chtntmineshoot(actor);
            game_setMapTransitionWithStyle(1, 5);
            _gcgoto_entrypoint_1(0x163, 3);
            break;
        case ASSET_FA2_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_COMPLETE:
            _glcutDll_entrypoint_6(0x163, 0x18);
            break;
        case ASSET_FB3_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_BEST_TIME:
            func_80801974_chtntmineshoot(actor, ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN);
            break;
        case ASSET_CEC_DIALOG_MINIGAME_COUNTDOWN:
            func_800F7F98(character_getActiveIndex(), 0);
            func_80800E64_chtntmineshoot(actor, 9);
            break;
        case ASSET_FB4_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_NEW_RECORD:
        case ASSET_FB5_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_RECORD_EQUALED:
        case ASSET_FB6_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_NO_NEW_RECORD:
            func_80800E64_chtntmineshoot(actor, 0xC);
            break;
        case ASSET_CEB_DIALOG_MINIGAME_PLAY_AGAIN:
            func_800F7F98(character_getActiveIndex(), 0);
            if (answer > 0)
                _gcfrontend_entrypoint_11();
            else
                _gcfrontend_entrypoint_10();
    }
}

ActorData* chtntmineshoot_entrypoint_1(void)
{
    return &D_808026D8_chtntmineshoot;
}
void func_80801BA0_chtntmineshoot(void)
{
    f32 pos[3] = {1e+02f, -25.0f, 3e+03f};
    func_800BBCB8(pos, 0, 1.0f, 2, D_8080272C_chtntmineshoot);
    func_800E1610(0, 20.0f, 0.9f, pos);
}

s16 D_8080272C_chtntmineshoot[36] = {
    29, ASSET_9DC_SPRITE_SMOKE_2, 24, 0, 0, 3927, 4807, 1, -20, -20, -50, 20, -40, -50, 44, -20, 100, -300, 20, 200,
    -400, 22, 11264, 34, 256, 450, 640, 768, 21, 40, 220, 43, 1026, 1026, 0, 0
};
ActorData D_80802774_chtntmineshoot = {MARKER_158_GENERIC, PROP_2BD_GGM_ORDNANCE_STORAGE_ENTRANCE_TRIGGER, 0, 1, NULL, func_80801D6C_chtntmineshoot, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 0}}, func_80801C18_chtntmineshoot, NULL, 0, 0, func_80801C10_chtntmineshoot,
    actor_new, {{-32768, 514}}, func_80801DEC_chtntmineshoot, NULL};
MineEntry D_808027BC_chtntmineshoot[4] = {
    {2, 0, ASSET_84B_MODEL_GGM_TNT_PART_1, -1000.0f, -500.0f, 50.0f, 50.0f, 0.0f, 0.0f, 500.0f, 500.0f, 45.0f, 45.0f},
    {3, 0, ASSET_84C_MODEL_GGM_TNT_PART_2, -1000.0f, -500.0f, 20.0f, 50.0f, 100.0f, 200.0f, 300.0f, 500.0f, 90.0f, 180.0f},
    {4, 0, ASSET_84B_MODEL_GGM_TNT_PART_1, -1000.0f, -500.0f, 50.0f, 50.0f, 0.0f, 0.0f, 750.0f, 750.0f, 180.0f, 180.0f},
    {
        5, 0, ASSET_84C_MODEL_GGM_TNT_PART_2, -2000.0f, -1000.0f, 20.0f, 50.0f, 200.0f, 400.0f, 500.0f, 1250.0f, 180.0f,
        360.0f
    },
};
s16 D_8080287C_chtntmineshoot[36] = {
    272, 21, 0, 51, 44, -30, 60, -30, 30, 100, 30, 27, -20, 30, 10, -10, 0, -10, 10, 0, 10, 34, 15,
    25, 35, 46, 43, 76, 128, 21, 102, 179, 22, 4, 0, 0
};
s16 D_808028C4_chtntmineshoot[16] = {272, 29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 34, 51, 128, 25, 38, 21, 0, 51, 43, 66, 128, 0, 0};
ActorData D_808028E4_chtntmineshoot = {MARKER_158_GENERIC, PROP_2C3_GGM_TNT_DEBRIS, ASSET_84C_MODEL_GGM_TNT_PART_2, 1, NULL, func_80802198_chtntmineshoot, func_80105834, func_80802148_chtntmineshoot,
    0, 0, 0.0f, 0, 0, {{0, 64}}, NULL, NULL, 0, 0, func_80802140_chtntmineshoot,
    actor_new, {{-32768, 1026}}, NULL, NULL};

void func_80801C10_chtntmineshoot(Actor *arg0) 
{
}
void func_80801C18_chtntmineshoot(Actor *arg0) 
{
}
// Entrance trigger: puts the player into first-person mode.
void func_80801C20_chtntmineshoot(Actor *actor)
{
    if (!actor->unk74_18) {
        actor->unk74_18 = 1;
        if (actor->unk70_10 != 3) {
            switch (map_getCurrentExit()) {
                case 3:
                    func_800C964C(6);
                    func_80801BA0_chtntmineshoot();
                    func_80800078_chtntmineshoot(0, 0.25f);
                    func_80101FDC(actor, 4);
                    _capod_entrypoint_13(actor->unk0, 0, 7, 0x2000);
                    break;
                case 2:
                    func_80101FDC(actor, 4);
                    _capod_entrypoint_13(actor->unk0, 0, 2, 0x2000);
                    break;
                case 1:
                    if (ability_getValue(ABILITY_15_BREEGULL_BLASTER) && character_getTransform(0) == TRANSFORM_1_BK && !flag_getAndSetValue(FLAG2_6B9_GGM_ORDNANCE_STORAGE_BREEGULL_BLASTER_CUTSCENE, 1)) {
                        func_80101FDC(actor, 2);
                        _capod_entrypoint_13(actor->unk0, 0, 5, 0x2020);
                        func_800F49D4(character_getActiveIndex(), (s32 (*)()) _bsfirstp_entrypoint_18, 0);
                    }
            }
        }
    }
}

void func_80801D6C_chtntmineshoot(Actor *actor)
{
    func_80801C20_chtntmineshoot(actor);
    switch (actor->unk70_10) {
        case 2:
            break;
        case 3:
            if (timer_reachedZero(&actor->unk58)) {
                collectable_spawnItem(JIGGY_F_GGM_ORDNANCE_STORAGE, TYPE_1_JIGGY, 0, 1, 0);
                func_80101FDC(actor, 1);
            }
        case 4:
            break;
    }
}

s32 func_80801DEC_chtntmineshoot(Actor *actor, s32 event, s32 event_arg)
{
    switch (event) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (actor->unk70_10 == 4) {
                func_800F7F98(character_getActiveIndex(), 0);
                func_800F7B9C(character_getActiveIndex(), 0x73);
                func_80101FDC(actor, 1);
                if (!collectable_isSpawned(JIGGY_F_GGM_ORDNANCE_STORAGE, TYPE_1_JIGGY)) {
                    if (map_getCurrentExit() == 2) {
                        func_80801974_chtntmineshoot(actor, ASSET_FAB_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_COWARD);
                    } else {
                        func_80801974_chtntmineshoot(actor, ASSET_FA4_DIALOG_BULLION_BILL_ORDNANCE_STORAGE_RETRY);
                    }
                }
            }
            return 3;
        case EVENT_49_MAP_LOADED:
            if (_glcutDll_entrypoint_19(0x18)) {
                _capod_entrypoint_13(actor->unk0, 0, 0, 0x900);
                func_80101FDC(actor, 3);
                actor->unk58 = 0.15f;
                return 1;
            }
            break;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_800F7F98(character_getActiveIndex(), 0);
            return 1;
        case EVENT_77_PLAYER_ENTERED_FIRST_PERSON:
            if (actor->unk70_10 == 2) {
                func_800F7B9C(event_arg, 0x73);
                func_80101FDC(actor, 1);
                _capod_entrypoint_14();
                func_800F7B9C(character_getActiveIndex(), 0x99);
                return 1;
            }
    }
    return 0;
}

ActorData* chtntmineshoot_entrypoint_2(void)
{
    return &D_80802774_chtntmineshoot;
}
// Spawns the 5 debris pieces (actor 0x2C3) of an explosion.
void func_80801F90_chtntmineshoot(Actor **actor, s32 kind)
{
    s32 i;
    s32 table_index;
    Actor *obj;
    f32 vec[3];
    Actor *spawned;
    MineEntry *base;
    MineEntry *entry;
    f32 angle;
    s32 *color_ptr;

    base = D_808027BC_chtntmineshoot;
    if (kind == 4) {
        table_index = 0;
    } else {
        table_index = 1;
    }
    base += table_index * 2;
    entry = base;
    angle = (*actor)->rotation[1];

    // Matching: "entry = base + 1" is needed for the match.
    for (i = 0; i < 5;) {
        spawned = spawn_child_actor(PROP_2C3_GGM_TNT_DEBRIS, actor);
        color_ptr = (s32 *) &(*actor)->unk98;
        *(s32 *) &spawned->unk98 = *color_ptr;
        func_80101FDC(spawned, entry->f00);
        func_80103140(spawned, entry->f06, spawned->unk0->unk16);
        TNTMINESHOOT_DATA(spawned)->unk1C = entry->f08;
        spawned->unk54 = entry->f0C;
        spawned->rotation[1] = rand_fBounded(-30.0f, 30.0f) + angle;
        angle = angle + 72.0f;
        ml_vec3f_getVecFromYaw(vec, spawned->rotation[1], entry->f10);
        vec[1] = entry->f14;
        ml_vec3f_add(spawned->position, vec);
        vec[1] = 0.0f;
        ml_vec3f_getVectorOfMagnitude(TNTMINESHOOT_DATA(spawned)->unk10, vec, rand_fBounded(entry->f18, entry->f1C));
        TNTMINESHOOT_DATA(spawned)->unk10[1] = rand_fBounded(entry->f20, entry->f24);
        spawned->unk50 = rand_fBounded(entry->f28, entry->f2C);
        entry = base + 1;
        i++;
    }
}

void func_80802140_chtntmineshoot(Actor *arg0) 
{
}
void func_80802148_chtntmineshoot(Actor *actor, GraphicsBuffers *param_1)
{
    modelRender_setEnvColor(actor->unk98, actor->unk99, actor->unk9A, actor->alpha);
    actor_draw(actor, param_1);
    func_80802320_chtntmineshoot(actor);
}

void func_80802198_chtntmineshoot(Actor *actor)
{
    s32 hit;
    hit = func_808021C4_chtntmineshoot(actor);
    func_808022A8_chtntmineshoot(actor, hit);
}

s32 func_808021C4_chtntmineshoot(Actor *actor)
{
    CollisionTri *hit;
    f32 new_pos[3];
    f32 dt;
    f32 step[3];
    f32 normal[3];

    dt = time_getDelta();
    TNTMINESHOOT2_DATA(actor)->unk10[1] += TNTMINESHOOT2_DATA(actor)->unk1C * dt;
    if (TNTMINESHOOT2_DATA(actor)->unk10[1] < actor->unk54) {
        TNTMINESHOOT2_DATA(actor)->unk10[1] = actor->unk54;
    }
    ml_getScaledVec3f(step, TNTMINESHOOT2_DATA(actor)->unk10, dt);
    ml_vec3f_sum(new_pos, actor->position, step);
    hit = func_800FAB50(actor->position, new_pos, normal, 0x024200A1, 15.0f);
    if (hit != NULL) {
        func_800F059C(TNTMINESHOOT2_DATA(actor)->unk10, TNTMINESHOOT2_DATA(actor)->unk10, normal);
    }
    ml_vec3f_copy(actor->position, new_pos);
    return hit != NULL ? 1 : 0;
}

void func_808022A8_chtntmineshoot(Actor *actor, s32 hit)
{
    f32 angle;
    if (hit) {
        if (func_800F1EA4(TNTMINESHOOT2_DATA(actor)->unk10, &angle))
            actor->rotation[1] = angle;
        ml_vec3f_apply_scale(TNTMINESHOOT2_DATA(actor)->unk10, 0.8f);
        _subaddiefade_entrypoint_3(actor);
    }
    actor->rotation[0] += actor->unk50 * time_getDelta();
}

void func_80802320_chtntmineshoot(Actor *actor)
{
    f32 pos[3];
    Emitter *fx_a;
    Emitter *fx_b;

    switch (actor->unk70_10) {
        case 5:
            if (!(rand_i() & 3) &&
                _subaddieskeleton_entrypoint_2(actor->unk0, 4, pos)) {
                fx_a = func_800BABB8(0, pos, NULL, 1.0f, D_8080287C_chtntmineshoot);
                func_800BA3FC(fx_a, globalTimer_getTime() & 1 ? ASSET_9E3_SPRITE_ORANGE_SPARKLE : ASSET_9E2_SPRITE_GOLD_SPARKLE);
                func_800BA22C(fx_a, 1);
            }
            break;
        case 3:
            if ((rand_i() & 0xF) < 3U &&
                _subaddieskeleton_entrypoint_2(actor->unk0, 4, pos)) {
                fx_b = func_800BABB8(0, pos, NULL, 1.0f, D_808028C4_chtntmineshoot);
                func_800BA4B0(fx_b, actor->alpha);
                func_800BA22C(fx_b, 1);
            }
    }
}

ActorData* chtntmineshoot_entrypoint_3(void)
{
    return &D_808028E4_chtntmineshoot;
}
