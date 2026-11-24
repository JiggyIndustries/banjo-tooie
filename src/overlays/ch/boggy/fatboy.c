#include "ch/boggy/fatboy.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} BoggyFatboyData;

typedef struct {
    /* 0x00 */ s16 unk0[3];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u32 unk8_31 : 1;
    /* 0x08 */ u32 pad8_0 : 31;
    /* 0x0C */ u8 unkC[0x14];
    /* 0x20 */ f32 unk20;
} BoggyFatboyMem;

#define BOGGY_FATBOY_DATA(a) ((BoggyFatboyData*)((a)->actorData))

s32 func_80800018_chboggyfatboy(Actor* arg0);
void func_80800078_chboggyfatboy(Actor* arg0);
void func_80800808_chboggyfatboy(Actor* arg0, s32 arg1, s32 arg2);
void func_80800998_chboggyfatboy(Actor* arg0);
void func_808009E0_chboggyfatboy(Actor* arg0);
void func_80800AF0_chboggyfatboy(Actor* arg0, s32 arg1);
void func_80800C5C_chboggyfatboy(Actor* arg0, s32 arg1);
void func_80800D84_chboggyfatboy(Actor* arg0);
void func_80800E80_chboggyfatboy(Actor* arg0);
void func_80800F40_chboggyfatboy(Actor* arg0);
s32 func_80800FE0_chboggyfatboy(s32 arg0);

void func_808000AC_chboggyfatboy();
s32 func_80800BA0_chboggyfatboy(s32 arg0, f32* arg1, f32* arg2);
void func_80800B38_chboggyfatboy(s32 arg0, s32* arg1, u32 arg2, Unk80132ED0* arg3);
void func_8080052C_chboggyfatboy(Actor* arg0);
void func_80800978_chboggyfatboy(Actor* arg0);
s32 func_808005AC_chboggyfatboy(Actor* arg0, s32 msg, s32 arg2);
void _sudeflect_entrypoint_1_raw(f32 *, f32, f32, f32, s32);
s32 func_801058C4_raw();

s32 D_80801120_chboggyfatboy = (s32)func_80800BA0_chboggyfatboy;
s32 D_80801124_chboggyfatboy[1] = {(s32)func_80800B38_chboggyfatboy};
subaddiedialog_UnkStruct1 D_80801128_chboggyfatboy[4] = {{0x201, -1, 1, 0}, {0x601, -2, 2, 0}, {0x400, 4368, 1, 0}, {0xFFFEDFFF, 4642, 3, 0}};
s32 D_80801148_chboggyfatboy[3] = {0x130524, 0xA00CC, 0};
u8 D_80801154_chboggyfatboy[136] = {
    0x0,  0x0,  0x0,  0x0,  0x0, 0x0,  0x0, 0x0, 0x40, 0x9C, 0xCC, 0xCD, 0x2, 0x46, 0x0, 0x1,
    0x3F, 0x40, 0x0,  0x0,  0x2, 0x47, 0x0, 0x1, 0x3F, 0x40, 0x0,  0x0,  0x2, 0x47, 0x0, 0x1,
    0x40, 0x9C, 0xCC, 0xCD, 0x2, 0x46, 0x0, 0x1, 0x3F, 0x40, 0x0,  0x0,  0x2, 0x47, 0x0, 0x1,
    0x3F, 0x40, 0x0,  0x0,  0x2, 0x47, 0x0, 0x1, 0x3F, 0x40, 0x0,  0x0,  0x2, 0x47, 0x0, 0x1,
    0x40, 0x9C, 0xCC, 0xCD, 0x2, 0x46, 0x0, 0x1, 0x40, 0x9C, 0xCC, 0xCD, 0x2, 0x46, 0x0, 0x1,
    0x40, 0x9C, 0xCC, 0xCD, 0x2, 0x46, 0x0, 0x1, 0x40, 0x9C, 0xCC, 0xCD, 0x2, 0x46, 0x0, 0x1,
    0x40, 0x9C, 0xCC, 0xCD, 0x2, 0x46, 0x0, 0x1, 0x40, 0x9C, 0xCC, 0xCD, 0x2, 0x46, 0x0, 0x1,
    0x40, 0xA0, 0x0,  0x0,  0x2, 0x48, 0x0, 0x2, 0x40, 0x9C, 0xCC, 0xCD, 0x2, 0x46, 0x0, 0x1,
    0x0,  0x0,  0x0,  0x0,  0x0, 0x0,  0x0, 0x0};
