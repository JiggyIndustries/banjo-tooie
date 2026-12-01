#include "core2/inventory.h"

typedef struct {
    s16 *inventory; // counts, each xored with the code of inventory_getValue
    s32 heapSide; // the heap side the counts were last allocated on
}InventoryState;

// D_8012B250
InventoryState sInventory;

typedef struct {
    s16 hud_id;
    s16 capacity;
} InventoryItemInfo;

s32 inventory_getIndex(s32 arg0);
void inventory_setValue(s32 index, s32 value);

// D_8011AF50
InventoryItemInfo sInventoryItems[21] = {
    {0xD1, 100}, {0xD2, 50}, {0xD3, 50}, {0xD4, 25}, {0xD5, 10}, {0x11A, 0}, {0xD7, 100},
    {0xD8, 10}, {0xD9, 16}, {0xDA, 25}, {0xDB, 25}, {0xDC, 5}, {0xDD, 5}, {0xDE, 4},
    {0xDF, 30}, {0xE0, 1}, {0xED, 2}, {0x108, 1}, {0x109, 2}, {0x10C, 1}, {0x10D, 1}};

//Make the code for inventory_getValue the starting values for the inventory
void inventory_init(void)
{
    s32 index;
    for (index = 0; index < 0x15; index++)
    {
        sInventory.inventory[index] = ((s16*)&inventory_getValue)[index * 0x4];
    }
}

void inventory_setup(void)
{
    sInventory.heapSide = 0;
    sInventory.inventory = heap_alloc_sided(0x2A, sInventory.heapSide);
    inventory_init();
}

// Every 0x400 frames, copies the counts to a new block on the next heap side.
// func_800D154C
void inventory_relocate(void)
{
    s16 *sp1C;

    if (globalTimer_getTimeMasked(0x3FF) == 0x1FF)
    {
        sp1C = sInventory.inventory;
        sInventory.heapSide++;
        if (sInventory.heapSide == 3)
        {
            sInventory.heapSide = 0;
        }
        sInventory.inventory = heap_alloc_sided(0x2A, sInventory.heapSide);
        rare_memcpy(sInventory.inventory, sp1C, 0x2A);
        heap_free(sp1C);
    }
}

void inventory_defrag(void) 
{
    if (sInventory.inventory != 0)
    {
        sInventory.inventory = defrag(sInventory.inventory);
    }
}

void inventory_free(void)
{
    heap_free(sInventory.inventory);
    sInventory.inventory = NULL;
}


// func_800D162C
void inventory_updateHud(void)
{
    s32 i;
    for (i = 0; i < 0x15; i++) {
        func_800D2770(sInventoryItems[i].hud_id, sInventory.inventory[i] ^ ((s16 *) &inventory_getValue)[i * 4]);
    }
}

s32 inventory_getIndex(s32 arg0)
{
    return arg0 - ITEM_40_NORMAL_EGGS;
}


// Stores a count, clamped to 0..capacity (-2 = infinite, stored as 999).
void inventory_setValue(s32 index, s32 value)
{
    InventoryItemInfo *entry;
    s16 capacity;

    entry = &sInventoryItems[index];
    capacity = entry->capacity;
    if (capacity == -2) {
        sInventory.inventory[index] = ((s16 *) &inventory_getValue)[index * 4] ^ 0x3E7;
        return;
    }
    if (value < 0) {
        value = 0;
    }
    if (capacity >= 0 && capacity < value) {
        value = capacity;
    }
    sInventory.inventory[index] = ((s16 *) &inventory_getValue)[index * 4] ^ value;
}

