#include "common.h"
#include "core1/trig.h"
#include "core2/map/mapModel.h"
#include "core2/sfx/source.h"
#include "core2/vtx/gclights.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/model/modelRender.h"
#include "core2/viewport.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlmtxf.h"
#include "core2/actor_array.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/1EDC7B0.h"
#include "core2/actorspline.h"
#include "core2/actorlist.h"
#include "core2/actorlayer.h"
#include "core2/rand.h"
#include "gl/id.h"
#include "su/baddiezone.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 pad10[0xC];
    /* 0x1C */ f32 unk1C;
} FactoryLightData;

#define FACTORYLIGHT_DATA(a) ((FactoryLightData *) (a)->actorData)

typedef struct {
    /* 0x00 */ s32 ids[2];
    /* 0x08 */ f32 angles[2];
    /* 0x10 */ s32 color[3];
} FactoryLightMem;

void _chfactorylight_entrypoint_1(s32, Vtx *, Vtx *, s32, Unk80132ED0 *);
void func_80800830_chfactorylight(Actor *actor);
void func_808008E4_chfactorylight(Actor *actor);

void chfactorylight_update(Actor *actor);
void func_808006B8_chfactorylight(Actor *actor, GraphicsBuffers *param_1);
void func_80800408_chfactorylight(Actor *actor);
void func_8080000C_chfactorylight(Actor *actor);
s32 chfactorylight_eventHandler(Actor *actor, s32 msg, s32 value);

ActorData D_80800B90_chfactorylight = {MARKER_2A3_GI_LIGHT, PROP_3A7_GI_LIGHT, ASSET_743_MODEL_GI_LIGHT, 1, NULL, chfactorylight_update, func_80105834, func_808006B8_chfactorylight,
    0, 0, 0.0f, 0, 0, {{0, 23552}}, func_80800408_chfactorylight, NULL, 0x1C, 0,
    func_8080000C_chfactorylight, actor_new, {{-32768, 9218}}, chfactorylight_eventHandler,
    NULL};

ActorData* chfactorylight_entrypoint_0(void)
{
    return &D_80800B90_chfactorylight;
}
void func_8080000C_chfactorylight(Actor *actor)
{
    func_80800830_chfactorylight(actor);
    func_8010A800(actor, 2);
}

// func_80800038_chfactorylight
void chfactorylight_update(Actor *actor)
{
    s32 color[3];
    FactoryLightMem *lights;
    s32 i;
    f32 pos[3];
    f32 dt;
    s32 near;
    s32 color_end[3];
    u16 t;
    lights = actor_getAdditionalMem(actor, 0);
    dt = time_getDelta();
    ml_vec3f_copy(pos, actor->position);
    ml_translateAngleDist(pos, actor->rotation[1], actor->scale * 300.0f);
    near = func_800E3E8C(pos, actor->scale * 1300.0f);

    switch (actor->unk70_10) {
        case 1:
            ml_vec3i_copy_dupe(color, lights->color);
            actor->unk54 = 1.0f;
            break;
        case 2:
            ml_vec3i_clear(color);
            actor->unk54 = 0.0f;
            break;
        case 3:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                func_80101FDC(actor, 1);
            }
            actor->unk54 = ml_map_f(actor->unk58, 5.0f, 0.0f, 0.0f, 1.0f);
            ml_vec3i_clear(color_end);
            func_800F3214(color, color_end, lights->color, actor->unk54);
    }

    actor->rotation[2] = ml_normalizeAngle_f(
        ((dt * FACTORYLIGHT_DATA(actor)->unk1C) * actor->unk54) + actor->rotation[2]);

    if (actor->unk78 && !_subaddiezone_entrypoint_1(actor)) {
        near = 0;
    }

    for (i = 0; i < 2; i++) {
        lights->angles[i] = ml_normalizeAngle_f(
            lights->angles[i] + dt * FACTORYLIGHT_DATA(actor)->unk1C * actor->unk54);
        func_800EEC30(pos, lights->angles[i], actor->rotation[1] + 90.0f,
                      actor->scale * 500.0f);
        ml_vec3f_add(pos, actor->position);
        ml_translateAngleDist(pos, actor->rotation[1], actor->scale * 300.0f);

        if (near) {
            light_setPosition(lights->ids[i], pos);
            light_setColors(lights->ids[i], color);
        }
    }
    if (actor->unk7C_12) {
        if (func_801065A4(actor)) {
            _glid_entrypoint_0(func_801065A4(actor), 1, (GlIdRunFunc) _chfactorylight_entrypoint_1, actor->unk0);
        }
    }
    if (map_getCurrent() == MAP_10D_GI_FLOOR_4_QUALITY_CONTROL) {
        if (actor->unk70_10 == 3 || actor->unk70_10 == 1) {
            if (timer_reachedZeroRepeating(&FACTORYLIGHT_DATA(actor)->unkC, 1.3f)) {
                t = (u32) (ml_mapNormal_f(actor->unk54, 0.9f, 1.1f) * 1023.0f);
                sfx_playFadeShorthand((t << 21) + 0x1F4000 + SFX_566_GI_LIGHT_SPIN, actor->position, 0x138800FA);
            }
        }
    }
}

void func_80800408_chfactorylight(Actor *actor)
{
    s32 i;
    FactoryLightMem *lights;

    lights = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < 2; i++) {
        if (lights->ids[i] != 0) {
            func_800C8B84(lights->ids[i]);
            lights->ids[i] = 0;
        }
    }
}

