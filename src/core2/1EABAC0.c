#include "core2/1EABAC0.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 icon;
    /* 0x02 */ u8 style;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ f32 unk8;
} ItemTagEntry;

typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ u8* slots;
} ItemTagSlotEntry;

extern s16 D_8012B2C0[];

ItemTagEntry D_8011AFB0[91] = {{9, 0x40, 0, 0, 0, 0.0f}, {9, 0x5B, 0, 0, 0, 0.0f}, {9, 0x58, 0, 0, 0, 0.0f}, {0xC,
    0, 0, 0, 0, 0.0f}, {0xD, 0, 0, 0, 0, 0.0f}, {0xE, 0, 0, 0, 0, 0.0f}, {0xF, 0,
    0, 0, 0, 0.0f}, {9, 0x41, 0, 0, 0, 0.0f}, {9, 0x42, 0, 0, 0, 0.0f}, {0, 0x37,
    0, 0, 0, 0.0f}, {9, 0x2F, 0, 0, 0, 0.0f}, {0, 0x5F, 0, 0, 0, 0.0f}, {0xB, 0xE,
    0, 0, 0, 0.0f}, {1, 1, 3, 0, 0, 0.0f}, {0, 0x35, 0, 0, 0, 0.0f}, {0, 1, 2, 0,
    0, 0.0f}, {2, 2, 0, 0, 0, 0.0f}, {4, 3, 8, 0, 0, 0.0f}, {5, 4, 8, 0, 0, 0.0f},
    {7, 5, 8, 0, 0, 0.0f}, {6, 6, 8, 0, 0, 0.0f}, {8, 7, 8, 0, 0, 0.0f}, {0xA, 8,
    0, 0, 0, 0.0f}, {3, 9, 8, 0, 0, 0.0f}, {3, 0xA, 8, 0, 0, 0.0f}, {9, 0xD, 0, 0,
    0, 0.0f}, {9, 0xC, 0, 0, 0, 0.0f}, {9, 0x3B, 0, 0, 0, 0.0f}, {9, 0x38, 0, 0,
    0, 0.0f}, {9, 0x3C, 0, 0, 0, 0.0f}, {9, 0x2A, 0, 0, 0, 0.0f}, {9, 0x2B, 0, 0,
    0, 0.0f}, {9, 0x3D, 0, 0, 0, 0.0f}, {0xA, 0x18, 1, 0, 0, 0.0f}, {0xA, 0x17, 1,
    0, 0, 0.0f}, {0xA, 0xB, 1, 0, 0, 0.0f}, {0xA, 0x1A, 1, 0, 0, 0.0f}, {0xA, 0x16,
    1, 0, 0, 0.0f}, {0xA, 0x14, 1, 0, 0, 0.0f}, {0xA, 0x13, 1, 0, 0, 0.0f}, {0xA,
    0x15, 1, 0, 0, 0.0f}, {0xA, 0x19, 1, 0, 0, 0.0f}, {9, 0x1E, 0, 0, 0, 0.0f}, {9,
    8, 0, 0, 0, 0.0f}, {9, 0x43, 0, 0, 0, 0.0f}, {9, 0x2C, 0, 0, 0, 0.0f}, {9, 0x3E,
    0, 0, 0, 0.0f}, {9, 0, 0, 0, 0, 0.0f}, {0xE, 0x48, 0, 0, 0, 0.0f}, {0xD, 0x49,
    0, 0, 0, 0.0f}, {0xC, 0x4A, 0, 0, 0, 0.0f}, {9, 0x44, 0, 0, 0, 0.0f}, {0xB, 0xE,
    0, 0, 0, 0.0f}, {9, 0x12, 0, 0, 0, 0.0f}, {0x10, 0xE, 0, 0, 0, 0.0f}, {9, 0x5B,
    0, 0, 0, 0.0f}, {9, 0x58, 0, 0, 0, 0.0f}, {9, 0x27, 0, 0, 0, 0.0f}, {9, 0x28,
    0, 0, 0, 0.0f}, {9, 0x45, 0, 0, 0, 0.0f}, {9, 0x2F, 0, 0, 0, 0.0f}, {9, 0x46,
    0, 0, 0, 0.0f}, {9, 0x47, 0, 0, 0, 0.0f}, {9, 0x12, 0, 0, 0, 0.0f}, {0xB, 0xE,
    0, 0, 0, 0.0f}, {9, 0x4B, 0, 0, 0, 0.0f}, {9, 0x4C, 0, 0, 0, 0.0f}, {9, 0x4D,
    0, 0, 0, 0.0f}, {0xB, 0xE, 0, 0, 0, 0.0f}, {3, 0x29, 0, 0, 0, 0.0f}, {0xB, 0x55,
    0, 0, 0, 0.0f}, {0xB, 0x54, 0, 0, 0, 0.0f}, {9, 0x3F, 0, 0, 0, 0.0f}, {9, 0x4E,
    0, 0, 0, 0.0f}, {9, 0x56, 0, 0, 0, 0.0f}, {9, 0x50, 0, 0, 0, 0.0f}, {9, 0x4F,
    0, 0, 0, 0.0f}, {9, 0x51, 0, 0, 0, 0.0f}, {9, 8, 0, 0, 0, 0.0f}, {0x11, 0x52,
    0, 0, 0, 0.0f}, {0x12, 0x53, 0, 0, 0, 0.0f}, {0x13, 0x5B, 0, 0, 0, 0.0f}, {0x14,
    0x11, 0, 0, 0, 0.0f}, {0x15, 0x33, 0, 0, 0, 0.0f}, {0x16, 0x1E, 0, 0, 0, 0.0f},
    {0x17, 0x5B, 0, 0, 0, 0.0f}, {0x18, 0x39, 0, 0, 0, 0.0f}, {0x19, 0x3A, 0, 0,
    0, 0.0f}, {0x12, 0x1D, 0, 0, 0, 0.0f}, {0, 1, 7, 0, 0, 0.0f}, {8, 0, 0, 0, 0,
    0.0f}};
