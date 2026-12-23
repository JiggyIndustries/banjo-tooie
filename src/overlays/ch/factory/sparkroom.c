#include "common.h"
#include "core1/trig.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/mlmtxf.h"
#include "core2/rand.h"
#include "gs/propctrl.h"
#include "ch/electricfence.h"
#include "ch/switch.h"
#include "core1/bamotor.h"
#include "core2/spline.h"
#include "core2/vtx/gclights.h"
#include "core2/asset.h"
#include "core2/model/modelRender.h"
#include "core2/viewport.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actormodel.h"
#include "core2/actorspawn.h"
#include "core2/actorcollision.h"
#include "gc/cubesearch.h"
#include "gl/cutDll.h"
#include "gl/splinefind.h"
#include "su/baddieaudioloop.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"

typedef struct SparkRoomColor {
    s32 rgb[3];
} SparkRoomColor;
// size: 0x20
typedef struct {
    /* 0x00 */ f32 total_time;
    /* 0x04 */ f32 time_left;
    /* 0x08 */ f32 t_from;
    /* 0x0C */ f32 t_to;
    /* 0x10 */ f32 unk10[2];
    /* 0x18 */ s32 spline;
    /* 0x1C */ s32 light;
} FactorySpark;
// The additional memory of actor 1043.
typedef struct {
    /* 0x000 */ FactorySpark sparks[16];
    /* 0x200 */ s32 lights[4];
} FactorySparkroomMem;
void func_80800DC8_chfactorysparkroom(Actor *actor);
void func_808006D0_chfactorysparkroom(Actor *actor, f32 param_1);
void func_80800BE0_chfactorysparkroom(Actor *actor, s32 index);
void func_80800B60_chfactorysparkroom(Actor *actor, s32 index);
void func_808007E0_chfactorysparkroom(Actor *actor);
void func_808005E0_chfactorysparkroom(Actor *actor, f32 *center);

void func_8080013C_chfactorysparkroom(Actor *actor);
void func_80800838_chfactorysparkroom(Actor *actor, GraphicsBuffers *param_1);
void func_80800D30_chfactorysparkroom(Actor *actor);
void func_80800000_chfactorysparkroom(Actor *actor);
s32 func_80800D90_chfactorysparkroom(Actor *actor, s32 event, s32 param_2);
void func_80800E94_chfactorysparkroom(Actor *actor);
s32 func_80800EC8_chfactorysparkroom(Actor *actor, s32 event, s32 param_2);

s16 D_80801060_chfactorysparkroom[8] = {19, SFX_52E_SPARK_LOOP, 22, 20000, 13, 230, 281, 0};
s16 D_80801070_chfactorysparkroom[6] = {19, SFX_52E_SPARK_LOOP, 22, 28000, 0, 0};
SparkRoomColor D_8080107C_chfactorysparkroom = {0x0, 0x0, 0x0};
SparkRoomColor D_80801088_chfactorysparkroom = {0xFF, 0xFF, 0xFF};
extern f32 D_808010A0_chfactorysparkroom[2];
extern f32 D_808010A8_chfactorysparkroom[4][3];
extern f32 D_808010D8_chfactorysparkroom[3];

// Controller init: finds the wire props and attaches a spline to each.
void func_80800000_chfactorysparkroom(Actor *actor)
{
    Prop *wires[16];
    u32 i;
    Prop **wire;
    f32 spline_pos[3];
    FactorySpark *sparks;
    FactorySpark *spark;

    sparks = actor_getAdditionalMem(actor, 0);
    actor->unk6C_0 = _gccubesearch_entrypoint_9(PROP_299_POINT_D_UNKNOWN, wires, 0x10);
    i = 0;
    wire = wires;
    spark = sparks;
    while (i < actor->unk6C_0) {
        spark->unk10[0] = (f32) _gspropctrl_entrypoint_8(*wire) * 10.0f;
        spark->unk10[1] = (f32) _gspropctrl_entrypoint_8(*wire) * 20.0f;
        _gspropctrl_entrypoint_11(*wire, spline_pos);
        spark->spline = _glsplinefind_entrypoint_3(spline_pos);
        i++;
        wire++;
        spark++;
    }
    actor->unk50b = _subaddieaudioloop_entrypoint_7(
        actor->unk50b, actor->position, 0, D_80801070_chfactorysparkroom,
        actor->unk70_0);
}

