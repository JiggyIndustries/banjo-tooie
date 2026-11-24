#include "core2/1EAAD80.h"

typedef struct {
    s16 unk0[];
}Inventory;
typedef struct {
    Inventory* inventory;
    s32 unk4;
}UNKD_8012B250;

extern UNKD_8012B250 D_8012B250;

typedef struct {
    s16 *counts;
    s32 side;
} G_D154C;
typedef struct {
    s16 hud_id;
    s16 capacity;
} S8011AF50;
extern s16 D_8011AF52[][2];

s32 inventory_getIndex(s32 arg0);
void inventory_setValue(s32 index, s32 value);

// TU-NOTE: the .data of this file is defined here in C, values taken from the ROM.
// Linker symbols (undefined_syms.us.txt): D_8011AE5B = D_8011AE50 + 0xB,
// D_8011AE76 = D_8011AE74 + 0x2, D_8011AF52 = D_8011AF50 + 0x2.
u8 D_8011AE50[11] = {0x3, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0};
static u32 D_8011AE50_rest[1] = {0x1020304};
u32 D_8011AE60[1] = {0x0};
u32 D_8011AE64[2] = {0x170001, 0xA0001};
u32 D_8011AE6C[2] = {0xB0001, 0x470001};
u32 D_8011AE74[4] = {0xB0001, 0x43FA0000, 0x443B8000, 0xFFFF9603};
u32 D_8011AE84[32] = {
    0x130001, 0x43FA0000, 0x443B8000, 0xFFFF9603, 0x140001, 0x43FA0000, 0x443B8000, 0xFFFF9603,
    0x170001, 0x43FA0000, 0x443B8000, 0xFFFF9603, 0x1F0001, 0x43FA0000, 0x443B8000, 0xFFFF9603,
    0x250001, 0x43FA0000, 0x443B8000, 0xFFFF9603, 0x2D0001, 0x43FA0000, 0x443B8000, 0xFFFF9603,
    0x3B0001, 0x43FA0000, 0x443B8000, 0xFFFF9603, 0x3E0001, 0x43FA0000, 0x443B8000, 0xFFFF9603};
u32 D_8011AF04[9] = {0x1F4, 0x250, 0x222, 0x23F, 0x2DB, 0x2FC, 0x44F, 0x13F, 0x50C};
u32 D_8011AF28[10] = {0x221, 0x2AA, 0x23B, 0x250, 0x2F4, 0x0, 0x0, 0x509, 0x510, 0x0};
u8 D_8011AF50[96] = {0x0, 0xD1, 0x0, 0x64, 0x0, 0xD2, 0x0, 0x32, 0x0, 0xD3, 0x0, 0x32, 0x0, 0xD4,
                     0x0, 0x19, 0x0, 0xD5, 0x0, 0xA,  0x1, 0x1A, 0x0, 0x0,  0x0, 0xD7, 0x0, 0x64,
                     0x0, 0xD8, 0x0, 0xA,  0x0, 0xD9, 0x0, 0x10, 0x0, 0xDA, 0x0, 0x19, 0x0, 0xDB,
                     0x0, 0x19, 0x0, 0xDC, 0x0, 0x5,  0x0, 0xDD, 0x0, 0x5,  0x0, 0xDE, 0x0, 0x4,
                     0x0, 0xDF, 0x0, 0x1E, 0x0, 0xE0, 0x0, 0x1,  0x0, 0xED, 0x0, 0x2,  0x1, 0x8,
                     0x0, 0x1,  0x1, 0x9,  0x0, 0x2,  0x1, 0xC,  0x0, 0x1,  0x1, 0xD,  0x0, 0x1,
                     0x0, 0x0,  0x0, 0x0,  0x0, 0x0,  0x0, 0x0,  0x0, 0x0,  0x0, 0x0};

//Make the code for inventory_getValue the starting values for the inventory
void inventory_init()
{
    s32 index;
    for (index = 0; index < 0x15; index++)
    {
        D_8012B250.inventory->unk0[index] = ((s16*)&inventory_getValue)[index * 0x4];
    }
}

void inventory_setup(void)
{
    D_8012B250.unk4 = 0;
    D_8012B250.inventory = heap_alloc_sided(0x2A, D_8012B250.unk4);
    inventory_init();
}

