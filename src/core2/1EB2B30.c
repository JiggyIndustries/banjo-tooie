#include "core2/1EB2B30.h"

void func_800D9240(s32 arg0) {
    s32 pad;
    s32 temp_v0;

    bs_multiCharErase(arg0);
    temp_v0 = func_800F89BC();
    _glcutDll_entrypoint_10(transform_multiCharGetMap(temp_v0));
    func_800F9070(temp_v0, 1);
    _glcutDll_entrypoint_12(1);
}

void func_800D9290(void) {
    s32 i;

    for (i = 0; i < character_getMaxCharacters(); i++) {
        if (character_existsAtIndex(i)) {
            bs_multiCharCreate(i);
        }
    }
}

void func_800D92EC(void) {
}

void func_800D92F4(void) {
    u32 temp_v0;

    temp_v0 = func_800F8AA4();
    if (func_800F8DA8(temp_v0)) {
        bs_multiCharErase(temp_v0);
    }
}

void func_800D9330(u32 arg0) {
    s32 i;

    for (i = 0; i < character_getMaxCharacters(); i++) {
        if (character_existsAtIndex(i)) {
            func_800F78C8(i, arg0);
        }
    }
}
