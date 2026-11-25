#include "common.h"
#include "ch/firefx.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ED4E30.h"
#include "core2/rand.h"
#include "su/expression.h"
#include "ca/pod.h"
#include "core2/1E93440.h"
#include "core2/1E99980.h"
#include "core2/1EA9160.h"
#include "core2/1EB5E70.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE27C0.h"
#include "core2/1EE5DF0.h"
#include "core2/1EE7080.h"
#include "gc/dialogcamera.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddieitem.h"
#include "su/baddiepallette.h"
#include "su/baddieskeleton.h"

s32 _capod_entrypoint_2_raw();
s32 _capod_entrypoint_3_raw();
s32 _capod_entrypoint_6_raw();
s32 _subaddiepalette_entrypoint_2_raw(Actor *, void *, s32, f32);
s32 func_800F640C_raw();

typedef struct {
    /* 0x000 */ u16 asset;
    /* 0x002 */ u16 prevAsset;
    /* 0x004 */ s16 state;
    /* 0x006 */ s16 dirty;
    /* 0x008 */ f32 timer;
    /* 0x00C */ f32 duration;
    /* 0x010 */ u8 colors[0x800];
} NicecavemenPalette;
typedef struct {
    /* 0x000 */ u8 pad0[0x10];
    /* 0x010 */ f32 unk10;
    /* 0x014 */ NicecavemenPalette palette;
    /* 0x824 */ s32 unk824;
} NicecavemenMem;
extern void func_800DF744_raw();
typedef union {
    Unk80132ED0 *local_0;
    s32 local_1;
} CaveEvent60;
typedef struct {
    f32 v[7];
} CavemenSnd;
void func_80800624_chnicecavemen();
void func_8080077C_chnicecavemen();
int func_80800AB8_chnicecavemen();
int func_80800BF8_chnicecavemen();
int func_80800C6C_chnicecavemen();
void func_80801200_chnicecavemen();
s32 func_8080126C_chnicecavemen();
int func_808013D0_chnicecavemen();
int func_80801428_chnicecavemen();
int func_80801464_chnicecavemen();
int func_80801508_chnicecavemen();
int func_80801580_chnicecavemen();
void func_80800CC8_chnicecavemen();
s32 func_8080134C_chnicecavemen();
// TU-NOTE: the .data of this overlay is defined in this file. The tables hold pointers to
// functions of this file; IDO schedules some of them differently unless the tables are in the
// same unit. D_80801A5C and D_80801AA4 are declared int[] (uses written as NAME[0]).
extern void _chfirefx_entrypoint_4();
extern u8 boot_thread_stack[];

void func_80800128_chnicecavemen(Actor *actor);
void func_808003B8_chnicecavemen(Actor* arg0);
void func_80800030_chnicecavemen(Actor *actor);
int func_808003D8_chnicecavemen(Actor *actor, s32 msg, s32 arg);
void func_80801604_chnicecavemen(Actor *actor);
int func_808016E8_chnicecavemen(Actor *actor, s32 event, CaveEvent60 arg);

