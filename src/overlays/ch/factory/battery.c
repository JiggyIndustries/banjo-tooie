#include "common.h"
#include "core1/trig.h"
#include "core2/taxi.h"
#include "core2/gc/bound.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlangle.h"
#include "core2/mlmtxf.h"
#include "core2/rand.h"
#include "su/baddierouteDll.h"
#include "su/baddietaxi.h"
#include "ch/baddiesetup.h"
#include "ch/door.h"
#include "ch/doormake.h"
#include "core2/vtx/gclights.h"
#include "core2/model/modelRender.h"
#include "core2/map/gsworld.h"
#include "ba/playerapi.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/1EDC7B0.h"
#include "core2/actormodel.h"
#include "core2/actorrespawn.h"
#include "core2/actorcollision.h"
#include "core2/actormove.h"
#include "core2/actorplayer.h"
#include "gc/cubesearch.h"
#include "su/baddieDll.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefx.h"
#include "su/baddiejoy.h"
#include "su/baddieskeleton.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} FactoryBatteryData;

#define FACTORYBATTERY_DATA(a) ((FactoryBatteryData *) (a)->actorData)

extern TaxiCallbacks *_chfactorybattery_entrypoint_0(void);
typedef struct {
    s32 rgb[3];
} BatteryColor;
int func_80800444_chfactorybattery(void);
int func_80800480_chfactorybattery(void);
int func_808004E8_chfactorybattery(void);
int func_80800558_chfactorybattery(Actor *);
f32 func_80800580_chfactorybattery(f32 *out_pos);
int func_80800678_chfactorybattery(Actor *actor);
void func_808006E4_chfactorybattery(Actor *actor);
void func_8080130C_chfactorybattery(Actor *actor, s32 state);

s32 func_808003C0_chfactorybattery(s32 param_0, f32 *target_pos, f32 *out_pos);
void func_8080019C_chfactorybattery(volatile s32 param_0, f32 *param_1, f32 param_2, s32 param_3);
void func_80800AB8_chfactorybattery(Actor *actor);
void func_808014C0_chfactorybattery(Actor *actor);
s32 func_80801040_chfactorybattery(Actor *actor, s32 event, s32 arg);
void func_80801728_chfactorybattery(Actor *actor);
void func_8080150C_chfactorybattery(Actor *actor);
s32 func_80801804_chfactorybattery(Actor *actor, s32 param_1, s32 param_2);

Unk80107388Entry D_80801AB0_chfactorybattery[5] = {{6, 0}, {11, 0}, {0, 0}, {0, 0}, {12, 0}};
ActorAnimation D_80801AC4_chfactorybattery[14] = {
    {0.0f, 0, 0},
    {0.467f, ASSET_2CC_ANIM_GI_BATTERY_IDLE, 1},
    {0.467f, ASSET_2CC_ANIM_GI_BATTERY_IDLE, 1},
    {0.467f, ASSET_2CC_ANIM_GI_BATTERY_IDLE, 1},
    {0.467f, ASSET_2CC_ANIM_GI_BATTERY_IDLE, 1},
    {0.467f, ASSET_2CC_ANIM_GI_BATTERY_IDLE, 1},
    {0.467f, ASSET_2CB_ANIM_GI_BATTERY_WALK, 1},
    {0.467f, ASSET_2CC_ANIM_GI_BATTERY_IDLE, 1},
    {0.467f, ASSET_2CB_ANIM_GI_BATTERY_WALK, 1},
    {0.467f, ASSET_2CC_ANIM_GI_BATTERY_IDLE, 1},
    {0.467f, ASSET_2CB_ANIM_GI_BATTERY_WALK, 1},
    {0.467f, ASSET_2CB_ANIM_GI_BATTERY_WALK, 1},
    {0.467f, ASSET_2CB_ANIM_GI_BATTERY_WALK, 1},
    {0.467f, ASSET_2CC_ANIM_GI_BATTERY_IDLE, 1},
};
TaxiCallbacks D_80801B34_chfactorybattery = {func_808003C0_chfactorybattery, func_8080019C_chfactorybattery};
BatteryColor D_80801B3C_chfactorybattery = {{200, 200, 200}};

