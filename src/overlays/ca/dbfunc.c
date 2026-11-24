#include "ca/dbfunc.h"

f32* func_80800000_cadbfunc(void)
{
    switch (func_800A587C()) {
        case 3:
            return (f32*)func_800A586C();
        case 1:
            return (f32*)func_800A586C();
        case 2:
            return (f32*)func_800A586C();
        case 5:
            return (f32*)func_800A586C();
        case 6:
            return (f32*)func_800A586C();
        case 8:
            return (f32*)func_800A586C();
    }
    return NULL;
}

s32 cadbfunc_entrypoint_0(f32 arg0[3])
{
    f32* ptr = func_80800000_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    ml_vec3f_copy(arg0, ptr);
    return TRUE;
}

s32 cadbfunc_entrypoint_1(f32 arg0[3])
{
    f32* ptr = func_80800000_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    ml_vec3f_copy(ptr, arg0);
    return TRUE;
}

f32* func_80800120_cadbfunc(void)
{
    switch (func_800A587C()) {
        case 2:
            return (f32*)(func_800A586C() + 0xC);
        case 5:
            return (f32*)(func_800A586C() + 0xC);
        case 6:
            return (f32*)(func_800A586C() + 0xC);
        case 8:
            return (f32*)(func_800A586C() + 0xC);
    }
    return NULL;
}

s32 cadbfunc_entrypoint_2(f32 arg0[3])
{
    f32* ptr = func_80800120_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    ml_vec3f_copy(arg0, ptr);
    return TRUE;
}

s32 cadbfunc_entrypoint_3(f32 arg0[3])
{
    f32* ptr = func_80800120_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    ml_vec3f_copy(ptr, arg0);
    return TRUE;
}

f32* func_80800224_cadbfunc(void)
{
    switch (func_800A587C()) {
        case 1:
            return (f32*)(func_800A586C() + 0x1C);
        case 3:
            return (f32*)(func_800A586C() + 0x24);
    }
    return NULL;
}

s32 cadbfunc_entrypoint_4(f32 arg0[3])
{
    f32* ptr = func_80800224_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    ml_vec3f_copy(arg0, ptr);
    return TRUE;
}

s32 cadbfunc_entrypoint_5(f32 arg0[3])
{
    f32* ptr = func_80800224_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    ml_vec3f_copy(ptr, arg0);
    return TRUE;
}

f32* func_808002F8_cadbfunc(void)
{
    switch (func_800A587C()) {
        case 1:
            return (f32*)(func_800A586C() + 0xC);
        case 3:
            return (f32*)(func_800A586C() + 0xC);
    }
    return NULL;
}

s32 cadbfunc_entrypoint_6(f32* arg0, f32* arg1)
{
    f32* ptr = func_808002F8_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *arg0 = ptr[0];
    *arg1 = ptr[1];
    return TRUE;
}

s32 cadbfunc_entrypoint_7(f32 arg0, f32 arg1)
{
    f32* ptr = func_808002F8_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    ptr[0] = arg0;
    ptr[1] = arg1;
    return TRUE;
}

f32* func_808003EC_cadbfunc(void)
{
    switch (func_800A587C()) {
        case 1:
            return (f32*)(func_800A586C() + 0x14);
        case 3:
            return (f32*)(func_800A586C() + 0x14);
    }
    return NULL;
}

s32 cadbfunc_entrypoint_8(f32* arg0, f32* arg1)
{
    f32* ptr = func_808003EC_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *arg0 = ptr[0];
    *arg1 = ptr[1];
    return TRUE;
}

s32 cadbfunc_entrypoint_9(f32 arg0, f32 arg1)
{
    f32* ptr = func_808003EC_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    ptr[0] = arg0;
    ptr[1] = arg1;
    return TRUE;
}

f32* func_808004E0_cadbfunc(void)
{
    switch (func_800A587C()) {
        case 5:
            return (f32*)(func_800A586C() + 0x18);
        case 6:
            return (f32*)(func_800A586C() + 0x1C);
    }
    return NULL;
}

