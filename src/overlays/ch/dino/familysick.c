#include "common.h"
#include "ch/dino/familyfx.h"
#include "core2/1EA4CD0.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1ECBCC0.h"
#include "gs/propctrl.h"
#include "su/baddietaxi.h"
#include "su/deflect.h"
#include "ca/pod.h"
#include "ch/baddiesetup.h"
#include "core2/1EA1DA0.h"
#include "core2/1EB5E70.h"
#include "core2/1EC3810.h"
#include "core2/1ECD170.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDED00.h"
#include "gc/cubesearch.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "su/baddiedialog.h"

#define SFX (*(s32 *) &this->unk54)
#define F74 ((ActorFlags74 *) ((u8 *) this + 0x74))
extern f32 func_800F3780_raw(f32, void *, u32);
typedef struct {
    u32 pad74_4 : 28;
    u32 unk74_0 : 4;
} ActorFlags74;
extern s32 map_getCurrent_raw();
typedef struct {
    u8 local_0[0x78];
    u32 local_1 : 26;
    u32 local_2 : 1;
    u32 local_3 : 5;
} DinoSickFlags49;
extern u8 _chdinofamilysick_entrypoint_0[];
typedef struct {
    u32 local_0[3];
} Mass64DinoColor;
extern f32 func_80101F24_raw();
void func_80800A1C_chdinofamilysick();
extern u8 boot_thread_stack[];

s32 func_80800368_chdinofamilysick(s32 param_0, s32 param_1, s32 param_2);
void func_8080030C_chdinofamilysick(s32 param_0[3], s32 param_1[3], s32 param_2, Unk80132ED0 *param_3);
void func_8080000C_chdinofamilysick(Actor *actor);
s32 func_808003B0_chdinofamilysick(Actor *actor, s32 msg, s32 arg);
void func_80800768_chdinofamilysick(Actor *actor);
void func_808005F8_chdinofamilysick(Actor *actor);
s32 func_80800AB0_chdinofamilysick(Actor *this, s32 msg, s32 arg);

int D_80800E60_chdinofamilysick[2] = {(u32) func_80800368_chdinofamilysick,
                                      (u32) func_8080030C_chdinofamilysick};
ActorAnimation D_80800E68_chdinofamilysick[6] = {
    {0.0f, 0, 0},
    {8.4f, 0x3F7, 1},
    {8.4f, 0x3F7, 1},
    {8.4f, 0x3F7, 1},
    {8.4f, 0x3F7, 1},
    {8.4f, 0x3F7, 1},
};
f32 D_80800E98_chdinofamilysick[4] = {200.0f, 100.0f, 200.0f, 100.0f};
ActorData D_80800EA8_chdinofamilysick = {
    297, 657, 0x89B, 1, D_80800E68_chdinofamilysick, func_8080000C_chdinofamilysick, func_80105834,
    func_801018A4, 0x1388, 0, 2.0f, 0, 0, {{132, 288}}, NULL, func_80108ED0, 0, 0, NULL,
    func_80107C2C, {{-0x8000, 21508}}, func_808003B0_chdinofamilysick, NULL
};
ActorAnimation D_80800EF0_chdinofamilysick[8] = {
    {0.0f, 0, 0},
    {8.4f, 0x3F7, 1},
    {8.4f, 0x3F7, 1},
    {2.2f, 0x3F8, 1},
    {0.5f, 332, 1},
    {0.35f, 332, 1},
    {2.2f, 0x3F8, 1},
    {2.2f, 0x3F8, 1},
};
Mass64DinoColor D_80800F30_chdinofamilysick = {0x0, 0xFF, 0x0};
Mass64DinoColor D_80800F3C_chdinofamilysick = {0xFF, 0xFF, 0xFF};
f32 D_80800F48_chdinofamilysick[8] = {0.0f, 1.0f, 0.25f, 0.75f, 0.5f, 1.0f, 0.75f, 0.75f};
f32 D_80800F68_chdinofamilysick[4] = {200.0f, 100.0f, 200.0f, 100.0f};
ActorData D_80800F78_chdinofamilysick = {
    344, 1325, 0x89B, 1, D_80800EF0_chdinofamilysick, func_80800768_chdinofamilysick,
    func_80800768_chdinofamilysick, func_801018A4, 0x7D0, 0, 2.0f, 0, 0, {{132, 288}}, NULL,
    func_80108ED0, 0, 0, func_808005F8_chdinofamilysick, func_80107C2C, {{-0x8000, 21510}},
    func_80800AB0_chdinofamilysick, NULL
};