// Carriable battery: carry/route, sparks, sounds, delivery sets the floor flag.
TaxiCallbacks *chfactorybattery_entrypoint_0(void)
{
    return &D_80801B34_chfactorybattery;
}

// Snaps the battery to the nearest marker (0x28C).
s32 func_8080000C_chfactorybattery(Actor *actor)
{
    f32 snap_pos[3];
    s32 result;

    result = _gccubesearch_entrypoint_12(snap_pos, PROP_28C_GI_BATTERY, actor->position);
    ml_vec3f_copy(actor->position, snap_pos);
    return result;
}

void func_80800050_chfactorybattery(Actor *actor, s32 unk_1)
{
    f32 delivery_pos[3];
    switch (func_800CB3E0(unk_1)) {
        case 6:
            break;
        case 1:
            actor->unk6C_0 = unk_1;
            func_80102FDC(actor, 0.45f);
            func_8080130C_chfactorybattery(actor, 6);
            actor->unk64_24 = 1;
            break;
        case 3:
            actor->unk6C_0 = unk_1;
            func_80102FDC(actor, 0.45f);
            _subaddietaxi_entrypoint_10(actor, unk_1, 4);
            break;
        case 4:
            actor->rotation[1] = func_80800580_chfactorybattery(delivery_pos);
            actor->unk6C_0 = unk_1;
            func_80102FDC(actor, 0.45f);
            _subaddietaxi_entrypoint_0(actor, unk_1, delivery_pos, 3);
    }
    if (actor && !actor->unk6C_21)
        actor->unk6C_0 = unk_1;
}

void func_8080019C_chfactorybattery(volatile s32 param_0, f32 *param_1, f32 param_2,
                                    s32 param_3)
{
    _chbaddiesetup_entrypoint_6((void (*)()) _subaddietaxi_entrypoint_16, param_0, *(s32 *) &param_1[0], *(s32 *) &param_1[1],
                                *(s32 *) &param_1[2], *(s32 *) &param_2, param_3);
}

int func_808001F8_chfactorybattery(Actor *actor)
{
    func_80102FDC(actor, 0.45f);
    func_8010A3E8(actor, 0.6f);
    if (actor->unk78_5) {
        if (func_80800678_chfactorybattery(actor)) {
            if (!func_80800558_chfactorybattery(actor)) {
                if (_subaddietaxi_entrypoint_13(actor, func_80800678_chfactorybattery(actor),
                                                _chfactorybattery_entrypoint_0, 3))
                    actor->unk64_24 = 1;
                else {
                    actor_mark_delete(actor);
                    return 0;
                }
            } else {
                actor_mark_delete(actor);
                return 0;
            }
        } else {
            actor->unk64_24 = 0;
            actor->unk64_27 = 0;
            if (func_80800444_chfactorybattery())
                func_8080130C_chfactorybattery(actor, 13);
            else {
                actor_mark_delete(actor);
                return 0;
            }
        }
    } else {
        if (func_80800678_chfactorybattery(actor)) {
            if (func_80800558_chfactorybattery(actor)) {
                actor_mark_delete(actor);
                return 0;
            }
        } else {
            actor_mark_delete(actor);
            return 0;
        }
    }
    func_808006E4_chfactorybattery(actor);
    func_8080130C_chfactorybattery(actor, actor->unk70_10);
    if (actor->unk70_10 != 3 && actor->unk70_10 != 4 && actor->unk70_10 != 5 &&
        actor->unk70_10 != 13) {
        if (actor->unk70_25 == 0 ||
            actor->unk70_4 == 0) {
            func_8080000C_chfactorybattery(actor);
            _subaddieDll_entrypoint_1(actor);
        }
        _subaddierouteDll_entrypoint_1(actor);
    }
    return 1;
}

s32 func_808003C0_chfactorybattery(s32 param_0, f32 *target_pos, f32 *out_pos)
{
    if (!func_80800444_chfactorybattery()) {
        if (func_808004E8_chfactorybattery()) {
            func_80800580_chfactorybattery(out_pos);
            if (ml_vec3f_distance(out_pos, target_pos) < 1000.0f) {
                return 2;
            }
            return 1;
        }
    }
    return 1;
}

