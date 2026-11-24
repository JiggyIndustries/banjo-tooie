#include "ch/jollyroger.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[0x4];
    /* 0x10 */ s32 unk10;
} JollyRogerData;

#define JOLLYROGER_DATA(a) ((JollyRogerData*)(a)->actorData)

extern u8 D_80801456_chjollyroger;

void func_8080056C_chjollyroger(Actor* arg0);
s32 func_8080059C_chjollyroger(Actor* arg0, subaddiedialog_UnkStruct1* arg1, s32 arg2, s32 arg3);
void func_80800624_chjollyroger(Actor* arg0, s32 arg1, s32 arg2);
void func_80800CC4_chjollyroger(Actor* arg0);
void func_80800D28_chjollyroger(Actor* arg0, s32 arg1, s32 arg2);
s32 func_80800DD8_chjollyroger(Actor* arg0, s32 arg1, s32 arg2);
void func_80800E30_chjollyroger(Actor* arg0);
void func_80800E6C_chjollyroger(Actor* arg0, s32 arg1, s32 arg2);
void func_80800F3C_chjollyroger(Actor* arg0, s32 arg1, s32 arg2);
void func_80800FBC_chjollyroger(Actor* arg0, s32 arg1, s32 arg2);
void func_80801194_chjollyroger(Actor* arg0);

#define F94 ((ActorFlags94 *) ((u8 *) this + 0x94))
typedef struct {
    u32 pad94_31 : 1;
    u32 unk94_30 : 1;
    u32 pad94_0 : 30;
} ActorFlags94;
extern void _bsbtrot_entrypoint_8();

void func_80800024_chjollyroger(Actor *this);
void func_80800DB8_chjollyroger(Actor* arg0);
void func_808002E8_chjollyroger(Actor* arg0);
s32 func_80800370_chjollyroger(Actor *actor, s32 msg, s32 arg);
void func_80800930_chjollyroger(Actor* arg0);
void func_80800AEC_chjollyroger(Actor* arg0);
s32 func_80800BA0_chjollyroger(Actor* arg0, s32 arg1, s32 arg2);
void func_8080103C_chjollyroger(Actor* arg0);
s32 func_808010A0_chjollyroger(Actor* arg0, s32 arg1, s32 arg2);

subaddiedialog_UnkStruct1 D_80801200_chjollyroger[7] = {{1, 4094, 1, 0}, {1, 4095, 2, 0}, {0x200, 4176, 1, 0}, {0x200, 4095, 2, 0}, {0x400,
    4177, 1, 0}, {0x400, 4095, 2, 0}, {0xFFFEDFFF, 4624, 3, 0}};
subaddiedialog_UnkStruct1 D_80801238_chjollyroger[7] = {{1, 4096, 1, 0}, {1, 4097, 2, 0}, {0x200, 4178, 1, 0}, {0x200, 4097, 2, 0}, {0x400,
    4179, 1, 0}, {0x400, 4097, 2, 0}, {0xFFFEDFFF, 4624, 3, 0}};
subaddiedialog_UnkStruct1 D_80801270_chjollyroger[7] = {{1, 4092, 1, 0}, {1, 4093, 2, 0}, {0x200, 4092, 1, 0}, {0x200, 4182, 2, 0}, {0x400,
    4181, 1, 0}, {0x400, 4093, 2, 0}, {0xFFFEDFFF, 4624, 3, 0}};
f32 D_808012A8_chjollyroger[4] = {315.0f, 1.2e+02f, 8e+01f, 1.6e+02f};
f32 D_808012B8_chjollyroger[4] = {1.8e+02f, 2e+02f, 1.2e+02f, 1.5e+02f};
u32 D_808012C8_chjollyroger[20] = {0x0,        0x0,        0x41180000, 0x1540001,  0x411E6666,
                                   0x1540001,  0x40733333, 0x3E40001,  0x40E33333, 0x1550002,
                                   0x40733333, 0x3E40001,  0x40E33333, 0x1550001,  0x411E6666,
                                   0x1540001,  0x40733333, 0x3E40001,  0x40E33333, 0x1550001};
u32 D_80801318_chjollyroger[16] = {
    0x0,        0x0,       0x41100000, 0x1560001, 0x41100000, 0x1560001, 0x41100000, 0x1560001,
    0x3F4CCCCD, 0x1570001, 0x41100000, 0x1560001, 0x41100000, 0x1560001, 0x41100000, 0x1560001};
