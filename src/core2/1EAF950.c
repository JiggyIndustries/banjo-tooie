#include "core2/1EAF950.h"

extern GlSplines D_8012BE70;
extern s16 D_8012BE64;
extern s16 D_8012BE60;

typedef struct {
    s32 pad[2];
    u32 local_0 : 14;
    u32 pad2 : 18;
} EntryD6060;
typedef struct {
    u32 unk0_0 : 27;
    u32 unk0_27 : 4;
    u32 unk0_31 : 1;
    s32 unk4;
    u32 unk8_0 : 14;
    u32 unk8_14 : 1;
    u16 unk8_15 : 1;
    u16 unkA_0 : 4;
    u16 unkA_4 : 12;
} S8012B800;
typedef struct {
    u32 local_0 : 27;
    u32 local_1 : 4;
    u32 local_2 : 1;
    s32 local_3;
    u16 local_4 : 14;
    u16 local_5 : 2;
    u16 local_6;
} local_type_800D66AC;
typedef struct {
    u32 age : 27, type : 4, busy : 1;
    ImageStruct *asset;
    u32 id : 14, locked : 1, active : 1, refs : 4, unused : 4, slot : 8;
} LocalEntry_800D674C;
typedef struct {
    u32 local_0 : 27;
    u32 local_1 : 4;
    u32 local_2 : 1;
    s32 local_3;
    u32 local_4 : 14;
    u32 local_5 : 1;
    u32 local_6 : 1;
    u32 local_7 : 16;
} EntryD725C;
typedef struct {
    u8 local_0[10];
    u16 local_1 : 4;
    u16 local_2 : 12;
} local_type_800D6CEC;
typedef struct {
    u32 age : 27, type : 4, busy : 1;
    void *asset;
    u32 unused0 : 16, references : 4, unused1 : 12;
} LocalEntry_800D6E54;
typedef struct {
    u8 pad0[0xA];
    u16 fld : 4;
    u16 rest : 12;
} E_D7050;
typedef union {
    u8 raw[1];
    EntryD6060 EntryD6060[1];
    ImageStruct ImageStruct[1];
    S8012B800 S8012B800[1];
    local_type_800D66AC local_type_800D66AC[1];
    LocalEntry_800D674C LocalEntry_800D674C[1];
    EntryD725C EntryD725C[1];
    local_type_800D6CEC local_type_800D6CEC[1];
    LocalEntry_800D6E54 LocalEntry_800D6E54[1];
    E_D7050 E_D7050[1];
} Union_D_8012B800;

s16 D_8011B910 = -1;

// Frame-aged asset cache on top of the level-1 loader: get, touch, free, GC by age, defrag.
// Returns the sorted insert position for id and opens a gap there.
s32 func_800D6060(s32 id)
{
    s32 mid;
    s32 hi, lo;
    u32 mid_word;
    s32 move_count;
    hi = (*(s16 *)&D_8012BE62) - 1;
    mid = 0;
    lo = 0;
    while (lo <= hi) {
        mid = (hi + lo) >> 1;
        mid_word = *(u32 *) ((u8 *) &(*(Union_D_8012B800 *)&D_8012B800).EntryD6060[mid] + 8);
        if ((s32) (mid_word >> 18) < id) {
            lo = mid + 1;
            if (lo < (*(s16 *)&D_8012BE62)) {
                if (id < (s32) (*(Union_D_8012B800 *)&D_8012B800).EntryD6060[lo].local_0) {
                    mid = lo;
                    break;
                }
            } else {
                mid = (*(s16 *)&D_8012BE62);
                break;
            }
        } else {
            hi = mid - 1;
            if (hi >= 0) {
                if ((s32) (*(Union_D_8012B800 *)&D_8012B800).EntryD6060[hi].local_0 < id)
                    break;
            } else {
                mid = 0;
                break;
            }
        }
    }
    if (mid < 0)
        mid = 0;
    else if ((*(s16 *)&D_8012BE62) < mid)
        mid = (*(s16 *)&D_8012BE62);
    if (mid < (*(s16 *)&D_8012BE62)) {
        move_count = (*(s16 *)&D_8012BE62) - mid;
        aligned4_memmove(&(*(Union_D_8012B800 *)&D_8012B800).EntryD6060[mid + 1], &(*(Union_D_8012B800 *)&D_8012B800).EntryD6060[mid],
                         move_count * 12);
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

s32 func_800D6254(s32 id)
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
        entry = &D_8012B800[func_800D6254(id)];
        if (entry->unk0_1 == 2 && entry->unk8_17 && !entry->unk8_16) {
            entry->unk8_17 = 0;
        }
        D_8012BE64 = 0;
    }
}

