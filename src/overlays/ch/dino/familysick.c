#include "common.h"
#include "ch/dino/familyfx.h"
#include "core2/taxi.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlmtxf.h"
#include "gs/propctrl.h"
#include "su/baddietaxi.h"
#include "su/deflect.h"
#include "ca/pod.h"
#include "ch/baddiesetup.h"
#include "core2/vtx/gclights.h"
#include "core2/model/modelRender.h"
#include "core2/map/gsworld.h"
#include "ba/playerapi.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actormodel.h"
#include "core2/actorspline.h"
#include "gc/cubesearch.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "su/baddiedialog.h"

extern TaxiCallbacks *_chdinofamilysick_entrypoint_0(void);
typedef struct {
    s32 local_0[3];
} Mass64DinoColor;
void func_80800A1C_chdinofamilysick(Actor *actor);

s32 func_80800368_chdinofamilysick(s32 param_0, f32 *param_1, f32 *param_2);
void func_8080030C_chdinofamilysick(s32 param_0, f32 param_1[3], f32 param_2, s32 param_3);
void func_8080000C_chdinofamilysick(Actor *actor);
s32 func_808003B0_chdinofamilysick(Actor *actor, s32 msg, s32 arg);
void func_80800768_chdinofamilysick(Actor *actor);
void func_808005F8_chdinofamilysick(Actor *actor);
s32 func_80800AB0_chdinofamilysick(Actor *this, s32 msg, s32 arg);

TaxiCallbacks D_80800E60_chdinofamilysick = {func_80800368_chdinofamilysick, func_8080030C_chdinofamilysick};
ActorAnimation D_80800E68_chdinofamilysick[6] = {
    {0.0f, 0, 0},
    {8.4f, ASSET_3F7_ANIM_SCRAT_SICK_IDLE, 1},
    {8.4f, ASSET_3F7_ANIM_SCRAT_SICK_IDLE, 1},
    {8.4f, ASSET_3F7_ANIM_SCRAT_SICK_IDLE, 1},
    {8.4f, ASSET_3F7_ANIM_SCRAT_SICK_IDLE, 1},
    {8.4f, ASSET_3F7_ANIM_SCRAT_SICK_IDLE, 1},
};
f32 D_80800E98_chdinofamilysick[4] = {200.0f, 100.0f, 200.0f, 100.0f};
ActorData D_80800EA8_chdinofamilysick = {
    MARKER_129_SCRAT_SICK, PROP_291_SCRAT_SICK, ASSET_89B_MODEL_SCRAT, 1, D_80800E68_chdinofamilysick, func_8080000C_chdinofamilysick, func_80105834,
    actor_drawWithPreDrawEvent, 0x1388, 0, 2.0f, 0, 0, {{132, 288}}, NULL, func_80108ED0, 0, 0, NULL,
    actor_new, {{-0x8000, 21508}}, func_808003B0_chdinofamilysick, NULL
};
ActorAnimation D_80800EF0_chdinofamilysick[8] = {
    {0.0f, 0, 0},
    {8.4f, ASSET_3F7_ANIM_SCRAT_SICK_IDLE, 1},
    {8.4f, ASSET_3F7_ANIM_SCRAT_SICK_IDLE, 1},
    {2.2f, ASSET_3F8_ANIM_STYRACOSAURUS_KID_IDLE, 1},
    {0.5f, ASSET_14C_ANIM_STYRACOSAURUS_FAMILY_WALK, 1},
    {0.35f, ASSET_14C_ANIM_STYRACOSAURUS_FAMILY_WALK, 1},
    {2.2f, ASSET_3F8_ANIM_STYRACOSAURUS_KID_IDLE, 1},
    {2.2f, ASSET_3F8_ANIM_STYRACOSAURUS_KID_IDLE, 1},
};
Mass64DinoColor D_80800F30_chdinofamilysick = {0x0, 0xFF, 0x0};
Mass64DinoColor D_80800F3C_chdinofamilysick = {0xFF, 0xFF, 0xFF};
Vec2f D_80800F48_chdinofamilysick[4] = {{0.0f, 1.0f}, {0.25f, 0.75f}, {0.5f, 1.0f}, {0.75f, 0.75f}};
f32 D_80800F68_chdinofamilysick[4] = {200.0f, 100.0f, 200.0f, 100.0f};
ActorData D_80800F78_chdinofamilysick = {
    MARKER_158_GENERIC, PROP_52D_SCRAT_HEALED, ASSET_89B_MODEL_SCRAT, 1, D_80800EF0_chdinofamilysick, func_80800768_chdinofamilysick,
    func_80800768_chdinofamilysick, actor_drawWithPreDrawEvent, 0x7D0, 0, 2.0f, 0, 0, {{132, 288}}, NULL,
    func_80108ED0, 0, 0, func_808005F8_chdinofamilysick, actor_new, {{-0x8000, 21510}},
    func_80800AB0_chdinofamilysick, NULL
};

