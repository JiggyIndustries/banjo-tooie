#include "ch/gold/statue.h"

void func_80800528_chgoldstatue(Actor* arg0);
void func_808000B4_chgoldstatue(Actor* arg0, GraphicsBuffers* arg1);
void func_808002C8_chgoldstatue(Actor* arg0);

s32 D_80800890_chgoldstatue[4] = {0x1304CC, 0x167D00, 0x109C4, 0x13880000};
s32 D_808008A0_chgoldstatue[6] = {0x1304A1, 0xD00E1, 0xF30016, 0x2AF80001, 0x9C41388, 0};
s32 D_808008B8_chgoldstatue[6] = {0x130632, 0xD008C, 0xA60016, 0x1F400001, 0x9C41388, 0};
u32 D_808008D0_chgoldstatue[16] = {
    0x0,        0x0,       0x4159999A, 0x1ED0044, 0x4159999A, 0x1ED0044, 0x4159999A, 0x1ED0002,
    0x4159999A, 0x1ED0002, 0x40E00000, 0x1EE0002, 0x40E00000, 0x1EE0002, 0x40E00000, 0x1EE0001};
Vec3f D_80800910_chgoldstatue = {{0.0f, 0.0f, 0.0f}};
Vec3f D_8080091C_chgoldstatue = {{0.0f, 2.5e+02f, 0.0f}};
Vec3f D_80800928_chgoldstatue = {{0.0f, 75.0f, 0.0f}};
Vec3f D_80800934_chgoldstatue = {{0.0f, -2.5e+02f, 0.0f}};
f32 D_80800940_chgoldstatue[5] = {0.43f, 0.56f, 0.77f, 0.9f, -1.0f};
f32 D_80800954_chgoldstatue[5] = {0.5f, 0.66f, 0.84f, 0.97f, -1.0f};
s32 D_80800968_chgoldstatue[5] = {0x1304AD, 0x1661A8, 0xA0099, 0x109C4, 0x13880000};
s32 D_8080097C_chgoldstatue[5] = {0x1304A9, 0x1661A8, 0xA0100, 0x109C4, 0x13880000};
ActorData D_80800990_chgoldstatue = {629, 355, 0x83E, 1, D_808008D0_chgoldstatue, func_80800528_chgoldstatue, func_80105834,
    func_808000B4_chgoldstatue, 0x3E8, 0, 0.0f, 0, 0, {{8, 321}}, NULL, NULL, 0,
    0, func_808002C8_chgoldstatue, func_80107C2C, {{-32768, 1026}}, NULL, 0, 0};

void func_80800000_chgoldstatue(Actor* arg0)
{
    void* fx;

    _sumumbofx_entrypoint_0(arg0, 1, 0x2D, _chmumbopad_entrypoint_0(2));
    fx = actor_getAdditionalMem(arg0, 1);
    _sumumbofx_entrypoint_2(fx);
    _sumumbofx_entrypoint_24(fx, 0.65f);
    if (!flag_getValue(FLAG_57C_MAGIC_SUMMON_GOLDEN_GOLIATH)) {
        _sumumbofx_entrypoint_15(fx, 3.0f);
    } else {
        _sumumbofx_entrypoint_15(fx, 0.25f);
    }
}

void func_80800094_chgoldstatue(Actor* arg0)
{
    _sumumbofx_entrypoint_1(arg0, 1);
}

void func_808000B4_chgoldstatue(Actor* arg0, GraphicsBuffers* arg1)
{
    void* fx;
    s32 alpha;

    fx = actor_getAdditionalMem(arg0, 1);
    func_80101870(arg0, arg1);
    if (fx != NULL) {
        alpha = _sumumbofx_entrypoint_10(fx);
        _sumumbofx_entrypoint_8(fx, arg1);
        func_800DF5D8(0xFF, (s32)(alpha * 0.5f + 128.0f), 0xFF, 0xFF);
    }
}

void func_80800150_chgoldstatue(Actor* arg0, s32 arg1)
{
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10) {
        case 2:
            _subaddieDll_entrypoint_4(arg0, 1);
            func_801032B0(arg0, 0x673, arg0->unk0->unk16);
            if (!flag_getValue(FLAG_57C_MAGIC_SUMMON_GOLDEN_GOLIATH)) {
                _capod_entrypoint_13(arg0->unk0, NULL, 2, 0x20);
            } else {
                _capod_entrypoint_13(arg0->unk0, NULL, 8, 0x20);
            }
            event_sendToActorsOfType(0x2B0, 0xBB, 2);
            func_80800000_chgoldstatue(arg0);
            func_80090734(2, arg0->position);
            break;

        case 3:
            flag_setValue(FLAG_57C_MAGIC_SUMMON_GOLDEN_GOLIATH, TRUE);
            break;

        case 5:
            _capod_entrypoint_14();
            func_80800094_chgoldstatue(arg0);
            func_800F7D38(character_getActiveIndex(), 0x3F, arg0->position, arg0->rotation[1]);
            flag_setValueFalse(FLAG3_9DE_UNK);
            func_8010381C(arg0);
            arg0->unk64_16 = FALSE;
            break;

        case 6:
            if (arg0->unk64_16) {
                func_8010381C(arg0);
                arg0->unk64_16 = FALSE;
            }
            break;

        case 7:
            func_801032B0(arg0, 0x673, arg0->unk0->unk16);
            break;
    }
}