void func_800D154C(void)
{
    Inventory* sp1C;

    if (func_8001210C(0x3FF) == 0x1FF)
    {
        sp1C = D_8012B250.inventory;
        D_8012B250.unk4++;
        if (D_8012B250.unk4 == 3)
        {
            D_8012B250.unk4 = 0;
        }
        D_8012B250.inventory = heap_alloc_sided(0x2A, D_8012B250.unk4);
        rare_memcpy(D_8012B250.inventory, sp1C, 0x2A);
        heap_free(sp1C);
    }
}

void inventory_defrag(void) 
{
    if (D_8012B250.inventory != 0)
    {
        D_8012B250.inventory = defrag(D_8012B250.inventory);
    }
}

void inventory_free(void)
{
    heap_free(D_8012B250.inventory);
    D_8012B250.inventory = NULL;
}


// Matching: the line breaks in this function are needed for the match.
void func_800D162C(void)
{
    s32 counts_off;
    u8 *entry;
    s32 key_off;
    do { entry = D_8011AF50; counts_off = 0; key_off = 0; do { func_800D2770(*(s16 *) entry, *(s16 *) ((u8 *) (*(G_D154C *)&D_8012B250).counts + counts_off) ^ *(s16 *) ((u8 *) &inventory_getValue + key_off)); counts_off += 2; entry += 4; key_off += 8; } while (counts_off != 0x2A); } while (0);
}

s32 inventory_getIndex(s32 arg0)
{
    return arg0 - 0x40;
}


// Stores a count, clamped to 0..capacity (-2 = infinite, stored as 999).
void inventory_setValue(s32 index, s32 value)
{
    s16 capacity;
    s32 entry_off;

    entry_off = index * 4;
    // Matching: the doubled (u8 *) cast is needed for the match.
    capacity = *(s16 *) ((u8 *) (u8 *) D_8011AF52 + entry_off);
    if (capacity == -2) {
        *(s16 *) ((u8 *) (*(G_D154C *)&D_8012B250).counts + index * 2) =
            *(s16 *) ((u8 *) inventory_getValue + entry_off * 2) ^ 0x3E7;
        return;
    }
    if (value < 0) {
        value = 0;
    }
    if (capacity >= 0 && capacity < value) {
        value = capacity;
    }
    *(s16 *) ((u8 *) (*(G_D154C *)&D_8012B250).counts + index * 2) =
        *(s16 *) ((u8 *) inventory_getValue + entry_off * 2) ^ value;
}

void inventory_addValue(s32 item_id, s32 delta)
{
    s32 index;
    index = inventory_getIndex(item_id);
    inventory_setValue(index,
                  ((*(G_D154C *)&D_8012B250).counts[index] ^ ((s16 *) &inventory_getValue)[index * 4]) + delta);
    func_800D24E8(((s16(*)[2]) D_8011AF50)[index][0],
                  (*(G_D154C *)&D_8012B250).counts[index] ^ ((s16 *) &inventory_getValue)[index * 4], 0);
}

void inventory_decrementValue(s32 inventoryId)
{
    inventory_addValue(inventoryId, -1);
}

void inventory_showValue(s32 inventoryId)
{
    inventory_addValue(inventoryId,0);
}

void inventory_incrementValue(s32 inventoryId)
{
    inventory_addValue(inventoryId,1);
}

void func_800D1864(u32 item_id, u32 count, u32 unk_2)
{
    s32 index;
    index = inventory_getIndex(item_id);
    inventory_setValue(index, count);
    if (unk_2 != 0) {
        func_800D2498(((S8011AF50 *) D_8011AF50)[index].hud_id,
                      (*(G_D154C *)&D_8012B250).counts[index] ^ ((s16 *) &inventory_getValue)[index * 4],
                      ((S8011AF50 *) D_8011AF50)[index].capacity);
        return;
    }
    func_800D2770(((S8011AF50 *) D_8011AF50)[index].hud_id,
                  (*(G_D154C *)&D_8012B250).counts[index] ^ ((s16 *) &inventory_getValue)[index * 4]);
}

void func_800D192C(s32 inventoryId, u32 arg1)
{
    func_800D1864(inventoryId, inventory_getValue(inventoryId), arg1);
}

