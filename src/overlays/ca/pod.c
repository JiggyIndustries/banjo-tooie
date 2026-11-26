#include "ca/pod.h"

s32 capod_entrypoint_0(s32 arg0, s32 arg1, Unk80132ED0* arg2)
{
    NcPod *pod;

    pod = func_80110024(func_8008FFE8());
    if (pod != NULL) {
        return _ncpod_entrypoint_6(func_8008FFE8(), pod, arg0, arg1, arg2);
    }
    return -1;
}

void capod_entrypoint_1(f32* arg0, f32* arg1)
{
    NcPod *pod;

    pod = func_80110024(func_8008FFE8());
    if (pod != NULL) {
        _ncpod_entrypoint_8(pod, arg0, arg1);
    }
}

s32 capod_entrypoint_2(Unk80132ED0* arg0, u32 arg1, s32 arg2)
{
    Unk8010FB34 *id;

    id = func_8008FFE8();
    if (id != NULL) {
        return _ncpod_entrypoint_16(id, arg0, arg1, arg2);
    }
    return 0;
}

s32 capod_entrypoint_3(u32 arg0)
{
    Unk8010FB34 *id;

    id = func_8008FFE8();
    if (id != NULL) {
        return _ncpod_entrypoint_17(id, arg0);
    }
    return 0;
}

s32 capod_entrypoint_4(void)
{
    Unk8010FB34 *id;

    id = func_8008FFE8();
    if (id != NULL) {
        return _ncpod_entrypoint_18(id);
    }
    return -1;
}

void capod_entrypoint_5(s32 arg0)
{
    NcPod *pod;

    pod = func_80110024(func_8008FFE8());
    if (pod != NULL) {
        _ncpod_entrypoint_19(pod, arg0);
    }
}

s32 capod_entrypoint_6(Unk80132ED0* arg0, s32 arg1, s32 arg2)
{
    Unk8010FB34 *id;

    id = func_8008FFE8();
    if (id != NULL) {
        return _ncpod_entrypoint_20(id, arg0, arg1, arg2);
    }
    return 0;
}

void capod_entrypoint_7(s32 arg0, s32 arg1)
{
    Unk8010FB34 *id;

    id = func_8008FFE8();
    if (id != NULL) {
        _ncpod_entrypoint_21(id, arg0, arg1);
    }
}

void capod_entrypoint_8(s32 arg0)
{
    NcPod *pod;

    pod = func_80110024(func_8008FFE8());
    if (pod != NULL) {
        _ncpod_entrypoint_12(pod, arg0);
    }
}

void capod_entrypoint_9(u32 arg0, f32* arg1)
{
    NcPod *pod;

    pod = func_80110024(func_8008FFE8());
    if (pod != NULL) {
        _ncpod_entrypoint_22(pod, arg0, arg1);
    }
}

void capod_entrypoint_10(u32 arg0, f32* arg1)
{
    NcPod *pod;

    pod = func_80110024(func_8008FFE8());
    if (pod != NULL) {
        _ncpod_entrypoint_23(pod, arg0, arg1);
    }
}

void capod_entrypoint_11(u32 arg0, f32* arg1)
{
    NcPod *pod;

    pod = func_80110024(func_8008FFE8());
    if (pod != NULL) {
        _ncpod_entrypoint_24(pod, arg0, arg1);
    }
}

void capod_entrypoint_12(s32 arg0)
{
    NcPod *pod;

    pod = func_80110024(func_8008FFE8());
    if (pod != NULL) {
        _ncpod_entrypoint_25(pod, arg0);
    }
}

s32 capod_entrypoint_13(Unk80132ED0* arg0, Unk80132ED0* arg1, s32 arg2, u32 arg3)
{
    Unk8010FB34 *id;

    id = func_8008FFE8();
    if (id != NULL) {
        if (_ncpod_entrypoint_26(id, arg0, arg1, arg2, arg3)) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 capod_entrypoint_14(void)
{
    Unk8010FB34 *id;

    id = func_8008FFE8();
    if (id != NULL) {
        return _ncpod_entrypoint_27(id, 0);
    }
    return 0;
}

s32 capod_entrypoint_15(void)
{
    Unk8010FB34 *id;

    id = func_8008FFE8();
    if (id != NULL) {
        return _ncpod_entrypoint_27(id, 1);
    }
    return 0;
}

s32 capod_entrypoint_16(f32 arg0)
{
    Unk8010FB34 *id;

    id = func_8008FFE8();
    if (id != NULL) {
        return _ncpod_entrypoint_28(id, arg0);
    }
    return 0;
}

s32 capod_entrypoint_17(f32 arg0)
{
    Unk8010FB34 *id;

    id = func_8008FFE8();
    if (id != NULL) {
        return _ncpod_entrypoint_29(id, arg0);
    }
    return 0;
}

f32 capod_entrypoint_18(void)
{
    Unk8010FB34 *id;

    id = func_8008FFE8();
    if (id != NULL) {
        return _ncpod_entrypoint_30(id);
    }
    return 0.0f;
}

void capod_entrypoint_19(f32 arg0[3])
{
    Unk8010FB34 *id;

    id = func_8008FFE8();
    if (id != NULL) {
        _ncpod_entrypoint_31(id, arg0);
    }
}

s32 capod_entrypoint_20(Unk80132ED0* arg0, s32 arg1, s32 arg2)
{
    Unk8010FB34 *id;

    id = func_8008FFE8();
    if (id != NULL) {
        return _ncpod_entrypoint_32(id, arg0, arg1, arg2);
    }
    return 0;
}

s32 capod_entrypoint_21(Unk80132ED0* arg0, Unk80132ED0 *arg1, s32 arg2, s32 arg3)
{
    Unk8010FB34 *id;

    id = func_8008FFE8();
    if (id != NULL) {
        if (_ncpod_entrypoint_33(id, arg0, arg1, arg2, arg3)) {
            return TRUE;
        }
    }
    return FALSE;
}

s32 capod_entrypoint_22(void)
{
    Unk8010FB34 *id;

    id = func_8008FFE8();
    if (id != NULL) {
        return _ncpod_entrypoint_27(id, 0);
    }
    return 0;
}