ActorData D_808011DC_chboggyfatboy = {404, 322, 0x75B, 1, D_80801154_chboggyfatboy, func_808000AC_chboggyfatboy, func_8080052C_chboggyfatboy,
    func_80101870, 0x9C4, 0, 2.0f, 0, 0, {{16388, 356}}, func_80800978_chboggyfatboy,
    func_80108ED0, 0x24, 0, NULL, func_80107C2C, {{-32752, 20500}}, func_808005AC_chboggyfatboy,
    0, 0};
subaddiedialog_UnkStruct2 D_80801224_chboggyfatboy = {0, 0, 0x190, 61, 0, 0xE, 0x46, 0x3C, 4};
f32 D_80801234_chboggyfatboy[4] = {1.8e+02f, 1.4e+02f, 1.4e+02f, 8e+01f};
s32 D_80801244_chboggyfatboy[3] = {0x1304A4, 0xA0140, 0};
u32 D_80801250_chboggyfatboy[3] = {0x130417, 0xD00E6, 0x1190000};
u32 D_8080125C_chboggyfatboy[2] = {0x13040E, 0};
s32 D_80801264_chboggyfatboy[11] = {0x1D09E3, 0x150019, 0x990022, 0x380042, 0x23002E, 0x2B0066, 0x80002D, 0x12C0190,
    0xB0014, 0x1E000A, 0};
u32 D_80801290_chboggyfatboy[4] = {0x3DF5C28F, 0x3E8A3D71, 0x3ECCCCCD, 0xBF800000};
s16 D_808012A0_chboggyfatboy[6] = {1344, 1067, 1368, 1369, 1367, 0};
f32 D_808012AC_chboggyfatboy[4] = {0.6f, 0.72f, 0.86f, -1.0f};
s32 D_808012BC_chboggyfatboy[4] = {0x21000D, 0xD900F3, 0x194E20, 0x5DC00000};
s32 D_808012CC_chboggyfatboy[7] = {0x130486, 0xD00C0, 0xD90015, 0xC00CC, 0x330019, 0x6D607D00, 0};
s32 D_808012E8_chboggyfatboy[6] = {0x1305CA, 0xD00D9, 0xF30018, 0, 0, 0};

s32* chboggyfatboy_entrypoint_0(void)
{
    return &D_80801120_chboggyfatboy;
}
ActorData* chboggyfatboy_entrypoint_1()
{
    return &D_808011DC_chboggyfatboy;
}
s32 func_80800018_chboggyfatboy(Actor* arg0)
{
    if (!_chboggykids_entrypoint_0(arg0)) {
        actor_mark_delete(arg0);
        return FALSE;
    }
    BOGGY_FATBOY_DATA(arg0)->unkC = 270.0f;
    if (flag_getValue(FLAG_08E_PROGRESS_WW_GROGGY_RETURNED)) {
        return FALSE;
    }
    return TRUE;
}

void func_80800078_chboggyfatboy(Actor* arg0)
{
    _subaddieitem_entrypoint_0(((BoggyFatboyMem*)actor_getAdditionalMem(arg0, 0))->unkC, 0x3CA, 400, 1);
}

