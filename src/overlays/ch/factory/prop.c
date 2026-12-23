#include "common.h"
#include "core1/trig.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/actorlist.h"
#include "core2/rand.h"
#include "ca/pod.h"
#include "ch/doormake.h"
#include "ba/activeplayer.h"
#include "core2/sfx/source.h"
#include "core2/timescore.h"
#include "core2/viewport.h"
#include "core2/map/gsworld.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actoranim.h"
#include "core2/actorcollision.h"
#include "gl/cutDll.h"
#include "gl/id.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiefade.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 pad1[3];
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 pad5[7];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
} FactoryPropData;

#define FACTORYPROP_DATA(a) ((FactoryPropData *) (a)->actorData)

// A view of an Actor: unk44 is rotation[0].
typedef struct {
    /* 0x00 */ u8 pad0[0x44];
    /* 0x44 */ f32 unk44;
} ChFactoryProp;
extern void _chfactoryprop_entrypoint_3(s32, Vtx *, Vtx *, s32, Unk80132ED0 *);
void func_80800988_chfactoryprop(Actor *param_0);
void func_80800324_chfactoryprop(Actor *actor);
void func_80800674_chfactoryprop(Actor *actor);
extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);

void func_80800070_chfactoryprop(Actor *prop);
void func_808001D8_chfactoryprop(Actor *prop);
void func_80800024_chfactoryprop(Actor *prop);
s32 func_80800214_chfactoryprop(Actor *prop, s32 msg, s32 param_2);
void func_80800B44_chfactoryprop(Actor *door);

ActorData D_80800C20_chfactoryprop = {MARKER_317_GI_FAN_1, PROP_3B2_GI_FAN_1, ASSET_744_MODEL_GI_FAN_1, 1, NULL, func_80800070_chfactoryprop, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 5120}}, func_808001D8_chfactoryprop, NULL, 0, 0, func_80800024_chfactoryprop,
    actor_new, {{-32760, 9234}}, func_80800214_chfactoryprop, NULL};
ActorData D_80800C68_chfactoryprop = {MARKER_318_GI_FAN_2, PROP_3B3_GI_FAN_2, ASSET_745_MODEL_GI_FAN_2, 1, NULL, func_80800070_chfactoryprop, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 17408}}, NULL, NULL, 0, 0, func_80800024_chfactoryprop,
    actor_new, {{-32760, 9234}}, func_80800214_chfactoryprop, NULL};
ActorData D_80800CB0_chfactoryprop = {MARKER_0AC_DOOR, PROP_4FE_GI_PROP_DOOR, ASSET_887_MODEL_GI_DOOR, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 1024}}, NULL, NULL, 0, 0, func_80800B44_chfactoryprop, actor_new,
    {{-32760, 11282}}, _chdoor_eventHandler, NULL};
s16 D_80800CF8_chfactoryprop[8] = {19, SFX_4A3_WIND_LOOP, 10, 204, 2, 20, 0, 0};
s16 D_80800D08_chfactoryprop[6] = {518, 19, SFX_635_GI_FAN_1_LOOP, 2, 3, 0};
s16 D_80800D14_chfactoryprop[8] = {774, 19, SFX_3FF_CLAW_SWIPE, 29, 30, 2, 17, 0};
s16 D_80800D24_chfactoryprop[14] = {518, 19, SFX_4BF_COGS_ROTATING, 10, 179, 2, 3, 0, 0, 0, 0, 0, 0, 0};

ActorData* chfactoryprop_entrypoint_0(void)
{
    return &D_80800C20_chfactoryprop;
}
ActorData* chfactoryprop_entrypoint_1(void)
{
    return &D_80800C68_chfactoryprop;
}
ActorData* chfactoryprop_entrypoint_2(void)
{
    return &D_80800CB0_chfactoryprop;
}
void func_80800024_chfactoryprop(Actor *prop)
{
    FACTORYPROP_DATA(prop)->unk1C = 1.0f;
    FACTORYPROP_DATA(prop)->unkC = 1.0f;
    _subaddiefade_entrypoint_14(prop);
    func_8010A63C(prop);
    prop->rotation[0] = 30.0f;
}