// Sick Styracosaurus child (TDL train station, Chuffy wagon, family cave). Actor kind 0.
TaxiCallbacks *chdinofamilysick_entrypoint_0(void)
{
    return &D_80800E60_chdinofamilysick;
}

void func_8080000C_chdinofamilysick(Actor *actor)
{
    s32 pad0;
    f32 *pos;
    f32 **pos_ref;
    switch ((*actor).unk70_10) {
        case 1:
            pos = actor->position;
            if (_subaddiedialog_entrypoint_4(pos, 600, 0)) {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17C7_DIALOG_SCRAT_SICK, 15, pos, ZOOMBOX_SPRITE_39_SCRUT);
            }
            _sudeflect_entrypoint_1(pos, actor->scale * 235.0f, 0.0f, actor->scale * 179.0f,
                                    30);
            break;

        case 3:
            if (_subaddietaxi_entrypoint_1(actor, 2)) {
                flag_setValueTrue(FLAG_189_TDL_SCRAT_ON_CHUFFY);
                func_80102424(actor, 5);
            }
            break;

        case 4:
            if (_subaddietaxi_entrypoint_11(actor, 2) && _subaddietaxi_entrypoint_5(actor, 2)) {
                func_80102424(actor, 1);
            }
            _sudeflect_entrypoint_1(actor->position, actor->scale * 235.0f, 0.0f,
                                    actor->scale * 179.0f, 30);
            break;

        case 5:
            pos = actor->position;
            // Matching: extra pointer to the local, needed for the match.
            pos_ref = &pos;
            if (_subaddiedialog_entrypoint_4(pos, 600, 0)) {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17C8_DIALOG_SCRAT_STILL_SICK, 15, *pos_ref, ZOOMBOX_SPRITE_39_SCRUT);
            }
            _sudeflect_entrypoint_1(pos, actor->scale * 235.0f, 0.0f, actor->scale * 179.0f,
                                    30);
    }

    _subaddietaxi_entrypoint_9(actor, 2);
    _chdinofamilyfx_entrypoint_0(actor);
}

f32 func_808001FC_chdinofamilysick(s32 param_0, f32 *value)
{
    Prop *prop_id;
    f32 result;
    _gccubesearch_entrypoint_9(PROP_52D_SCRAT_HEALED, &prop_id, 1);
    _gspropctrl_entrypoint_11(prop_id, value);
    result = _gspropctrl_entrypoint_12(prop_id);
    return result;
}

void func_80800244_chdinofamilysick(Actor *actor, s32 arg)
{
    f32 pos[3];

    switch (func_800CB3E0(arg)) {
        case 1:
            func_80102424(actor, 1);
            break;
        case 3:
            _subaddietaxi_entrypoint_10(actor, arg, 4);
            break;
        case 4:
            actor->rotation[1] = func_808001FC_chdinofamilysick(arg, pos);
            func_80102424(actor, 3);
            _subaddietaxi_entrypoint_0(actor, arg, pos, -1);
            break;
        case 6:
            func_80102424(actor, 5);
    }
}

void func_8080030C_chdinofamilysick(s32 param_0, f32 param_1[3], f32 param_2, s32 param_3)
{
    _chbaddiesetup_entrypoint_6((void (*)()) _subaddietaxi_entrypoint_16, param_0, *(s32 *) &param_1[0], *(s32 *) &param_1[1],
                                *(s32 *) &param_1[2], *(s32 *) &param_2, param_3);
    // Matching: empty block, needed for the match.
    if (param_0) {
    }
}

s32 func_80800368_chdinofamilysick(s32 param_0, f32 *param_1, f32 *param_2)
{
    if (map_getCurrent() == MAP_121_GGM_INSIDE_CHUFFY_WAGON) {
        func_808001FC_chdinofamilysick(param_0, param_2);
        return 2;
    }
    return 1;
}