// Sets the capacity of an item (-2 = infinite); fill also sets the count to the capacity.
void func_800D1960(s32 item_id, s32 capacity, s32 fill)
{
    s32 index;
    s32 count;
    index = inventory_getIndex(item_id);
    // Matching: the empty block is needed for the match.
    if (capacity > 0) {
    } else if (capacity != -2) {
        capacity = 1;
    }
    *(s16 *) ((u8 *) D_8011AF52 + index * 4) = capacity;
    if (fill != 0) {
        count = func_800D1A6C(item_id);
    } else {
        count = (*(G_D154C *)&D_8012B250).counts[index] ^ ((s16 *) &inventory_getValue)[index * 4];
    }
    inventory_setValue(index, count);
}

// Returns the current count of an item (999 if infinite).
s32 inventory_getValue(item_id)
s32 item_id;
{
    s32 index;
    index = inventory_getIndex(item_id);
    if (D_8011AF52[index][0] == -2)
        return 999;
    return (*(G_D154C *)&D_8012B250).counts[index] ^ ((s16 *) &inventory_getValue)[index * 4];
}


u32 func_800D1A6C(item_id)
u32 item_id;
{
    u32 index;
    s16 capacity;
    index = inventory_getIndex(item_id);
    capacity = *((s16 *) ((((char *) D_8011AF50) + (index * 4)) + 2));

if (capacity != -2) {
    if (capacity == -1) {
        return 0x32;
    }
}

else
{
    return 999;
}
return *((s16 *) ((((char *) D_8011AF50) + (index * 4)) + 2));

}

s32 func_800D1ACC(s32 arg0)
{
    switch (arg0)
    {
    case 0x40:
        return 100;
    case 0x41:
        return 50;
    case 0x42:
        return 50;
    case 0x43:
        return 25;
    case 0x44:
        return 10;
    case 0x46:
        return 100;
    case 0x47:
        return 10;
    }
    return 0;
}

s32 func_800D1B34(s32 arg0)
{
    switch (arg0)
    {
    case 0x29F:
        return 0x48;
    case 0x523:
        return 0x54;
    case 0x1D9:
        return 0x4F;
    case 0x3CA:
        return 0x4B;
    case 0x3CB:
        return 0x4C;
    case 0x40D:
    case 0x481:
        return 0x50;
    case 0x4E2:
        return 0x4D;
    case 0x4E3:
        return 0x4A;
    case 0x4E4:
        return 0x4E;
    case 0x4BA:
    case 0x4D7:
        return 0x51;
    case 0x515:
    case 0x516:
        return 0x52;
    case 0x4B7:
        return 0x49;
    default:
        return 0;
    }
}

s32 inventory_hasZeroItems(s32 inventoryId)
{
    return inventory_getValue(inventoryId) == 0;
}

s32 func_800D1C5C(u32 index)
{
    return (s32) *(s16 *) &D_8011AE50[index * 4];
}

s32 func_800D1C70() 
{
    return 0x2A;
}

void func_800D1C78(u8* arg0, u32 arg1)
{
    s32 i;
    s32 count;
    s32 value;

    inventory_init();
    count = arg1 / 2;
    if (count > 0x15)
    {
        count = 0x15;
    }
    for (i = 0; i < count; i++)
    {
        value = (arg0[i * 2] << 8) | arg0[i * 2 + 1];
        D_8012B250.inventory->unk0[i] = ((s16*)&inventory_getValue)[i * 4] ^ value;
    }
}

void func_800D1DFC(u8* arg0)
{
    s32 i;

    for (i = 0; i < 0x15; i++)
    {
        arg0[i * 2] = ((D_8012B250.inventory->unk0[i] ^ ((s16*)&inventory_getValue)[i * 4]) >> 8) & 0xFF;
        arg0[i * 2 + 1] = (D_8012B250.inventory->unk0[i] ^ ((s16*)&inventory_getValue)[i * 4]) & 0xFF;
    }
}

s32 func_800D1F34(u8* arg0, s32 arg1)
{
    s32 offset;
    u32 length;
    s32 count;
    s32 val;

    if (_glgamedata_entrypoint_3(arg0, 4, &offset, &length))
    {
        arg1 -= 0x40;
        count = length / 2;
        if (count < arg1)
        {
            return -1;
        }
        val = ((arg0 + offset)[arg1 * 2] << 8) | (arg0 + offset)[arg1 * 2 + 1];
        return val;
    }
    return -1;
}