subaddiedialog_UnkStruct1 D_80801810_chnicecavemen[7] = {
    {1, 6095, 1, 0},
    {1, 6096, 2, 0},
    {512, 6160, 1, 0},
    {512, 6096, 2, 0},
    {0x400, 6159, 1, 0},
    {0x400, 6096, 2, 0},
    {0xFFFEDFFF, 4619, 3, 0},
};
subaddiedialog_UnkStruct1 D_80801848_chnicecavemen[7] = {
    {1, 6097, 1, 0},
    {1, 6098, 2, 0},
    {512, 6097, 1, 0},
    {512, 6098, 2, 0},
    {0x400, 6097, 1, 0},
    {0x400, 6098, 2, 0},
    {0xFFFEDFFF, 4619, 3, 0},
};
subaddiedialog_UnkStruct1 D_80801880_chnicecavemen[7] = {
    {1, 6099, 1, 0},
    {1, 6100, 2, 0},
    {512, 6099, 1, 0},
    {512, 6100, 2, 0},
    {0x400, 6099, 1, 0},
    {0x400, 6100, 2, 0},
    {0xFFFEDFFF, 4619, 3, 0},
};
subaddiedialog_UnkStruct1 D_808018B8_chnicecavemen[4] = {{1, 6105, 2, 0}, {512, 6105, 2, 0}, {0x400, 6105, 2, 0}, {0xFFFEDFFF, 4619, 3, 0}};
f32 D_808018D8_chnicecavemen[4] = {130.0f, 120.0f, 120.0f, 60.0f};
s16 D_808018E8_chnicecavemen[18] = {29, 2024, 43, 1382, 1382, 34, 512, 512, 1920, 1920, 21, 0, 192, 30, 4, 4, 0, 0};
ActorAnimation D_8080190C_chnicecavemen[14] = {
    {0.0f, 0, 0},
    {6.5f, 717, 1},
    {6.5f, 717, 1},
    {6.02f, 738, 1},
    {3.73f, 726, 1},
    {6.5f, 717, 1},
    {6.02f, 738, 1},
    {3.7f, 720, 2},
    {6.5f, 717, 1},
    {6.5f, 717, 1},
    {6.02f, 738, 1},
    {0.43f, 725, 2},
    {3.73f, 726, 1},
    {3.73f, 726, 1},
};
ActorAnimation D_8080197C_chnicecavemen[14] = {
    {0.0f, 0, 0},
    {8.45f, 719, 1},
    {8.45f, 719, 1},
    {6.15f, 737, 1},
    {3.95f, 724, 1},
    {8.45f, 719, 1},
    {6.15f, 737, 1},
    {3.7f, 722, 2},
    {8.45f, 719, 1},
    {8.45f, 719, 1},
    {6.15f, 737, 1},
    {0.0f, 0, 1},
    {3.95f, 724, 1},
    {3.95f, 724, 1},
};
ActorAnimation D_808019EC_chnicecavemen[14] = {
    {0.0f, 0, 0},
    {7.33f, 718, 1},
    {7.33f, 718, 1},
    {6.02f, 738, 1},
    {2.6f, 723, 1},
    {7.33f, 718, 1},
    {6.02f, 738, 1},
    {3.7f, 721, 2},
    {7.33f, 718, 1},
    {7.33f, 718, 1},
    {6.02f, 738, 1},
    {0.0f, 0, 1},
    {2.6f, 723, 1},
    {2.6f, 723, 1},
};
ActorData D_80801A5C_chnicecavemen = {783, 934, 0x7E5, 1, D_8080190C_chnicecavemen, func_80800128_chnicecavemen, func_80105834,
    func_801018A4, 0, 0, 1.0f, 0, 0, {{16512, 356}}, func_808003B8_chnicecavemen,
    NULL, 0x828, 0, func_80800030_chnicecavemen, func_80107C2C, {{-32768, 29714}},
    func_808003D8_chnicecavemen, NULL};
ActorData D_80801AA4_chnicecavemen = {783, 1067, 0x7E5, 1, D_808019EC_chnicecavemen, func_80800128_chnicecavemen, func_80105834,
    func_801018A4, 0, 0, 1.0f, 0, 0, {{16512, 356}}, func_808003B8_chnicecavemen,
    NULL, 0x828, 0, func_80800030_chnicecavemen, func_80107C2C, {{-32768, 29714}},
    func_808003D8_chnicecavemen, NULL};
ActorData D_80801AEC_chnicecavemen = {783, 1068, 0x7E5, 1, D_8080197C_chnicecavemen, func_80800128_chnicecavemen, func_80105834,
    func_801018A4, 0, 0, 1.0f, 0, 0, {{16512, 356}}, func_808003B8_chnicecavemen,
    NULL, 0x828, 0, func_80800030_chnicecavemen, func_80107C2C, {{-32768, 29714}},
    func_808003D8_chnicecavemen, NULL};
ActorData D_80801B34_chnicecavemen = {
    784, 936, 0x6FB, 1, NULL, _chfirefx_entrypoint_3, func_80105834, _chfirefx_entrypoint_4, 0xFA0,
    0, 0.0f, 0, 0, {{0, 0}}, NULL, func_80108ED0, 0, 0, func_80801604_chnicecavemen, func_80107C2C,
    {{-0x8000, 25600}}, func_808016E8_chnicecavemen, NULL
};
subaddiedialog_UnkStruct2 D_80801B7C_chnicecavemen = {367, 0, 300, 162, 0, 12, 6, 60, 0};
CavemenSnd D_80801B8C_chnicecavemen = {0.64f, 0.72f, 0.78f, 0.85f, 0.92f, 0.99f, -1.0f};
s16 D_80801BA8_chnicecavemen[12] = {19, 1178, 14, 307, 332, 38, 22, 20000, 1, 300, 1800, 0};
s16 D_80801BC0_chnicecavemen[22] = {1040, 29, 2525, 34, 51, 64, 76, 89, 21, 51, 179, 45, 30, 40, 42, 12, 51, 256, 384, 15, 0, 0};
s16 D_80801BEC_chnicecavemen[24] = {
    29, 2525, 31, -8537, 28928, 34, 51, 64, 76, 89, 21, 51, 179, 45, 20, 30, 43, 204, 256, 14, 8,
    10, 0, 0
};
s16 D_80801C1C_chnicecavemen[34] = {
    29, 1700, 22, 4482, 27, -200, -300, 39, -600, -600, 600, 600, 45, 120, 140, 34, 7, 10, 3, 5, 43,
    358, 460, 21, 0, 179, 4, 102, 7, 2, 14, 5, 10, 0
};
f32 D_80801C60_chnicecavemen[6] = {1.746312e-39f,  2.054012e-39f,  1.194202e-39f,
                                   2.5713942e-38f, 3.1596455e-38f, 0.0f};
