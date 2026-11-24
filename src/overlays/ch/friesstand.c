#include "ch/friesstand.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
} FriesStandData;

#define FRIES_DATA(a) ((FriesStandData*)(a)->actorData)

void func_808005F0_chfriesstand(Actor* arg0);
void func_80800620_chfriesstand(Actor* arg0);
void func_80800904_chfriesstand(Actor* arg0);
void func_808009A4_chfriesstand(Actor* arg0);
void func_808009F0_chfriesstand(Actor* arg0, s32 arg1, s32 arg2);
void func_80800AEC_chfriesstand(Actor* arg0, s32 arg1, s32 arg2);
void func_80800BB0_chfriesstand(Actor* arg0);

extern u8 boot_thread_stack[];
extern void _chdoor_entrypoint_0();
extern void _chdoor_entrypoint_1();
extern u8 D_8011A270[];

void func_808006D4_chfriesstand();
void func_808000C4_chfriesstand(Actor* arg0);
void func_80800398_chfriesstand(Actor* arg0);
void func_80800030_chfriesstand(Actor* arg0);
s32 func_808003B8_chfriesstand(Actor* arg0, s32 msg, s32 arg2);
void func_80800C34_chfriesstand(s32 arg0);
void func_80800C3C_chfriesstand(Actor* arg0);
void func_80800CF0_chfriesstand(s32 arg0);
s32 func_80800D1C_chfriesstand(Actor* arg0, s32 msg, s32 arg2);

subaddiedialog_UnkStruct1 D_80800E50_chfriesstand[5] = {{1, 4269, 1, 0}, {1, -1, 2, 0}, {0x200, 4360, 1, 0}, {0x200, -2, 2, 0}, {0xFFFEDFFF, 4624, 3, 0}};
u32 D_80800E78_chfriesstand[14] = {0x0,        0x0,        0x41200000, 0xD00001,   0x41200000,
                                   0xD10002,   0x41200000, 0xD00001,   0x40100000, 0xDA0002,
                                   0x41200000, 0xD00002,   0x41200000, 0xD10002};
u32 D_80800EB0_chfriesstand[6] = {0x0, 0x0, 0x40100000, 0xDB0044, 0x40100000, 0xDB0002};
int D_80800EC8_chfriesstand[18] = {0x1B9032D,
                                   0x6AD0001,
                                   (u32) &D_80800E78_chfriesstand,
                                   (u32) func_808000C4_chfriesstand,
                                   (u32) func_80105834,
                                   (u32) func_80101870,
                                   0x7D00000,
                                   0x0,
                                   0x0,
                                   0x40000160,
                                   (u32) func_80800398_chfriesstand,
                                   0x0,
                                   0x0,
                                   (u32) func_80800030_chfriesstand,
                                   (u32) func_80107C2C,
                                   (u32) ((u8 *) boot_thread_stack + 0x1F32),
                                   (u32) func_808003B8_chfriesstand,
                                   0x0};
ActorData D_80800F10_chfriesstand = {442, 814, 0x6B0, 1, D_80800EB0_chfriesstand, func_80102EC0, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_80800C34_chfriesstand, func_80107C2C,
    {{-32752, 10258}}, NULL, 0, 0};
ActorData D_80800F58_chfriesstand = {172, 817, 0x775, 1, NULL, _chdoor_entrypoint_0, func_80105834, func_80101870, 0,
    0, 0.0f, 0, 0, {{16384, 3072}}, NULL, NULL, 0, 0, func_80800C3C_chfriesstand,
    func_80107C2C, {{-32768, 11266}}, _chdoor_entrypoint_1, 0, 0};
ActorData D_80800FA0_chfriesstand = {835, 818, 0x93D, 1, D_8011A270, _chswitch_entrypoint_6, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, NULL, 0, 0, func_80800CF0_chfriesstand,
    func_80107C2C, {{-32768, 11282}}, func_80800D1C_chfriesstand, 0, 0};