ActorData D_80801358_chjollyroger = {755, 864, 0x6D6, 1, D_808012C8_chjollyroger, func_80800024_chjollyroger, func_80105834,
    func_80101870, 0, 0, 0.0f, 0, 0, {{0, 1312}}, func_80800DB8_chjollyroger, NULL,
    0x14, 0, func_808002E8_chjollyroger, func_80107C2C, {{-32256, 9474}}, func_80800370_chjollyroger,
    0, 0};
ActorData D_808013A0_chjollyroger = {756, 865, 0x6D8, 1, D_80801318_chjollyroger, func_80800930_chjollyroger, func_80800930_chjollyroger,
    func_80101870, 0, 0, 1.5f, 0, 0, {{4, 288}}, func_80800DB8_chjollyroger, NULL,
    0, 0, func_80800AEC_chjollyroger, func_80107C2C, {{-32768, 1282}}, func_80800BA0_chjollyroger,
    0, 0};
void *D_808013E8_chjollyroger = (void *) 0x019C036A;
static u32 D_808013E8_chjollyroger_rest[17] = {0x7630001,
                                               0x0,
                                               (u32) _chdoor_entrypoint_0,
                                               (u32) func_80105834,
                                               (u32) func_80101870,
                                               0x0,
                                               0x0,
                                               0x410000,
                                               0x0,
                                               0x0,
                                               (u32) func_80108ED0,
                                               0x0,
                                               (u32) func_8080103C_chjollyroger,
                                               (u32) func_80107C2C,
                                               (u32) _bsbtrot_entrypoint_8,
                                               (u32) func_808010A0_chjollyroger,
                                               0x0};
u32 D_80801430_chjollyroger[3] = {0x130451, 0xD00F3, 0x10C0000};
u32 D_8080143C_chjollyroger[3] = {0x3DE147AE, 0x3F733333, 0xBF800000};
subaddiedialog_UnkStruct2 D_80801448_chjollyroger = {0xC3, 0, 0x1F4, 85, 0, 0xE, 6, 0x3C, 0};
subaddiedialog_UnkStruct2 D_80801458_chjollyroger = {0xC4, 0, 0x244, 86, 0, 0xE, 6, 0x3C, 6};
s32 D_80801468_chjollyroger[18] = {0x310001D, 0x9DD002B, 0x8000A00, 0x220200, 0x2800600,
    0x8000015, 0x26, 0x190000, 0x7002D, 0x320050, 0x20DEA7, 0x71C0000A, 0xFFCE0019,
    0xFFCE0032, 0x280032, 0x31A0000, 0, 0};

ActorData* chjollyroger_entrypoint_0()
{
    return &D_80801358_chjollyroger;
}
ActorData* chjollyroger_entrypoint_1()
{
    return &D_808013A0_chjollyroger;
}
ActorData* chjollyroger_entrypoint_2()
{
    return &D_808013E8_chjollyroger;
}
void func_80800024_chjollyroger(Actor *this)
{
    void *expr;
    f32 item[3];

    expr = _suexpression_entrypoint_20(this);
    if (!flag_getValue(0) && !_glcutDll_entrypoint_20()) {
        inventory_showValue(0x4E);
    }
    _suexpression_entrypoint_10(expr, this->unk0, 0);
    if (func_801022E4(this) == 0x155) {
        _suexpression_entrypoint_18(expr, 1);
    }
    ml_vec3f_copy((f32 *) this->actorData, this->position);
    if (this->unk7C_12 && _chbadshad_entrypoint_2(this, 3, 1.5, (f32 *) this->actorData)) {
        _sudeflect_entrypoint_1((f32 *) this->actorData, 250.0f, 0.0f, 80.0f, 10);
    }
    switch (this->unk70_10) {
        case 1:
            func_8080059C_chjollyroger(this, &D_80801200_chjollyroger, 7, 2);
            break;
        case 3:
            if (!func_8080059C_chjollyroger(this, &D_80801238_chjollyroger, 7, 5) &&
                func_80101E14(this, 0.999f)) {
                if (this->unk64_19) {
                    this->unk64_19 = 0;
                } else if (flag_getValue(0xC3) && rand_percentChance(0.35f)) {
                    func_80102424(this, 4);
                    this->unk64_19 = 1;
                }
            }
            break;
        case 4:
            if (func_80101DDC(this)) {
                func_80102424(this, 3);
            } else {
                func_8080059C_chjollyroger(this, &D_80801238_chjollyroger, 7, 6);
            }
            func_8080056C_chjollyroger(this);
            break;
        case 6:
            if (func_80101E14(this, 0.999f)) {
                func_80102424(this, 5);
            }
            break;
        case 7:
        case 8:
            func_80103DFC(this, item);
            if (_subaddieitem_entrypoint_3(this, item, actor_getAdditionalMem(this, 0))) {
                _subaddiedialog_entrypoint_11(this->unk0, 0x1004, 0xE, this->position, 0x55);
                func_80102424(this, flag_getValue(0xC0) ? 5 : 2);
            }
            break;
        case 9:
            func_8080056C_chjollyroger(this);
    }
    if (func_801022E4(this) == 0x155) {
        F94->unk94_30 = 0;
    } else {
        F94->unk94_30 = 1;
    }
}