f32 D_80801C78_chnicecavemen[5] = {1.746613e-39f, 1.194076e-39f, 1.6438555e-38f, 3.1596455e-38f,
                                   0.0f};
f32 D_80801C8C_chnicecavemen[5] = {1.746528e-39f, 1.1944e-39f, 5.620333e-38f, 3.1596455e-38f, 0.0f};
f32 D_80801CA0_chnicecavemen[6] = {1.746818e-39f, 1.194166e-39f,  2.2316056e-38f,
                                   13312.001f,    3.1596455e-38f, 0.0f};
f32 D_80801CB8_chnicecavemen[6] = {1.746412e-39f,  1.19413e-39f, 1.9928304e-38f,
                                   3.1596455e-38f, 2.0414e-39f,  0.0f};
f32 D_80801CD0_chnicecavemen[7] = {0.01f, 0.07f, 0.12f, 0.19f, 0.25f, 0.31f, -1.0f};
s16 D_80801CEC_chnicecavemen[4] = {19, 1467, 2, 0};
s16 D_80801CF4_chnicecavemen[10] = {19, 1076, 10, 153, 22, 28000, 1, 300, 1800, 0};
s16 D_80801D08_chnicecavemen[10] = {19, 1180, 13, 192, 217, 1, 300, 1800, 0, 0};
f32 D_80801D1C_chnicecavemen[3] = {0.2f, 0.5f, -1.0f};
f32 D_80801D28_chnicecavemen[4] = {1.746919e-39f, 2.045604e-39f, 9.2256e-41f, 1.0231503e-34f};
f32 D_80801D38_chnicecavemen[4] = {1.74692e-39f, 2.045604e-39f, 9.2256e-41f, 1.0231503e-34f};
f32 D_80801D48_chnicecavemen[5] = {1.746808e-39f, 1.194094e-39f, 1.7632417e-38f, 3.1596455e-38f,
                                   0.0f};
f32 D_80801D5C_chnicecavemen[5] = {0.09f, 0.2f, 0.31f, 0.43f, -1.0f};
f32 D_80801D70_chnicecavemen[9] = {0.09f, 0.23f, 0.35f, 0.48f, 0.6f, 0.73f, 0.85f, 0.97f, -1.0f};
f32 D_80801D94_chnicecavemen[5] = {1.746412e-39f, 1.194076e-39f, 1.6438555e-38f, 3.1596455e-38f,
                                   0.0f};
f32 D_80801DA8_chnicecavemen[4] = {0.06f, 0.15f, 0.24f, -1.0f};
f32 D_80801DB8_chnicecavemen[6] = {0.06f, 0.15f, 0.24f, -1.0f, 0.0f, 0.0f};

ActorData* chnicecavemen_entrypoint_0()
{
    return &D_80801A5C_chnicecavemen;
}
ActorData* chnicecavemen_entrypoint_1()
{
    return &D_80801AA4_chnicecavemen;
}
ActorData* chnicecavemen_entrypoint_2()
{
    return &D_80801AEC_chnicecavemen;
}
ActorData* chnicecavemen_entrypoint_3()
{
    return &D_80801B34_chnicecavemen;
}
void func_80800030_chnicecavemen(Actor *actor)
{
    s32 state;
    u32 variant;

    variant = actor->unk74_7;
    actor->actorData[6] = 0;
    switch (variant) {
        case 0x32:
            actor->actorData[4] = 0x324;
            actor->actorData[5] = 0x16C;
            break;
        case 0x33:
            actor->actorData[4] = 0x325;
            actor->actorData[5] = 0x16D;
            break;
        case 0x34:
            actor->actorData[4] = 0x326;
            actor->actorData[5] = 0x16E;
    }
    if (_glcutDll_entrypoint_20() != 0) {
        state = 0xD;
    } else if (flag_getValue(actor->actorData[4]) != 0) {
        if (flag_getValue(actor->actorData[5]) != 0) {
            state = 0xC;
        } else {
            state = 0xA;
        }
    } else {
        if (flag_getValue(actor->actorData[5]) != 0) {
            state = 9;
        } else {
            state = 1;
        }
    }
    func_80102424(actor, state);
    func_80801200_chnicecavemen(actor);
}