int func_80800444_chfactorybattery(void)
{
    s32 flag;
    flag = func_80800480_chfactorybattery();
    if (flag != 0) {
        return flag_getValue(flag);
    }
    return 0;
}

// Maps the floor's map id to its battery progress flag (FLAG_1B0..1B3).
int func_80800480_chfactorybattery(void)
{
    switch (map_getCurrent()) {
        case 0x101:
            return FLAG_1B0_GI_BATTERY_FLOOR_1;

        case 0x106:
            return FLAG_1B1_GI_BATTERY_FLOOR_2;

        case 0x109:
            return FLAG_1B2_GI_BATTERY_FLOOR_3;

        case 0x10B:
            return FLAG_1B3_GI_BATTERY_FLOOR_4;

        default:
            return 0;
    }
}

int func_808004E8_chfactorybattery(void)
{
    return map_getCurrent() == MAP_101_GI_FLOOR_1 || map_getCurrent() == MAP_106_GI_FLOOR_2 || map_getCurrent() == MAP_109_GI_FLOOR_3_BOILER_PLANT ||
           map_getCurrent() == MAP_10B_GI_FLOOR_4;
}

int func_80800558_chfactorybattery(Actor *actor)
{
    s32 battery_flag;
    battery_flag = func_80800678_chfactorybattery(actor);
    return flag_getValue(battery_flag - 3 + FLAG_1B4_GI_OPENED_DOOR_WITH_BATTERY_1);
}

// Writes the floor delivery point to out_pos and returns its yaw.
f32 func_80800580_chfactorybattery(f32 *out_pos)
{
    s32 map_id;

    map_id = map_getCurrent();

    switch (map_id) {
        case 0x101:
            ml_vec3f_assign_value(out_pos, 2521.0f, 750.0f, -2529.0f);
            return 310.0f;
        case 0x106:
            ml_vec3f_assign_value(out_pos, 6303.0f, 1550.0f, -986.0f);
            return 180.0f;
        case 0x109:
            ml_vec3f_assign_value(out_pos, -293.0f, 50.0f, 2634.0f);
            return 180.0f;
        case 0x10B:
            ml_vec3f_assign_value(out_pos, 3678.0f, 350.0f, -1994.0f);
            return 90.0f;
        default:
            return 0.0f;
    }
}

int func_80800678_chfactorybattery(Actor *actor)
{
    switch (actor->unk6C_21) {
        case 0x51:
            return 3;
        case 0x5C:
            return 4;
        case 0x63:
            return 5;
        case 0x65:
            return 6;
        case 0:
            return actor->unk6C_0;
        default:
            return 0;
    }
}

void func_808006E4_chfactorybattery(Actor *actor)
{
    f32 particle_params[2];
    f32 radius;

    radius = func_80103EAC(actor);
    particle_params[0] = radius + radius;
    particle_params[1] = func_80103EAC(actor) * 4.0f;
    actor->unk50s = light_createNew();

    if (actor->unk50s) {
        func_800C8F64(actor->unk50s, 3);
        func_800C8D4C(actor->unk50s, particle_params);
        func_800C8FE0(actor->unk50s, 0);
    }
}

void func_80800760_chfactorybattery(Actor *actor)
{
    f32 pos[3];
    BatteryColor unk_0;
    s32 unk_1[3];

    if (_subaddieskeleton_entrypoint_2(actor->unk0, 4, pos) &&
        actor->unk50s) {
        if (actor->unk70_10 == 1 || actor->unk70_10 == 9) {
            unk_0 = D_80801B3C_chfactorybattery;
            light_setPosition(actor->unk50s, pos);
            light_setColors(actor->unk50s, unk_0.rgb);
            func_800C8FE0(actor->unk50s, 1);
            return;
        }
        if (actor->unk79_4) {
            s32 unk_2[3] = {0, 0, 0};
            s32 unk_3[3] = {40, 200, 255};
            func_800F3214(unk_1, unk_2, unk_3, rand_fBounded(0.7f, 1.0f));
            light_setPosition(actor->unk50s, pos);
            light_setColors(actor->unk50s, unk_1);
            func_800C8FE0(actor->unk50s, 1);
            return;
        }
        func_800C8FE0(actor->unk50s, 0);
    }
}