void func_808002E8_chjollyroger(Actor* arg0)
{
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 9);
    } else if (flag_getValue(FLAG_0C0_UNK)) {
        func_80102424(arg0, 4);
    }
    _subaddieitem_entrypoint_0(actor_getAdditionalMem(arg0, 0), 0x4E4, -1, 3);
    _subaddieitem_entrypoint_1(actor_getAdditionalMem(arg0, 0), 2);
}

s32 func_80800370_chjollyroger(Actor *actor, s32 msg, s32 arg)
{
    s32 dialog_id;
    void *expr;

    switch (msg) {
        case 0xB:
            switch (arg) {
                case 1:
                    func_800F7F98(character_getActiveIndex(), 0);
                    if (!flag_getValue(0xC2) && !flag_getValue(0x41)) {
                        func_80800E6C_chjollyroger(actor, 3, 1);
                        _subaddiedialog_entrypoint_11(actor->unk0, 0x1002, 0x4E,
                                                      actor->position, 0x55);
                        return 4;
                    }
                    func_80800E30_chjollyroger(actor);
                    func_80102424(actor, 3);
                    return 4;
                case 3:
                    dialog_id = flag_getValue(0xC0) ? 0x1043 : 0x1042;
                    _subaddiedialog_entrypoint_11(actor->unk0, dialog_id, 0xE, actor->position,
                                                  0x55);
                default:
                    return 3;
            }
        case 0x2E:
            func_80800624_chjollyroger(actor, ((s16 *) &arg)[0], ((s16 *) &arg)[1]);
            return 1;
        case 0x52:
            _gcdialogcamera_entrypoint_3((s32 *) D_808012A8_chjollyroger, actor->scale);
            return 1;
        case 0x57:
            return func_80800DD8_chjollyroger(actor, arg & 0xFFFF,
                                              (u32) (arg & 0xFFFF0000) >> 16);
        case 0x95:
            expr = _suexpression_entrypoint_7(actor, 1, 0x55);
            _suexpression_entrypoint_12(expr, 60.0f, 20.0f);
            _suexpression_entrypoint_17(expr, 1000);
            return 1;
        case 0x6E:
            actor->unk64_16 = !arg;
            break;
        default:
            return 0;
    }
    return 1;
}

void func_8080056C_chjollyroger(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, JOLLYROGER_DATA(arg0)->unk0, D_80801430_chjollyroger, D_8080143C_chjollyroger);
}

s32 func_8080059C_chjollyroger(Actor* arg0, subaddiedialog_UnkStruct1* arg1, s32 arg2, s32 arg3)
{
    s32 dialog;

    D_80801456_chjollyroger = arg3;
    dialog = _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_80801448_chjollyroger, (s32)arg1, arg2);
    if (dialog == 0) {
        return 0;
    }
    if (_subaddiedialog_entrypoint_9(arg0, dialog, arg1, arg2) != 3) {
        func_80800E6C_chjollyroger(arg0, 3, 0);
    }
    return 1;
}