void func_80800128_chnicecavemen(Actor *actor)
{
    NicecavemenMem *data;
    data = actor_getAdditionalMem(actor, 0);
    func_800F4F34(character_getActiveIndex(), actor->position, 60.0f, 50.0f);
    _suexpression_entrypoint_10(actor_getAdditionalMem(actor, 1), actor->unk0, 0);
    switch (actor->unk70_10) {
        case 1:
            if (flag_getValue(actor->actorData[4])) {
                func_800F7B9C(character_getActiveIndex(), 0x93);
                func_80800AB8_chnicecavemen(actor, 8);
            } else {
                func_8080134C_chnicecavemen(actor, &D_80801B7C_chnicecavemen,
                                            D_80801810_chnicecavemen, 7, 2);
            }
            break;
        case 5:
        case 6:
            func_80801178_chnicecavemen(actor);
            if (data->unk10 > 0.75f) {
                func_80800AB8_chnicecavemen(actor, 7);
            }
            break;
        case 7:
            func_80801178_chnicecavemen(actor);
            if (func_80101DDC(actor)) {
                if (data->unk824) {
                    if (data->unk824) {
                        func_800F82D4(character_getActiveIndex(), 0);
                        data->unk824 = 0;
                    }
                    _subaddiedialog_entrypoint_11(actor->unk0, 0x17D7, 14, actor->position,
                                                  0xA2);
                    func_80800AB8_chnicecavemen(actor,
                                                flag_getValue(actor->actorData[4]) ? 4 : 2);
                }
            }
            break;
        case 9:
            if (flag_getValue(actor->actorData[4])) {
                func_80800AB8_chnicecavemen(actor, 8);
            } else {
                func_8080134C_chnicecavemen(actor, &D_80801B7C_chnicecavemen,
                                            D_80801848_chnicecavemen, 7, 2);
            }
            break;
        case 10:
            func_8080134C_chnicecavemen(actor, &D_80801B7C_chnicecavemen,
                                        D_80801880_chnicecavemen, 7, 3);
            break;
        case 11:
            if (func_80101DDC(actor)) {
                func_80800AB8_chnicecavemen(actor, 12);
            }
            break;
        case 12:
            func_8080134C_chnicecavemen(actor, &D_80801B7C_chnicecavemen,
                                        D_808018B8_chnicecavemen, 4, 4);
    }
    func_80800CC8_chnicecavemen(actor);
    _subaddiepalette_entrypoint_1(actor, &data->palette);
}

