#include "ch/kingjinjo.h"

typedef struct {
    /* 0x00 */ u8 pad0[6];
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u8 pad8[4];
    /* 0x0C */ f32 unkC;
} KingJinjoMem;

void func_808009FC_chkingjinjo(Actor* arg0, s32 arg1, s32 arg2);
void func_80800AE4_chkingjinjo(Actor* arg0, s32* arg1);
void func_80800B28_chkingjinjo(Actor* arg0);
s32 func_80800BBC_chkingjinjo(Actor* arg0, s32 arg1, s32 arg2);
void func_80800C18_chkingjinjo(Actor* arg0);
void func_80800C60_chkingjinjo(Actor* arg0, s32 arg1, s32 arg2);
void func_80800CFC_chkingjinjo(Actor* arg0, s32 arg1, s32 arg2);

void func_80800194_chkingjinjo(Actor* arg0);
void func_808009D0_chkingjinjo(Actor* arg0);
void func_80800018_chkingjinjo(Actor* arg0);
s32 func_80800634_chkingjinjo(Actor* arg0, s32 msg, s32 arg2);
void func_80800E58_chkingjinjo(Actor* arg0);
void func_80800F74_chkingjinjo(Actor* arg0, void* gfx);
void func_80800D80_chkingjinjo(Actor* arg0);
s32 func_80800F60_chkingjinjo(s32 arg0, s32 arg1, s32 arg2);

// TU-NOTE: the .data of this overlay is defined in this file; IDO schedules some of the
// functions differently unless the tables live in the same unit. Values are from the ROM.
u8 D_80801130_chkingjinjo[96] = {
    0x0,  0x0,  0x0,  0x0,  0x0, 0x0,  0x0, 0x0, 0x41, 0x44, 0xA3, 0xD7, 0x3, 0xA9, 0x0, 0x1,
    0x41, 0x44, 0xA3, 0xD7, 0x3, 0xA9, 0x0, 0x1, 0x41, 0x44, 0xA3, 0xD7, 0x3, 0xA9, 0x0, 0x1,
    0x41, 0x44, 0xA3, 0xD7, 0x3, 0xA9, 0x0, 0x1, 0x41, 0x44, 0xA3, 0xD7, 0x3, 0xA9, 0x0, 0x1,
    0x3F, 0xEA, 0x3D, 0x71, 0x3, 0xA6, 0x0, 0x1, 0x3F, 0x86, 0x66, 0x66, 0x3, 0xA8, 0x0, 0x2,
    0x3F, 0xEA, 0x3D, 0x71, 0x3, 0xA7, 0x0, 0x2, 0x41, 0x44, 0xA3, 0xD7, 0x3, 0xA9, 0x0, 0x1,
    0x41, 0x44, 0xA3, 0xD7, 0x3, 0xA9, 0x0, 0x1, 0x41, 0x44, 0xA3, 0xD7, 0x3, 0xA9, 0x0, 0x1};
u32 D_80801190_chkingjinjo[6] = {0x0, 0x0, 0x4144A3D7, 0x3AA0001, 0x0, 0x0};
ActorData D_808011A8_chkingjinjo = {59, 1080, 0x896, 3, D_80801130_chkingjinjo, func_80800194_chkingjinjo, func_80105834,
    func_801018A4, 0, 0, 2.0f, 0, 0, {{901, 1312}}, func_808009D0_chkingjinjo, func_80108ED0,
    0x10, 0, func_80800018_chkingjinjo, func_80107C2C, {{-32768, 1026}}, func_80800634_chkingjinjo,
    0, 0};
ActorData D_808011F0_chkingjinjo = {344, 327, 0x898, 1, D_80801190_chkingjinjo, func_80800E58_chkingjinjo, func_80105834,
    func_80800F74_chkingjinjo, 0, 0, 0.0f, 0, 0, {{128, 1284}}, NULL, NULL, 0, 0,
    func_80800D80_chkingjinjo, func_80107C2C, {{-32768, 9218}}, func_80800F60_chkingjinjo,
    0, 0};