u32 D_80800FE8_chfriesstand[2] = {0x1303FF, 0};
f32 D_80800FF0_chfriesstand[4] = {235.0f, 1.5e+02f, 1e+02f, 1e+02f};
u32 D_80801000_chfriesstand[3] = {0x130419, 0xD01A6, 0x1C00000};
u32 D_8080100C_chfriesstand[4] = {0x3E6B851F, 0x3E9EB852, 0x3EB33333, 0xBF800000};
u32 D_8080101C_chfriesstand[4] = {0x130449, 0xD0166, 0x1800016, 0x27100000};
u32 D_8080102C_chfriesstand[3] = {0x130500, 0xD0140, 0x1590000};
u32 D_80801038_chfriesstand[3] = {0x130502, 0xD0126, 0x1400000};
u32 D_80801044_chfriesstand[3] = {0x130503, 0xD0126, 0x1400000};
u32 D_80801050_chfriesstand[3] = {0x130501, 0xD0126, 0x1400000};
u32 D_8080105C_chfriesstand[4] = {0x3F4F5C29, 0x3F570A3D, 0x3F5D70A4, 0xBF800000};
s32 D_8080106C_chfriesstand[7] = {0x1D095C, 0x220002, 0x50007, 0xC0015, 153, 0x2B0080, 0xCC0000};
s32 D_80801088_chfriesstand[6] = {0x9E0000, 0x12C0051, 6, 0x7320300, 0, 0};

ActorData* chfriesstand_entrypoint_0()
{
    return &D_80800EC8_chfriesstand;
}
ActorData* chfriesstand_entrypoint_1()
{
    return &D_80800F10_chfriesstand;
}
ActorData* chfriesstand_entrypoint_2()
{
    return &D_80800F58_chfriesstand;
}
ActorData* chfriesstand_entrypoint_3()
{
    return &D_80800FA0_chfriesstand;
}
void func_80800030_chfriesstand(Actor* arg0)
{
    Actor* other;

    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 5);
    } else {
        arg0->unk64_16 = flag_getValue(FLAG_0A0_UNK);
    }
    func_80103110(arg0, arg0->unk64_16);
    other = _subaddiefind_entrypoint_2(0x331, 0);
    if (other) {
        ml_vec3f_copy(FRIES_DATA(arg0)->unk0, other->position);
        FRIES_DATA(arg0)->unk0[1] = arg0->position[1];
    }
}

void func_808000C4_chfriesstand(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
        if (func_801022E4(arg0) != 0xD0 || !func_80102320(arg0, 0.45f, 0.85f)) {
            _suexpression_entrypoint_18((s32)actor_getAdditionalMem(arg0, 1), 1);
        }
    }
    func_800F4EC8(character_getActiveIndex(), FRIES_DATA(arg0)->unk0, 300.0f, -10.0f, 200.0f);
    switch (arg0->unk70_10) {
        case 1:
            func_808005F0_chfriesstand(arg0);
            if (func_80101E14(arg0, 0.999f)) {
                if (arg0->unk6C_0 < 2) {
                    arg0->unk6C_0++;
                } else {
                    func_80102424(arg0, 2);
                }
            }
            func_808009A4_chfriesstand(arg0);
            break;

        case 2:
            func_80800620_chfriesstand(arg0);
            func_808006D4_chfriesstand(arg0);
            if (func_80101DDC(arg0)) {
                arg0->unk6C_0 = 0;
                func_80102424(arg0, 1);
            }
            func_808009A4_chfriesstand(arg0);
            break;

        case 3:
            func_808005F0_chfriesstand(arg0);
            break;

        case 4:
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800FE8_chfriesstand, 0.7f);
            if (func_80101E14(arg0, 0.837f)) {
                if (arg0->unk3C != NULL) {
                    func_800FC660(0xE);
                    inventory_addValue(0x4C, 5 - inventory_getValue(0x4C));
                    func_800FFA88(arg0->unk3C);
                    arg0->unk3C = NULL;
                }
                _subaddiedialog_entrypoint_11(arg0->unk0, character_includedInTransformMask(character_getActiveIndex(), ALLOW_BANJO) ? 0x110B : 0x10FD, 6, arg0->position, 0x51);
            }
            if (func_80101DDC(arg0)) {
                arg0->unk6C_0 = 0;
                func_80102424(arg0, 1);
            }
            break;

        case 5:
            func_808005F0_chfriesstand(arg0);
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 6);
            }
            break;

        case 6:
            func_80800620_chfriesstand(arg0);
            func_808006D4_chfriesstand(arg0);
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 5);
            }
            break;
    }
}