void func_808000AC_chboggyfatboy(actor) Actor *actor;
{
    u8 *fatboy_data;
    s32 use_deflect;
    f32 target_pos[3];
    f32 home_pos[3];
    f32 unk_0[4];
    s32 dialog_id;

    fatboy_data = actor_getAdditionalMem(actor, 0);
    use_deflect = 1;
    if (actor_getAdditionalMem(actor, 1)) {
        _suexpression_entrypoint_10(actor_getAdditionalMem(actor, 1), actor->unk0, 0);
    }
    switch (actor->unk70_10) {
        case 1:
            if (flag_getValue(0xBA)) {
                if (flag_getValue(0xBB)) {
                    actor->unk74_30 = 1;
                } else if (func_80800FE0_chboggyfatboy(0x3CA) &&
                           !func_8010CAC0(actor->position, 800)) {
                    actor->unk74_30 = 0;
                }
            }
            _subaddiedialog_entrypoint_8(actor, actor->position, ((s32 *)&D_80801224_chboggyfatboy),
                                         ((s32 *)&D_80801128_chboggyfatboy), 4);
            break;
        case 5:
            ml_vec3s_to_vec3f(target_pos, fatboy_data);
            if (func_801028C4(actor, target_pos, 0.2f, 30.0f, 180.0f) < 40.0f) {
                func_80102424(actor, 6);
            }
            break;
        case 6:
            ml_vec3s_to_vec3f(home_pos, fatboy_data);
            actor->unk54 = func_80102D78(actor, home_pos);
            func_80102BF8(actor, 0.2f, 30.0f, 180.0f);
            func_8010B990(actor, 0x1005);
            if (func_800F0064(actor->position, 100.0f, home_pos)) {
                func_801058C4_raw(actor, *(s16 *) (fatboy_data + 6), actor->actorData[3], 1);
                func_80105BAC(actor);
                func_80102424(actor, 7);
            }
            break;
        case 9:
            use_deflect = 0;
            break;
        case 10:
            actor->unk54 = func_80102D78(actor, func_80106790(actor->unk3C)->position);
            func_80102BF8(actor, 0.2f, 30.0f, 180.0f);
            use_deflect = 0;
            if (_subaddietaxi_entrypoint_1(actor, 1)) {
                flag_setValueTrue(0x8E);
                func_80102424(actor, 12);
            }
            break;
        case 11:
            if (_subaddietaxi_entrypoint_11(actor, 1) && _subaddietaxi_entrypoint_5(actor, 1)) {
                _subaddietaxi_entrypoint_14(actor, 1);
                func_80102424(actor, 13);
            }
            use_deflect = _subaddietaxi_entrypoint_12(actor, 1);
            break;
        case 12:
            actor->unk54 = func_80102D78(actor, func_80106790(actor->unk3C)->position);
            func_80102BF8(actor, 0.2f, 30.0f, 180.0f);
            if (!actor->unk64_20 &&
                event_sendToActor(func_80106790(actor->unk3C), 0x31, actor->unk6C_9) > 0) {
                actor->unk64_20 = 1;
            }
            break;
        case 13:
            if (_subaddietaxi_entrypoint_15(actor, 1)) {
                func_80102424(actor, 1);
                actor_enableCollision(actor);
            }
            break;
        case 14:
            func_80800D84_chboggyfatboy(actor);
            if (func_80101DDC(actor)) {
                func_80800998_chboggyfatboy(actor);
                func_80102424(actor, 5);
                _subaddieDll_entrypoint_4(actor, 1);
            }
            break;
        case 15:
            if (_subaddieitem_entrypoint_3(actor, 0, fatboy_data + 0xC)) {
                dialog_id = character_includedInTransformMask(character_getActiveIndex(), 0x200) ? 0x1111 : 0x1095;
                flag_setValueTrue(0xBB);
                _subaddiedialog_entrypoint_11(actor->unk0, dialog_id, 0xE, actor->position, 0x3B);
                func_80102424(actor, 4);
            }
    }
    if ((*(u32 *) (fatboy_data + 8) >> 31) && func_800D9154((f32 *) (fatboy_data + 0x20), 1.4f)) {
        _subaddieaudioquick_entrypoint_2(actor, actor->position, ((s32 *)&D_80801148_chboggyfatboy));
    }
    func_80800E80_chboggyfatboy(actor);
    _subaddietaxi_entrypoint_9(actor, 1);
    if (use_deflect) {
        _sudeflect_entrypoint_1_raw(actor->position, 100.0f, 0.0f, 70.0f, 10);
    }
}

void func_8080052C_chboggyfatboy(Actor* arg0)
{
    func_80105834(arg0);
    func_80105230(arg0, NULL);
    _sudeflect_entrypoint_0(arg0->position, 100.0f, 50.0f, 0xA);
    if (func_80105A5C(arg0)) {
        if (func_800DA980(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED, 3) != 3) {
            event_sendToActorsOfType(0x13F, 0x4F, 0);
        }
        actor_mark_delete(arg0);
    }
}