void func_808003B8_chnicecavemen(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
int func_808003D8_chnicecavemen(Actor *actor, s32 msg, s32 arg)
{
    s32 expr;
    s32 dialog_id;
    s32 item_dialog_id;
    switch (msg) {
        case 0x2E:
            func_8080077C_chnicecavemen(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            break;
        case 0x29:
            _subaddiepalette_entrypoint_4(actor, &((NicecavemenMem *) actor_getAdditionalMem(actor, 0))->palette);
            break;
        case 0xB:
            switch (arg) {
                case 9:
                case 12:
                case 16:
                    func_800F7F98(character_getActiveIndex(), 0);
                    if (!func_80800C6C_chnicecavemen(actor)) {
                        if (flag_getValue(actor->actorData[5]))
                            dialog_id = 0x17D9;
                        else
                            dialog_id = 0x17D4;
                        func_80801464_chnicecavemen(actor, 3, 1);
                        _subaddiedialog_entrypoint_11(actor->unk0, dialog_id, 0xE,
                                                      actor->position, 0xA2);
                    }
                    return 4;
                case 1:
                    if (character_includedInTransformMask(character_getActiveIndex(), 0x400))
                        item_dialog_id = 0x1811;
                    else
                        item_dialog_id = 0x17FD;
                    func_80801464_chnicecavemen(actor, 3, 1);
                    _subaddiedialog_entrypoint_11(actor->unk0, item_dialog_id, 0xE, actor->position,
                                                  0xA2);
                    return 4;
                default:
                    return 3;
            }
        case 0x1F:
            func_80800624_chnicecavemen(actor, *(s32 *) &arg);
            break;
        case 0x52:
            _gcdialogcamera_entrypoint_3(D_808018D8_chnicecavemen, actor->scale);
            break;
        case 0x57:
            return func_808013D0_chnicecavemen(actor, arg & 0xFFFF,
                                               (u32) (arg & 0xFFFF0000) >> 16);
        case 0x95:
            expr = _suexpression_entrypoint_7(actor, 1, 0xA2);
            _suexpression_entrypoint_12(expr, 6e+01f, 15.0f);
            _suexpression_entrypoint_17(expr, 800);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80800624_chnicecavemen(actor, arg) Actor *actor;
s32 arg;
{
    s32 is_variant_b;
    s32 is_dance;
    NicecavemenMem *palette;
    s32 anim_id;
    s32 blend;

    palette = actor_getAdditionalMem(actor, 0);
    anim_id = func_801022E4(actor);
    func_801015D0(actor);
    is_variant_b = actor->unk6C_9 == 0x42C ? 1 : 0;
    switch (anim_id) {
        case 0x2D5:
        case 0x2D6:
            is_dance = 1;
            break;
        default:
            is_dance = 0;
            break;
    }
    func_800DF744_raw(3, is_variant_b, is_dance);
    func_800DF744_raw(4, is_variant_b);
    func_800DF744_raw(5, is_dance);
    func_800DF744_raw(7, actor->unk74_7 - 0x31);
    func_800DF744_raw(8, actor->unk74_7 - 0x31);
    if (palette->palette.state == 1) {
        blend = (s32) func_800F12D4(palette->palette.timer, 0.0f, palette->palette.duration, 0.0f, 255.0f);
    } else {
        blend = palette->palette.asset == 0x7E7 ? 0 : 255;
    }
    func_800DF6BC(blend, 255);
    _subaddiepalette_entrypoint_3(actor, &palette->palette, arg);
}

void func_8080077C_chnicecavemen(actor, dialog_id, choice) Actor *actor;
s32 dialog_id;
s32 choice;
{
    NicecavemenMem *data;
    s32 local_1;
    s32 local_2;
    s32 local_3;
    s32 local_4;
    s32 next_state;

    switch (dialog_id) {
        case 0x17D5:
        case 0x1803:
            if (choice > 0) {
                data = actor_getAdditionalMem(actor, 0);
                func_800FC660(0xE);
                func_80800AB8_chnicecavemen(actor, flag_getValue(actor->actorData[4]) ? 6 : 5);
                _subaddieitem_entrypoint_0(data, actor->actorData[6], -1, 1);
                _subaddieitem_entrypoint_2(data);
            } else {
                _subaddiedialog_entrypoint_11(actor->unk0, 0x17D6, 15, actor->position, 0xA2);
            }
            break;
        case 0x17D7:
            if (!func_80800BF8_chnicecavemen(actor)) {
                func_80801428_chnicecavemen(actor);
            }
            func_80800AB8_chnicecavemen(actor, flag_getValue(actor->actorData[4]) ? 12 : 9);
            break;
        case 0x17D8:
            func_80801508_chnicecavemen(actor, 1, 0x30);
            collectable_spawnItem(0x2D, 1, NULL, 1, NULL);
            break;
        case 0x17FD:
        case 0x1811:
            func_80801428_chnicecavemen(actor);
            func_80800AB8_chnicecavemen(actor, 12);
            break;
        default:
            local_1 =
                _subaddiedialog_entrypoint_9(actor, dialog_id, (s32) D_80801810_chnicecavemen, 7);
            local_2 =
                _subaddiedialog_entrypoint_9(actor, dialog_id, (s32) D_80801848_chnicecavemen, 7);
            local_3 =
                _subaddiedialog_entrypoint_9(actor, dialog_id, (s32) D_80801880_chnicecavemen, 7);
            local_4 =
                _subaddiedialog_entrypoint_9(actor, dialog_id, (s32) D_808018B8_chnicecavemen, 4);
            if (_subaddiedialog_entrypoint_10(local_1) || _subaddiedialog_entrypoint_10(local_3)) {
                if (func_80801580_chnicecavemen(actor)) {
                    _subaddiedialog_entrypoint_11(actor->unk0,
                                                  func_8080126C_chnicecavemen(actor), 0x4E,
                                                  actor->position, 0xA2);
                } else {
                    func_800C01A8(100, 0);
                    func_800C0850();
                    func_80801428_chnicecavemen(actor);
                    func_80800AB8_chnicecavemen(actor,
                                                flag_getValue(actor->actorData[4]) ? 10 : 1);
                }
            } else if (_subaddiedialog_entrypoint_10(local_2)) {
                func_80801428_chnicecavemen(actor);
                func_80800AB8_chnicecavemen(actor, 9);
            } else if (_subaddiedialog_entrypoint_10(local_4)) {
                if (!func_80800BF8_chnicecavemen(actor)) {
                    func_80801428_chnicecavemen(actor);
                }
                func_80800AB8_chnicecavemen(actor, 12);
            } else {
                if (flag_getValue(actor->actorData[4])) {
                    if (flag_getValue(actor->actorData[5])) {
                        next_state = 12;
                    } else {
                        next_state = 10;
                    }
                } else if (flag_getValue(actor->actorData[5])) {
                    next_state = 9;
                } else {
                    next_state = 1;
                }
                func_80801428_chnicecavemen(actor);
                func_80800AB8_chnicecavemen(actor, next_state);
            }
    }
}

int func_80800AB8_chnicecavemen(actor, state)
Actor *actor;
s32 state;
{
    NicecavemenMem *data;
    s32 food_flag;
    u32 variant;
    data = actor_getAdditionalMem(actor, 0);
    switch (state) {
        case 7:
            break;
        case 11:
            if (func_801021BC(actor, 0xB) != 0) {
                break;
            }
            state = 0xC;
        // fallthrough
        case 12:
            func_80800C6C_chnicecavemen(actor);
            break;
        case 8:
            food_flag = 0;
            variant = actor->unk74_7;
            switch (variant) {
                case 0x32:
                    food_flag = 0x10;
                    break;
                case 0x33:
                    food_flag = 0xC;
                    break;
                case 0x34:
                    food_flag = 9;
            }
            func_80801508_chnicecavemen(actor, food_flag, 0x28, state);
            func_800F7F98(character_getActiveIndex(), 1);
            if (_subaddiepalette_entrypoint_2_raw(actor, &data->palette, 0x7E7, 3.0f) != 0) {
                func_800BBCB8(actor->position, 0, 1.0f, 1,
                              &D_808018E8_chnicecavemen);
            }
            break;
    }
    func_80102424(actor, state);
}

// True when both 3-bit counters (0x16C, 0x324) are full and the jiggy is not yet given.
int func_80800BF8_chnicecavemen(actor)
Actor *actor;
{
    int count_a;
    s32 count_b;

    if (!collectable_isSpawned(0x2D, 1)) {
        count_a = func_800DA980(0x16C, 3) == 3;
        count_b = func_800DA980(0x324, 3) == 3;
        return count_a && count_b;
    }
    return 0;
}

int func_80800C6C_chnicecavemen(actor)
s32 actor[4];
{
    if (func_80800BF8_chnicecavemen()) {
        func_80102424(actor, 4);
        _subaddiedialog_entrypoint_11(actor[0], 0x17D8, 0xE, &actor[1], 0xA2);
        return 1;
    }
    return 0;
}

void func_80800CC8_chnicecavemen(actor) Actor *actor;
{
    s32 anim_id;
    f32 anim_progress;
    s32 loop_snd;
    f32 local_3[3];
    f32 local_4[3];
    f32 local_5[3];
    CavemenSnd local_6;
    s32 local_7;
    s32 local_8;
    f32 local_9[3];
    f32 local_10[3];

    anim_id = func_801022E4(actor);
    anim_progress = func_80101F24(actor);
    loop_snd = 0;
    switch (anim_id) {
        case 0x2CD:
            if (func_80101E14(actor, 0.7f)) {
                if (_subaddieskeleton_entrypoint_2(actor->unk0, 4, local_3)) {
                    ml_vec3f_copy(local_4, local_3);
                    ml_translateAngleDist(local_4, actor->rotation[1], -50.0f);
                    local_4[1] += 30.0f;
                    func_800BABB8(0, local_3, local_4, 1.0f, D_80801BC0_chnicecavemen);
                }
                _subaddieaudioquick_entrypoint_2(actor, actor->position,
                                                 D_80801CA0_chnicecavemen);
            }
            loop_snd = 1;
            break;
        case 0x2CF:
            if (_subaddieaudioquick_entrypoint_4(actor, actor->position,
                                                 D_80801CB8_chnicecavemen,
                                                 D_80801CD0_chnicecavemen) &&
                rand_percentChance(0.4f) && _subaddieskeleton_entrypoint_2(actor->unk0, 5, local_5)) {
                func_800BBCB8(local_5, actor->position, 1.0f, 3, D_80801BEC_chnicecavemen);
            }
            loop_snd = 0.4f < anim_progress;
            break;
        case 0x2CE:
            local_6 = D_80801B8C_chnicecavemen;
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80801C60_chnicecavemen,
                                             local_6.v);
            loop_snd = anim_progress < 0.6f;
            break;
        case 0x2D0:
        case 0x2D1:
        case 0x2D2:
            if (func_80101E4C(actor, D_80801D1C_chnicecavemen)) {
                func_8010D930(4, actor->unk70_0, actor->position,
                              D_80801CEC_chnicecavemen);
            }
            if (func_80101E14(actor, 0.83f)) {
                func_8010D930(4, actor->unk70_0, actor->position,
                              D_80801CF4_chnicecavemen);
            }
            if (func_80101E14(actor, 0.08f)) {
                func_8010D930(4, actor->unk70_0, actor->position,
                              D_80801D08_chnicecavemen);
            }
            break;
        case 0x2D6:
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80801D28_chnicecavemen,
                                             0.05f);
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80801D38_chnicecavemen,
                                             0.16f);
            break;
        case 0x2D4:
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80801D48_chnicecavemen,
                                             D_80801D5C_chnicecavemen);
            break;
        case 0x2D3:
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80801C60_chnicecavemen,
                                             D_80801D70_chnicecavemen);
            break;
        case 0x2E2:
            local_7 = 0;
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80801C8C_chnicecavemen,
                                             D_80801DA8_chnicecavemen);
            if (_subaddieaudioquick_entrypoint_3(actor, actor->position,
                                                 D_80801C78_chnicecavemen, 0.3f)) {
                local_7 = 1;
                local_8 = 4;
            }
            if (_subaddieaudioquick_entrypoint_3(actor, actor->position,
                                                 D_80801D94_chnicecavemen, 0.84f)) {
                local_7 = 1;
                local_8 = 6;
            }
            if (local_7 && _subaddieskeleton_entrypoint_2(actor->unk0, local_8, local_9)) {
                ml_vec3f_copy(local_10, local_9);
                ml_translateAngleDist(local_10, actor->rotation[1] - 30.0f, -20.0f);
                local_10[1] -= 30.0f;
                func_800BBCB8(local_9, local_10, 1.0f, rand_iBounded(4, 8),
                              D_80801C1C_chnicecavemen);
            }
            break;
        case 0x2E1:
            _subaddieaudioquick_entrypoint_4(actor, actor->position, D_80801C8C_chnicecavemen,
                                             D_80801DB8_chnicecavemen);
            _subaddieaudioquick_entrypoint_3(actor, actor->position, D_80801C78_chnicecavemen,
                                             0.3f);
    }
    _subaddieaudioloop_entrypoint_4(actor, actor->position, loop_snd, D_80801BA8_chnicecavemen);
}