s16 D_80801B60_chfactorybattery[12] = {19, SFX_4D5_UNKNOWN, 22, 10000, 13, 204, 230, 1, 200, 6000, 0, 0};
s16 D_80801B78_chfactorybattery[8] = {19, SFX_52E_SPARK_LOOP, 13, 307, 358, 22, 14000, 0};
Vec2f D_80801B88_chfactorybattery[4] = {{0.0f, 0.0f}, {0.4f, 0.0f}, {0.8f, 1.0f}, {1.0f, 0.0f}};
ActorData D_80801BA8_chfactorybattery = {
    MARKER_124_GI_BATTERY, PROP_28C_GI_BATTERY, ASSET_7E4_MODEL_GI_BATTERY, 6, D_80801AC4_chfactorybattery, func_80800AB8_chfactorybattery, func_80105834,
    actor_drawWithPreDrawEvent, 0x7D0, 0, 1.5f, 0, 0, {{132, 357}}, func_808014C0_chfactorybattery,
    func_80108ED0, 0, 0, NULL, actor_new, {{-0x8000, 21509}}, func_80801040_chfactorybattery,
    D_80801AB0_chfactorybattery
};
ActorData D_80801BF0_chfactorybattery = {MARKER_11A_GI_BATTERY_DOOR, PROP_3FB_GI_BATTERY_DOOR, ASSET_87B_MODEL_GI_BATTERY_DOOR, 1, NULL, func_80801728_chfactorybattery, func_80105834, actor_draw,
    0x7D0, 0, 0.0f, 0, 0, {{16384, 3072}}, NULL, NULL, 0, 0, func_8080150C_chfactorybattery,
    actor_new, {{-32760, 25618}}, func_80801804_chfactorybattery, NULL};

void func_808008C8_chfactorybattery(Actor *actor)
{
    switch (actor->unk70_10) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
        case 9:
            actor->unk79_4 = 0;
            break;
        case 5:
        case 7:
        case 10:
        case 13:
            actor->unk79_4 = rand_iBounded(1, 4);
    }
}

void func_80800948_chfactorybattery(Actor *actor)
{
    switch (actor->unk70_10) {
        case 1:
        case 2:
            break;
        case 6:
        case 8:
        case 10:
            _subaddieaudioquick_entrypoint_3(actor, actor->position,
                                             D_80801B60_chfactorybattery, 0.5f);
    }

    if (actor->unk79_4) {
        _subaddieaudioloop_entrypoint_4(actor, actor->position, 1, D_80801B78_chfactorybattery);
    }
}

void func_808009C8_chfactorybattery(Actor *actor)
{
    switch (actor->unk70_10) {
        case 1:
        case 4:
        case 5:
        case 9:
        case 13:
            func_800F4EC8(character_getActiveIndex(), actor->position, func_80103EF4(actor), 0.0f,
                          func_80103EAC(actor) * 0.25f);
            break;
        case 8:
        case 10:
            if (actor->unk79_4 == 0) {
                func_800F4EC8(character_getActiveIndex(), actor->position, func_80103EF4(actor), 0.0f,
                              func_80103EAC(actor) * 0.25f);
            }
    }
}