// Controller update: sparks along the wires, buzz loop, zap on the electrified floor.
void func_8080013C_chfactorysparkroom(Actor *actor)
{
    f32 loud_pos[3];
    u32 i;
    FactorySpark *spark;
    f32 min_dist;
    f32 spark_pos[3];
    f32 player_pos[3];
    f32 t;
    f32 dist;
    SparkRoomColor color_a;
    SparkRoomColor color_b;
    s32 color[3];
    f32 flash_pos[3];
    FactorySpark *data;

    min_dist = 10000000.0f;
    data = actor_getAdditionalMem(actor, 0);
    for (i = 0, spark = data; i < actor->unk6C_0; i++, spark++) {
        if (spark->time_left == 0.0f) {
            if (timer_reachedZero_dupe(&spark->total_time) && (s32) actor->actorData[7] < 4) {
                func_80800BE0_chfactorysparkroom(actor, i);
            }
        } else if (timer_reachedZero_dupe(&spark->time_left)) {
            func_80800B60_chfactorysparkroom(actor, i);
        } else {
            t =
                ml_map_f(spark->time_left, spark->total_time, 0.0f, spark->t_from, spark->t_to);
            color_a = D_8080107C_chfactorysparkroom;
            color_b = D_80801088_chfactorysparkroom;
            character_getCoords(character_getActiveIndex(), player_pos);
            func_800C7A68(func_800D7520(spark->spline), t, spark_pos);
            if ((dist = ml_vec3f_horizontal_distance_squared_zero_likely(player_pos, spark_pos)) < min_dist) {
                min_dist = dist;
                ml_vec3f_copy(loud_pos, spark_pos);
            }
            spark_pos[1] += 50.0f;
            func_800F3214(color, color_a.rgb, color_b.rgb, rand_f() * 0.2f + 0.8f);
            light_setColors(spark->light, color);
            light_setPosition(spark->light, spark_pos);
        }
    }
    if (min_dist < 10000000.0f) {
        actor->unk50b = _subaddieaudioloop_entrypoint_7(actor->unk50b, loud_pos,
                                                                  1, D_80801060_chfactorysparkroom,
                                                                  actor->unk70_0);
    } else {
        actor->unk50b = _subaddieaudioloop_entrypoint_7(actor->unk50b, loud_pos,
                                                                  0, D_80801060_chfactorysparkroom,
                                                                  actor->unk70_0);
    }
    if (actor->unk54 == 0.0f) {
        if ((func_800F581C(character_getActiveIndex()) & 0x8000000) ||
            (character_getFloorProperties(character_getActiveIndex()) & 0x8000000)) {
            if (character_isStable(character_getActiveIndex())) {
                character_getCoords(character_getActiveIndex(), actor->position);
                func_800F796C(character_getActiveIndex(), 3);
                _chelectricfence_entrypoint_1(actor, actor->position);
                func_80018820(0, 5.0f, actor->unk74_7 / 10.0f);
                actor->unk54 = actor->unk74_7 / 10.0f;
                ml_vec3f_copy(flash_pos, actor->position);
                flash_pos[1] += 500.0f;
                func_808005E0_chfactorysparkroom(actor, flash_pos);
            }
        }
    } else if (timer_reachedZero_dupe(&actor->unk54)) {
        func_808007E0_chfactorysparkroom(actor);
        _subaddieaudioloop_entrypoint_2(actor);
    } else {
        _subaddieaudioloop_entrypoint_4(actor, actor->position, 1,
                                        D_80801070_chfactorysparkroom);
        if (actor->unk54 < actor->unk74_7 / 10.0f * 0.3f) {
            func_808006D0_chfactorysparkroom(
                actor,
                ml_map_f(actor->unk54, 0.0f, actor->unk74_7 / 10.0f * 0.3f, 0.0f, 1.0f));
        }
    }
}