int func_80801178_chnicecavemen(Actor *actor)
{
    NicecavemenMem *data;
    f32 hand_pos[3];
    data = actor_getAdditionalMem(actor, 0);
    _subaddieskeleton_entrypoint_3(actor->unk0, 4, hand_pos);
    if (_subaddieitem_entrypoint_3(actor, hand_pos, data)) {
        data->unk824 = 1;
        func_800F8300(character_getActiveIndex(), 2, actor->position);
        flag_setValueTrue(actor->actorData[5]);
        return 1;
    }
    return 0;
}

void func_80801200_chnicecavemen(actor) Actor *actor;
{
    s32 data;
    s32 palette_id;

    data = actor_getAdditionalMem(actor, 0);

if ((flag_getValue(actor->actorData[4]) != 0) || (_glcutDll_entrypoint_20() != 0)) {
    palette_id = 0x7E7;
} else {

palette_id = 0x7E6;

}
_subaddiepalette_entrypoint_0(actor, data + 0x14, palette_id & 0xFFFF);
}

// Picks which food item (0x3CA or 0x3CB) the caveman asks for; returns the dialog id.
s32 func_8080126C_chnicecavemen(actor)
Actor *actor;
{
    s32 player;

    player = character_getActiveIndex();
    if (actor->actorData[6] == 0) {
        if (rand_percentChance(0.5f)) {
            if (func_800F640C_raw(player, 0x3CA) > 0)
                actor->actorData[6] = 0x3CA;
            else
                actor->actorData[6] = 0x3CB;
        } else {

if (func_800F640C_raw(player, 0x3CB) > 0)
    actor->actorData[6] = 0x3CB;
else
    actor->actorData[6] = 0x3CA;
}
}
else if (!func_800F640C_raw(player, actor->actorData[6]))
{
    actor->actorData[6] = actor->actorData[6] == 0x3CA ? 0x3CB : 0x3CA;
}
return actor->actorData[6] == 0x3CA ? 0x17D5 : 0x1803;
}