s32 func_808003B0_chdinofamilysick(Actor *actor, s32 msg, s32 arg)
{
    u32 state;
    switch (msg) {
        case EVENT_3E_ACTOR_TOUCHED:
            state = actor->unk70_10;
            if (state == 1 || state == 2 || state == 4) {
                if (flag_getValue(FLAG_15D_DIALOG_TDL_SCROTTY) && _subaddietaxi_entrypoint_2(actor, 2))
                    func_80102424(actor, 2);
                return 1;
            }
            return 0;
        case EVENT_44_TAXI_PASSENGER_SPAWNED:
            func_80800244_chdinofamilysick(actor, arg);
            return 1;
        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(actor);
            if (func_801022E4(actor) == 0x3F7) {
                modelRender_setAppendageVisibility(3, 1);
                return 1;
            }
            modelRender_setAppendageVisibility(1, 0);
            modelRender_setAppendageVisibility(2, 1);
            modelRender_setAppendageVisibility(3, 2);
            return 1;
        case EVENT_37_RESTART_ANIM:
            func_80101EE4(actor, 0.0f);
            return 1;
        case EVENT_95_ACTOR_SPAWNED:
            if (_glcutDll_entrypoint_20()) {
                actor_mark_delete(actor);
                return 1;
            }
            if (actor->unk78_5) {
                if (flag_getValue(FLAG_189_TDL_SCRAT_ON_CHUFFY) || flag_getValue(FLAG_15E_MUMBO_MAGIC_HEAL_SCRAT)) {
                    actor_mark_delete(actor);
                    return 1;
                }
                if (!_subaddietaxi_entrypoint_13(actor, 2, &_chdinofamilysick_entrypoint_0, 7)) {
                    actor_mark_delete(actor);
                }
            } else if (func_800CB3E0(2) == 6 || flag_getValue(FLAG_189_TDL_SCRAT_ON_CHUFFY) || flag_getValue(FLAG_15E_MUMBO_MAGIC_HEAL_SCRAT)) {
                actor_mark_delete(actor);
            }
            return 1;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_4(actor->position);
            _gcdialogcamera_entrypoint_3(D_80800E98_chdinofamilysick, actor->scale);
            return 3;
        default:
            return 0;
    }
}

ActorData* chdinofamilysick_entrypoint_1(void)
{
    return &D_80800EA8_chdinofamilysick;
}
void func_808005F8_chdinofamilysick(Actor *actor)
{
    s32 map_id;

    map_id = map_getCurrent();
    switch (map_id) {
        case 0x114:
            if (_glcutDll_entrypoint_19(0x38) == 0) {
                actorMarker_mark_delete(actor->unk0);
            }
            return;
        case 0x118:
            if (_glcutDll_entrypoint_20() != 0) {
                if (func_80105494(actor) != 0) {
                    actor_mark_delete(actor);
                    return;
                }
                func_80102424(actor, 7);
                return;
            }
            if (_glcutDll_entrypoint_19(0x38) == 0) {
                if (func_80105494(actor) == 0) {
                    if ((flag_getValue(FLAG_189_TDL_SCRAT_ON_CHUFFY) == 0) && (flag_getValue(FLAG_15E_MUMBO_MAGIC_HEAL_SCRAT) != 0)) {
                        func_80102424(actor, 6);
                        return;
                    }
                    actor_mark_delete(actor);
                    return;
                }
                actor_mark_delete(actor);
            }
            break;
        case 0x121:
            if (flag_getValue(FLAG_189_TDL_SCRAT_ON_CHUFFY) != 0) {
                if (flag_getValue(FLAG_15E_MUMBO_MAGIC_HEAL_SCRAT) != 0) {
                    func_80102424(actor, 3);
                    return;
                }
                func_80102424(actor, 1);
                return;
            }
            actorMarker_mark_delete(actor->unk0);
            return;
        default:
            actorMarker_mark_delete(actor->unk0);
    }
}