void inventory_addValue(s32 item_id, s32 delta)
{
    s32 index;
    index = inventory_getIndex(item_id);
    inventory_setValue(index,
                  (sInventory.inventory[index] ^ ((s16 *) &inventory_getValue)[index * 4]) + delta);
    func_800D24E8(sInventoryItems[index].hud_id,
                  sInventory.inventory[index] ^ ((s16 *) &inventory_getValue)[index * 4], 0);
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

// func_800D1864
void inventory_setValueWithHud(u32 item_id, u32 count, u32 unk_2)
{
    s32 index;
    index = inventory_getIndex(item_id);
    inventory_setValue(index, count);
    if (unk_2 != 0) {
        func_800D2498(sInventoryItems[index].hud_id,
                      sInventory.inventory[index] ^ ((s16 *) &inventory_getValue)[index * 4],
                      sInventoryItems[index].capacity);
        return;
    }
    func_800D2770(sInventoryItems[index].hud_id,
                  sInventory.inventory[index] ^ ((s16 *) &inventory_getValue)[index * 4]);
}

// func_800D192C
void inventory_refresh(s32 inventoryId, u32 arg1)
{
    inventory_setValueWithHud(inventoryId, inventory_getValue(inventoryId), arg1);
}

// Sets the capacity of an item (-2 = infinite); fill also sets the count to the capacity.
// func_800D1960
void inventory_setMaxCount(s32 item_id, s32 capacity, s32 fill)
{
    s32 index;
    s32 count;
    index = inventory_getIndex(item_id);
    // Matching: the empty block is needed for the match.
    if (capacity > 0) {
    } else if (capacity != -2) {
        capacity = 1;
    }
    sInventoryItems[index].capacity = capacity;
    if (fill != 0) {
        count = inventory_getMaxCount(item_id);
    } else {
        count = sInventory.inventory[index] ^ ((s16 *) &inventory_getValue)[index * 4];
    }
    inventory_setValue(index, count);
}

// Returns the current count of an item (999 if infinite).
s32 inventory_getValue(s32 item_id)
{
    s32 index;
    index = inventory_getIndex(item_id);
    if (sInventoryItems[index].capacity == -2)
        return 999;
    return sInventory.inventory[index] ^ ((s16 *) &inventory_getValue)[index * 4];
}


// func_800D1A6C
u32 inventory_getMaxCount(u32 item_id)
{
    u32 index;
    s16 capacity;
    index = inventory_getIndex(item_id);
    capacity = sInventoryItems[index].capacity;

    if (capacity != -2) {
        if (capacity == -1) {
            return 0x32;
        }
    }

    else {
        return 999;
    }
    return sInventoryItems[index].capacity;
}

// func_800D1ACC
s32 inventory_getDefaultMaxCount(s32 arg0)
{
    switch (arg0)
    {
    case ITEM_40_NORMAL_EGGS:
        return 100;
    case ITEM_41_FIRE_EGGS:
        return 50;
    case ITEM_42_ICE_EGGS:
        return 50;
    case ITEM_43_GRENADE_EGGS:
        return 25;
    case ITEM_44_CLOCKWORK_KAZOOIE_EGGS:
        return 10;
    case ITEM_46_RED_FEATHER:
        return 100;
    case ITEM_47_GOLD_FEATHER:
        return 10;
    }
    return 0;
}

// func_800D1B34
s32 inventory_getInventIdFromPropId(PropId arg0)
{
    switch (arg0)
    {
    case PROP_29F_GLOWBO_HELD:
        return ITEM_48_GLOWBO;
    case PROP_523_MEGA_GLOWBO_HELD:
        return ITEM_54_MEGA_GLOWBO;
    case PROP_1D9_PICKUP_GOLD_RELIC:
        return ITEM_4F_GOLD_RELIC;
    case PROP_3CA_PICKUP_BURGER:
        return ITEM_4B_BURGER;
    case PROP_3CB_PICKUP_FRIES:
        return ITEM_4C_FRIES;
    case PROP_40D_BEANSTALK_SEED:
    case PROP_481_PICKUP_BEANSTALK_SEED:
        return ITEM_50_BEANSTALK_SEED;
    case PROP_4E2_PICKUP_BIG_TOP_TICKET:
        return ITEM_4D_BIG_TOP_TICKET;
    case PROP_4E3_PICKUP_CHEATO_PAGE:
        return ITEM_4A_CHEATO_PAGE;
    case PROP_4E4_PICKUP_DOUBLOON:
        return ITEM_4E_DOUBLOON;
    case PROP_4BA_BOGGY_FISH:
    case PROP_4D7_PICKUP_BOGGY_FISH:
        return ITEM_51_BOGGY_FISH;
    case PROP_515_PICKUP_BLUE_EGG:
    case PROP_516_PICKUP_PINK_EGG:
        return ITEM_52_SNS_EGG;
    case PROP_4B7_PICKUP_EMPTY_HONEYCOMB:
        return ITEM_49_EMPTY_HONEYCOMB;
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
    return sInventoryItems[index - ITEM_40_NORMAL_EGGS].hud_id;
}

s32 func_800D1C70(void) 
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
        sInventory.inventory[i] = ((s16*)&inventory_getValue)[i * 4] ^ value;
    }
}

void func_800D1DFC(u8* arg0)
{
    s32 i;

    for (i = 0; i < 0x15; i++)
    {
        arg0[i * 2] = ((sInventory.inventory[i] ^ ((s16*)&inventory_getValue)[i * 4]) >> 8) & 0xFF;
        arg0[i * 2 + 1] = (sInventory.inventory[i] ^ ((s16*)&inventory_getValue)[i * 4]) & 0xFF;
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
        arg1 -= ITEM_40_NORMAL_EGGS;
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