// Matching: reading rotation[0] through ChFactoryProp is needed for the match.
void func_80800070_chfactoryprop(Actor *prop)
{
    f32 dt;
    f32 speed;
    dt = time_getDelta();
    if (FACTORYPROP_DATA(prop)->unk10 > 0.0f) {
        if (prop->unk6C_9 == PROP_3B2_GI_FAN_1) {
            func_80800674_chfactoryprop(prop);
        } else {
            func_80800988_chfactoryprop(prop);
        }
    } else {
        _subaddieaudioloop_entrypoint_2(prop);
    }
    switch (prop->unk70_10) {
        case 1:
            prop->rotation[0] = ml_normalizeAngle_f((FACTORYPROP_DATA(prop)->unk10 * dt) + ((ChFactoryProp *) prop)->unk44);
            func_80800324_chfactoryprop(prop);
            break;

        case 2:
            speed = func_800F15F8(FACTORYPROP_DATA(prop)->unk10, 0, 40.0f * dt);
            FACTORYPROP_DATA(prop)->unk10 = speed;
            prop->rotation[0] = ml_normalizeAngle_f((speed * dt) + ((ChFactoryProp *) prop)->unk44);
            if (FACTORYPROP_DATA(prop)->unk10 == 0.0f) {
                func_80101FDC(prop, 3);
            }
    }

    if (func_801065A4(prop) != NULL) {
        _glid_entrypoint_0(func_801065A4(prop), 1, (GlIdRunFunc) _chfactoryprop_entrypoint_3, prop->unk0);
    }
}

void func_808001D8_chfactoryprop(Actor *prop)
{
    FACTORYPROP_DATA(prop)->unk0 =
        _subaddieaudioloop_entrypoint_3(FACTORYPROP_DATA(prop)->unk0);
    FACTORYPROP_DATA(prop)->unk4 =
        _subaddieaudioloop_entrypoint_3(FACTORYPROP_DATA(prop)->unk4);
}

s32 func_80800214_chfactoryprop(Actor *prop, s32 msg, s32 param_2)
{
    switch (msg) {
        case EVENT_49_MAP_LOADED:
            if (_glcutDll_entrypoint_19(0x45) == 0) {
                return 0;
            } else {
                func_80101FDC(prop, 2);
                if (prop->unk6C_9 == PROP_3B2_GI_FAN_1) {
                    _capod_entrypoint_13(prop->unk0, 0, 3, 0x2910);
                }
            }
            break;
        case EVENT_4F_FINISHED:
            func_80101FDC(prop, 2);
            break;
        case EVENT_95_ACTOR_SPAWNED:
            FACTORYPROP_DATA(prop)->unk4 = 0;
            FACTORYPROP_DATA(prop)->unk0 = 0;
            if ((flag_getValue(FLAG_18C_GI_WELDAR_DEFEATED) != 0) && (_glcutDll_entrypoint_19(0x45) == 0) &&
                (_glcutDll_entrypoint_20() == 0)) {
                func_80101FDC(prop, 3);
                FACTORYPROP_DATA(prop)->unk10 = 0.0f;
            } else {
                FACTORYPROP_DATA(prop)->unk10 = 400.0f;
                FACTORYPROP_DATA(prop)->unk14 = 0.0f;
            }
    }
    return 0;
}