s32 D_80801238_chkingjinjo[7] = {350, 5374, 513, 0x12080000, 0xAE0000, 0xE063C, 0x4000000};
s16 D_80801254_chkingjinjo[8] = {774, 19, 1687, 13, 243, 268, 17, 0};
s32 D_80801264_chkingjinjo[4] = {0x130531, 0xD008C, 0xA60018, 0};
s32 D_80801274_chkingjinjo[4] = {0x130617, 0xD008C, 0xA60018, 0};
s32 D_80801284_chkingjinjo[7] = {0x1A5015E, 0x15561557, 513, 0x12080000, 0xAE0000, 0xE063C, 0xA000000};
f32 D_808012A0_chkingjinjo[4] = {4e+02f, 3e+02f, 1.3e+02f, 1.8e+02f};
f32 D_808012B0_chkingjinjo[4] = {4.5e+02f, 1.5e+02f, 2.5e+02f, 2.5e+02f};
u32 D_808012C0_chkingjinjo[4] = {0x1305CA, 0xD00F3, 0x10C0016, 0x65900000};
u32 D_808012D0_chkingjinjo[3] = {0x130562, 0xD0140, 0x1590000};
u32 D_808012DC_chkingjinjo[3] = {0x130562, 0xD0119, 0x1330000};
u32 D_808012E8_chkingjinjo[4] = {0x3F35C28F, 0x3F47AE14, 0x3F5C28F6, 0xBF800000};
u32 D_808012F8_chkingjinjo[3] = {0x3F0CCCCD, 0x3F147AE1, 0xBF800000};
u32 D_80801304_chkingjinjo[3] = {0x3F428F5C, 0x3F570A3D, 0xBF800000};

ActorData* chkingjinjo_entrypoint_0()
{
    return &D_808011A8_chkingjinjo;
}
ActorData* chkingjinjo_entrypoint_1()
{
    return &D_808011F0_chkingjinjo;
}
void func_80800018_chkingjinjo(Actor* arg0)
{
    KingJinjoMem* mem;
    MarkerRecord record;

    mem = actor_getAdditionalMem(arg0, 0);
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 0xB);
        arg0->unk74_20 = FALSE;
    } else if (flag_getValue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED)) {
        _subaddiemarker_entrypoint_1(arg0, 0x154, 0x32, &record, 1);
        ml_vec3f_copy(arg0->position, record.position);
        arg0->rotation[1] = rand_fBounded(0.0f, 360.0f);
        _subaddieDll_entrypoint_1(arg0);
        _subaddierouteDll_entrypoint_3(arg0, mem, arg0->position);
        func_80102424(arg0, 6);
        actor_enableCollision(arg0);
        func_80104E78(arg0);
        arg0->unk74_20 = TRUE;
        arg0->unk58 = rand_fBounded(8.0f, 12.0f);
        mem->unkC = rand_fBounded(4.0f, 6.0f);
        arg0->unk78_1 = TRUE;
    } else if (flag_getValue(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY)) {
        if (!flag_getValue(FLAG_043_PROGRESS_DEFEATED_HAG_1)) {
            actor_mark_delete(arg0);
            return;
        }
        func_80102424(arg0, 9);
        arg0->unk74_20 = FALSE;
    } else {
        arg0->unk74_20 = FALSE;
    }
}

void func_80800194_chkingjinjo(Actor* arg0)
{
    KingJinjoMem* mem;
    f32 coords[3];
    s32 pad;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
        case 3:
            func_80800AE4_chkingjinjo(arg0, D_80801238_chkingjinjo);
            break;

        case 5:
            if (timer_reachedZero(&arg0->unk58)) {
                character_getCoords(character_getActiveIndex(), coords);
                coords[1] += 200.0f;
                collectable_spawnItem(0x5A, TYPE_1_JIGGY, coords, 1, NULL);
                func_80102424(arg0, 4);
            }
            break;

        case 6:
            if (timer_reachedZero(&mem->unkC)) {
                if (!arg0->unk5F) {
                    arg0->unk5F = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
                }
                arg0->unk5F = func_800C4350(arg0->unk5F, arg0->position, D_80801254_chkingjinjo);
                mem->unkC = rand_fBounded(4.0f, 6.0f);
            }
            if (!func_800C0638() && func_8010CAC0(arg0->position, 1000) && timer_reachedZero_dupe(&arg0->unk58)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, rand_iBounded(0, 6) + 0x152F, 0x44, arg0->position, 0xA5);
                arg0->unk58 = rand_fBounded(8.0f, 12.0f);
            }
            if (func_8010D248() && func_8010C500(arg0)) {
                arg0->unk54 = func_8010CD28(arg0);
            }
            ((f32*)arg0->actorData)[3] = arg0->scale * 60.0f;
            _subaddierouteDll_entrypoint_7(arg0, mem, arg0->rotation[1], arg0->unk54, 400.0f, 0x4000);
            _subaddierouteDll_entrypoint_6(arg0, mem, mem->unk6, 0x7F, 0.2f, 0x14, 0x28);
            _subaddierouteDll_entrypoint_5(arg0, mem, mem->unk6, 0.1f, 4.0f, 80.0f);
            func_8010B990(arg0, 0x1405);
            if (func_8010C9B0(arg0->position, 200) && func_8010CD88(arg0, 180.0f, 60.0f)) {
                func_80102424(arg0, 8);
            }
            break;

        case 7:
            if (func_80101E14(arg0, 0.3f)) {
                if (arg0->unk5F && func_800C3D78(arg0->unk5F)) {
                    func_800C3CE8(arg0->unk5F);
                }
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801264_chkingjinjo);
            }
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 6);
            }
            break;

        case 8:
            if (func_8010D248() && func_8010C500(arg0)) {
                arg0->unk54 = func_8010CD28(arg0);
            }
            func_80102BF8(arg0, 0.1f, 4.0f, 80.0f);
            if (func_80101E14(arg0, 0.3f)) {
                if (arg0->unk5F && func_800C3D78(arg0->unk5F)) {
                    func_800C3CE8(arg0->unk5F);
                }
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801274_chkingjinjo);
            }
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 6);
            }
            break;

        case 9:
            func_80800AE4_chkingjinjo(arg0, D_80801284_chkingjinjo);
            break;
    }
    if (flag_getValue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED)) {
        func_800F4EC8(character_getActiveIndex(), arg0->position, arg0->scale * 300.0f, 0.0f, arg0->scale * 90.0f);
    } else if (func_801022E4(arg0) == 0x3A9 && func_80102320(arg0, 0.55f, 0.95f)) {
        _suexpression_entrypoint_18(_suexpression_entrypoint_20(arg0), 1);
    }
    _suexpression_entrypoint_10(_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
}