void func_80800398_chfriesstand(Actor* arg0)
{
    func_80800970_chfriesstand(arg0);
}

s32 func_808003B8_chfriesstand(Actor* arg0, s32 msg, s32 arg2)
{
    s32 id;

    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_808009F0_chfriesstand(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case 0x2F:
            func_80800AEC_chfriesstand(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case 0x32:
            func_80090734(2, arg0->position);
            break;

        case 0x3D:
            func_80800BB0_chfriesstand(arg0);
            break;

        case 0x52:
            _gcdialogcamera_entrypoint_3(D_80800FF0_chfriesstand, arg0->scale);
            break;

        case 0xA:
            arg0->unk64_16 = TRUE;
            func_80102424(arg0, 3);
            func_80101EE4(arg0, 0.0f);
            func_80103110(arg0, 1);
            if (arg0->unk3C != NULL) {
                func_80106790(arg0->unk3C)->unk64_16 = arg0->unk64_16;
            }
            _capod_entrypoint_13(arg0->unk0, NULL, 0x16, 0x30);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x10E0, 4, arg0->position, 0x51);
            break;

        case 0x29:
            func_80800904_chfriesstand(arg0);
            break;

        case 0x2A:
            func_80800970_chfriesstand(arg0);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            if (!inventory_getValue(0x4C)) {
                func_80108B04(arg0, 0);
            }
            break;

        case 0xB8:
            id = arg2 & 0xFFFF;
            switch (id) {
                default:
                    return FALSE;

                case 1:
                    return (arg0->unk3C != NULL) ? 0x10AE : 0x10AF;

                case 2:
                    return (arg0->unk3C != NULL) ? 0x1109 : 0x110A;
            }

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808005F0_chfriesstand(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801000_chfriesstand, D_8080100C_chfriesstand);
}

void func_80800620_chfriesstand(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_8080102C_chfriesstand, 0.08f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801038_chfriesstand, 0.23f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801044_chfriesstand, 0.34f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801050_chfriesstand, 0.42f);
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_8080101C_chfriesstand, D_8080105C_chfriesstand);
}

// Matching: the line breaks in this function are needed for the match.
// Spawns the cooking steam particles.
void func_808006D4_chfriesstand(actor) Actor *actor;
{
    f32 pos[3];
    s32 particle;
    f32 angle;
    f32 base_scale;
    if (func_80101E14(actor, 0.345f)) {
        if (!_subaddieskeleton_entrypoint_3(actor->unk0, 4, pos)) return;
        ml_translateAngleDist(pos, actor->rotation[1], 20.0f); particle = func_800B53A4(12); func_800BABB8(particle, pos, 0, actor->scale, D_8080106C_chfriesstand);
        func_800BA610(particle, -100, -100);
        angle = actor->rotation[1]; base_scale = actor->scale; func_800BA994(particle, 15, (s16)(s32)(angle - 50.0f), (s16)(s32)(base_scale * 300.0f), 20, (s32)(angle + 50.0f), (s32)(base_scale * 450.0f));
        func_800BA22C(particle, 12);
    }
    if (func_80101E14(actor, 0.43f) && _subaddieskeleton_entrypoint_3(actor->unk0, 4, pos)) {
        particle = func_800B53A4(5); func_800BABB8(particle, pos, 0, actor->scale * 1.2f, D_8080106C_chfriesstand);
        func_800BA610(particle, -800, -1000);
        angle = actor->rotation[1] + 90.0f; base_scale = actor->scale; func_800BA994(particle, -25, (s16)(s32)(angle - 10.0f), (s16)(s32)(base_scale * 200.0f), -15, (s32)(angle + 10.0f), (s32)(base_scale * 400.0f));
        func_800BA22C(particle, 5);
    }
}