// Fan variant 0x3B2: blows the player along +x with distance falloff.
void func_80800324_chfactoryprop(Actor *actor)
{
    f32 velocity[3];
    f32 player_pos[3];
    f32 dx;
    f32 wind;
    f32 dt;
    s32 active;
    s32 volume;
    if (actor->unk6C_9 != PROP_3B2_GI_FAN_1)
        return;
    activePlayer_getCoords(player_pos);
    if (player_pos[2] > 1700.0f || player_pos[2] < -1700.0f)
        return;
    dx = player_pos[0] - actor->position[0];
    if (dx <= -100.0f)
        wind = ml_map_f(dx, -500.0f, -100.0f, 0.0f, 800.0f);
    else
        wind = ml_map_f(dx, -100.0f, 4000.0f, 800.0f, 0.0f);
    dt = time_getDelta();
    FACTORYPROP_DATA(actor)->unk14 =
        func_800F15F8(FACTORYPROP_DATA(actor)->unk14, 0.0f, dt * 400.0f);
    if (player_pos[0] < 1300.0f && player_pos[0] > 0.0f && player_pos[1] < actor->position[1])
        FACTORYPROP_DATA(actor)->unk14 = 600.0f;
    func_80090794(velocity);
    ml_translateAngleDist(velocity, 90.0f, (FACTORYPROP_DATA(actor)->unk14 + wind) * dt);
    func_800907C0(velocity);
    active = FACTORYPROP_DATA(actor)->unk14 + wind > 240.0000153f;
    if (active || (!active && FACTORYPROP_DATA(actor)->unk4)) {
        volume = ml_map_f(FACTORYPROP_DATA(actor)->unk14 + wind, 0.0f, 800.0f, 8000.0f,
                                22000.0f);
        FACTORYPROP_DATA(actor)->unk4 = _subaddieaudioloop_entrypoint_7(
            FACTORYPROP_DATA(actor)->unk4, player_pos, active, D_80800CF8_chfactoryprop,
            actor->unk70_0);
        if (FACTORYPROP_DATA(actor)->unk4 != 0)
            sfxsource_setVolume(FACTORYPROP_DATA(actor)->unk4, volume);
    }
}

// Vertex callback: sets vertex alpha from the actor's value.
void chfactoryprop_entrypoint_3(s32 param_0, Vtx *param_1, Vtx *verts, s32 count,
                                Unk80132ED0 *ctx)
{
    f32 alpha_f;
    Vtx *end;
    u8 alpha;

    alpha_f = func_800F12D4(FACTORYPROP_DATA(actorList_getFromMarker(ctx))->unk10, 0.0f, 160.0f, 0, 64.0f);
    end = verts + count;
    if (verts < end) {
        alpha = alpha_f;
        do {
            verts->v.cn[3] = alpha;
            verts++;
        } while (verts < end);
    }
}