void func_80800AB8_chfactorybattery(Actor *actor)
{
    f32 local_0;
    RouteResult *local_1;
    f32 local_x;
    f32 local_2;
    f32 local_3;

    switch (actor->unk70_10) {
        case 1:
            _subaddiefx_entrypoint_0(actor, 4, actor_getAdditionalMem(actor, 0));
            if (timer_reachedZero_dupe(&actor->unk58)) {
                func_8080130C_chfactorybattery(actor, 6);
            }
            break;
        case 3:
            if (_subaddietaxi_entrypoint_1(actor, func_80800678_chfactorybattery(actor))) {
                func_8080130C_chfactorybattery(actor, 5);
            }
            break;
        case 4:
            if (_subaddietaxi_entrypoint_11(actor, func_80800678_chfactorybattery(actor))) {
                if (_subaddietaxi_entrypoint_5(actor, func_80800678_chfactorybattery(actor))) {
                    func_8080130C_chfactorybattery(actor, 6);
                }
            }
            break;
        case 6:
            local_0 = func_800F3780(func_80101F24(actor), D_80801B88_chfactorybattery, 4);
            local_1 = actor_getAdditionalMem(actor, 1);
            if (_subaddierouteDll_entrypoint_4(actor)) {
                if (func_8010C500(actor)) {
                    local_2 = func_800F1DF4(func_800CC63C(actor->unk70_25 - 1,
                                                          actor->unk70_4 - 1),
                                            actor->position);
                    actor->unk54 = func_8010CD50(actor, character_getActiveIndex()) - 180.0f;
                    if (local_2 + 90.0f < actor->unk54) {
                        actor->unk54 = local_2 + 90.0f;
                    } else if (actor->unk54 < local_2 - 90.0f) {
                        actor->unk54 = local_2 - 90.0f;
                    }
                } else {
                    _subaddierouteDll_entrypoint_6(actor, local_1, actor->unk74_7, 0x3F, 0.4f,
                                                   0x14, 0x28);
                }
                _subaddierouteDll_entrypoint_7(actor, local_1, actor->rotation[1],
                                               actor->unk54, 200.0f, 0x4803);
                actor->unk74_7 = local_1->flags;
            }
            _subaddierouteDll_entrypoint_5(actor, local_1, actor->unk74_7, 0.3f, 1.0f,
                                           300.0f * local_0);
            func_8010C3A8(actor, 0x305425, local_0);
            break;
        case 7:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                func_8080130C_chfactorybattery(actor, 6);
            }
            break;
        case 10:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                func_8080130C_chfactorybattery(actor, 8);
            }
        case 8:
            if (actor->unk64_20) {
                if (_subaddiejoy_entrypoint_6(actor, 1)) {
                    if (timer_reachedZero_dupe(&actor->unk58)) {
                        actor->unk64_20 = 0;
                        actor->unk79_4 = 0;
                        actor->unk58 = 1.0f;
                    } else {
                        actor->unk79_4 = rand_iBounded(1, 4);
                    }
                } else {
                    actor->unk79_4 = 0;
                }
            } else if (timer_reachedZero_dupe(&actor->unk58) && _subaddiejoy_entrypoint_6(actor, 1)) {
                actor->unk64_20 = 1;
                actor->unk58 = 2.0f;
                actor->unk79_4 = rand_iBounded(1, 4);
            }
            local_3 = 600.0f;
            local_3 *= _subaddiejoy_entrypoint_3(actor);
            if (0.5f < func_80101F24(actor)) {
                if (!func_80102CCC(actor)) {
                    func_80102BAC(actor, 1.5f, 1.0f, 20.0f);
                } else {
                    local_x = (0.5f < func_80101F24(actor))
                                  ? (func_80101F24(actor) - 0.5f) * 2.0f
                                  : 0.0f;
                    FACTORYBATTERY_DATA(actor)->unkC = ml_sin_deg(local_x * 180.0f) * local_3;
                    func_8010BA80(actor, 0x201005, 0x20);
                }
            }
            break;
        case 9:
            _subaddiefx_entrypoint_0(actor, 4, actor_getAdditionalMem(actor, 0));
            if (timer_reachedZero_dupe(&actor->unk58)) {
                func_8080130C_chfactorybattery(actor, 8);
            }
            break;
        case 5:
        case 13:
            if (func_8010C9FC(actor->position, func_80103EAC(actor), func_80103EF4(actor),
                              0)) {
                event_sendToActor(actor, EVENT_3E_ACTOR_TOUCHED, 0);
            }
    }

    func_808009C8_chfactorybattery(actor);
    func_80800948_chfactorybattery(actor);
    func_808008C8_chfactorybattery(actor);
    func_80800760_chfactorybattery(actor);
    _subaddietaxi_entrypoint_9(actor, func_80800678_chfactorybattery(actor));
}

