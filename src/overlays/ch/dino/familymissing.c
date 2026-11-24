#include "ch/dino/familymissing.h"

typedef struct
{
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
}unkDinoFamilyMissing;

s32 func_80800324_chdinofamilymissing(Actor* arg0, s32 arg1);
void func_80800418_chdinofamilymissing(Actor* arg0);

extern u8 boot_thread_stack[];

int func_808004A4_chdinofamilymissing(Actor *actor, s32 msg, s32 msg_arg);
void func_80800104_chdinofamilymissing(Actor* arg0);
void func_80800000_chdinofamilymissing(Actor* arg0);

u32 D_80800660_chdinofamilymissing[1] = {0x0};
u8 D_80800664_chdinofamilymissing[60] = {
    0x0,  0x0,  0x0,  0x0,  0x3F, 0x0,  0x0,  0x0,  0x1,  0x4C, 0x0,  0x1,  0x3E, 0xB3, 0x33,
    0x33, 0x1,  0x4C, 0x0,  0x1,  0x40, 0xC,  0xCC, 0xCD, 0x3,  0xF8, 0x0,  0x1,  0x40, 0xC,
    0xCC, 0xCD, 0x3,  0xF8, 0x0,  0x1,  0x40, 0xC,  0xCC, 0xCD, 0x3,  0xF8, 0x0,  0x1,  0x40,
    0xC,  0xCC, 0xCD, 0x3,  0xF8, 0x0,  0x1,  0x40, 0xC,  0xCC, 0xCD, 0x3,  0xF8, 0x0,  0x1};
u32 D_808006A0_chdinofamilymissing[3] = {0x13044C, 0xA00B3, 0};
s32 D_808006AC_chdinofamilymissing[8] = {0, 0x3F800000, 0x3E800000, 0x3F400000, 0x3F000000, 0x3F800000, 0x3F400000, 0x3F400000};
f32 D_808006CC_chdinofamilymissing[4] = {2e+02f, 1e+02f, 2e+02f, 1e+02f};
int D_808006DC_chdinofamilymissing[21] = {0x12B0293,
                                          0x6CC0001,
                                          (u32) &D_80800660_chdinofamilymissing,
                                          (u32) func_80800104_chdinofamilymissing,
                                          (u32) func_80800104_chdinofamilymissing,
                                          (u32) func_801018A4,
                                          0x13880000,
                                          0x40000000,
                                          0x0,
                                          0x840100,
                                          0x0,
                                          0x0,
                                          0x0,
                                          (u32) func_80800000_chdinofamilymissing,
                                          (u32) func_80107C2C,
                                          (u32) ((u8 *) boot_thread_stack + 0xF26),
                                          (u32) func_808004A4_chdinofamilymissing,
                                          0x0,
                                          0x0,
                                          0x0,
                                          0x0};

void func_80800000_chdinofamilymissing(Actor* arg0)
{
    switch (map_getCurrent())
    {
    case MAP_114_TDL_TRAIN_STATION:
        if (!_glcutDll_entrypoint_19(0x35))
        {
            actor_mark_delete(arg0);
        }
        break;
    case MAP_118_TDL_STYRACOSAURUS_FAMILY_CAVE:
        if (_glcutDll_entrypoint_20())
        {
            if (func_80105494(arg0))
            {
                actor_mark_delete(arg0);
            }
            else
            {
                func_80102424(arg0, 7);
            }
        }
        else if (!_glcutDll_entrypoint_19(0x35) || !func_80105494(arg0))
        {
            if (flag_getValue(FLAG_08A_UNK) && !func_80105494(arg0))
            {
                func_80102424(arg0, 5);
            }
            else
            {
                actor_mark_delete(arg0);
            }
        }
        break;
    default:
        actor_mark_delete(arg0);
        break;
    }
}

