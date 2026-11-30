#include "core2/sfxchannel.h"

Unk80136F90 D_80136F90[13][2];

u8 D_80124730[13] = {1, 1, 2, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1};

void func_8010D790(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 13; i++) {
        for (j = 0; j < D_80124730[i]; j++) {
            D_80136F90[i][j].id = 0;
            D_80136F90[i][j].time = -1;
        }
    }
}

void func_8010D7EC(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 13; i++) {
        for (j = 0; j < D_80124730[i]; j++) {
            if (D_80136F90[i][j].id != 0 && !func_800C3D78(D_80136F90[i][j].id)) {
                func_8010DA30(&D_80136F90[i][j]);
            }
        }
    }
}

void func_8010D89C(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 13; i++) {
        for (j = 0; j < D_80124730[i]; j++) {
            func_8010DA30(&D_80136F90[i][j]);
        }
    }
}

s32 func_8010D930(s32 arg0, s32 arg1, f32* arg2, s16* arg3) {
    Unk80136F90* slot;

    slot = func_8010DA70(arg0);
    if (slot->id == 0) {
        slot->id = sfxsource_createSfxsourceAndReturnIndex();
    } else {
        func_800C2E40(slot->id);
    }
    if (arg2 != NULL) {
        sfxsource_set_fade_distances(slot->id, 200.0f, 3000.0f);
    }
    sfxSource_setunk43_7ByIndex(slot->id, 3);
    if (arg1 >= 0) {
        if (arg1 != 0) {
            func_800C3418(slot->id, 1);
            func_800C32C4(slot->id, 0x40);
        } else {
            func_800C3418(slot->id, 2);
        }
    } else {
        func_800C3418(slot->id, 0);
    }
    sfxsource_runCommandList(slot->id, arg2, arg3);
    func_800C3B8C(slot->id, 0);
    func_800C3BDC(slot->id);
    slot->time = globalTimer_getTime();
    return TRUE;
}

void func_8010DA30(Unk80136F90* arg0) {
    if (arg0->id != 0) {
        sfxsource_freeSfxsourceByIndex(arg0->id);
        arg0->id = 0;
    }
    arg0->time = -1;
}

Unk80136F90* func_8010DA70(s32 arg0) {
    Unk80136F90* oldest;
    s32 i;

    oldest = &D_80136F90[arg0][0];
    for (i = 1; i < D_80124730[arg0]; i++) {
        if (D_80136F90[arg0][i].time < oldest->time) {
            oldest = &D_80136F90[arg0][i];
        }
    }
    return oldest;
}
