#include "core2/cheat.h"

typedef struct {
    /* 0x0 */ u16 typeableFlag;  // set when Cheato gives the code; 0 for codes that need no page
    /* 0x2 */ u16 availableFlag; // set once the code is entered, which lists the cheat in the menu
    /* 0x4 */ u16 activeFlag;    // set while the cheat is turned on
    /* 0x6 */ u16 portrait;      // shown beside the cheat in the menu
} CheatEntry;

typedef struct {
    /* 0x0 */ s16 inventoryId;
    /* 0x2 */ s16 ability;
} CheatItemEntry;

// By cheat number, from 1.
// D_8011B5C0
CheatEntry sCheats[12] = {
    {FLAG_06C_CHEAT_FEATHERS_TYPEABLE, FLAG_071_CHEAT_FEATHERS_AVAILABLE, FLAG_534_CHEAT_FEATHERS_ACTIVE, ZOOMBOX_SPRITE_0A_HUD_RED_FEATHER_NEST},
    {FLAG_06D_CHEAT_EGGS_TYPEABLE, FLAG_072_CHEAT_EGGS_AVAILABLE, FLAG_535_CHEAT_EGGS_ACTIVE, ZOOMBOX_SPRITE_05_HUD_NORMAL_EGG_NEST},
    {FLAG_06E_CHEAT_FALLPROOF_TYPEABLE, FLAG_073_CHEAT_FALLPROOF_AVAILABLE, FLAG_536_CHEAT_FALLPROOF_ACTIVE, ZOOMBOX_SPRITE_02_HUD_HEALTH},
    {FLAG_06F_CHEAT_HONEYBACK_TYPEABLE, FLAG_074_CHEAT_HONEYBACK_AVAILABLE, FLAG_537_CHEAT_HONEYBACK_ACTIVE, ZOOMBOX_SPRITE_02_HUD_HEALTH},
    {FLAG_070_CHEAT_JUKEBOX_TYPEABLE, FLAG_075_CHEAT_JUKEBOX_AVAILABLE, FLAG_538_CHEAT_JUKEBOX_ACTIVE, ZOOMBOX_SPRITE_55_JOLLY_ROGER},
    {FLAG_076_CHEAT_GETJIGGY_TYPEABLE, FLAG_077_CHEAT_GETJIGGY_AVAILABLE, FLAG_539_CHEAT_GETJIGGY_ACTIVE, ZOOMBOX_SPRITE_01_HUD_JIGGY},
    {0x0, FLAG_078_CHEAT_SUPERBANJO_AVAILABLE, FLAG_53A_CHEAT_SUPERBANJO_ACTIVE, ZOOMBOX_SPRITE_0C_BANJO},
    {0x0, FLAG_079_CHEAT_SUPERBADDY_AVAILABLE, FLAG_53B_CHEAT_SUPERBADDY_ACTIVE, ZOOMBOX_SPRITE_22_GRUNTY},
    {0x0, FLAG_07A_CHEAT_HONEYKING_AVAILABLE, FLAG_53C_CHEAT_HONEYKING_ACTIVE, ZOOMBOX_SPRITE_02_HUD_HEALTH},
    {0x0, FLAG_042_CHEAT_NESTKING_AVAILABLE, FLAG_53D_CHEAT_NESTKING_ACTIVE, ZOOMBOX_SPRITE_0B_HUD_GOLD_FEATHER_NEST},
    {0x0, FLAG_04B_CHEAT_JIGGYWIGGY_SPECIAL_AVAILABLE, FLAG_04C_CHEAT_JIGGYWIGGY_SPECIAL_ACTIVE, ZOOMBOX_SPRITE_97_JIGGYWIGGY},
    {FLAG_5A4_CHEAT_HOMING_TYPEABLE, FLAG_446_CHEAT_HOMING_AVAILABLE, FLAG_5A3_CHEAT_HOMING_ACTIVE, ZOOMBOX_SPRITE_CB_HEGGY},
};
// D_8011B620
CheatItemEntry sCheatItemAbilities[8] = {{ITEM_40_NORMAL_EGGS, ABILITY_06_BK_USE_EGGS}, {ITEM_41_FIRE_EGGS, ABILITY_2C_EGGS_FIRE}, {ITEM_42_ICE_EGGS, ABILITY_2F_EGGS_ICE}, {ITEM_43_GRENADE_EGGS, ABILITY_2D_EGGS_GRENADE}, {ITEM_44_CLOCKWORK_KAZOOIE_EGGS, ABILITY_2E_EGGS_CLOCKWORK}, {ITEM_46_RED_FEATHER, ABILITY_09_BK_FLYING}, {ITEM_47_GOLD_FEATHER, ABILITY_12_BK_WONDERWING}, {0, 0}};