s32 func_808005AC_chboggyfatboy(Actor* arg0, s32 msg, s32 arg2)
{
    s16* temp;
    s32 id;

    switch (msg) {
        case 0x3E:
            func_80800AF0_chboggyfatboy(arg0, arg2);
            break;

        case 0x44:
            func_80800C5C_chboggyfatboy(arg0, arg2);
            break;

        case 0x52:
            _gcdialogcamera_entrypoint_3(D_80801234_chboggyfatboy, arg0->scale);
            break;

        case 0x29:
            func_80800F40_chboggyfatboy(arg0);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            func_808009E0_chboggyfatboy(arg0);
            arg0->unk74_30 = flag_getValue(FLAG_0BA_FTT_WW_GROGGY);
            break;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            temp = (s16*)&arg2;
            func_80800808_chboggyfatboy(arg0, temp[0], temp[1]);
            break;

        case 0xB8:
            id = arg2 & 0xFFFF;
            switch (id) {
                case 1:
                    if (flag_getValue(FLAG_0BA_FTT_WW_GROGGY)) {
                        return func_80800FE0_chboggyfatboy(0x3CA) ? 0x1093 : 0x1092;
                    }
                    return character_includedInTransformMask(character_getActiveIndex(), 0x200) ? 0x110F : 0x1091;

                case 2:
                    if (flag_getValue(FLAG_0BB_PROGRESS_WW_GROGGY_FED)) {
                        return 0x1096;
                    }
                    return func_80800FE0_chboggyfatboy(0x3CA) ? 0x1093 : 0x1092;
            }
            break;

        case 0x2D:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801244_chboggyfatboy);
            func_800C9C70(1.0f, 0x525, 1.05f, 0x55F0, arg0->position, 200.0f, 3000.0f);
            break;

        case 0x30:
            return 3 - func_800DA980(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED, 3);

        case 0x2A:
            func_80800FAC_chboggyfatboy(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800808_chboggyfatboy(Actor* arg0, s32 arg1, s32 arg2)
{
    BoggyFatboyMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0x1093:
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x108B, 0x4E, arg0->position, 0x3D);
            break;

        case 0x1095:
        case 0x1111:
            func_80102424(arg0, 1);
            break;

        case 0x108B:
            if (arg2 > 0) {
                func_80102424(arg0, 0xF);
                _subaddieitem_entrypoint_2(mem->unkC);
            } else {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1094, 0xE, arg0->position, 0x3D);
            }
            break;

        default:
            if (_subaddiedialog_entrypoint_9(arg0, arg1, D_80801128_chboggyfatboy, 4) == 1) {
                flag_setValueTrue(FLAG_0BA_FTT_WW_GROGGY);
                if (func_80800FE0_chboggyfatboy(0x3CA)) {
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x1093, 0xE, arg0->position, 0x3D);
                } else {
                    func_800C01A8(0x64, 0);
                    func_800C0850();
                    func_80102424(arg0, 1);
                }
            } else {
                func_80102424(arg0, 1);
            }
            break;
    }
}

void func_80800978_chboggyfatboy(Actor* arg0)
{
    func_80800FAC_chboggyfatboy(arg0);
}

void func_80800998_chboggyfatboy(Actor* arg0)
{
    BoggyFatboyMem* mem;
    Actor* other;

    mem = actor_getAdditionalMem(arg0, 0);
    other = func_80106790(arg0->unk3C);
    mem->unk6 = other->actorData[5];
    ml_vec3f_to_vec3s(mem->unk0, (f32*)other->actorData);
}

void func_808009E0_chboggyfatboy(Actor* arg0)
{
    Actor* other;

    if (!func_80800018_chboggyfatboy(arg0)) {
        actor_mark_delete(arg0);
        return;
    }
    if (_subaddietaxi_entrypoint_13(arg0, 1, &_chboggyfatboy_entrypoint_0, 7)) {
        func_80800078_chboggyfatboy(arg0);
        func_80102FDC(arg0, 1.0f);
    } else {
        if (arg0->unk78_5) {
            actor_mark_delete(arg0);
            return;
        }
        func_80800078_chboggyfatboy(arg0);
        func_80102FDC(arg0, 1.0f);
    }
    other = _subaddiefind_entrypoint_2(0x13F, NULL);
    if (other != NULL) {
        arg0->unk3C = other->unk0;
    } else {
        arg0->unk3C = NULL;
    }
    if (func_80800FE0_chboggyfatboy(0x3CA) && !flag_getValue(FLAG_0BB_PROGRESS_WW_GROGGY_FED)) {
        flag_setValueFalse(FLAG_0BA_FTT_WW_GROGGY);
    }
    func_801088A8(arg0, 0x10002000, 0, NULL);
}