// Sick Styracosaurus child (TDL train station, Chuffy wagon, family cave). Actor kind 0.
int *chdinofamilysick_entrypoint_0()
{
    return D_80800E60_chdinofamilysick;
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
                _subaddiedialog_entrypoint_11(actor->unk0, 0x17C7, 15, pos, 0x39);
            }
            _sudeflect_entrypoint_1(pos, actor->scale * 235.0f, 0.0f, actor->scale * 179.0f,
                                    30);
            break;

        case 3:
            if (_subaddietaxi_entrypoint_1(actor, 2)) {
                flag_setValueTrue(0x189);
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
                _subaddiedialog_entrypoint_11(actor->unk0, 0x17C8, 15, *pos_ref, 0x39);
            }
            _sudeflect_entrypoint_1(pos, actor->scale * 235.0f, 0.0f, actor->scale * 179.0f,
                                    30);
    }

    _subaddietaxi_entrypoint_9(actor, 2);
    _chdinofamilyfx_entrypoint_0(actor);
}

f32 func_808001FC_chdinofamilysick(s32 param_0, s32 value)
{
    s32 prop_id;
    f32 result;
    _gccubesearch_entrypoint_9(0x52D, &prop_id, 1);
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

void func_8080030C_chdinofamilysick(s32 param_0[3], s32 param_1[3], s32 param_2, Unk80132ED0 *param_3)
{
    _chbaddiesetup_entrypoint_6(&_subaddietaxi_entrypoint_16, param_0, param_1[0], param_1[1],
                                param_1[2], param_2, param_3);
    // Matching: empty block, needed for the match.
    if (param_0) {
    }
}

s32 func_80800368_chdinofamilysick(s32 param_0, s32 param_1, s32 param_2)
{
    if (map_getCurrent_raw(param_0) == 0x121) {
        func_808001FC_chdinofamilysick(param_0, param_2);
        return 2;
    }
    return 1;
}

s32 func_808003B0_chdinofamilysick(Actor *actor, s32 msg, s32 arg)
{
    u32 state;
    switch (msg) {
        case 0x3E:
            state = actor->unk70_10;
            if (state == 1 || state == 2 || state == 4) {
                if (flag_getValue(0x15D) && _subaddietaxi_entrypoint_2(actor, 2))
                    func_80102424(actor, 2);
                return 1;
            }
            return 0;
        case 0x44:
            func_80800244_chdinofamilysick(actor, arg);
            return 1;
        case 0x1F:
            func_801015D0(actor);
            if (func_801022E4(actor) == 0x3F7) {
                func_800DF744(3, 1);
                return 1;
            }
            func_800DF744(1, 0);
            func_800DF744(2, 1);
            func_800DF744(3, 2);
            return 1;
        case 0x37:
            func_80101EE4(actor, 0.0f);
            return 1;
        case 0x95:
            if (_glcutDll_entrypoint_20()) {
                actor_mark_delete(actor);
                return 1;
            }
            if (((DinoSickFlags49 *) actor)->local_2) {
                if (flag_getValue(0x189) || flag_getValue(0x15E)) {
                    actor_mark_delete(actor);
                    return 1;
                }
                if (!_subaddietaxi_entrypoint_13(actor, 2, &_chdinofamilysick_entrypoint_0, 7)) {
                    actor_mark_delete(actor);
                }
            } else if (func_800CB3E0(2) == 6 || flag_getValue(0x189) || flag_getValue(0x15E)) {
                actor_mark_delete(actor);
            }
            return 1;
        case 0x52:
            _gcdialogcamera_entrypoint_4(actor->position);
            _gcdialogcamera_entrypoint_3(D_80800E98_chdinofamilysick, actor->scale);
            return 3;
        default:
            return 0;
    }
}

ActorData* chdinofamilysick_entrypoint_1()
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
                func_800FFA88(actor->unk0);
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
                    if ((flag_getValue(0x189) == 0) && (flag_getValue(0x15E) != 0)) {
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
            if (flag_getValue(0x189) != 0) {
                if (flag_getValue(0x15E) != 0) {
                    func_80102424(actor, 3);
                    return;
                }
                func_80102424(actor, 1);
                return;
            }
            func_800FFA88(actor->unk0);
            return;
        default:
            func_800FFA88(actor->unk0);
    }
}