void func_80800624_chjollyroger(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 result;

    switch (arg1) {
        case 0x1002:
            if (arg2 > 0) {
                if (inventory_getValue(0x4E) < 2) {
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x1005, 0xE, arg0->position, 0x55);
                    return;
                }
                if (character_includedInTransformMask(character_getActiveIndex(), ALLOW_BANJO | ALLOW_BK)) {
                    func_80800FBC_chjollyroger(arg0, 0xD, 0);
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x1041, 0xE, arg0->position, 0x55);
                    return;
                }
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1225, 0xE, arg0->position, 0x55);
                return;
            }
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1003, 0xE, arg0->position, 0x55);
            return;
        case 0x1041:
            _subaddieitem_entrypoint_2(actor_getAdditionalMem(arg0, 0));
            func_80102424(arg0, flag_getValue(FLAG_0C0_UNK) ? 8 : 7);
            return;
        case 0x1004:
            event_sendToActorsOfType(0x36A, 7, 0);
            func_80800F3C_chjollyroger(arg0, 3, 0x10);
            return;
    }
    if (flag_getValue(FLAG_0C0_UNK)) {
        switch (_subaddiedialog_entrypoint_9(arg0, arg1, D_80801238_chjollyroger, 7)) {
            case 1:
                if (!collectable_isSpawned(JRL_MERRY_MAGGIE_MALPASS, TYPE_1_JIGGY)) {
                    func_800F7F98(character_getActiveIndex(), 1);
                    func_80800F3C_chjollyroger(arg0, 1, 0x20);
                    collectable_spawnItem(JRL_MERRY_MAGGIE_MALPASS, TYPE_1_JIGGY, NULL, 1, NULL);
                    return;
                }
            case 2:
                if (!flag_getValue(FLAG_0C2_PHYSICAL_JRL_JollysRoomRented) && !flag_getValue(FLAG_041_UNK)) {
                    _subaddiedialog_entrypoint_11(arg0->unk0, 0x1002, 0x4E, arg0->position, 0x55);
                    return;
                }
                func_800C01A8(0x64, 0);
                func_800C0850();
        }
        func_80800E30_chjollyroger(arg0);
        func_80102424(arg0, 3);
    } else {
        result = _subaddiedialog_entrypoint_9(arg0, arg1, D_80801200_chjollyroger, 7);
        if (result == 1 || result == 2) {
            if (!flag_getValue(FLAG_0C2_PHYSICAL_JRL_JollysRoomRented) && !flag_getValue(FLAG_041_UNK)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1002, 0x4E, arg0->position, 0x55);
                return;
            }
            func_800C01A8(0x64, 0);
            func_800C0850();
        }
        func_80800E30_chjollyroger(arg0);
        func_80102424(arg0, 1);
    }
}

void func_80800930_chjollyroger(Actor* arg0)
{
    f32 pos[3];

    _sudeflect_entrypoint_1(arg0->position, 230.0f, 0.0f, 100.0f, 0xA);
    _suexpression_entrypoint_10((u32*)_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
    switch (arg0->unk70_10) {
        case 1:
            if (character_includedInTransformMask(character_getActiveIndex(), ALLOW_BANJO | ALLOW_BK) && func_8010CA74(arg0->position, 1200)) {
                func_80102424(arg0, 2);
                func_80800F3C_chjollyroger(arg0, 1, 0x220);
                ml_vec3f_copy(pos, arg0->position);
                ml_translateAngleDist(pos, arg0->rotation[1] + 20.0f, 250.0f);
                func_8008F8B0();
                func_8008F8D8(1);
                func_8008F904(func_8010D5DC, (s32)arg0->unk0);
                func_8008F990((s32)pos, 250.0f);
            }
            break;
        case 2:
            if (arg0->unk64_20) {
                func_80800CC4_chjollyroger(arg0);
            }
            break;
        case 4:
            func_80105230(arg0, NULL);
            func_80105854(arg0);
            if (func_80105A5C(arg0)) {
                flag_setValueTrue(FLAG_0C0_UNK);
                flag_setValueFalse(FLAG_0C3_FTT_JRL_JOLLY);
                func_80800E30_chjollyroger(arg0);
            }
            break;
        case 5:
            _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_80801458_chjollyroger, (s32)D_80801270_chjollyroger, 7);
            break;
    }
}

void func_80800AEC_chjollyroger(Actor* arg0)
{
    s32 sp1C;

    sp1C = flag_getValue(FLAG_0C0_UNK) || _glcutDll_entrypoint_20();
    switch (map_getCurrent()) {
        case MAP_ED_JRL_JOLLYS:
            if (!sp1C) {
                actor_mark_delete(arg0);
                break;
            }
            func_80102424(arg0, _glcutDll_entrypoint_20() ? 7 : 5);
            break;
        case MAP_F8_JRL_INSIDE_BIG_FISH:
            if (sp1C) {
                actor_mark_delete(arg0);
            }
            break;
    }
}

