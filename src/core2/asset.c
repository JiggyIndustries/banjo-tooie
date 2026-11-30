#include "core2/asset.h"
#include "gl/spline/Dll.h"

unkD_8012B800 D_8012B800[136];
s16 D_8012BE60;
s16 D_8012BE62;
s16 D_8012BE64;
u8 D_8012BE66[0x2];
u8 D_8012BE68[0x8];


s16 D_8011B910 = -1;

// Frame-aged asset cache on top of the level-1 loader: get, touch, free, GC by age, defrag.
// Returns the sorted insert position for id and opens a gap there.
s32 func_800D6060(s32 id)
{
    s32 mid;
    s32 hi, lo;
    s32 mid_id;
    s32 move_count;
    hi = (D_8012BE62) - 1;
    mid = 0;
    lo = 0;
    while (lo <= hi) {
        mid = (hi + lo) >> 1;
        mid_id = D_8012B800[mid].id;
        if (mid_id < id) {
            lo = mid + 1;
            if (lo < (D_8012BE62)) {
                if (id < (s32) D_8012B800[lo].id) {
                    mid = lo;
                    break;
                }
            } else {
                mid = (D_8012BE62);
                break;
            }
        } else {
            hi = mid - 1;
            if (hi >= 0) {
                if ((s32) D_8012B800[hi].id < id)
                    break;
            } else {
                mid = 0;
                break;
            }
        }
    }
    if (mid < 0)
        mid = 0;
    else if ((D_8012BE62) < mid)
        mid = (D_8012BE62);
    if (mid < (D_8012BE62)) {
        move_count = (D_8012BE62) - mid;
        aligned4_memmove(&D_8012B800[mid + 1], &D_8012B800[mid],
                         move_count * sizeof(unkD_8012B800));
    }
    return mid;
}

void func_800D61B4(unkD_8012B800* entry)
{
    s32 count;

    count = D_8012BE62 - (entry - D_8012B800) - 1;
    if (count > 0) {
        aligned4_memmove(entry, entry + 1, count * sizeof(unkD_8012B800));
    }
    D_8012BE62--;
    D_8012B800[D_8012BE62].unk0_1 = 0;
    D_8012B800[D_8012BE62].id = 0x3FFF;
}

// func_800D6254
s32 asset_findIndex(s32 id)
{
    s32 high;
    s32 low;
    s32 mid;
    s32 entryId;

    high = D_8012BE62 - 1;
    low = 0;
    while (low <= high) {
        mid = (high + low) >> 1;
        entryId = D_8012B800[mid].id;
        if (entryId < id) {
            low = mid + 1;
        } else if (id < entryId) {
            high = mid - 1;
        } else {
            return mid;
        }
    }
    return -1;
}

void func_800D62E4(s32 id)
{
    unkD_8012B800* entry;

    if (D_8012BE64 != 0) {
        entry = &D_8012B800[asset_findIndex(id)];
        if (entry->unk0_1 == 2 && entry->unk8_17 && !entry->unk8_16) {
            entry->unk8_17 = 0;
        }
        D_8012BE64 = 0;
    }
}