void func_808002C8_chgoldstatue(Actor* arg0)
{
    _subaddieDll_entrypoint_1(arg0);
    if (func_8010D278() == 0xE) {
        func_80800150_chgoldstatue(arg0, 6);
        return;
    }
    flag_setValueFalse(FLAG3_9DE_UNK);
    if (_glcutDll_entrypoint_20()) {
        func_80800150_chgoldstatue(arg0, 7);
    }
}

void func_8080032C_chgoldstatue(Actor* arg0)
{
    Vec3f sp64 = D_80800910_chgoldstatue;
    f32 sp58[3];
    Vec3f sp4C = D_8080091C_chgoldstatue;
    Vec3f sp40 = D_80800928_chgoldstatue;
    Vec3f sp34 = D_80800934_chgoldstatue;
    void* fx;

    fx = actor_getAdditionalMem(arg0, 1);
    if (arg0->unk7C_12) {
        _subaddieskeleton_entrypoint_2(arg0->unk0, 2, sp58);
        _sumumbofx_entrypoint_7(fx, 175.0f, 0, 0x14, sp40.f, sp58, sp64.f);
        _sumumbofx_entrypoint_6(fx, 150.0f, 150.0f, 0x15, 0x23, sp34.f, sp58, sp64.f);
        _sumumbofx_entrypoint_6(fx, 150.0f, 100.0f, 0x24, 0x2D, sp4C.f, sp58, sp64.f);
        _sumumbofx_entrypoint_14(fx);
        if (arg0->unk70_10 == 2 && _sumumbofx_entrypoint_21(fx) == 0.0f && _sumumbofx_entrypoint_5(fx, 2.0f)) {
            _sumumbofx_entrypoint_17(fx, 1.0f);
            if (!flag_getValue(FLAG_57C_MAGIC_SUMMON_GOLDEN_GOLIATH)) {
                func_80800150_chgoldstatue(arg0, 3);
            } else {
                func_80800150_chgoldstatue(arg0, 4);
            }
        }
    }
}

void func_80800528_chgoldstatue(Actor* arg0)
{
    s32 loop = FALSE;
    void* fx;

    if (arg0->unk64_17) {
        return;
    }
    fx = actor_getAdditionalMem(arg0, 1);
    switch (arg0->unk70_10) {
        case 1:
            _sudeflect_entrypoint_1(arg0->position, 240.0f, 0.0f, 100.0f, 0xE);
            if (flag_getValue(FLAG3_9DE_UNK)) {
                func_80800150_chgoldstatue(arg0, 2);
            }
            break;

        case 2:
            func_8080032C_chgoldstatue(arg0);
            break;

        case 3:
            if (func_80101E14(arg0, 0.35f)) {
                _chglowbo_entrypoint_6();
            }
            if (func_80101F24(arg0) < 0.38f) {
                loop = TRUE;
            }
            if (func_80101E14(arg0, 0.38f)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800890_chgoldstatue);
            } else if (func_80101E4C(arg0, D_80800940_chgoldstatue)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808008A0_chgoldstatue);
            } else if (func_80101E4C(arg0, D_80800954_chgoldstatue)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808008B8_chgoldstatue);
            }
            if (func_80101E14(arg0, 0.39f)) {
                flag_setValueTrue(FLAG3_9DF_UNK);
                _sumumbofx_entrypoint_16(fx, 3.0f);
            }
            func_8080032C_chgoldstatue(arg0);
            if (func_80101DDC(arg0)) {
                func_80800150_chgoldstatue(arg0, 5);
            }
            break;

        case 4:
            func_8080032C_chgoldstatue(arg0);
            if (func_80101F24(arg0) < 0.38f) {
                loop = TRUE;
            }
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800890_chgoldstatue, 0.38f);
            if (func_80101E14(arg0, 0.34f)) {
                _sumumbofx_entrypoint_16(fx, 0.25f);
                flag_setValueTrue(FLAG3_9DF_UNK);
            } else if (func_80101E14(arg0, 0.39f)) {
                func_80800150_chgoldstatue(arg0, 5);
            }
            break;

        case 5:
            if (!func_8010C500(arg0)) {
                func_80800150_chgoldstatue(arg0, 6);
            }
            break;

        case 6:
            if (func_8010C500(arg0)) {
                func_800F7B9C(character_getActiveIndex(), 0x82);
            }
            break;
    }
    if (loop) {
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800968_chgoldstatue);
        arg0->unk6C_0 = _subaddieaudioloop_entrypoint_7((u8)arg0->unk6C_0, arg0->position, 1, D_8080097C_chgoldstatue, arg0->unk70_0);
    }
}

ActorData* chgoldstatue_entrypoint_0()
{
    return &D_80800990_chgoldstatue;
}