s32 func_80800BA0_chjollyroger(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 expression;
    s16* temp = (s16*)&arg2;

    switch (arg1) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800D28_chjollyroger(arg0, temp[0], temp[1]);
            break;
        case 0x32:
            arg0->unk64_20 = TRUE;
            func_800F8300(character_getActiveIndex(), 1, arg0->position);
            break;
        case 0x57:
            return func_80800DD8_chjollyroger(arg0, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 0x10);
        case 0x52:
            _gcdialogcamera_entrypoint_3(D_808012B8_chjollyroger, arg0->scale);
            break;
        case EVENT_95_ACTOR_SPAWNED:
            expression = _suexpression_entrypoint_7(arg0, 1, 0x56);
            _suexpression_entrypoint_12((void*)expression, 60.0f, 20.0f);
            _suexpression_entrypoint_17(expression, 1000);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80800CC4_chjollyroger(Actor* arg0)
{
    _subaddiedialog_entrypoint_11(arg0->unk0, character_includedInTransformMask(character_getActiveIndex(), ALLOW_BANJO) ? 0x1054 : 0xFFB, 6, arg0->position, 0x56);
    func_80102424(arg0, 3);
}

void func_80800D28_chjollyroger(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0xFFB || arg1 == 0x1054) {
        func_80102424(arg0, 4);
        func_80105A9C(arg0, 350.0f);
        func_80105BAC(arg0);
        func_800F82D4(character_getActiveIndex(), 0);
        func_80800F3C_chjollyroger(arg0, 4, 0x30);
        return;
    }
    func_80102424(arg0, 5);
}

void func_80800DB8_chjollyroger(Actor* arg0)
{
    _suexpression_entrypoint_8(arg0, 1);
}
s32 func_80800DD8_chjollyroger(Actor* arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_entrypoint_0(arg1, arg2) != 0) {
        if (JOLLYROGER_DATA(arg0)->unk10 != 2) {
            func_80800E6C_chjollyroger(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_80800E30_chjollyroger(Actor* arg0)
{
    if (JOLLYROGER_DATA(arg0)->unk10 != 0) {
        _capod_entrypoint_3(0);
        JOLLYROGER_DATA(arg0)->unk10 = 0;
    }
}

void func_80800E6C_chjollyroger(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (JOLLYROGER_DATA(arg0)->unk10) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x10, 0);
        case 1:
        case 3:
            _capod_entrypoint_8(1);
            JOLLYROGER_DATA(arg0)->unk10 = 2;
            _gcdialogcamera_entrypoint_3((arg0->unk6C_9 == 0x360) ? D_808012A8_chjollyroger : D_808012B8_chjollyroger, arg0->scale);
            _gcdialogcamera_entrypoint_4(arg0->position);
            _gcdialogcamera_entrypoint_5(arg0->rotation);
            _gcdialogcamera_entrypoint_8();
        case 2:
            _capod_entrypoint_7(arg1, arg2);
            return;
    }
}

void func_80800F3C_chjollyroger(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (JOLLYROGER_DATA(arg0)->unk10) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x10, arg2);
        case 2:
        case 3:
            JOLLYROGER_DATA(arg0)->unk10 = 1;
        case 1:
            _capod_entrypoint_6(arg0->unk0, arg1, arg2);
            return;
    }
}

void func_80800FBC_chjollyroger(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (JOLLYROGER_DATA(arg0)->unk10) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x10, arg2);
        case 1:
        case 2:
            JOLLYROGER_DATA(arg0)->unk10 = 1;
        case 3:
            _capod_entrypoint_20(arg0->unk0, arg1, arg2);
            return;
    }
}

void func_8080103C_chjollyroger(Actor* arg0)
{
    if (_chdoormake_entrypoint_0(arg0, -120.0f, 0x8000, FLAG_0C2_PHYSICAL_JRL_JollysRoomRented)) {
        _chdoormake_entrypoint_8(arg0, 1);
        _chdoormake_entrypoint_5(arg0, 3.5f);
    }
    func_8010A800(arg0, 0);
    func_8010A63C(arg0);
}

s32 func_808010A0_chjollyroger(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 pos[3];
    Actor* actor;

    switch (arg1) {
        case 0x90:
            func_80801194_chjollyroger(arg0);
            break;
        case 0x40:
            actor = _subaddiefind_entrypoint_2(0x360, NULL);
            ml_vec3f_copy(pos, arg0->position);
            ml_translateAngleDist(pos, arg0->rotation[1] - 90.0f, 100.0f);
            pos[1] += 25.0f;
            _chexploder_entrypoint_3(arg0, pos, 0x28);
            _subaddiedialog_entrypoint_11(actor->unk0, 0x1044, 0x4C, actor->position, 0x55);
            func_80102424(actor, 2);
            break;
        default:
            return _chdoor_entrypoint_1(arg0, arg1, arg2);
    }
    return 1;
}

void func_80801194_chjollyroger(Actor* arg0)
{
    _chexploder_entrypoint_12(func_80106790(func_80101080()), 0x3C);
    flag_setValueTrue(FLAG_041_UNK);
}