// Creates the four flashing room lights.
void func_808005E0_chfactorysparkroom(Actor *actor, f32 *center)
{
    s32 i;
    s32 color[3] = {0xFF, 0xFF, 0xFF};
    FactorySparkroomMem *data;

    data = actor_getAdditionalMem(actor, 0);
    ml_vec3f_copy(D_808010D8_chfactorysparkroom, center);
    for (i = 0; i < 4; i++) {
        data->lights[i] = light_createNew();
        light_setPosition(data->lights[i],
                      D_808010A8_chfactorysparkroom[i]);
        func_800C8D4C(data->lights[i], D_808010A0_chfactorysparkroom);
        func_800C8F64(data->lights[i], 3);
        func_800C8FE0(data->lights[i], 3);
        light_setColors(data->lights[i], color);
    }
}

f32 D_808010A0_chfactorysparkroom[2] = {875.0f, 1700.0f};
f32 D_808010A8_chfactorysparkroom[4][3] = {875.0f,  5e+02f, 875.0f, 875.0f,  5e+02f, -875.0f,
                                               -875.0f, 5e+02f, 875.0f, -875.0f, 5e+02f, -875.0f};
f32 D_808010D8_chfactorysparkroom[3] = {0.0f, 0.0f, 0.0f};

// Sets the flicker color of the four room lights.
void func_808006D0_chfactorysparkroom(Actor *actor, f32 blend)
{
    s32 color_off[3] = {0x0, 0x0, 0x0};
    s32 color_on[3] = {0xFF, 0xFF, 0xFF};
    FactorySparkroomMem *data;
    s32 blended[3];
    s32 i;
    data = actor_getAdditionalMem(actor, 0);
    if (blend > 0.5f)
        blend = rand_f() * 0.2f + 0.8f;
    else
        blend += blend;
    func_800F3214(blended, color_off, color_on, blend);
    for (i = 0; i < 4; i++) {
        light_setColors(data->lights[i], blended);
    }
}

SparkRoomColor D_808010FC_chfactorysparkroom = {0xFF, 0xFF, 0xFF};
ActorData D_80801108_chfactorysparkroom = {MARKER_158_GENERIC, PROP_413_SPARK_ROOM_CABLE_SPARK, ASSET_6B9_MODEL_CABLE_SPARK, 1, NULL, func_8080013C_chfactorysparkroom, func_80105834, func_80800838_chfactorysparkroom,
    0, 0, 0.0f, 0, 0, {{2, 1024}}, func_80800D30_chfactorysparkroom, func_80108ED0,
    0x210, 0, func_80800000_chfactorysparkroom, actor_new, {{-32768, 1024}},
    func_80800D90_chfactorysparkroom, NULL};
Vec3f D_80801150_chfactorysparkroom = {{-2500.0f, 0.0f, 0.0f}};
ActorData D_8080115C_chfactorysparkroom = {MARKER_343_SWITCH, PROP_3ED_GI_EXTRACTOR_FAN_SWITCH, ASSET_883_MODEL_GI_EXTRACTOR_FAN_SWITCH, 1, D_8011A220, _chswitch_update, func_80105834,
    actor_draw, 0, 0, 0.0f, 0, 0, {{0, 8}}, NULL, NULL, 0, 0, func_80800E94_chfactorysparkroom,
    actor_new, {{-32760, 11282}}, func_80800EC8_chfactorysparkroom, NULL};

// Frees the four room lights.
void func_808007E0_chfactorysparkroom(Actor *actor)
{
    FactorySparkroomMem *data = actor_getAdditionalMem(actor, 0);
    s32 i;
    for (i = 0; i < 4; i++) {
        func_800C8B84(data->lights[i]);
        data->lights[i] = 0;
    }
}