// func_800D3DD0
s32 cheat_isTypeable(s32 arg0)
{
    u16 flag = sCheats[arg0 - 1].typeableFlag;

    if (flag != 0) {
        return flag_getValue(flag);
    }
    return FALSE;
}

// func_800D3E14
s32 cheat_isAvailable(s32 arg0)
{
    return flag_getValue(sCheats[arg0 - 1].availableFlag);
}

s32 cheat_isActive(u32 arg0)
{
    return flag_getValue(sCheats[arg0 - 1].activeFlag);
}

// Whether the cheat's code can be entered: not entered yet, and given by Cheato if it has a page.
// func_800D3E6C
s32 cheat_canEnter(s32 cheat)
{
    u16 unlock_flag;
    if (cheat_isAvailable(cheat)) {
        return 0;
    }
    unlock_flag = sCheats[cheat - 1].typeableFlag;
    if (unlock_flag) {
        return flag_getValue(unlock_flag);
    }
    return 1;
}

// func_800D3EC8
s32 cheat_isNotAvailable(s32 arg0)
{
    if (cheat_isAvailable(arg0)) {
        return FALSE;
    }
    return TRUE;
}

// func_800D3EF4
void cheat_setTypeable(s32 arg0)
{
    u16 flag = sCheats[arg0 - 1].typeableFlag;

    if (flag != 0) {
        flag_setValueTrue(flag);
    }
}

// func_800D3F2C
void cheat_setAvailable(s32 arg0)
{
    flag_setValueTrue(sCheats[arg0 - 1].availableFlag);
}

// Turns a cheat on or off; HONEYKING fills the health as it comes on.
// func_800D3F58
void cheat_setActive(s32 arg0, s32 arg1)
{
    flag_setValue(sCheats[arg0 - 1].activeFlag, arg1);
    if (arg0 == CHEAT_9_HONEYKING && arg1) {
        character_affectCurrentHealth(character_getActiveIndex(), 999);
    }
}

// func_800D3FC0
u16 cheat_getPortrait(s32 arg0)
{
    return sCheats[arg0 - 1].portrait;
}