s32 func_80801040_chfactorybattery(Actor *actor, s32 event, s32 arg)
{
    s32 state;

    switch (event) {
        case EVENT_3E_ACTOR_TOUCHED:
            switch (actor->unk70_10) {
                case 1:
                case 4:
                case 9:
                    if (_subaddietaxi_entrypoint_2(actor,
                                                   func_80800678_chfactorybattery(actor))) {
                        func_8080130C_chfactorybattery(actor, 2);
                    }
                    return 1;
                case 6:
                case 7:
                    func_8080130C_chfactorybattery(actor, 7);
                    return 1;
                case 8:
                case 10:
                    if (actor->unk79_4 != 0) {
                        func_8080130C_chfactorybattery(actor, 0xA);
                    }
                    return 1;
                case 5:
                case 13:
                    func_800F7A2C(character_getActiveIndex(), 5, actor->position);
                    return 1;
            }
            return 1;
        case EVENT_40_ACTOR_KILLED:
            switch (actor->unk70_10) {
                case 1:
                case 6:
                    func_8080130C_chfactorybattery(actor, 1);
                    return 1;
                case 8:
                case 9:
                case 10:
                    func_8080130C_chfactorybattery(actor, 9);
                    return 1;
            }
            return 1;
        case EVENT_01_EVIL_SPIRIT_POSSESS:
            state = actor->unk70_10;
            if (state == 1 || state == 6 || state == 7) {
                func_8080130C_chfactorybattery(actor, 8);
                return 1;
            }
            return 1;
        case EVENT_02_EVIL_SPIRIT_RELEASE:
            func_80107070(actor, 1);
            return 1;
        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(actor);
            modelRender_setAppendageVisibility(3, actor->unk79_4);
            return 1;
        case EVENT_44_TAXI_PASSENGER_SPAWNED:
            func_80800050_chfactorybattery(actor, arg);
            return 1;
        case EVENT_29_MODEL_LOADED:
            actor->unk0->unk20s = (s32) (func_8010A40C(actor) * 120.0f);
            return 1;
        case EVENT_95_ACTOR_SPAWNED:
            func_808001F8_chfactorybattery(actor);
            return 1;
        case EVENT_4D_FELL_OUT_OF_MAP:
            func_8080000C_chfactorybattery(actor);
            // Matching: empty block steers IDO's register allocation.
            if (1) {
            }
            state = actor->unk70_10;
            if (actor->unk70_10 != 3 &&
                actor->unk70_10 != 4 && state != 5 && state != 0xD) {
                _subaddieDll_entrypoint_1(actor);
                _subaddierouteDll_entrypoint_1(actor);
            }
            return 1;
        default:
            return 0;
    }
}

void func_8080130C_chfactorybattery(Actor *actor, s32 state)
{
    s32 flag;

    switch (state) {
        case 1:
        case 9:
            actor->unk79_4 = 0;
            actor->unk58 = 6.0f;
            break;
        case 6:
            FACTORYBATTERY_DATA(actor)->unkC = 800.0f;
            if (actor_getAdditionalMem(actor, 0) == 0) {
                actor_reallocAdditionalMem(actor, 0, 8);
            }
            if (actor_getAdditionalMem(actor, 1) == 0) {
                actor_reallocAdditionalMem(actor, 1, 0xC);
                _subaddierouteDll_entrypoint_3(actor, actor_getAdditionalMem(actor, 1), actor->position);
            }
            if (actor_getAdditionalMem(actor, 0) != 0) {
                _subaddiefx_entrypoint_1(actor, actor_getAdditionalMem(actor, 0));
            }
            break;
        case 7:
        case 10:
            func_800F7A2C(character_getActiveIndex(), 5, actor->position);
            actor->unk58 = 1.0f;
            break;
        case 8:
            actor->unk64_20 = 0;
            actor->unk79_4 = 0;
            actor->unk58 = 0.0f;
            if (actor_getAdditionalMem(actor, 0) != 0) {
                _subaddiefx_entrypoint_1(actor, actor_getAdditionalMem(actor, 0));
            }
            break;
        case 5:
            flag = func_80800480_chfactorybattery();
            if (flag != 0) {
                flag_setValueTrue(flag);
                flag_setValueTrue(func_80800678_chfactorybattery(actor) - 3 + FLAG_1B4_GI_OPENED_DOOR_WITH_BATTERY_1);
            }
        case 13:
            actor_disableCollision(actor);
    }

    func_80102424(actor, state);
}