void func_80800768_chdinofamilysick(Actor *actor)
{
    Mass64DinoColor color;
    Mass64DinoColor color_from;
    Mass64DinoColor color_to;

    switch (actor->unk70_10) {
        case 1:
            if (_subaddiedialog_entrypoint_4(actor->position, 600, 0)) {
                _subaddiedialog_entrypoint_11(actor->unk0, 0x17C8, 0xF, actor->position, 0x39);
            }
            break;
        case 2:
            color_from = D_80800F30_chdinofamilysick;
            color_to = D_80800F3C_chdinofamilysick;
            func_800F3214(color.local_0, color_from.local_0, color_to.local_0,
                          func_80101F24(actor));
            func_800C8E84(*(s32 *) &actor->unk54, color.local_0);
            break;
        case 3:
            if (_subaddiedialog_entrypoint_4(actor->position, 600, 0)) {
                _subaddiedialog_entrypoint_11(actor->unk0, 0x17C9, 0xF, actor->position, 0x39);
            }
            _sudeflect_entrypoint_1(actor->position, actor->scale * 235.0f, 0.0f,
                                    actor->scale * 179.0f, 30);
            break;
        case 4:
            if (func_80105A5C(actor)) {
                _glcutDll_entrypoint_24(0x118, -1, 0x38);
                func_800FFA88(actor->unk0);
            } else {
                if (func_80105998(actor, 0.15f)) {
                    _subaddiedialog_entrypoint_11(actor->unk0, 0x180D, 0xF, actor->position,
                                                  0x39);
                }
                func_80800A1C_chdinofamilysick(actor);
            }
            break;
        case 5:
            if (func_80105A5C(actor)) {
                flag_setValueFalse(0x189);
                event_sendToActorsOfType(0x290, 0x33, 0);
                func_80102424(actor, 6);
                actor->unk74_0 = 0;
            } else {
                func_80800A1C_chdinofamilysick(actor);
            }
            break;
        case 6:
            if (_subaddiedialog_entrypoint_4(actor->position, 600, 0)) {
                _subaddiedialog_entrypoint_11(actor->unk0, 0x17CA, 0xF, actor->position, 0x39);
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
    curve = func_800F3780_raw(func_80101F24_raw(), &D_80800F48_chdinofamilysick, 4);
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
        case 0x49:
            switch (map_getCurrent()) {
                case 0x114:
                    if (_glcutDll_entrypoint_19(0x38)) {
                        func_80102424(this, 4);
                        _capod_entrypoint_13(this->unk0, 0, 5, 0x2831);
                        F74->unk74_0 = 0;
                        return 1;
                    }
                    break;
                case 0x118:
                    if (_glcutDll_entrypoint_19(0x38)) {
                        if (func_80105494(this)) {
                            func_80102424(this, 5);
                            _capod_entrypoint_13(
                                this->unk0, 0, 0xC,
                                ((flag_getValue(0x8A) && flag_getValue(0x15F)) ? 0 : 0x100) |
                                    0x2831);
                            F74->unk74_0 = 0;
                            return 1;
                        }
                        actor_mark_delete(this);
                    }
                    break;
                case 0x121:
                    if (_glcutDll_entrypoint_19(0x71)) {
                        SFX = func_800C8A98();
                        func_800C8E54(SFX, func_80103EAC(this) * 1.5f, func_80103EAC(this) * 2.0f);
                        func_800C8FB0(SFX, 0, 0xFF, 0);
                        func_800C8F64(SFX, 3);
                        func_800EEC30(vec, 45.0f, this->rotation[1], func_80103EAC(this) * 2.0f);
                        ml_vec3f_add(vec, this->position);
                        func_800C8CB8(SFX, vec);
                        func_80102424(this, 2);
                        return 1;
                    }
            }
            return 0;
        case 0x1F:
            func_801015D0(this);
            if (func_801022E4(this) == 0x3F7) {
                func_800DF744(3, 1);
            } else {
                func_800DF744(1, 0);
                func_800DF744(2, 1);
                func_800DF744(3, 2);
            }
            return 1;
        case 0x33:
            func_80102424(this, 3);
            return 1;
        case 0x52:
            _gcdialogcamera_entrypoint_4(this->position);
            _gcdialogcamera_entrypoint_3(D_80800F68_chdinofamilysick, this->scale);
            return 3;
    }
    return 0;
}

ActorData* chdinofamilysick_entrypoint_2()
{
    return &D_80800F78_chdinofamilysick;
}