s32 cadbfunc_entrypoint_10(f32* arg0)
{
    f32* ptr = func_808004E0_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *arg0 = *ptr;
    return TRUE;
}

s32 cadbfunc_entrypoint_11(f32 arg0)
{
    f32* ptr = func_808004E0_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *ptr = arg0;
    return TRUE;
}

f32* func_808005B8_cadbfunc(void)
{
    switch (func_800A587C()) {
        case 5:
            return (f32*)(func_800A586C() + 0x1C);
        case 6:
            return (f32*)(func_800A586C() + 0x20);
        case 8:
            return (f32*)(func_800A586C() + 0x1C);
    }
    return NULL;
}

s32 cadbfunc_entrypoint_12(f32* arg0)
{
    f32* ptr = func_808005B8_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *arg0 = *ptr;
    return TRUE;
}

s32 cadbfunc_entrypoint_13(f32 arg0)
{
    f32* ptr = func_808005B8_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *ptr = arg0;
    return TRUE;
}

f32* func_808006A8_cadbfunc(void)
{
    switch (func_800A587C()) {
        case 5:
            return (f32*)(func_800A586C() + 0x20);
        case 6:
            return (f32*)(func_800A586C() + 0x24);
        case 8:
            return (f32*)(func_800A586C() + 0x20);
    }
    return NULL;
}

s32 cadbfunc_entrypoint_14(f32* arg0)
{
    f32* ptr = func_808006A8_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *arg0 = *ptr;
    return TRUE;
}

s32 cadbfunc_entrypoint_15(f32 arg0)
{
    f32* ptr = func_808006A8_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *ptr = arg0;
    return TRUE;
}

s16* func_80800798_cadbfunc(void)
{
    switch (func_800A587C()) {
        case 5:
            return (s16*)(func_800A586C() + 0x28);
        case 6:
            return (s16*)(func_800A586C() + 0x30);
        case 8:
            return (s16*)(func_800A586C() + 0x2C);
    }
    return NULL;
}

s32 cadbfunc_entrypoint_16(s16* arg0)
{
    s16* ptr = func_80800798_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *arg0 = *ptr;
    return TRUE;
}

s32 cadbfunc_entrypoint_17(s16 arg0)
{
    s16* ptr = func_80800798_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *ptr = arg0;
    return TRUE;
}

f32* func_80800888_cadbfunc(void)
{
    switch (func_800A587C()) {
        case 3:
            return (f32*)(func_800A586C() + 0x1C);
        case 6:
            return (f32*)(func_800A586C() + 0x18);
    }
    return NULL;
}

s32 cadbfunc_entrypoint_18(f32* arg0)
{
    f32* ptr = func_80800888_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *arg0 = *ptr;
    return TRUE;
}

s32 cadbfunc_entrypoint_19(f32 arg0)
{
    f32* ptr = func_80800888_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *ptr = arg0;
    return TRUE;
}

f32* func_80800960_cadbfunc(void)
{
    switch (func_800A587C()) {
        case 3:
            return (f32*)(func_800A586C() + 0x20);
    }
    return NULL;
}

s32 cadbfunc_entrypoint_20(f32* arg0)
{
    f32* ptr = func_80800960_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *arg0 = *ptr;
    return TRUE;
}

s32 cadbfunc_entrypoint_21(f32 arg0)
{
    f32* ptr = func_80800960_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *ptr = arg0;
    return TRUE;
}

s32* func_80800A1C_cadbfunc(void)
{
    switch (func_800A587C()) {
        case 4:
            return (s32*)func_800A586C();
    }
    return NULL;
}

s32 cadbfunc_entrypoint_22(s32* arg0)
{
    s32* ptr = func_80800A1C_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *arg0 = *ptr;
    return TRUE;
}