// Sets each egg and feather capacity from the active cheats: infinite (NESTKING), doubled (EGGS, FEATHERS)
// or normal. arg0 also fills them and pops their counters; a file loading passes 0, the Cheato menu 1.
// func_800D3FD4
void cheat_applyItemMaxCounts(u32 arg0)
{
    s32 sp2C = FALSE;
    s32 sp28 = FALSE;
    s32 sp24 = FALSE;

    if (cheat_isActive(CHEAT_A_NESTKING)) {
        cheat_setItemInfinite(ITEM_40_NORMAL_EGGS, arg0);
        cheat_setItemInfinite(ITEM_41_FIRE_EGGS, arg0);
        cheat_setItemInfinite(ITEM_42_ICE_EGGS, arg0);
        cheat_setItemInfinite(ITEM_43_GRENADE_EGGS, arg0);
        cheat_setItemInfinite(ITEM_44_CLOCKWORK_KAZOOIE_EGGS, arg0);
        cheat_setItemInfinite(ITEM_46_RED_FEATHER, arg0);
        cheat_setItemInfinite(ITEM_47_GOLD_FEATHER, arg0);
        sp2C = sp28 = sp24 = TRUE;
    } else {
        if (cheat_isActive(CHEAT_2_EGGS)) {
            cheat_setItemMaxCountDoubled(ITEM_40_NORMAL_EGGS, arg0);
            cheat_setItemMaxCountDoubled(ITEM_41_FIRE_EGGS, arg0);
            cheat_setItemMaxCountDoubled(ITEM_42_ICE_EGGS, arg0);
            cheat_setItemMaxCountDoubled(ITEM_43_GRENADE_EGGS, arg0);
            cheat_setItemMaxCountDoubled(ITEM_44_CLOCKWORK_KAZOOIE_EGGS, arg0);
            sp2C = sp28 = TRUE;
        }
        if (cheat_isActive(CHEAT_1_FEATHERS)) {
            cheat_setItemMaxCountDoubled(ITEM_46_RED_FEATHER, arg0);
            cheat_setItemMaxCountDoubled(ITEM_47_GOLD_FEATHER, arg0);
            sp2C = TRUE;
            sp24 = TRUE;
        }
    }
    if (!sp2C) {
        cheat_setItemMaxCountDefault(ITEM_40_NORMAL_EGGS, arg0);
        cheat_setItemMaxCountDefault(ITEM_41_FIRE_EGGS, arg0);
        cheat_setItemMaxCountDefault(ITEM_42_ICE_EGGS, arg0);
        cheat_setItemMaxCountDefault(ITEM_43_GRENADE_EGGS, arg0);
        cheat_setItemMaxCountDefault(ITEM_44_CLOCKWORK_KAZOOIE_EGGS, arg0);
        cheat_setItemMaxCountDefault(ITEM_46_RED_FEATHER, arg0);
        cheat_setItemMaxCountDefault(ITEM_47_GOLD_FEATHER, arg0);
        sp28 = sp24 = TRUE;
    }
    if (!arg0) {
        sp24 = FALSE;
        sp28 = FALSE;
    }
    cheat_updateItemHud(ITEM_40_NORMAL_EGGS, sp28);
    cheat_updateItemHud(ITEM_41_FIRE_EGGS, sp28);
    cheat_updateItemHud(ITEM_42_ICE_EGGS, sp28);
    cheat_updateItemHud(ITEM_43_GRENADE_EGGS, sp28);
    cheat_updateItemHud(ITEM_44_CLOCKWORK_KAZOOIE_EGGS, sp28);
    cheat_updateItemHud(ITEM_46_RED_FEATHER, sp24);
    cheat_updateItemHud(ITEM_47_GOLD_FEATHER, FALSE);
}

// The ability that uses an egg or feather item, 0x3C for an item with none.
// func_800D41D8
s32 cheat_getItemAbility(s32 arg0)
{
    s32 i;

    for (i = 0; i < 7; i++) {
        if (arg0 == sCheatItemAbilities[i].inventoryId) {
            return sCheatItemAbilities[i].ability;
        }
    }
    return 0x3C;
}

// Keeps the item's capacity and redraws its counter, popping it up when arg1 is set and the ability is learned.
// func_800D4298
void cheat_updateItemHud(s32 arg0, s32 arg1)
{
    s32 ability = cheat_getItemAbility(arg0);

    if (ability != 0x3C && !ability_getValue(ability)) {
        arg1 = FALSE;
    }
    inventory_refresh(arg0, arg1);
}

// func_800D42E8
void cheat_setItemInfinite(s32 arg0, s32 arg1)
{
    s32 ability = cheat_getItemAbility(arg0);

    if (ability != 0x3C && !ability_getValue(ability)) {
        arg1 = FALSE;
    }
    inventory_setMaxCount(arg0, -2, arg1);
}

// func_800D433C
void cheat_setItemMaxCountDefault(s32 arg0, s32 arg1)
{
    s32 ability = cheat_getItemAbility(arg0);

    if (ability != 0x3C && !ability_getValue(ability)) {
        arg1 = FALSE;
    }
    inventory_setMaxCount(arg0, inventory_getDefaultMaxCount(arg0), arg1);
}

// func_800D4398
void cheat_setItemMaxCountDoubled(s32 arg0, s32 arg1)
{
    s32 ability = cheat_getItemAbility(arg0);

    if (ability != 0x3C && !ability_getValue(ability)) {
        arg1 = FALSE;
    }
    inventory_setMaxCount(arg0, inventory_getDefaultMaxCount(arg0) * 2, arg1);
}