void func_808014C0_chfactorybattery(Actor *actor)
{
    SuBaddieFx *effect;

    effect = actor_getAdditionalMem(actor, 0);

    if (effect) {
        _subaddiefx_entrypoint_1(actor, actor_getAdditionalMem(actor, 0));
    }
}

ActorData* chfactorybattery_entrypoint_1(void)
{
    return &D_80801BA8_chfactorybattery;
}
void func_8080150C_chfactorybattery(Actor *actor)
{
    switch (map_getCurrent()) {
        case 0x101:
            func_80103140(actor, ASSET_87F_MODEL_GI_BATTERY_DOOR_FLOOR_1, 0);
            _chdoormake_entrypoint_1(actor, -90.0f, 0x4C, func_80800480_chfactorybattery());
            _chdoormake_entrypoint_9(actor, 0, 6, 0x10);
            break;
        case 0x106:
            _chdoormake_entrypoint_3(actor, 0.0f, 90.0f, func_80103EF4(actor) * 0.75f, 0x44,
                                     func_80800480_chfactorybattery());
            _chdoormake_entrypoint_9(actor, 0, 3, 0x10);
            break;
        case 0x109:
            _chdoormake_entrypoint_3(actor, 0.0f, 90.0f, func_80103EF4(actor) * 0.75f, 0x44,
                                     func_80800480_chfactorybattery());
            _chdoormake_entrypoint_9(actor, 0, 1, 0x10);
            break;
        case 0x10B:
            _chdoormake_entrypoint_3(actor, 0.0f, 90.0f, func_80103EF4(actor) * 0.75f, 0x44,
                                     func_80800480_chfactorybattery());
            _chdoormake_entrypoint_9(actor, 0, 1, 0x10);
    }

    _chdoormake_entrypoint_8(actor, 4);
    _chdoormake_entrypoint_5(actor, 3.0f);
    _chdoormake_entrypoint_6(actor, 1.0f);

    if (flag_getValue(func_80800480_chfactorybattery())) {
        actor->unk74_30 = 1;
        actor->unk74_29 = actor->unk74_30;
    }
}

void func_80801728_chfactorybattery(Actor *actor)
{
    if (!flag_getValue(FLAG_343_DIALOG_GI_BATTERY_DOOR) && func_8010CA74(actor->position, 750) &&
        !flag_getValue(func_80800480_chfactorybattery())) {
        flag_setValueTrue(FLAG_343_DIALOG_GI_BATTERY_DOOR);
        _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1352_DIALOG_MR_TANNOY_BATTERY_DOOR_NO_POWER, 6, actor->position, 0);
        actor->unk74_30 = 1;
    }

    if (!actor->unk74_29 && flag_getValue(func_80800480_chfactorybattery())) {
        _subaddiedialog_entrypoint_11(actor->unk0, ASSET_1353_DIALOG_MR_TANNOY_BATTERY_DOOR_POWERED, 6, actor->position, 0);
        actor->unk74_29 = 1;
    }

    _chdoor_update(actor);
}

s32 func_80801804_chfactorybattery(Actor *actor, s32 param_1, s32 param_2)
{
    if (param_1 == EVENT_95_ACTOR_SPAWNED) {
        if (map_getCurrent() == MAP_101_GI_FLOOR_1) {
            func_80103140(actor, ASSET_87F_MODEL_GI_BATTERY_DOOR_FLOOR_1, 0);
        }
        return _chdoor_eventHandler(actor, param_1, param_2);
    } else {
        return _chdoor_eventHandler(actor, param_1, param_2);
    }
}

ActorData* chfactorybattery_entrypoint_2(void)
{
    return &D_80801BF0_chfactorybattery;
}
