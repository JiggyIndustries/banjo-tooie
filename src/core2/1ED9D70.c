#include "core2/1ED9D70.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ void* unk8;
} Unk801243A0;

typedef struct {
    /* 0x00 */ u8 pad0[0x16];
    /* 0x16 */ u16 unk16_1 : 15;
    /* 0x16 */ u16 unk16_0 : 1;
} Unk800B2400;

typedef struct {
    /* 0x00 */ Unk800B2400* unk0[2];
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ u8 unkA;
} Unk80100D24;

typedef struct {
    /* 0x00 */ GlPackVtx* unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9[3];
} Unk801007B8;

typedef struct {
    /* 0x00 */ FreeList* unk0;
    /* 0x04 */ FreeList* unk4;
    /* 0x08 */ s32 unk8;
} Unk80135A60;

extern Unk80135A60 D_80135A60;

Unk801243A0 D_801243A0[5] = {{3, 0, 0, NULL}, {4, 0, 0, NULL}, {12, 0, 0, NULL}, {12, 0, 0, NULL}, {6, 0, 0, NULL}};

void* func_80100480(s32 arg0, s32 arg1)
{
    Unk801243A0* entry = &D_801243A0[arg0];

    if (entry->unk8 == NULL) {
        entry->unk2 = arg1;
        entry->unk8 = heap_alloc(entry->unk0 * entry->unk2);
    } else if (entry->unk2 < arg1) {
        entry->unk2 = arg1;
        entry->unk8 = heap_realloc(entry->unk8, entry->unk0 * entry->unk2);
    }
    entry->unk4 = func_8001211C();
    return entry->unk8;
}

void func_8010052C(void) {
}

void func_80100534(void)
{
    s32 time;
    s32 i;

    time = func_8001211C();
    for (i = 0; i < ARRLEN(D_801243A0); i++) {
        if (D_801243A0[i].unk8 != NULL && time - D_801243A0[i].unk4 >= 0x1F) {
            heap_free(D_801243A0[i].unk8);
            D_801243A0[i].unk8 = NULL;
            D_801243A0[i].unk2 = 0;
            D_801243A0[i].unk4 = 0;
        }
    }
}

void func_801005B8(void)
{
    s32 i;

    for (i = 0; i < ARRLEN(D_801243A0); i++) {
        if (D_801243A0[i].unk8 != NULL) {
            D_801243A0[i].unk8 = defrag(D_801243A0[i].unk8);
        }
    }
}

void func_80100610(void)
{
    s32 i;

    for (i = 0; i < ARRLEN(D_801243A0); i++) {
        if (D_801243A0[i].unk8 != NULL) {
            heap_free(D_801243A0[i].unk8);
            D_801243A0[i].unk8 = NULL;
            D_801243A0[i].unk2 = 0;
            D_801243A0[i].unk4 = 0;
        }
    }
}

void func_80100670()
{
    func_80100610();
}

Unk80100D24* func_80100690(s32* index)
{
    if (D_80135A60.unk0 == NULL) {
        D_80135A60.unk0 = freelist_new(sizeof(Unk80100D24), 2);
    }
    return freelist_next(&D_80135A60.unk0, index);
}

Unk801007B8* func_801006E0(s32* index)
{
    if (D_80135A60.unk4 == NULL) {
        D_80135A60.unk4 = freelist_new(sizeof(Unk801007B8), 2);
    }
    return freelist_next(&D_80135A60.unk4, index);
}

int func_8010072C(s32* tint, u8* color)
{
    if (tint != NULL) {
        return tint[0] == color[0] && tint[1] == color[1] && tint[2] == color[2];
    }
    return color[0] == 0xFF && color[1] == 0xFF && color[2] == 0xFF;
}

s32 func_801007B8(void* model, s32 modelId, s32 paletteId, s32* tint)
{
    Unk801007B8* entry;
    u32* palette;
    s32 i;

    if (D_80135A60.unk4 != NULL) {
        for (i = 1; i < freelist_capacity(D_80135A60.unk4); i++) {
            if (freelist_is_element_alive(D_80135A60.unk4, i)) {
                entry = freelist_at(D_80135A60.unk4, i);
                if (modelId == entry->unk4 && paletteId == entry->unk6 && func_8010072C(tint, entry->unk9)) {
                    entry->unk8++;
                    return i;
                }
            }
        }
    }
    entry = func_801006E0(&i);
    if (paletteId != 0) {
        palette = asset_load(paletteId);
    } else {
        palette = NULL;
    }
    entry->unk0 = _glpackvtx_entrypoint_0((void*)func_800B2840(model), palette, tint);
    entry->unk4 = modelId;
    entry->unk6 = paletteId;
    entry->unk8 = 1;
    if (tint != NULL) {
        func_800F2F20(entry->unk9, tint);
    } else {
        func_800F31EC(entry->unk9, 0xFF, 0xFF, 0xFF);
    }
    return i;
}

void func_80100938(s32 index)
{
    Unk801007B8* entry;

    entry = freelist_at(D_80135A60.unk4, index);
    if (--entry->unk8 == 0) {
        _glpackvtx_entrypoint_1(entry->unk0);
        entry->unk0 = NULL;
        entry->unk4 = 0;
        freelist_erase(D_80135A60.unk4, index);
        if (freelist_used_count(D_80135A60.unk4) == 0) {
            freelist_free(D_80135A60.unk4);
            D_80135A60.unk4 = NULL;
        }
    }
}