void func_80800AF0_chboggyfatboy(Actor* arg0, s32 arg1)
{
    if (flag_getValue(FLAG_0BB_PROGRESS_WW_GROGGY_FED) && _subaddietaxi_entrypoint_2(arg0, 1)) {
        func_80102424(arg0, 9);
    }
}

void func_80800B38_chboggyfatboy(s32 arg0, s32* arg1, u32 arg2, Unk80132ED0* arg3)
{
    if (!flag_getValue(FLAG_08E_PROGRESS_WW_GROGGY_RETURNED)) {
        _chbaddiesetup_entrypoint_6(&_subaddietaxi_entrypoint_16, arg0, arg1[0], arg1[1], arg1[2], arg2, arg3);
    }
}

s32 func_80800BA0_chboggyfatboy(s32 arg0, f32* arg1, f32* arg2)
{
    Actor* other;

    other = _subaddiefind_entrypoint_2(0x13F, NULL);
    if (other != NULL && func_800CBC3C(arg1) + 1 == (s32)other->unk70_25) {
        ml_vec3f_copy(arg2, other->position);
        ml_translateAngleDist(arg2, other->rotation[1] - 45.0f, 180.0f);
        return 2;
    }
    func_800C05B8(0x1097, 1, NULL, NULL, 0, 0, 0);
    return 1;
}

void func_80800C5C_chboggyfatboy(Actor* arg0, s32 arg1)
{
    f32 pos[3];
    Actor* other;

    func_80102FDC(arg0, 1.0f);
    switch (func_800CB3E0(arg1)) {
        case 1:
            func_80102424(arg0, 1);
            actor_enableCollision(arg0);
            break;

        case 3:
            _subaddietaxi_entrypoint_10(arg0, arg1, 0xB);
            break;

        case 4:
            other = _subaddiefind_entrypoint_2(0x13F, NULL);
            ml_vec3f_copy(pos, other->position);
            ml_translateAngleDist(pos, other->rotation[1] - 45.0f, 180.0f);
            actor_disableCollision(arg0);
            _subaddietaxi_entrypoint_0(arg0, arg1, pos, 0xA);
            break;

        case 6:
            _subaddiefind_entrypoint_2(0x13F, NULL);
            func_80102424(arg0, 0xC);
            actor_disableCollision(arg0);
            arg0->unk64_20 = TRUE;
            break;
    }
}

void func_80800D84_chboggyfatboy(Actor* arg0)
{
    BoggyFatboyMem* mem;
    f32 sp38[3];
    f32 sp2C[3];

    mem = actor_getAdditionalMem(arg0, 0);
    if (func_80101E14(arg0, 0.8f)) {
        mem->unk8_31 = TRUE;
    }
    if (_subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801250_chboggyfatboy, D_80801290_chboggyfatboy) || _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_8080125C_chboggyfatboy, 0.64f)) {
        ml_vec3f_copy(sp38, arg0->position);
        sp38[1] += 120.0f;
        ml_vec3f_copy(sp2C, sp38);
        sp2C[1] -= 30.0f;
        func_800BBCB8(sp38, sp2C, 1.0f, 8, D_80801264_chboggyfatboy);
    }
}

void func_80800E80_chboggyfatboy(Actor* arg0)
{
    if (func_801022E4(arg0) == 0x246) {
        if (func_80101E14(arg0, 0.0f)) {
            func_800C4B7C(D_808012A0_chboggyfatboy[rand_iBounded(0, 5)]);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012BC_chboggyfatboy);
        }
        if (func_80101E14(arg0, 0.5f)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012CC_chboggyfatboy);
        }
        if (func_80101E4C(arg0, D_808012AC_chboggyfatboy)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012E8_chboggyfatboy);
        }
    }
}

void func_80800F40_chboggyfatboy(Actor* arg0)
{
    if (!actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_7(arg0, 1, 0x3D);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 20.0f);
        _suexpression_entrypoint_17((s32)actor_getAdditionalMem(arg0, 1), 1000);
    }
}

void func_80800FAC_chboggyfatboy(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
s32 func_80800FE0_chboggyfatboy(s32 arg0)
{
    s32 character;

    character = character_getActiveIndex();
    if (!character_includedInTransformMask(character, 0x201)) {
        return FALSE;
    }
    return func_800F640C(character, arg0) > 0;
}