s32 func_800D6378(unkD_8012B800* entry)
{
    s32 ret;

#ifdef AVOID_UB
    ret = 0;
#endif
    switch (entry->unk0_1) {
        case 1:
            break;
        case 2:
            ret = func_800D56C4(entry->unk4);
            if (entry->unk8_0) {
                AnimTextureListCache_freeList(entry->unk8_0);
                entry->unk8_0 = 0;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            ret = func_800D56C4(entry->unk4);
            break;
    }
    func_800D61B4(entry);
    return ret;
}

s32 func_800D6408(unkD_8012B800* entry)
{
    s32 ret;

#ifdef AVOID_UB
    ret = 0;
#endif
    switch (entry->unk0_1) {
        case 1:
            break;
        case 6:
        case 7:
            if ((s32)entry->unk0_5 + 1 < globalTimer_getTime()) {
                ret = func_800D56C4(entry->unk4);
            } else {
                func_800D5E54(entry->unk4);
                ret = -1;
            }
            break;
        case 2:
            if ((s32)entry->unk0_5 + 1 < globalTimer_getTime()) {
                ret = func_800D56C4(entry->unk4);
            } else if (!entry->unk8_17 && !entry->unk8_16 && !entry->unk0_0) {
                ret = func_800D56C4(entry->unk4);
            } else {
                func_800D5E54(entry->unk4);
                ret = -1;
            }
            if (entry->unk8_0) {
                AnimTextureListCache_freeList(entry->unk8_0);
                entry->unk8_0 = 0;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 8:
        case 9:
            ret = func_800D56C4(entry->unk4);
            break;
    }
    func_800D61B4(entry);
    return ret;
}

s32 func_800D6550(unkD_8012B800* entry)
{
    switch (entry->unk0_1) {
        case 1:
        case 9:
            return FALSE;
        case 3:
        case 4:
        case 5:
        case 8:
            if (!func_800D5E94(entry->unk4)) {
                entry->unk4 = func_800D5804(entry->unk4, 1);
            }
            return TRUE;
        case 6:
        case 7:
            if ((s32)entry->unk0_5 + 1 < globalTimer_getTime()) {
                entry->unk4 = func_800D5804(entry->unk4, 1);
                return TRUE;
            }
            return FALSE;
        case 2:
            if ((s32)entry->unk0_5 + 1 < globalTimer_getTime()) {
                if (!func_800D5E94(entry->unk4)) {
                    entry->unk4 = func_800D5804(entry->unk4, 1);
                }
            } else if (!entry->unk8_17 && !entry->unk8_16 && !entry->unk0_0) {
                if (!func_800D5E94(entry->unk4)) {
                    entry->unk4 = func_800D5804(entry->unk4, 1);
                }
                return TRUE;
            } else {
                return FALSE;
            }
            break;
    }
    return FALSE;
}

void func_800D66AC(void)
{
    s32 i;

    for (i = 0; i < ARRLEN(D_8012B800); i++) {
        D_8012B800[i].unk0_1 = 0;
        D_8012B800[i].id = 0x3FFF;
        D_8012B800[i].unk4 = NULL;
    }
    D_8011B910 = -1;
    D_8012BE62 = 0;
}

void* asset_load(s32 id) {
    s32 index; // sp34
    u32 sp30;
    unkD_8012B800* sp2C;
    ModelBin *sp28;
    AnimTextureList *sp24;

    index = asset_findIndex(id);
    // If the asset is already loaded, return it.
    if (index != -1) {
        D_8011B910 = index;
        D_8012BE64 = id;
        sp2C = &D_8012B800[index];
        if (sp2C->unk0_1 == 2) {
            if (globalTimer_getTime() == sp2C->unk0_5) {
                if (sp2C->unk8_17) {
                    sp2C->unk8_16 = 1;
                }
                else {
                    sp2C->unk8_17 = 1;
                }
            }
            else {
                if (globalTimer_getTime() == sp2C->unk0_5 + 1) {
                    sp2C->unk0_0 = sp2C->unk8_17 || sp2C->unk8_16;
                }
                sp2C->unk8_17 = 1;
                sp2C->unk8_16 = 0;
            }
        }
        sp2C->unk0_5 = globalTimer_getTime();
        return sp2C->unk4;
    }
    // Otherwise, try to load the asset.
    else {
        // No free asset slots, so the asset can't be loaded.
        if (D_8012BE62 >= (u32)ARRLEN(D_8012B800) - 1) {
            return NULL;
        }
        sp30 = func_800D58FC(id);
        sp28 = func_800D5B34(id);
        if (sp28 == NULL) {
            D_8012BE64 = 0;
            return NULL;
        }
        index = func_800D6060(id);
        sp2C = &D_8012B800[index];
        D_8012BE62++;
        D_8011B910 = index;
        sp2C->unk0_5 = globalTimer_getTime();
        sp2C->unk4 = sp28;
        sp2C->unk8_12 = 0;
        sp2C->unk8_8 = 0;
        sp2C->id = id;
        D_8012BE64 = id;
        switch (sp30) {
        case 0:
            sp2C->unk0_1 = 2;
            sp2C->unk8_17 = 1;
            sp2C->unk8_16 = 0;
            sp2C->unk8_0 = 0;
            if (sp2C->unk4->unk2C != 0) {
                sp24 = (AnimTextureList *) ((u8*)sp2C->unk4 + sp2C->unk4->unk2C);
            }
            else {
                sp24 = NULL;
            }
            if (sp24 != NULL) {
                sp2C->unk8_0 = AnimTextureListCache_newList();
                AnimTextureListCache_setAnimTextureList(sp2C->unk8_0, sp24);
            }
            break;
        case 1:
            sp2C->unk0_1 = 1;
            break;
        case 3:
        case 10:
            sp2C->unk0_1 = 4;
            break;
        case 5:
            sp2C->unk0_1 = 3;
            break;
        case 6:
            sp2C->unk0_1 = 5;
            break;
        case 7:
            sp2C->unk0_1 = 6;
            break;
        case 8:
            sp2C->unk0_1 = 7;
            break;
        case 2:
            sp2C->unk0_1 = 8;
            break;
        case 9:
            sp2C->unk0_1 = 9;
            break;
        }
        return sp28;
    }
}

// Touches the entry for id and returns its asset, or 0 if not cached.
ModelBin *func_800D6B0C(s32 id)
{
    s32 index;
    index = asset_findIndex(id);

    if (index != -1) {
        (D_8012BE64) = id;
        if (D_8012B800[index].unk0_1 == 2) {
            if (D_8012B800[index].unk0_5 == globalTimer_getTime()) {
                if (D_8012B800[index].unk8_17) {
                    D_8012B800[index].unk8_16 = 1;
                } else {
                    D_8012B800[index].unk8_17 = 1;
                }
            } else {
                D_8012B800[index].unk8_17 = 1;
            }
        }
        D_8012B800[index].unk0_5 = globalTimer_getTime();
        return D_8012B800[index].unk4;
    }

    return NULL;
}

s32 func_800D6C34(s32 id)
{
    if (asset_findIndex(id) != -1) {
        return TRUE;
    }
    return FALSE;
}

void func_800D6C64(void)
{
    s32 i;
    s32 id;

    for (i = D_8012BE62 - 1; i >= 0; i--) {
        id = D_8012B800[i].id;
        if (id < 0x1DDD || id >= 0x1ED8) {
            func_800D6408(&D_8012B800[i]);
        }
    }
}

s32 func_800D6CEC(s32 id)
{
    s32 index;

    index = asset_findIndex(id);
    if (index != -1) {
        if (D_8012B800[index].unk8_12) {
            return 1;
        }
        return func_800D6408(&D_8012B800[index]);
    }
    return 2;
}

void func_800D6D68(void)
{
    s32 i;
    s32 count;
    unkD_8012B800* entry;

    i = 0;
    count = 0;
    do {
        entry = &D_8012B800[D_8012BE60];
        if (entry->id != 0x3FFF && entry->unk8_8 == 0) {
            func_800D6550(entry);
            count++;
        }
        D_8012BE60++;
        if (D_8012BE60 >= D_8012BE62) {
            D_8012BE60 = 0;
        }
        i++;
    } while (i < 32 && count < 8);
}

// Age-based garbage collection under memory pressure; mode selects the age limit and scan budget.
void func_800D6E54(s32 mode)
{
    s32 now;
    s32 cutoff;
    s32 budget;
    unkD_8012B800 *entry;
    f32 load;
    static s32 D_8011B914 = 0;
    // Fill ratio of the 136-entry array.
    load = (D_8012BE62) *0.007352941f;

    if (load > 0.85f || !func_800A9F30() || mode != 1) {
        now = globalTimer_getTime();
        cutoff = now - func_800A9F14(mode);
        budget = mode == 1 ? 8 : (D_8012BE62) -1;
        for (; budget >= 0; budget--) {
            entry = &D_8012B800[D_8011B914];
            if (entry->unk0_1 && !entry->unk8_12 &&
                ((s32) entry->unk0_5 < cutoff ||
                 (mode == 3 && (entry->unk0_1 == 1 || entry->unk0_1 == 2 || entry->unk0_1 == 6 ||
                                entry->unk0_1 == 7 || entry->unk0_1 == 5 || entry->unk0_1 == 8)))) {
                func_800D6378(entry);
                if (D_8011B914 > 0)
                    D_8011B914--;
            }
            if (D_8011B914 >= (D_8012BE62) -1)
                D_8011B914 = 0;
            else
                D_8011B914++;
        }
    }
}

// TU-NOTE: these follow the function-static D_8011B914 of func_800D6E54.
s32 D_8011B918[2] = {0, 0};

void func_800D7050(s32 index, s32 arg1)
{
    if (arg1) {
        D_8012B800[index].unk8_12++;
    } else {
        D_8012B800[index].unk8_12--;
    }
}

void func_800D70D0(s32 arg0)
{
    func_800D7050(D_8011B910, arg0);
}

s32 func_800D70F8(s32 id, s32 arg1)
{
    s32 index;

    index = asset_findIndex(id);
    if (index != -1) {
        func_800D7050(index, arg1);
        return TRUE;
    }
    return FALSE;
}

s32 func_800D7138(s32 id)
{
    s32 index;

    index = asset_findIndex(id);
    if (index != -1) {
        return D_8012B800[index].unk8_12;
    }
    return -1;
}

void func_800D7184(s32 index, s32 arg1)
{
    if (arg1) {
        D_8012B800[index].unk8_8++;
    } else {
        D_8012B800[index].unk8_8--;
    }
}

void func_800D71F4(s32 arg0)
{
    func_800D7184(D_8011B910, arg0);
}

s32 func_800D721C(s32 id, s32 arg1)
{
    s32 index;

    index = asset_findIndex(id);
    if (index != -1) {
        func_800D7184(index, arg1);
        return TRUE;
    }
    return FALSE;
}

ModelBin *func_800D725C(s32 id)
{
    s32 index;
    s32 pad[2];

    index = asset_findIndex(id);
    if (index == -1) {
        return asset_load(id);
    }
    D_8011B910 = index;
    D_8012B800[index].unk0_5 = globalTimer_getTime();
    if (func_800D5EB4(id, D_8012B800[index].unk4, func_800D5950(id))) {
        return D_8012B800[index].unk4;
    }
    return NULL;
}

u8 func_800D731C(s32 id)
{
    s32 index;

    index = asset_findIndex(id);
    if (index != -1 && D_8012B800[index].unk0_1 == 2) {
        return D_8012B800[index].unk8_0;
    }
    return 0;
}

s32 func_800D738C(s32 arg0)
{
    return func_800D58FC(arg0);
}

void func_800D73AC(s32 arg0)
{
    func_800D59C0(arg0);
}

s32 func_800D73CC(s32 id)
{
    return (asset_findIndex(id) == -1) ? FALSE : TRUE;
}