u8 D_8011B3F4[4] = {0, 0, 0, 0};
u8 D_8011B3F8[4] = {1, 0, 0, 0};
u8 D_8011B3FC[4] = {2, 0, 0, 0};
u8 D_8011B400[4] = {3, 0, 0, 0};
u8 D_8011B404[4] = {4, 0, 0, 0};
u8 D_8011B408[4] = {5, 0, 0, 0};
u8 D_8011B40C[4] = {6, 0, 0, 0};
u8 D_8011B410[4] = {7, 0, 0, 0};
u8 D_8011B414[4] = {8, 9, 0, 0};
u8 D_8011B418[4] = {9, 8, 11, 46};
u8 D_8011B41C[4] = {10, 0, 0, 0};
u8 D_8011B420[4] = {11, 46, 9, 8};
u8 D_8011B424[4] = {12, 0, 0, 0};
u8 D_8011B428[4] = {13, 0, 0, 0};
u8 D_8011B42C[4] = {14, 0, 0, 0};
u8 D_8011B430[4] = {15, 0, 0, 0};
u8 D_8011B434[4] = {16, 0, 0, 0};
u8 D_8011B438[4] = {35, 0, 0, 0};
u8 D_8011B43C[4] = {36, 0, 0, 0};
u8 D_8011B440[4] = {37, 0, 0, 0};
u8 D_8011B444[4] = {38, 0, 0, 0};
u8 D_8011B448[4] = {39, 0, 0, 0};
u8 D_8011B44C[4] = {40, 0, 0, 0};
u8 D_8011B450[4] = {41, 0, 0, 0};
u8 D_8011B454[4] = {42, 0, 0, 0};
u8 D_8011B458[4] = {45, 0, 0, 0};
ItemTagSlotEntry D_8011B45C[26] = {{1, D_8011B3F4}, {1, D_8011B3F8}, {1, D_8011B3FC}, {1, D_8011B400}, {1, D_8011B404},
    {1, D_8011B408}, {1, D_8011B40C}, {1, D_8011B410}, {2, D_8011B414}, {4, D_8011B418},
    {1, D_8011B41C}, {4, D_8011B420}, {1, D_8011B424}, {1, D_8011B428}, {1, D_8011B42C},
    {1, D_8011B430}, {1, D_8011B434}, {1, D_8011B438}, {1, D_8011B43C}, {1, D_8011B440},
    {1, D_8011B444}, {1, D_8011B448}, {1, D_8011B44C}, {1, D_8011B450}, {1, D_8011B454},
    {1, D_8011B458}};

ItemTagEntry* func_800D21D0(s32 item)
{
    return &D_8011AFB0[item - 0xC0];
}

s32 func_800D21F0(s32 item, s32 list)
{
    u8* ptr = D_8011B45C[list].slots;
    u8* end = D_8011B45C[list].count + ptr;

    for (; ptr < end; ptr++)
    {
        if (item == D_8012B2C0[*ptr])
        {
            return *ptr;
        }
    }
    return -1;
}

s32 func_800D225C(s32 list)
{
    u8* ptr = D_8011B45C[list].slots;
    u8* end = D_8011B45C[list].count + ptr;

    for (; ptr < end; ptr++)
    {
        if (D_8012B2C0[*ptr] == -1)
        {
            return *ptr;
        }
    }
    return -1;
}

s32 func_800D22C8(s32 list)
{
    return D_8011B45C[list].slots[0];
}