s32 func_80800634_chkingjinjo(Actor* arg0, s32 msg, s32 arg2)
{
    Actor* other;
    s32 expression;
    MarkerRecord record;
    s32 player;
    MarkerRecord record2;
    s32 player2;

    switch (msg) {
        case 0x2E:
            func_808009FC_chkingjinjo(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case 0x3F:
            if (arg0->unk70_10 != 7) {
                func_80102424(arg0, 7);
            }
            break;

        case 0x52:
            func_80800B28_chkingjinjo(arg0);
            break;

        case 0x95:
            other = _subaddiefind_entrypoint_2(0x147, NULL);
            if (other != NULL) {
                arg0->unk3C = other->unk0;
            } else {
                arg0->unk3C = NULL;
            }
            if (flag_getValue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED)) {
                func_801032B0(arg0, 0x897, arg0->unk0->unk16);
                _subaddierouteDll_entrypoint_1(arg0);
            } else {
                if (!flag_getValue(FLAG_1A5_UNK) && !flag_getValue(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY) && !_glcutDll_entrypoint_20()) {
                    player = character_getActiveIndex();
                    _subaddiemarker_entrypoint_1(arg0, 0x154, 0x33, &record, 1);
                    func_800F497C(player);
                    func_800F49A8(player, 1);
                    func_800F49D4(player, func_8010D5DC, arg0->unk0);
                    func_800F4A58(player, record.position, 300.0f);
                    func_80800CFC_chkingjinjo(arg0, 5, 0x20);
                    func_80102424(arg0, 1);
                }
                func_801032B0(arg0, 0x896, arg0->unk0->unk16);
            }
            if (arg0->unk70_10 == 2) {
                player2 = character_getActiveIndex();
                _subaddiemarker_entrypoint_1(arg0, 0x154, 0x34, &record2, 1);
                func_800F497C(player2);
                func_800F49A8(player2, 1);
                func_800F49D4(player2, func_8010D5DC, arg0->unk0);
                func_800F4A58(player2, record2.position, 300.0f);
                func_80800CFC_chkingjinjo(arg0, 0x17, 0x2020);
            }
            expression = _suexpression_entrypoint_7(arg0, 1, flag_getValue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED) ? 0xA5 : 0xAE);
            _suexpression_entrypoint_12((void*)expression, 60.0f, 20.0f);
            _suexpression_entrypoint_17(expression, 0x5DC);
            break;

        case 0x57:
            return func_80800BBC_chkingjinjo(arg0, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 16);

        case 0xB:
            if (arg2 == 1) {
                func_80800C60_chkingjinjo(arg0, 3, 1);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1535, 6, arg0->position, 0xAE);
                return 4;
            }
            return 3;

        case 0x32:
            switch (arg0->unk70_10) {
                case 1:
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x14FD, 0xE, arg0->position, 0xAE);
                    break;

                case 2:
                    _gcgoto_entrypoint_1(0x142, 1);
                    break;
            }
            break;

        case 0x1F:
            func_801015D0(arg0);
            func_800DF744(3, 0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808009D0_chkingjinjo(Actor* arg0)
{
    func_80800C18_chkingjinjo(arg0);
    _suexpression_entrypoint_8(arg0, 1);
}

void func_808009FC_chkingjinjo(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0x14FD:
            flag_setValueTrue(FLAG_1A5_UNK);
            func_80800CFC_chkingjinjo(arg0, 1, 0x30);
            func_80102424(arg0, 5);
            arg0->unk58 = 0.4f;
            break;

        case 0x1535:
            func_80800C18_chkingjinjo(arg0);
            func_80102424(arg0, 2);
            _glcutDll_entrypoint_6(0x143, 0x65);
            break;

        default:
            if (!flag_getValue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED)) {
                if (arg0->unk6C_0) {
                    func_80800C18_chkingjinjo(arg0);
                }
                func_80102424(arg0, flag_getValue(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY) ? 9 : 3);
            }
            break;
    }
}