// Vertex callback: scales vertex alpha by the lamp intensity.
void chfactorylight_entrypoint_1(s32 param_0, Vtx *src,
                                 Vtx *verts, s32 count, Unk80132ED0 *ctx)
{
    Actor *actor;
    Vtx *end;
    actor = actorList_getFromMarker(ctx);
    end = verts + count;
    for (; verts < end; src++, verts++) {
        verts->v.cn[3] = (u32) (src->v.cn[3] * actor->unk54);
    }
}

// func_8080057C_chfactorylight
s32 chfactorylight_eventHandler(Actor *actor, s32 msg, s32 value)
{
    s32 enable;
    s32 i;
    FactoryLightMem *lights;

    switch (msg) {
        case EVENT_0A_TRIGGER:
            if (value)
                enable = 1;
            else
                enable = 0;
            lights = actor_getAdditionalMem(actor, 0);

            if (!actor->unk7C_15) {
                func_808008E4_chfactorylight(actor);
                actor->unk7C_15 = 1;
            }

            if (map_getCurrent() == MAP_10D_GI_FLOOR_4_QUALITY_CONTROL) {
                func_80101FDC(actor, enable ? 3 : 2);
                actor->unk58 = 5.0f;
                FACTORYLIGHT_DATA(actor)->unkC = 1.3f;
            } else {
                func_80101FDC(actor, enable ? 1 : 2);
            }
            for (i = 0; i < 2; i++) {
                func_800C8FE0(lights->ids[i], enable);
            }
            break;
        case EVENT_95_ACTOR_SPAWNED:
            func_808008E4_chfactorylight(actor);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_808006B8_chfactorylight(Actor *actor, GraphicsBuffers *param_1)
{
    FactoryLightMem *mem;
    f32 intensity;

    mem = actor_getAdditionalMem(actor, 0);
    switch (actor->unk70_10) {
        case 1:
        case 3:
        intensity = actor->unk54;
        modelRender_setEnvColor((s32)(mem->color[0] * intensity),
        (s32)(mem->color[1] * intensity),
        (s32)(mem->color[2] * intensity), 255);
    }
    func_80101970(actor);
    actor_drawWithPreDraw(actor, actor_predrawMethod);
}

// Matching: the line breaks in this function are needed for the match.
// Picks the beacon colour (RGB) from the variant.
void func_80800778_chfactorylight(Actor *actor, s32 *rgb)
{
    u32 color;

    switch (actor->unk6C_0) {
        case 0:
            color = 0xFFFF2000;
            break;
        case 1:
            color = 0x20FF0000;
            break;
        case 2:
            color = 0xFF202000;
            break;
        case 3:
            color = 0x0096FF00;
            break;
        case 4:
            color = 0x20FFFF00;
            break;
        case 5:
            color = 0xFF802000;
            break;
        case 6:
            color = 0xFF60FF00;
            break;
        case 7:
            color = 0xFFFFFF00;
            break;
        default:
            color = 0xFFFF2000;
            break;
    }
    rgb[0] = (color & 0xFF000000) >> 24; rgb[1] = (color & 0x00FF0000) >> 16; rgb[2] = (color & 0x0000FF00) >> 8;
}

// Snaps the lamp to the wall via a raycast.
void func_80800830_chfactorylight(Actor *actor)
{
    f32 start[3];
    f32 end[3];
    f32 hit[3];
    ml_vec3f_copy(start, actor->position);
    ml_translateAngleDist(start, actor->rotation[1], 100.0f);
    ml_vec3f_copy(end, actor->position);
    ml_translateAngleDist(end, actor->rotation[1], -200.0f);
    if (mapModel_intersectLine(start, end, hit, actor->unk14)) {
        ml_vec3f_copy(actor->position, end);
        ml_translateAngleDist(actor->position, actor->rotation[1], actor->scale * 5.0f);
        func_80103014(actor);
    }
}

// Sets up the two orbiting point lights; in Quality Control starts on if flag 0x1BD is set.
void func_808008E4_chfactorylight(Actor *actor)
{
    FactoryLightMem *lights;
    f32 scale;
    f32 pos[3];
    f32 angle;
    s32 i;
    s32 variant;
    lights = actor_getAdditionalMem(actor, 0);
    variant = actor->unk74_7 - 0x32;
    if (variant < 0 || variant >= 8) variant = 0;
    actor->unk6C_0 = variant;
    FACTORYLIGHT_DATA(actor)->unk1C = rand_iBounded(200, 300);
    func_80800778_chfactorylight(actor, lights->color);
    for (i = 0; i != 2; i++) {
        lights->ids[i] = light_createNew();
        angle = i * 180.0f;
        lights->angles[i] = angle;
        light_setColors(lights->ids[i], lights->color);
        func_800EEC30(pos, angle, actor->rotation[1] + 90.0f, actor->scale * 500.0f);
        ml_vec3f_add(pos, actor->position);
        ml_translateAngleDist(pos, actor->rotation[1], actor->scale * 300.0f);
        light_setPosition(lights->ids[i], pos);
        scale = actor->scale;
        func_800C8E54(lights->ids[i], scale * 350.0f, scale * 800.0f);
    }
    if (map_getCurrent() == MAP_10D_GI_FLOOR_4_QUALITY_CONTROL) {
        if (flag_getValue(FLAG_1BD_GI_QUALITY_CONTROL_TOXIC_GAS_RELEASED)) {
            func_80101FDC(actor, 1);
            func_800C8FE0(lights->ids[0], 1);
            func_800C8FE0(lights->ids[1], 1);
            FACTORYLIGHT_DATA(actor)->unkC = 1.3f;
        } else {
            func_80101FDC(actor, 2);
            func_800C8FE0(lights->ids[0], 0);
            func_800C8FE0(lights->ids[1], 0);
        }
    }
}