void func_801009C4(Unk80100D24* arg0, s32 index)
{
    s32 i;

    for (i = 0; i < ARRLEN(arg0->unk0); i++) {
        if (arg0->unk0[i] != NULL) {
            func_800B23E0(arg0->unk0[i]);
        }
    }
    if (arg0->unk8) {
        func_80100938(arg0->unk8);
    }
    arg0->unk9 = 0;
    freelist_erase(D_80135A60.unk0, index);
    if (freelist_used_count(D_80135A60.unk0) == 0) {
        freelist_free(D_80135A60.unk0);
        D_80135A60.unk0 = NULL;
    }
}

s32 func_80100A74(s16 arg0, s32 arg1)
{
    Unk80100D24* entry;

    entry = freelist_at(D_80135A60.unk0, arg0);
    return entry->unk9 ? (s32)entry->unk0[arg1] : 0;
}

s32 func_80100AC4(s16 arg0)
{
    Unk80100D24* entry;
    Unk801007B8* pack;

    entry = freelist_at(D_80135A60.unk0, arg0);
    if (entry->unk8 == 0) {
        return 0;
    }
    pack = freelist_at(D_80135A60.unk4, entry->unk8);
    return pack->unk8 ? (s32)pack->unk0 : 0;
}

void func_80100B3C(void)
{
    D_80135A60.unk8 = 0x3667;
}

void func_80100B4C(void)
{
    s32 i;

    func_80100C74();
    func_80100C74();
    for (i = 1; D_80135A60.unk0 != NULL && i < freelist_capacity(D_80135A60.unk0); i++) {
        if (freelist_is_element_alive(D_80135A60.unk0, i)) {
            func_801009C4(freelist_at(D_80135A60.unk0, i), i);
        }
    }
    if (D_80135A60.unk0 != NULL) {
        freelist_free(D_80135A60.unk0);
        D_80135A60.unk0 = NULL;
    }
    if (D_80135A60.unk4 != NULL) {
        for (i = 1; i < freelist_capacity(D_80135A60.unk4); i++) {
            if (freelist_is_element_alive(D_80135A60.unk4, i)) {
                _glpackvtx_entrypoint_1(((Unk801007B8*)freelist_at(D_80135A60.unk4, i))->unk0);
            }
        }
        freelist_free(D_80135A60.unk4);
        D_80135A60.unk4 = NULL;
    }
}

void func_80100C74(void)
{
    s32 i;
    Unk80100D24* entry;

    for (i = 1; D_80135A60.unk0 != NULL && i < freelist_capacity(D_80135A60.unk0); i++) {
        if (freelist_is_element_alive(D_80135A60.unk0, i)) {
            entry = freelist_at(D_80135A60.unk0, i);
            if (entry->unkA != 0 && --entry->unkA == 0) {
                func_801009C4(entry, i);
            }
        }
    }
}

s16 func_80100D24(void* model, s32 modelId, s32 count, s32 arg3, s32 paletteId, s32* tint)
{
    Unk80100D24* entry;
    s32 index;
    void* vtxList;
    s32 i;

    entry = func_80100690(&index);
    vtxList = (void*)func_800B2840(model);
    for (i = 0; i < ARRLEN(entry->unk0); i++) {
        if (i < count) {
            entry->unk0[i] = func_800B2400(vtxList, 0);
            entry->unk0[i]->unk16_0 = TRUE;
        } else {
            entry->unk0[i] = NULL;
        }
    }
    if (arg3) {
        entry->unk8 = func_801007B8(model, modelId, paletteId, tint);
    } else {
        entry->unk8 = 0;
    }
    entry->unk9 = 1;
    entry->unkA = 0;
    return index;
}

void func_80100E18(s16 arg0)
{
    ((Unk80100D24*)freelist_at(D_80135A60.unk0, arg0))->unkA = 2;
}

void func_80100E54(void)
{
    s32 i;
    Unk801007B8* entry;

    if (D_80135A60.unk0 != NULL) {
        D_80135A60.unk0 = freelist_defrag(D_80135A60.unk0);
    }
    if (D_80135A60.unk4 != NULL) {
        for (i = 1; i < freelist_capacity(D_80135A60.unk4); i++) {
            if (freelist_is_element_alive(D_80135A60.unk4, i)) {
                entry = freelist_at(D_80135A60.unk4, i);
                entry->unk0 = defrag(entry->unk0);
            }
        }
        D_80135A60.unk4 = freelist_defrag(D_80135A60.unk4);
    }
}

void func_80100F0C(s16 arg0, void* palette)
{
    Unk80100D24* entry;
    Unk801007B8* pack;
    void* model;
    s32 modelId;
    s32 index;

    entry = freelist_at(D_80135A60.unk0, arg0);
    if (entry->unk8 != 0) {
        pack = freelist_at(D_80135A60.unk4, entry->unk8);
        if (pack->unk8 != 0) {
            modelId = pack->unk4;
            if (pack->unk6 < 0x3666) {
                func_80100938(entry->unk8);
                pack = func_801006E0(&index);
                entry->unk8 = index;
            } else {
                _glpackvtx_entrypoint_1(pack->unk0);
            }
            model = asset_load(modelId);
            pack->unk0 = _glpackvtx_entrypoint_0((void*)func_800B2840(model), palette, NULL);
            pack->unk4 = modelId;
            pack->unk6 = D_80135A60.unk8;
            D_80135A60.unk8++;
            pack->unk8 = 1;
        }
    }
}