s32 func_800D6378(unkD_8012B800* entry)
{
    s32 ret;

    switch (entry->unk0_1) {
        case 1:
            break;
        case 2:
            ret = func_800D56C4(entry->unk4);
            if (entry->unk8_0) {
                func_800DBB9C(entry->unk8_0);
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

    switch (entry->unk0_1) {
        case 1:
            break;
        case 6:
        case 7:
            if ((s32)entry->unk0_5 + 1 < func_8001211C()) {
                ret = func_800D56C4(entry->unk4);
            } else {
                func_800D5E54(entry->unk4);
                ret = -1;
            }
            break;
        case 2:
            if ((s32)entry->unk0_5 + 1 < func_8001211C()) {
                ret = func_800D56C4(entry->unk4);
            } else if (!entry->unk8_17 && !entry->unk8_16 && !entry->unk0_0) {
                ret = func_800D56C4(entry->unk4);
            } else {
                func_800D5E54(entry->unk4);
                ret = -1;
            }
            if (entry->unk8_0) {
                func_800DBB9C(entry->unk8_0);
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
            if ((s32)entry->unk0_5 + 1 < func_8001211C()) {
                entry->unk4 = func_800D5804(entry->unk4, 1);
                return TRUE;
            }
            return FALSE;
        case 2:
            if ((s32)entry->unk0_5 + 1 < func_8001211C()) {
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
    void* sp28;
    void* sp24;

    index = func_800D6254(id);
    // If the asset is already loaded, return it.
    if (index != -1) {
        D_8011B910 = index;
        D_8012BE64 = id;
        sp2C = &D_8012B800[index];
        if (sp2C->unk0_1 == 2) {
            if (func_8001211C() == sp2C->unk0_5) {
                if (sp2C->unk8_17) {
                    sp2C->unk8_16 = 1;
                }
                else {
                    sp2C->unk8_17 = 1;
                }
            }
            else {
                if (func_8001211C() == sp2C->unk0_5 + 1) {
                    sp2C->unk0_0 = sp2C->unk8_17 || sp2C->unk8_16;
                }
                sp2C->unk8_17 = 1;
                sp2C->unk8_16 = 0;
            }
        }
        sp2C->unk0_5 = func_8001211C();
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
        if (sp28 == 0) {
            D_8012BE64 = 0;
            return NULL;
        }
        index = func_800D6060(id);
        sp2C = &D_8012B800[index];
        D_8012BE62++;
        D_8011B910 = index;
        sp2C->unk0_5 = func_8001211C();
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
                sp24 = (u8*)sp2C->unk4 + sp2C->unk4->unk2C;
            }
            else {
                sp24 = NULL;
            }
            if (sp24 != NULL) {
                sp2C->unk8_0 = func_800DBA84();
                func_800DBBF8(sp2C->unk8_0, sp24);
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
void * func_800D6B0C(s32 id)
{
    s32 index;
    index = func_800D6254(id);

if (index != -1) {
    (*(s16 *)&D_8012BE64) = id;
    if ((*(Union_D_8012B800 *)&D_8012B800).EntryD725C[index].local_1 == 2) {
        if ((*(Union_D_8012B800 *)&D_8012B800).EntryD725C[index].local_0 == func_8001211C()) {
            if ((*(Union_D_8012B800 *)&D_8012B800).EntryD725C[index].local_5) {
                (*(Union_D_8012B800 *)&D_8012B800).EntryD725C[index].local_6 = 1;
            } else {
                (*(Union_D_8012B800 *)&D_8012B800).EntryD725C[index].local_5 = 1;
            }
        } else {
            (*(Union_D_8012B800 *)&D_8012B800).EntryD725C[index].local_5 = 1;
        }
    }
    (*(Union_D_8012B800 *)&D_8012B800).EntryD725C[index].local_0 = func_8001211C();
    return (*(Union_D_8012B800 *)&D_8012B800).EntryD725C[index].local_3;
}

return 0;

}

s32 func_800D6C34(s32 id)
{
    if (func_800D6254(id) != -1) {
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

    index = func_800D6254(id);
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
    LocalEntry_800D6E54 *entry;
    f32 load;
    static s32 D_8011B914 = 0;
    // Fill ratio of the 136-entry array.
    load = (*(s16 *)&D_8012BE62) * 0.007352941f;

if (load > 0.85f || !func_800A9F30() || mode != 1) {
    now = func_8001211C();
    cutoff = now - func_800A9F14(mode);
    budget = mode == 1 ? 8 : (*(s16 *)&D_8012BE62) - 1;
    for (; budget >= 0; budget--) {
        entry = &(*(Union_D_8012B800 *)&D_8012B800).LocalEntry_800D6E54[D_8011B914];
        if (entry->type && !entry->references &&
            ((s32) entry->age < cutoff ||
             (mode == 3 && (entry->type == 1 || entry->type == 2 || entry->type == 6 ||
                               entry->type == 7 || entry->type == 5 || entry->type == 8)))) {
            func_800D6378(entry);
            if (D_8011B914 > 0)
                D_8011B914--;
        }
        if (D_8011B914 >= (*(s16 *)&D_8012BE62) - 1)
            D_8011B914 = 0;
        else
            D_8011B914++;
    }
}

}

// TU-NOTE: the rest of this file's .data (formerly asm/data/core2/1EF5210.data.s) is defined here in C,
// values from the ROM. They follow the function-static D_8011B914 of func_800D6E54, as in the ROM.
// D_8011B918 and D_8011B924 are not referenced by name anywhere.
s32 D_8011B918[2] = {0, 0};
s32 D_8011B920 = 0;
u32 D_8011B924[15] = {0xFFFFFFFF, 0xFF,       0xFF,     0xFFFF00FF, 0xFF00FF,
                      0xFF808080, 0xFF8000FF, 0x808080, 0x8080,     0xFF400000,
                      0x40800000, 0x40400000, 0x0,      0x0,        0x0};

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

    index = func_800D6254(id);
    if (index != -1) {
        func_800D7050(index, arg1);
        return TRUE;
    }
    return FALSE;
}

s32 func_800D7138(s32 id)
{
    s32 index;

    index = func_800D6254(id);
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

    index = func_800D6254(id);
    if (index != -1) {
        func_800D7184(index, arg1);
        return TRUE;
    }
    return FALSE;
}

void* func_800D725C(s32 id)
{
    s32 index;
    s32 pad[2];

    index = func_800D6254(id);
    if (index == -1) {
        return asset_load(id);
    }
    D_8011B910 = index;
    D_8012B800[index].unk0_5 = func_8001211C();
    if (func_800D5EB4(id, D_8012B800[index].unk4, func_800D5950(id))) {
        return D_8012B800[index].unk4;
    }
    return NULL;
}

u8 func_800D731C(s32 id)
{
    s32 index;

    index = func_800D6254(id);
    if (index != -1 && D_8012B800[index].unk0_1 == 2) {
        return D_8012B800[index].unk8_0;
    }
    return 0;
}

s32 func_800D738C(s32 arg0)
{
    return func_800D58FC(arg0);
}

void func_800D73AC()
{
    func_800D59C0();
}

s32 func_800D73CC(s32 id)
{
    return (func_800D6254(id) == -1) ? FALSE : TRUE;
}

void* func_800D7400(void)
{
    return &D_8012BE70;
}

void func_800D740C(void)
{
    D_8012BE70.unk18C = 0;
}

void func_800D7418()
{
    _glsplineDll_entrypoint_0(&D_8012BE70);
}

void func_800D743C()
{
    _glsplineDll_entrypoint_1(&D_8012BE70);
}

void func_800D7460()
{
    func_800D743C();
    func_800D7418();
}

s32 func_800D7488(s16 arg0, s16 arg1)
{
    s16* points;
    s16* nodes;

    D_8012BE70.unk188++;
    points = func_8001B710(D_8012BE70.unk184, D_8012BE70.unk188 * sizeof(s16));
    nodes = func_8001B710(D_8012BE70.unk186, D_8012BE70.unk188 * sizeof(s16));
    points[D_8012BE70.unk188 - 1] = arg0;
    nodes[D_8012BE70.unk188 - 1] = arg1;
    return D_8012BE70.unk188 - 1;
}

void* func_800D7520(s32 index)
{
    if (index == -1) {
        return NULL;
    }
    return func_8001B798(((s16*)func_8001B798(D_8012BE70.unk184))[index]);
}

GlSplineNode* func_800D7570(s32 index)
{
    s16* list;
    GlSplineNodes* nodes;

    list = func_8001B798(D_8012BE70.unk186);
    if (index == -1) {
        return NULL;
    }
    nodes = func_8001B798(list[index]);
    if (nodes->count == 0) {
        return NULL;
    }
    return nodes->nodes;
}

s32 func_800D75DC(s32 index, f32 dist)
{
    s16* list;
    GlSplineNodes* nodes;
    GlSplineNode* node;
    GlSplineNode* end;
    s32 i;

    list = func_8001B798(D_8012BE70.unk186);
    if (index == -1) {
        return 0;
    }
    nodes = func_8001B798(list[index]);
    if (nodes->count == 0) {
        return 0;
    }
    node = nodes->nodes;
    end = nodes->count + nodes->nodes;
    for (i = 0; node < end && (node->unk0 < dist || (dist == 1.0f && 1.0f == node->unk0)); node++) {
        i++;
    }
    return i;
}

f32 func_800D7708(s32 index, f32 dist, s32 arg2)
{
    return func_800C7AE4(func_800D7520(index), dist, 1.0f) / ((f32)arg2 / 4);
}

void func_800D7754(Actor* actor, s32 arg1)
{
    Unk80105494* record;

    record = func_80105494(actor);
    switch (arg1) {
        case 1:
            record->unk28_0 = 0;
            record->unk24_6 = 0;
            record->unk24_13 = 1;
            record->unk24_15 = 1;
            record->unk24_14 = 1;
            break;
        case 2:
            record->unk28_0 = 0;
            record->unk24_6 = 0;
            record->unk24_13 = 0;
            record->unk24_15 = 0;
            break;
        case 3:
            record->unk28_0 = 0;
            record->unk24_6 = 0;
            record->unk24_13 = 0;
            record->unk24_15 = 1;
            break;
        case 4:
            record->unk28_0 = 0;
            record->unk24_6 = 0;
            record->unk24_13 = 0;
            record->unk24_14 = 0;
            break;
        case 5:
            record->unk28_0 = 0;
            record->unk24_6 = 0;
            record->unk24_13 = 0;
            record->unk24_14 = 1;
            break;
        case 6:
            record->unk28_0 = 0;
            record->unk24_6 = 0;
            record->unk24_13 = 0;
            record->unk24_15 = 0;
            record->unk24_14 = 0;
            break;
        case 7:
            record->unk28_0 = 0;
            record->unk24_6 = 0;
            record->unk24_13 = 0;
            record->unk24_15 = 1;
            record->unk24_14 = 1;
            break;
    }
}

void func_800D7900(Actor* actor)
{
}

void func_800D7908(Actor* actor, f32 target[3])
{
    f32 rot[3];

    func_800A516C(rot, target, actor->position);
    actor->unk54 = rot[1];
    actor->unk50 = rot[0];
}

void func_800D7948(Actor* actor, s32 flags, s32 arg2, s32 arg3)
{
    Unk80105494* record;
    f32 sp70[3];
    f32 sp64[3];
    s32 i;
    f32 sp54[3];
    Unk8012C014Entry* entry;
    Actor* other;
    f32 sp40[3];
    f32 dist;
    f32 t;

    record = func_80105494(actor);
    if (flags & 0x300) {
        func_800C810C(func_800D7520(record->unk2_1), record->unkC, sp70, sp64);
        if (flags & 1) {
            if (flags & 0x100) {
                actor->unk54 = sp64[1];
            }
            if (flags & 0x200) {
                actor->unk50 = sp64[0];
            }
        } else {
            if (flags & 0x100) {
                if (sp64[1] >= 180.0f) {
                    actor->unk54 = sp64[1] - 180.0f;
                } else {
                    actor->unk54 = sp64[1] + 180.0f;
                }
            }
            if (flags & 0x200) {
                actor->unk50 = 360.0f - sp64[0];
            }
        }
    }
    if (record->unk24_6 != 0) {
        entry = D_8012BE70.unk1A4 - 1 + record->unk24_6;
        if (entry->unk0_30) {
            for (i = 0; i < 3; i++) {
                sp54[i] = entry->unk2[i];
            }
        } else {
            for (i = 0; i < 3; i++) {
                sp54[i] = (&entry->unk8->unk0->unk4)[i];
            }
        }
        func_800D7908(actor, sp54);
    } else if (record->unk28_0 != 0) {
        other = func_80106790(D_8012BE70.unk100[record->unk28_0]);
        func_800D7908(actor, other->position);
    } else if (record->unk24_13) {
        activePlayer_getCoords(sp40);
        func_800D7908(actor, sp40);
    } else {
        dist = record->unk44_31 ? D_8012BE70.unk190 : record->unkC;
        if (record->unk38 <= dist && dist < record->unk3C) {
            t = (dist - record->unk38) / (record->unk3C - record->unk38);
            if (record->unk44_29 & 1) {
                if (flags & 0x800) {
                    actor->unk54 = ml_normalizeAngle_f(func_800F1DCC(record->unk40_23, record->unk40_14) * t + record->unk40_14);
                }
                if (flags & 0x1000) {
                    actor->unk50 = ml_normalizeAngle_f(func_800F1DCC(record->unk44_20, record->unk40_5) * t + record->unk40_5);
                }
            }
            if (record->unk44_29 & 2) {
                record->unk14 = (record->unk34 - record->unk30) * t + record->unk30;
            }
        } else if (record->unk38 != 0.0f || record->unk3C != 0.0f) {
            record->unk38 = 0;
            record->unk44_31 = 0;
            record->unk3C = 0;
        }
    }
    func_800D7900(actor);
    actor->rotation[1] = actor->unk54;
    actor->rotation[0] = actor->unk50;
}

s32 func_800D7DE8(Actor* actor)
{
    Unk80105494* record;

    record = func_80105494(actor);
    return (record->unk24_15 ? 0x800 : 0x100) + (record->unk24_14 ? 0x1000 : 0x200);
}

s32 func_800D7E38(Actor* actor, s32 index, s32 begin, s32 end, s32 count, s32 stride)
{
    s16* list;
    Unk80105494* record;
    GlSplineNodes* nodes;
    GlSplineNode* node;
    s32 ret;
    GlSplineNode* last;
    f32 dist;

    list = func_8001B798(D_8012BE70.unk186);
    ret = 0;
    record = func_80105494(actor);
    nodes = func_8001B798(list[index]);
    if (nodes->count == 0) {
        return 0;
    }
    node = nodes->nodes + ((begin == -9999) ? nodes->count - 1 : begin);
    last = nodes->nodes + ((end == -9999) ? nodes->count + count : end);
    for (; node != last && ret != 1; node += stride) {
        if ((stride >= 1 && node->unk10_0 == 0) || (stride < 0 && node->unk10_0 == 1)) {
            if (D_8011B920 == 1) {
                dist = record->unkC;
            }
            ret = _glsplinenode_entrypoint_1(&D_8012BE70, actor, node, nodes);
            if ((record->unk38 != 0.0f || record->unk3C != 0.0f) && (!(record->unk38 <= record->unkC) || !(record->unkC < record->unk3C))) {
                record->unk38 = 0.0f;
                record->unk3C = 0.0f;
            }
        }
    }
    if (D_8011B920 == 1 && ret == 1) {
        record->unkC = 0.00001f + dist;
    }
    return ret;
}

s32 func_800D8070(Actor* actor, s32 flags, s32 arg2, s32 arg3)
{
    s32 start;
    s32 end;
    s32 looped;
    Unk80105494* record;
    f32 speed;
    Unk800C7A68* spline;
    s32 cur;
    s32 prev;

    looped = 0;
    record = func_80105494(actor);
    speed = record->unk14;
    if (record->unk2_1 == -1) {
        return 0;
    }
    record->unk10 = record->unkC;
    start = func_800D75DC(record->unk2_1, record->unkC);
    if (record->unk20 == 0.0f && record->unk24_9 == 0 && record->unk28_7 == 0 && record->unk28_18 == 0 && record->unk2C == 0.0f) {
        spline = func_8001B798(((s16*)func_8001B798(D_8012BE70.unk184))[record->unk2_1]);
        record->unkC = func_800C8070(spline, record->unkC, speed, &looped);
        func_800C7A68(spline, record->unkC, actor->position);
    } else {
        if (record->unk20 != 0.0f) {
            record->unk20 -= record->unk18_30 ? _glintrosyncDll_entrypoint_5() : time_getDelta();
            if (record->unk20 < 0.0f) {
                record->unk20 = 0.0f;
            }
        }
        if (record->unk28_7 != 0 && flag_getValue(_seqdefine_entrypoint_0(record->unk28_7 - 1))) {
            if (record->unk28_6) {
                record->unk28_6 = 0;
                flag_setValueFalse(_seqdefine_entrypoint_0(record->unk28_7 - 1));
            }
            record->unk28_7 = 0;
        }
        if (record->unk28_18 != 0 && D_8012BE70.unk0[record->unk28_18 - 1] == 0) {
            record->unk28_18 = 0;
        }
        if (record->unk2C > 0.0f && _capod_entrypoint_16(record->unk2C)) {
            record->unk2C = 0.0f;
        }
    }
    end = func_800D75DC(record->unk2_1, record->unkC);
    if (!record->unk2_0) {
        record->unk2_0 = 1;
        actor->rotation[1] = actor->unk54;
        actor->rotation[0] = actor->unk50;
    }
    if (start == end && looped == 0) {
        func_800D7948(actor, flags, arg2, arg3);
        return 1;
    }
    prev = func_800D7DE8(actor);
    if (speed > 0.0f) {
        if (looped == 0) {
            if (func_800D7E38(actor, record->unk2_1, start, end, 0, 1) == 2) {
                D_8012BE70.unk18C = 1;
            }
        } else if (!func_800D7E38(actor, record->unk2_1, start, -9999, 0, 1)) {
            func_800D7E38(actor, record->unk2_1, func_800D75DC(record->unk2_1, func_800C7E28(func_800D7520(record->unk2_1))), end, 0, 1);
        }
    } else if (speed < 0.0f) {
        if (looped == 0) {
            func_800D7E38(actor, record->unk2_1, start - 1, end - 1, 0, -1);
        } else if (!func_800D7E38(actor, record->unk2_1, start - 1, -1, 0, -1)) {
            func_800D7E38(actor, record->unk2_1, -9999, end - 1, 0, -1);
        }
    }
    cur = func_800D7DE8(actor);
    if (prev == cur || (prev != cur && prev != (flags & 0x3F00))) {
        func_800D7948(actor, flags, arg2, arg3);
    } else {
        func_800D7948(actor, (flags & ~0x3F00) | (cur & 0x3F00), arg2, arg3);
    }
    return 1;
}

s32 func_800D8588(Actor* actor, s32 flags, s32 arg2, s32 arg3)
{
    s32 ret;
    Unk80105494* record;

    ret = 0;
    record = func_80105494(actor);
    do {
        D_8012BE70.unk18C = 0;
        ret += func_800D8070(actor, flags, arg2, arg3);
    } while (D_8012BE70.unk18C);
    if (record->unk0) {
        _glsplinecs_entrypoint_1(&D_8012BE70, actor);
    }
    return ret ? 1 : 0;
}

void func_800D8648(s32 index, f32* pos)
{
    Unk800C7A68* spline;

    spline = func_800D7520(index);
    ml_vec3f_copy(spline->unk14[0], pos);
}

void func_800D8674(void)
{
    s32 i;

    if (D_8012BE70.unk1A4 != NULL) {
        D_8012BE70.unk1A4 = defrag(D_8012BE70.unk1A4);
    }
    for (i = 0; i < D_8012BE70.unk188; i++) {
    }
    if (D_8012BE70.unk19C != NULL) {
        D_8012BE70.unk19C = defrag(D_8012BE70.unk19C);
    }
}

void func_800D86F0(s32 index, f32 dist, f32* pos)
{
    func_800C7A68(func_8001B798(((s16*)func_8001B798(D_8012BE70.unk184))[index]), dist, pos);
}

void func_800D8744(void)
{
    f32 dt;

    D_8012BE70.unk194 = D_8012BE70.unk190;
    if (D_8012BE70.unk1A8) {
        dt = _glintrosyncDll_entrypoint_5();
    } else {
        dt = time_getDelta();
    }
    D_8012BE70.unk190 += dt * 60.0f;
}

void func_800D87B0()
{
    _glsplineDll_entrypoint_2(&D_8012BE70);
}

void func_800D87D4(Actor* actor, s32 slot)
{
    D_8012BE70.unk100[slot] = actor->unk0;
}

Unk80132ED0* func_800D87EC(s32 slot)
{
    return D_8012BE70.unk100[slot];
}

void func_800D8800(void) {
}

void func_800D8808(s32 arg0)
{
    if (arg0) {
        D_8012BE70.unk1A4[arg0 - 1].unk0_31 = 0;
    }
}