s32 func_8080134C_chnicecavemen(Actor *actor, subaddiedialog_UnkStruct2 *dialog, subaddiedialog_UnkStruct1 *lines, s32 line_count, s32 camera_id)
{
    s32 result;

    dialog->unkE = camera_id;
    result = _subaddiedialog_entrypoint_8(actor, actor->position, dialog, lines, line_count);
    if (!result) {
        return 0;
    }
    if (_subaddiedialog_entrypoint_9(actor, result, lines, line_count) != 3) {
        func_80801464_chnicecavemen(actor, 2, 0);
    }
    return 1;
}

int func_808013D0_chnicecavemen(actor, dialog_a, dialog_b)
s32 actor[3];
s32 dialog_a;
s32 dialog_b;
{
    // Matching: "| 0" needed for the match.
    if (_gcdialogcamera_entrypoint_0(dialog_a | 0, dialog_b | 0)) {
        if (actor[6] != 2) {
            func_80801464_chnicecavemen(actor, 2, 1);
        }
        return 2;
    }
    return 1;
}

int func_80801428_chnicecavemen(actor)
Actor *actor;
{
    if (actor->actorData[0] != 0) {
        _capod_entrypoint_3_raw(0, actor);
        actor->actorData[0] = 0;
    }
}

int func_80801464_chnicecavemen(actor, arg_a, arg_b)
Actor *actor;
s32 arg_a;
s32 arg_b;
{
    s32 cam_state = actor->actorData[0];
    switch (cam_state) {
        case 0:
            _capod_entrypoint_2(actor->unk0, 0x13, 0);
        // fallthrough
        case 1:
            _capod_entrypoint_8(1);
            actor->actorData[0] = 2;
            _gcdialogcamera_entrypoint_3(&D_808018D8_chnicecavemen,
                                         actor->scale);
            _gcdialogcamera_entrypoint_4(actor->position);
            _gcdialogcamera_entrypoint_5(actor->rotation);
            _gcdialogcamera_entrypoint_8();
        // fallthrough
        case 2:
            _capod_entrypoint_7(arg_a, arg_b);
    }
}