void func_80800104_chdinofamilymissing(Actor* arg0)
{
    _sudeflect_entrypoint_1(arg0->position, func_80103EF4(arg0), 0.0f, func_80103EAC(arg0), 0xA);
    switch (arg0->unk70_10)
    {
    case 1:
        func_80800418_chdinofamilymissing(arg0);
        func_80105834(arg0);
        if (func_80105998(arg0, 0.15f))
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x17CD, 0xF, arg0->position, 0x39);
        }
        if (func_80105A5C(arg0))
        {
            _glcutDll_entrypoint_24(MAP_118_TDL_STYRACOSAURUS_FAMILY_CAVE, -1, 0x35);
            actor_mark_delete(arg0);
        }
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808006A0_chdinofamilymissing, 0.47f);
        break;
    case 2:
        if (func_80105A5C(arg0))
        {
            flag_setValueFalse(FLAG_588_UNK);
            func_80102424(arg0, 3);
            arg0->unk74_0 = 0;
        }
        else
        {
            func_80800418_chdinofamilymissing(arg0);
            func_80105834(arg0);
        }
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_808006A0_chdinofamilymissing, 0.47f);
        break;
    case 3:
        if (func_80105A5C(arg0))
        {
            flag_setValueTrue(FLAG_08A_UNK);
            event_sendToActorsOfType(0x290, 0x33, 2);
            func_80102424(arg0, 4);
        }
        break;
    case 4:
        break;
    case 5:
        _sudeflect_entrypoint_1(arg0->position, arg0->scale * 235.0f, 0.0f, arg0->scale * 179.0f, 0x1E);
        if (_subaddiedialog_entrypoint_4(arg0->position, 600, 0))
        {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x17CE, 0xF, arg0->position, 0x39);
        }
        break;
    }
    _chdinofamilyfx_entrypoint_0(arg0);
}

s32 func_80800324_chdinofamilymissing(Actor* arg0, s32 arg1)
{
    switch (map_getCurrent())
    {
    case MAP_114_TDL_TRAIN_STATION:
        if (_glcutDll_entrypoint_19(0x35))
        {
            func_80102424(arg0, 1);
            _capod_entrypoint_13(arg0->unk0, NULL, 5, 0x2831);
            return TRUE;
        }
        break;
    case MAP_118_TDL_STYRACOSAURUS_FAMILY_CAVE:
        if (_glcutDll_entrypoint_19(0x35) && func_80105494(arg0))
        {
            func_80102424(arg0, 2);
            _capod_entrypoint_13(arg0->unk0, NULL, 0xC, 0x2831);
            return TRUE;
        }
        if (_glcutDll_entrypoint_19(0x38) && func_80105494(arg0))
        {
            actor_mark_delete(arg0);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

void func_80800418_chdinofamilymissing(Actor* arg0)
{
    f32 temp;

    temp = func_800F3780(func_80101F24(arg0), D_808006AC_chdinofamilymissing, 4);
    func_80105A9C(arg0, ((arg0->unk70_10 == 1) ? 0.75f : 1.0f) * (temp * 1200.0f));
}

int func_808004A4_chdinofamilymissing(Actor *actor, s32 msg, s32 msg_arg)
{
    switch (msg) {
        case 0x49:
            return func_80800324_chdinofamilymissing(actor, msg_arg);
        case 0x1F:
            func_801015D0(actor);
            if (*(u16 *) (D_80800664_chdinofamilymissing + actor->unk70_10 * 8) == 0x14D) {
                func_800DF744(3, 1);
                return 1;
            }
            func_800DF744(1, 0);
            func_800DF744(2, 1);
            func_800DF744(3, 2);
            return 1;
        case 0x52:
            _gcdialogcamera_entrypoint_4(actor->position);
            _gcdialogcamera_entrypoint_3(((u8 *)&D_808006CC_chdinofamilymissing), actor->scale);
            return 3;
        case 0xB:
            if (msg_arg == 12 && _glcutDll_entrypoint_19(0x35)) {
                if (flag_getValue(0x189) && flag_getValue(0x15E)) {
                    _glcutDll_entrypoint_24(0x114, -1, 0x38);
                    return 3;
                }
                if (!flag_getValue(0x15E) || flag_getValue(0x189) || !flag_getValue(0x15F))
                    _glcutDll_entrypoint_17();
            }
            return 3;
        default:
            return 0;
    }
}

ActorData* chdinofamilymissing_entrypoint_0()
{
    return &D_808006DC_chdinofamilymissing;
}