void func_80800768_chdinofamilysick(Actor *actor)
{
    s32 color[3];
    Mass64DinoColor color_from;
    Mass64DinoColor color_to;

    switch (actor->unk70_10) {
        case 1:
            if (_subaddiedialog_entrypoint_4(actor->position, 600, 0)) {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17C8_DIALOG_SCRAT_STILL_SICK, 0xF, actor->position, ZOOMBOX_SPRITE_39_SCRUT);
            }
            break;
        case 2:
            color_from = D_80800F30_chdinofamilysick;
            color_to = D_80800F3C_chdinofamilysick;
            func_800F3214(color, color_from.local_0, color_to.local_0,
                          func_80101F24(actor));
            light_setColors(actor->unk54s, color);
            break;
        case 3:
            if (_subaddiedialog_entrypoint_4(actor->position, 600, 0)) {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17C9_DIALOG_SCRAT_HEALED_1, 0xF, actor->position, ZOOMBOX_SPRITE_39_SCRUT);
            }
            _sudeflect_entrypoint_1(actor->position, actor->scale * 235.0f, 0.0f,
                                    actor->scale * 179.0f, 30);
            break;
        case 4:
            if (func_80105A5C(actor)) {
                _glcutDll_entrypoint_24(0x118, -1, 0x38);
                actorMarker_mark_delete(actor->unk0);
            } else {
                if (func_80105998(actor, 0.15f)) {
                    _subaddiedialog_entrypoint_11(actor->unk0, ASSET_180D_DIALOG_SCRAT_HEALED_2, 0xF, actor->position,
                                                  ZOOMBOX_SPRITE_39_SCRUT);
                }
                func_80800A1C_chdinofamilysick(actor);
            }
            break;
        case 5:
            if (func_80105A5C(actor)) {
                flag_setValueFalse(FLAG_189_TDL_SCRAT_ON_CHUFFY);
                event_sendToActorsOfType(PROP_290_SCROTTY, EVENT_33_STYRACOSAURUS_KID_HELPED, 0);
                func_80102424(actor, 6);
                actor->unk74_0 = 0;
            } else {
                func_80800A1C_chdinofamilysick(actor);
            }
            break;
        case 6:
            if (_subaddiedialog_entrypoint_4(actor->position, 600, 0)) {
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_17CA_DIALOG_SCRAT_HOME_HEALED, 0xF, actor->position, ZOOMBOX_SPRITE_39_SCRUT);
            }
    }
    _sudeflect_entrypoint_1(actor->position, actor->scale * 235.0f, 0.0f,
                            actor->scale * 179.0f, 30);
    _chdinofamilyfx_entrypoint_0(actor);
}

void func_80800A1C_chdinofamilysick(Actor *actor)
{
    f32 curve;
    f32 scale_factor;
    curve = func_800F3780(func_80101F24(actor), D_80800F48_chdinofamilysick, 4);
    if (actor->unk70_10 == 4) {
        scale_factor = 0.75f;
    } else {
        scale_factor = 1.0f;
    }
    // Matching: the `* 1.0f` is needed for the match.
    func_80105A9C(actor, (scale_factor * 1.0f) * (curve * 1200.0f));
    func_80105834(actor);
}

s32 func_80800AB0_chdinofamilysick(Actor *this, s32 msg, s32 arg)
{
    f32 vec[3];

    switch (msg) {
        case EVENT_49_MAP_LOADED:
            switch (map_getCurrent()) {
                case 0x114:
                    if (_glcutDll_entrypoint_19(0x38)) {
                        func_80102424(this, 4);
                        _capod_entrypoint_13(this->unk0, 0, 5, 0x2831);
                        this->unk74_0 = 0;
                        return 1;
                    }
                    break;
                case 0x118:
                    if (_glcutDll_entrypoint_19(0x38)) {
                        if (func_80105494(this)) {
                            func_80102424(this, 5);
                            _capod_entrypoint_13(
                                this->unk0, 0, 0xC,
                                ((flag_getValue(FLAG_08A_TDL_SCRUT_RETURNED) && flag_getValue(FLAG_15F_MUMBO_MAGIC_ENLARGE_SCRIT)) ? 0 : 0x100) |
                                    0x2831);
                            this->unk74_0 = 0;
                            return 1;
                        }
                        actor_mark_delete(this);
                    }
                    break;
                case 0x121:
                    if (_glcutDll_entrypoint_19(0x71)) {
                        this->unk54s = light_createNew();
                        func_800C8E54(this->unk54s, func_80103EAC(this) * 1.5f, func_80103EAC(this) * 2.0f);
                        func_800C8FB0(this->unk54s, 0, 0xFF, 0);
                        func_800C8F64(this->unk54s, 3);
                        func_800EEC30(vec, 45.0f, this->rotation[1], func_80103EAC(this) * 2.0f);
                        ml_vec3f_add(vec, this->position);
                        light_setPosition(this->unk54s, vec);
                        func_80102424(this, 2);
                        return 1;
                    }
            }
            return 0;
        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(this);
            if (func_801022E4(this) == 0x3F7) {
                modelRender_setAppendageVisibility(3, 1);
            } else {
                modelRender_setAppendageVisibility(1, 0);
                modelRender_setAppendageVisibility(2, 1);
                modelRender_setAppendageVisibility(3, 2);
            }
            return 1;
        case EVENT_33_STYRACOSAURUS_KID_HELPED:
            func_80102424(this, 3);
            return 1;
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_4(this->position);
            _gcdialogcamera_entrypoint_3(D_80800F68_chdinofamilysick, this->scale);
            return 3;
    }
    return 0;
}

ActorData* chdinofamilysick_entrypoint_2(void)
{
    return &D_80800F78_chdinofamilysick;
}