int func_80801508_chnicecavemen(actor, arg_a, arg_b)
Actor *actor;
s32 arg_a;
s32 arg_b;
{
    switch (actor->actorData[0]) {
        case 0:
            _capod_entrypoint_2_raw(actor->unk0, 0x13, arg_b, actor);

        case 2:
            actor->actorData[0] = 1;

        case 1:
            _capod_entrypoint_6_raw(actor->unk0, arg_a, arg_b, actor);
    }
}

int func_80801580_chnicecavemen(actor)
Actor *actor;
{
    s32 player;

    player = character_getActiveIndex();
    if (!character_includedInTransformMask(player, 0x201)) {
        return 0;
    }
    if (!func_8010CB84(actor->position, 300)) {
        return 0;
    }
    return func_800F640C(player, 0x3CA) > 0 || func_800F640C(player, 0x3CB) > 0;
}

// Fire pit: a fire hit lights it; other messages go to the fire effect.
void func_80801604_chnicecavemen(Actor *actor)
{
    u32 variant;

    variant = actor->unk74_7;
    switch (variant) {
        case 0x32:;
        case 0x33:
            _chfirefx_entrypoint_2(actor, 1.2f, 50.0f, 0xF, 0xD);
            actor->actorData[4] =
                (s32) (actor->unk74_7 + 0x2F2);
            break;
        case 0x34:
            _chfirefx_entrypoint_2(actor, 1.5f, 100.0f, 0x14, 5);
            actor->actorData[4] = 0x326;
            func_80102FDC(actor, 1.0f);
    }
    if ((flag_getValue(actor->actorData[4]) != 0) ||
        (_glcutDll_entrypoint_20() != 0)) {
        actor_disableCollision(actor);
        func_80101FDC(actor, 2);
    }
}

int func_808016E8_chnicecavemen(Actor *actor, s32 event, CaveEvent60 arg)
{
    if (event == 0x40) {
        if (arg.local_0->unk18_16) {
            func_8010114C(arg.local_0, 0x92, 0);
        }
        // Matching: empty block needed for the match.
        if (arg.local_0) {
        }
        actor_disableCollision(actor);
        func_80101FDC(actor, 2);
        flag_setValueTrue(actor->actorData[4]);
        func_800FC6B0(0xE);
        return 1;
    }
    return _chfirefx_entrypoint_5(actor, event, arg.local_0);
}