void func_80800904_chfriesstand(Actor* arg0)
{
    if (!actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_7(arg0, 1, 0x51);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 50.0f, 20.0f);
        _suexpression_entrypoint_17((s32)actor_getAdditionalMem(arg0, 1), 1000);
    }
}

void func_80800970_chfriesstand(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
void func_808009A4_chfriesstand(Actor* arg0)
{
    if (_subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)D_80801088_chfriesstand, (s32)D_80800E50_chfriesstand, 5)) {
        func_80090734(1, arg0->position);
    }
}

void func_808009F0_chfriesstand(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0x10E0:
            _capod_entrypoint_14();
            arg0->unk6C_0 = 0;
            func_80102424(arg0, 1);
            break;

        case 0x10FD:
        case 0x110B:
            func_8008FC9C(0);
            func_80102424(arg0, 1);
            break;

        default:
            if (arg0->unk3C != NULL && _subaddiedialog_entrypoint_9(arg0, arg1, D_80800E50_chfriesstand, 5) == 2) {
                func_80102424(arg0, 4);
                func_80102424(func_80106790(arg0->unk3C), 2);
            } else {
                arg0->unk6C_0 = 0;
                func_80102424(arg0, 1);
                func_80090708(0);
            }
            break;
    }
}

void func_80800AEC_chfriesstand(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 target[3];
    f32 playerPos[3];
    s32 pad[2];

    if (arg0->unk3C != NULL && _subaddiedialog_entrypoint_9(arg0, arg1, D_80800E50_chfriesstand, 5) == 2) {
        func_8010D254(playerPos);
        ml_vec3f_copy(target, arg0->position);
        ml_translateAngleDist(target, arg0->rotation[1], 255.0f);
        if (ml_vec3f_distance(playerPos, target) > 50.0f) {
            func_80090708(0);
            func_8008F8B0();
            func_8008F904(func_8010D5DC, (s32)arg0->unk0);
            func_8008F990((s32)target, 170.0f);
        }
    }
}

void func_80800BB0_chfriesstand(Actor* arg0)
{
    Actor* other;
    s32 color[3];

    other = func_801084B0(0x32E, &arg0);
    func_80102FDC(other, arg0->scale);
    _subaddiefade_entrypoint_9(arg0, color);
    _subaddiefade_entrypoint_11(other, color);
    arg0->unk3C = other->unk0;
    other->unk64_16 = arg0->unk64_16;
}

void func_80800C34_chfriesstand(s32 arg0) 
{
}
void func_80800C3C_chfriesstand(Actor* arg0)
{
    s32 flag;

    if (map_getCurrent() == MAP_124_WW_SAUCER_OF_PERIL) {
        func_8010A624(arg0);
    }
    arg0->position[1] -= 225.0f;
    if (_glcutDll_entrypoint_20()) {
        flag = -1;
        func_80101FDC(arg0, 4);
    } else {
        flag = FLAG_0A0_UNK;
    }
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 225.0f, 0x20, flag)) {
        _chdoormake_entrypoint_5(arg0, 2.0f);
        _chdoormake_entrypoint_8(arg0, 3);
    }
}

void func_80800CF0_chfriesstand(s32 arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_0A0_UNK);
    _chswitch_entrypoint_9(arg0);
}

s32 func_80800D1C_chfriesstand(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 7:
            event_sendToActorsOfType(0x331, 7, 0);
            event_sendToActorsOfType(0x32D, 0xA, 0);
            break;

        default:
            return _chswitch_entrypoint_10(arg0, msg, arg2);
    }
    return TRUE;
}