void func_80800AE4_chkingjinjo(Actor* arg0, s32* arg1)
{
    s32 text;

    text = _subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, arg1);
    if (text != 0 && text != 0x1208) {
        func_80800C60_chkingjinjo(arg0, 3, 0);
    }
}

void func_80800B28_chkingjinjo(Actor* arg0)
{
    f32 position[3];

    if (func_801022E4(arg0) == 0x3A9) {
        ml_vec3f_copy(position, arg0->position);
        ml_translateAngleDist(position, arg0->rotation[1], -50.0f);
        _gcdialogcamera_entrypoint_3(D_808012A0_chkingjinjo, arg0->scale);
        _gcdialogcamera_entrypoint_4(position);
        _gcdialogcamera_entrypoint_5(arg0->rotation);
    } else {
        _gcdialogcamera_entrypoint_3(D_808012B0_chkingjinjo, arg0->scale);
        _gcdialogcamera_entrypoint_4(arg0->position);
        _gcdialogcamera_entrypoint_5(arg0->rotation);
    }
}

s32 func_80800BBC_chkingjinjo(Actor* arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_entrypoint_0(arg1, arg2)) {
        if (arg0->unk6C_0 != 2) {
            func_80800C60_chkingjinjo(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_80800C18_chkingjinjo(Actor* arg0)
{
    if (arg0->unk6C_0) {
        _capod_entrypoint_3(0);
        arg0->unk6C_0 = 0;
    }
}

void func_80800C60_chkingjinjo(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg0->unk6C_0) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x17, 0);
        case 1:
            _capod_entrypoint_8(1);
            arg0->unk6C_0 = 2;
            func_80800B28_chkingjinjo(arg0);
            _gcdialogcamera_entrypoint_8();
        case 2:
            _capod_entrypoint_7(arg1, arg2);
            break;
    }
}

void func_80800CFC_chkingjinjo(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg0->unk6C_0) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x17, arg2);
        case 2:
            arg0->unk6C_0 = 1;
        case 1:
            _capod_entrypoint_6(arg0->unk0, arg1, arg2);
            break;
    }
}

void func_80800D80_chkingjinjo(Actor* arg0)
{
    if (_glcutDll_entrypoint_20()) {
        arg0->unk64_19 = TRUE;
        arg0->unk6C_0 = 1;
    } else if (flag_getValue(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY) && !flag_getValue(FLAG_043_PROGRESS_DEFEATED_HAG_1)) {
        arg0->unk6C_0 = 1;
    } else if (flag_getValue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED)) {
        func_80102424(arg0, 2);
        arg0->unk64_19 = FALSE;
        arg0->unk6C_0 = 2;
    } else {
        arg0->unk64_19 = TRUE;
        arg0->unk6C_0 = 1;
    }
}

void func_80800E58_chkingjinjo(Actor* arg0)
{
    f32 min[3];
    f32 max[3];

    if (arg0->unk70_10 == 1 && arg0->unk64_19) {
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808012C0_chkingjinjo, D_808012E8_chkingjinjo);
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808012D0_chkingjinjo, D_808012F8_chkingjinjo);
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808012DC_chkingjinjo, D_80801304_chkingjinjo);
    }
    ml_vec3f_assign_value(min, -280.0f, 0.0f, -250.0f);
    ml_vec3f_assign_value(max, 170.0f, 400.0f, 80.0f);
    ml_vec3f_apply_scale(min, arg0->scale);
    ml_vec3f_apply_scale(max, arg0->scale);
    ml_vec3f_add(min, arg0->position);
    ml_vec3f_add(max, arg0->position);
    _sudeflect_entrypoint_2(min, max, 0xA);
}

s32 func_80800F60_chkingjinjo(s32 arg0, s32 arg1, s32 arg2) 
{
    return 0;
}
void func_80800F74_chkingjinjo(Actor* arg0, void* gfx)
{
    func_800DF744(3, arg0->unk6C_0);
    func_800DF744(4, arg0->unk64_19);
    func_80101870(arg0, gfx);
}
