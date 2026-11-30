#include "core2/fx/weather.h"
#include "core2/fx/weather_snow.h"

void *D_801282B0[2];

extern Struct_80127128 D_80127128;

void func_800B7BB0(void) {
    if (D_801282B0[0] != 0) {
        _fxleaves_entrypoint_1(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_entrypoint_1(D_801282B0[1]);
    }
    if (D_80127128.unk0 != NULL) {
        func_800B956C();
    }
}

FxLeaves *func_800B7C10(void)
{
    if (D_801282B0[0] == 0) {
        D_801282B0[0] = _fxleaves_entrypoint_4(0x32);
    }
    return D_801282B0[0];
}

FxRain *func_800B7C54(void) {
    if (D_801282B0[1] == 0) {
        D_801282B0[1] = _fxrain_entrypoint_5(0x1E);
    }
    return D_801282B0[1];
}

FxRain *func_800B7C98(void)
{
    return D_801282B0[1];
}

void func_800B7CA4(void)
{
    func_800B9038();
}

void func_800B7CC4(void) {
    if (D_801282B0[0] != 0) {
        _fxleaves_entrypoint_3(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_entrypoint_4(D_801282B0[1]);
    }
    func_800B8FEC();
}

void func_800B7D14(void) {
    D_801282B0[0] = 0;
    D_801282B0[1] = 0;
}

void func_800B7D28(void) {
    if (D_801282B0[0] != 0) {
        _fxleaves_entrypoint_5(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_entrypoint_7(D_801282B0[1]);
    }
    func_800B90C8();
}

void func_800B7D78(void) {
    if (D_801282B0[0] != 0) {
        _fxleaves_entrypoint_6(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_entrypoint_8(D_801282B0[1]);
    }
    func_800B90E8();
}

void func_800B7DC8(void) {
    if (D_801282B0[0] != 0) {
        _fxleaves_entrypoint_0(D_801282B0[0]);
        _fxleaves_entrypoint_6(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_entrypoint_0(D_801282B0[1]);
        _fxrain_entrypoint_8(D_801282B0[1]);
    }
    func_800B8FE0();
    func_800B90E8();
}

void func_800B7E38(void)
{
    if (D_801282B0[0] != 0) {
        _fxleaves_entrypoint_7(D_801282B0[0]);
    }
    if (D_801282B0[1] != 0) {
        _fxrain_entrypoint_9(D_801282B0[1]);
    }
    if (D_80127128.unk0 != NULL) {
        func_800B9170();
    }
}