s32 cadbfunc_entrypoint_23(s32 arg0)
{
    s32* ptr = func_80800A1C_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *ptr = arg0;
    return TRUE;
}

s32* func_80800AD8_cadbfunc(void)
{
    switch (func_800A587C()) {
        case 4:
            return (s32*)(func_800A586C() + 0x8);
        case 6:
            return (s32*)(func_800A586C() + 0x2C);
        case 7:
            return (s32*)func_800A586C();
        case 8:
            return (s32*)(func_800A586C() + 0x28);
    }
    return NULL;
}

s32 cadbfunc_entrypoint_24(s32* arg0)
{
    s32* ptr = func_80800AD8_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *arg0 = *ptr;
    return TRUE;
}

s32 cadbfunc_entrypoint_25(s32 arg0)
{
    s32* ptr = func_80800AD8_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *ptr = arg0;
    return TRUE;
}

s32* func_80800BE0_cadbfunc(void)
{
    switch (func_800A587C()) {
        case 4:
            return (s32*)(func_800A586C() + 0xC);
    }
    return NULL;
}

s32 cadbfunc_entrypoint_26(s32* arg0)
{
    s32* ptr = func_80800BE0_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *arg0 = *ptr;
    return TRUE;
}

s32 cadbfunc_entrypoint_27(s32 arg0)
{
    s32* ptr = func_80800BE0_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *ptr = arg0;
    return TRUE;
}

s32* func_80800C9C_cadbfunc(void)
{
    switch (func_800A587C()) {
        case 4:
            return (s32*)(func_800A586C() + 0x4);
        case 3:
            return (s32*)(func_800A586C() + 0x30);
        case 1:
            return (s32*)(func_800A586C() + 0x28);
        case 5:
            return (s32*)(func_800A586C() + 0x24);
        case 6:
            return (s32*)(func_800A586C() + 0x28);
        case 8:
            return (s32*)(func_800A586C() + 0x24);
    }
    return NULL;
}

s32 cadbfunc_entrypoint_28(s32 flag, s32 set)
{
    s32* ptr = func_80800C9C_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    if (set) {
        *ptr |= flag;
    } else {
        *ptr &= ~flag;
    }
    return TRUE;
}

s32 cadbfunc_entrypoint_29(s32 flag, s32* arg1)
{
    s32* ptr = func_80800C9C_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    if (*ptr & flag) {
        *arg1 = TRUE;
    } else {
        *arg1 = FALSE;
    }
    return TRUE;
}

s32 cadbfunc_entrypoint_30(s32* arg0)
{
    s32* ptr = func_80800C9C_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *arg0 = *ptr;
    return TRUE;
}

s32 cadbfunc_entrypoint_31(s32 arg0)
{
    s32* ptr = func_80800C9C_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *ptr = arg0;
    return TRUE;
}

f32* func_80800E80_cadbfunc(void)
{
    switch (func_800A587C()) {
        case 4:
            return (f32*)(func_800A586C() + 0x10);
    }
    return NULL;
}

s32 cadbfunc_entrypoint_32(f32* arg0)
{
    f32* ptr = func_80800E80_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *arg0 = *ptr;
    return TRUE;
}

s32 cadbfunc_entrypoint_33(f32 arg0)
{
    f32* ptr = func_80800E80_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *ptr = arg0;
    return TRUE;
}

s32* func_80800F3C_cadbfunc(void)
{
    switch (func_800A587C()) {
        case 4:
            return (s32*)(func_800A586C() + 0x14);
    }
    return NULL;
}

s32 cadbfunc_entrypoint_34(s32* arg0)
{
    s32* ptr = func_80800F3C_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *arg0 = *ptr;
    return TRUE;
}

s32 cadbfunc_entrypoint_35(s32 arg0)
{
    s32* ptr = func_80800F3C_cadbfunc();

    if (ptr == NULL) {
        return FALSE;
    }
    *ptr = arg0;
    return TRUE;
}