// Draws the arcs of the spark zap.
void func_80800838_chfactorysparkroom(Actor *actor, GraphicsBuffers *param_1)
{
    FactorySpark *sparks;
    f32 t;
    f32 spark_pos[3];
    Vec3f spark_rot;
    u32 i;
    ModelBin *arc_model;
    f32 bone_pos[3];
    Vec3f bone_rot;
    u32 player;
    f32 scale;

    sparks = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < actor->unk6C_0; i++) {
        if (sparks[i].time_left > 0.0f) {
            t = ml_map_f(sparks[i].time_left, sparks[i].total_time, 0.0f,
                                    sparks[i].t_from, sparks[i].t_to);
            func_800C7A68(func_800D7520(sparks[i].spline), t, spark_pos);
            viewport_getPosition_vec3f(spark_rot.f);
            func_800F1E6C(spark_pos, spark_rot.f, &actor->rotation[1]);
            actor->scale = ml_sin_deg(t * 180.0f);
            if (actor->scale > 0.5f) {
                actor->scale = rand_f() * 0.2f + 0.8f;
            } else {
                actor->scale += actor->scale;
            }
            spark_rot.pos.x = -90.0f;
            spark_rot.pos.y = actor->rotation[1] - 90.0f;
            spark_rot.pos.z = 0.0f;
            modelRender_setDepthMode(1);
            modelRender_setAppendageVisibility(1, rand_iBounded(1, 5));
            modelRender_draw(param_1, spark_pos, spark_rot.f, actor->scale, NULL,
                          func_8010347C(actor->unk0));
        }
    }
    if ((actor->unk74_7 / 10.0f) * 0.3f < actor->unk54) {
        arc_model = asset_load(ASSET_6B9_MODEL_CABLE_SPARK);
        for (i = 0; i < 10; i++) {
            player = character_getActiveIndex();
            func_800F5A2C(player, i, bone_pos);
            func_800F1E6C(actor->position, bone_pos, &bone_rot.pos.y);
            bone_rot.pos.x = func_800F1828(bone_pos, actor->position);
            bone_rot.pos.z = 0.0f;
            bone_rot.pos.y -= 90.0f;
            scale = ml_vec3f_distance(actor->position, bone_pos) / 100.0f;
            modelRender_setDepthMode(1);
            modelRender_setAppendageVisibility(1, rand_iBounded(1, 5));
            modelRender_draw(param_1, actor->position, bone_rot.f, scale, NULL, arc_model);
        }
    }
}

// Ends a spark and frees its light.
void func_80800B60_chfactorysparkroom(Actor *actor, s32 index)
{
    FactorySpark *sparks;
    sparks = actor_getAdditionalMem(actor, 0);
    sparks[index].total_time = rand_fBounded(1.0f, 3.0f);
    sparks[index].time_left = 0.0f;
    func_800C8B84(sparks[index].light);
    sparks[index].light = 0;
    actor->actorData[7]--;
}

// Starts a spark on its wire.
void func_80800BE0_chfactorysparkroom(Actor *actor, s32 index)
{
    SparkRoomColor color;
    f32 pos[3];
    FactorySpark *obj;

    color = D_808010FC_chfactorysparkroom;
    obj = actor_getAdditionalMem(actor, 0);
    obj[index].time_left = rand_fBounded(4.0f, 5.0f);
    obj[index].total_time = obj[index].time_left;
    if (rand_i() & 1) {
        obj[index].t_from = 0.0f;
        obj[index].t_to = 1.0f;
    } else {
        obj[index].t_from = 1.0f;
        obj[index].t_to = 0.0f;
    }
    func_800C7A68(func_800D7520(obj[index].spline), obj[index].t_from, pos);
    pos[1] = pos[1] + 50.0f;
    if (obj[index].light == 0) {
        obj[index].light = light_createNew();
        func_800C8F64(obj[index].light, 3);
    }
    func_800C8FE0(obj[index].light, 1);
    light_setColors(obj[index].light, color.rgb);
    light_setPosition(obj[index].light, pos);
    func_800C8D4C(obj[index].light, obj[index].unk10);
    actor->actorData[7] = actor->actorData[7] + 1;
}