void func_80800674_chfactoryprop(Actor *actor)
{
    f32 pitch;
    Vec3f player_pos;
    f32 dx;
    f32 *pos;
    s32 volume;
    s32 flags;

    if (!func_800DB9B0()) {
        flags = character_getFloorProperties(character_getActiveIndex());
        activePlayer_getCoords(player_pos.f);
        if (flags & 0x08000000) {
            FACTORYPROP_DATA(actor)->unk1C = 0.3f;
        } else if (flags & 0x30000000) {
            FACTORYPROP_DATA(actor)->unk1C =
                ml_map_f(player_pos.pos.z, -1200.0f, -2400.0f, 1.0f, 0.3f);
        } else {
            FACTORYPROP_DATA(actor)->unk1C = 1.0f;
        }
    } else {
        FACTORYPROP_DATA(actor)->unk1C = 1.0f;
        viewport_getPosition_vec3f(player_pos.f);
    }
    FACTORYPROP_DATA(actor)->unkC = func_800F15F8(
        FACTORYPROP_DATA(actor)->unkC, FACTORYPROP_DATA(actor)->unk1C, time_getDelta());
    dx = actor->position[0] - player_pos.pos.x;
    if (dx < 0.0f) {
        volume = ml_map_f(dx, 0.0f, -8000.0f, 32767.0f, 14000.0f);
    } else {
        volume = ml_map_f(dx, 0.0f, 2000.0f, 32767.0f, 0);
    }
    if (actor->unk5F == 0) {
        actor->unk5F = sfxsource_runCommandList(0, actor->position, D_80800D08_chfactoryprop);
    }
    pos = actor->position;
    pitch = func_800F12D4(FACTORYPROP_DATA(actor)->unk10, 0.0f, 400.0f, 0.4f, 1.0f);
    volume *= FACTORYPROP_DATA(actor)->unkC *
               func_800F12D4(FACTORYPROP_DATA(actor)->unk10, 0.0f, 400.0f, 0.4f, 1.0f);
    sfxsource_setPitch(actor->unk5F, pitch);
    sfxsource_setVolume(actor->unk5F, volume);
    sfxsource_runCommandList(actor->unk5F, pos, NULL);
    if (timer_reachedZeroRepeating(&FACTORYPROP_DATA(actor)->unk18,
                      ml_map_f(FACTORYPROP_DATA(actor)->unk10, 0.0f, 400.0f, 0.8f, 0.3f)) &&
        FACTORYPROP_DATA(actor)->unk10 > 80.0f && volume != 0) {
        if (FACTORYPROP_DATA(actor)->unk0 == 0) {
            FACTORYPROP_DATA(actor)->unk0 = _subaddieaudioquick_entrypoint_1(actor, pos);
        }
        pitch = func_800F12D4(FACTORYPROP_DATA(actor)->unk10, 0.0f, 400.0f, 0.2f, 0.5f) +
                  rand_fBounded(-0.05f, 0.05f);
        func_800C4B70((s32) (FACTORYPROP_DATA(actor)->unkC * volume));
        func_800C4B64(pitch);
        sfxsource_runCommandList(FACTORYPROP_DATA(actor)->unk0, pos, D_80800D14_chfactoryprop);
    }
}

void func_80800988_chfactoryprop(Actor *param_0)
{
    f32 pos[3];
    f32 player_pos[3];
    f32 dist;
    s32 volume;

    if (!func_800DB9B0()) {
        activePlayer_getCoords(player_pos);
    } else {
        viewport_getPosition_vec3f(player_pos);
    }
    ml_vec3f_copy(pos, param_0->position);
    pos[0] = player_pos[0];
    if (param_0->unk5F == 0) {
        param_0->unk5F = sfxsource_runCommandList(0, pos, D_80800D24_chfactoryprop);
    }
    switch (map_getCurrent()) {
        case 0x10F:
            dist = -1200.0f - player_pos[0];
            if (dist < 0) {
                volume = ml_map_f(dist, 0.0f, -800.0f, 20000.0f, 0.0f);
            } else {
                volume = 20000;
            }
            break;
        case 0x110:
            dist = param_0->position[1] - player_pos[1];
            if (0 < dist) {
                volume = ml_map_f(dist, 0.0f, 4000.0f, 20000.0f, 0.0f);
            } else {
                volume = 20000;
            }
            break;
    }
    volume *= func_800F12D4(FACTORYPROP_DATA(param_0)->unk10, 0.0f, 400.0f, 0.4f, 1.0f);
    sfxsource_setVolume(param_0->unk5F, volume);
    sfxsource_runCommandList(param_0->unk5F, pos, NULL);
}

void func_80800B44_chfactoryprop(Actor *door)
{
    func_8010A63C(door);
    if (_chdoormake_entrypoint_3(door, 0.0f, 90.0f, 200.0f, 0x20, 0x18C)) {
        _chdoormake_entrypoint_6(door, 2.25f);
        _chdoormake_entrypoint_12(door, 0, 0x45);
        _chdoormake_entrypoint_8(door, 0xC);
    }
    if (flag_getValue(FLAG_18C_GI_WELDAR_DEFEATED) && !_glcutDll_entrypoint_19(0x45))
        actor_mark_delete(door);
}