s32 func_800D22E0(ItemTagEntry* entry, s32 item)
{
    s32 result = 0;
    s32 slot;

    slot = func_800D21F0(item, entry->unk0);
    if (slot < 0)
    {
        slot = func_800D225C(entry->unk0);
    }
    if (slot < 0)
    {
        slot = func_800D22C8(entry->unk0);
    }
    if (slot >= 0)
    {
        result = func_800FA708((s32)entry->unk8, slot, entry->icon, entry->style);
        if (result != 0)
        {
            func_800FA9B4(slot, entry->unk6);
            D_8012B2C0[slot] = item;
        }
    }
    return result;
}

int func_800D2398(ItemTagEntry* entry, s32 item)
{
    s32 slot = func_800D21F0(item, entry->unk0);

    return slot >= 0 && func_800FA8E8(slot, entry->icon) == 1;
}

int func_800D23E8(ItemTagEntry* entry, s32 item)
{
    s32 slot = func_800D21F0(item, entry->unk0);

    return slot >= 0 && func_800FA874(slot, entry->icon) == 1;
}

void func_800D2438()
{
    s32 i;

    for (i = 0; i < 91; i++)
    {
        D_8011AFB0[i].unk4 = -1;
        D_8011AFB0[i].unk6 = 0;
        D_8011AFB0[i].unk8 = 0.0f;
    }
    for (i = 0; i < 0x30; i++)
    {
        D_8012B2C0[i] = -1;
    }
}

s32 func_800D2498(s32 item, s32 value, s32 arg2)
{
    ItemTagEntry* entry = func_800D21D0(item);

    entry->unk4 = value;
    entry->unk8 = value;
    entry->unk6 = arg2;
    return func_800D22E0(entry, item);
}

s32 func_800D24E8(s32 item, s32 value, s32 arg2)
{
    s32 result;
    ItemTagEntry* entry = func_800D21D0(item);

    if (entry->unk4 < 0)
    {
        return func_800D2498(item, value, arg2);
    }
    entry->unk4 = value;
    entry->unk6 = arg2;
    result = func_800D22E0(entry, item);
    if (result == 0)
    {
        entry->unk8 = entry->unk4;
    }
    return result;
}

void func_800D2574(void)
{
    f32 dt = time_getDelta();
    ItemTagEntry* entry;
    s32 item;
    s32 slot;
    s32 i;
    f32 diff;
    f32 sign;
    f32 step;

    for (i = 0; i < 91; i++)
    {
        entry = &D_8011AFB0[i];
        item = i + 0xC0;
        slot = func_800D21F0(item, entry->unk0);
        if (slot < 0)
        {
            continue;
        }
        if (func_800FA8E8(slot, entry->icon) != 1)
        {
            D_8012B2C0[slot] = -1;
            continue;
        }
        if (func_800FA874(slot, entry->icon) == 0)
        {
            continue;
        }
        if ((s32)entry->unk8 == entry->unk4)
        {
            continue;
        }
        diff = entry->unk4 - entry->unk8;
        sign = (diff >= 0.0f) ? 1.0f : -1.0f;
        step = ((((diff < 8.0f) ? 8.0f : diff) * dt) > 1.0f) ? 1.0f : ((diff < 8.0f) ? 8.0f : diff) * dt;
        entry->unk8 = entry->unk8 + sign * step;
        func_800D22E0(entry, item);
    }
}

void func_800D2748(s32 item, s32 icon)
{
    func_800D21D0(item)->icon = icon;
}

void func_800D2770(s32 item, s32 value)
{
    ItemTagEntry* entry = func_800D21D0(item);

    entry->unk4 = value;
    entry->unk8 = value;
}

s32 func_800D27A4(s32 item)
{
    return func_800D21D0(item)->icon;
}

s32 func_800D27C8(s32 item)
{
    return func_800D21F0(item, func_800D21D0(item)->unk0);
}

s32 func_800D27F4(s32 arg0)
{
    return func_800D23E8(func_800D21D0(arg0),arg0);
}

s32 func_800D2820(s32 arg0)
{
    return func_800D2398(func_800D21D0(arg0),arg0);
}

int func_800D284C(s32 item)
{
    ItemTagEntry* entry = func_800D21D0(item);
    s32 slot = func_800D21F0(item, entry->unk0);

    return slot >= 0 && func_800FA818(slot, entry->icon) == 1;
}

s32 func_800D28A0(s32 item)
{
    s32 slot = func_800D21F0(item, func_800D21D0(item)->unk0);

    if (slot >= 0)
    {
        func_800FAA74(slot);
        return TRUE;
    }
    return FALSE;
}

u32 func_800D28E8(s32 item)
{
    return func_800D21D0(item)->style;
}