void func_80800D30_chfactorysparkroom(Actor *actor)
{
    u32 i;


    for (i = 0; i < actor->unk6C_0; i++) {
            _subaddieaudioloop_entrypoint_3(actor->unk50b);
            actor->unk50b = 0U;
        }
}

s32 func_80800D90_chfactorysparkroom(Actor *actor, s32 event, s32 param_2)
{
    if (event == EVENT_95_ACTOR_SPAWNED) {
        func_80800DC8_chfactorysparkroom(actor);
        return 1;
    }

    return 0;
}

// Resets all sparks.
void func_80800DC8_chfactorysparkroom(Actor *actor)
{
    FactorySparkroomMem *pool;
    u32 i;

    pool = actor_getAdditionalMem(actor, 0);
    actor->actorData[7] = 0;
    actor->unk54 = 0.0f;
    for (i = 0; i < actor->unk6C_0; i++) {
        pool->sparks[i].light = 0;
        pool->sparks[i].total_time = rand_fBounded(0.0f, 3.0f);
        pool->sparks[i].time_left = 0.0f;
    }
    pool->lights[1] = 0;
    pool->lights[2] = 0;
    pool->lights[3] = 0;
    pool->lights[0] = 0;
}

ActorData* chfactorysparkroom_entrypoint_0(void)
{
    return &D_80801108_chfactorysparkroom;
}
void func_80800E94_chfactorysparkroom(Actor *actor)
{
    _subaddiefade_entrypoint_14(actor);
    func_8010A63C(actor);
    _chswitch_entrypoint_7(actor, FLAG3_A2F_GI_EXTRACTOR_FAN_SWITCH_PRESSED);
}

// Light switch events.
s32 func_80800EC8_chfactorysparkroom(Actor *actor, s32 event, s32 param_2)
{
    Vec3f spawn_pos;
    switch (event) {
        case EVENT_07_ACTIVATE:
            if (flag_getValue(FLAG_1BD_GI_QUALITY_CONTROL_TOXIC_GAS_RELEASED)) {
                if (!flag_getValue(FLAG_1BC_GI_QUALITY_CONTROL_FAN_CUTSCENE)) {
                    flag_setValueTrue(FLAG3_A04_GI_QUALITY_CONTROL_FAN_CUTSCENE_ACTIVE);
                    _glcutDll_entrypoint_6(0x10D, 0x41);
                    return 1;
                }
                _chmrtannoy_entrypoint_0();
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1365_DIALOG_MR_TANNOY_ECONOMY_DETOX, 7, actor->position, ZOOMBOX_SPRITE_A3_MR_TANNOY);
                flag_setValueFalse(FLAG_1BD_GI_QUALITY_CONTROL_TOXIC_GAS_RELEASED);
                actor_queueSpawnCall(actor, 0);
                return 1;
            }

            if (!flag_getValue(FLAG_1BD_GI_QUALITY_CONTROL_TOXIC_GAS_RELEASED) && !actor->unk74_30) {
                actor->unk74_30 = 1;
                _chmrtannoy_entrypoint_0();
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_133C_DIALOG_MR_TANNOY_EXTRACTOR_FAN_NOT_REQUIRED, 7, actor->position, ZOOMBOX_SPRITE_A3_MR_TANNOY);
            }

            return 1;
        case EVENT_3D_SPAWN_QUEUE_CALL:
            spawn_pos = *&D_80801150_chfactorysparkroom;
            func_80108528(PROP_47C_GI_EXTRACTOR_FAN_ECONOMY_DETOX, spawn_pos.f, 0, &actor);
            return 1;
        default:
            return _chswitch_entrypoint_10(actor, event, param_2);
    }
}

ActorData* chfactorysparkroom_entrypoint_1(void)
{
    return &D_8080115C_chfactorysparkroom;
}
