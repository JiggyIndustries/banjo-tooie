#include "core2/health.h"


u8 D_80127090[16];

// TU-NOTE: this .rodata holds constants used by ba/modelappendages.c. They follow that file's literals in the ROM,
// so they cannot live there: IDO places a file's const objects before its literals. This is the next file in link
// order without .rodata of its own.
const f32 D_80125490[1] = {0.65f};

void func_800A1240(TransformationId arg0)
{

    D_80127090[9] = transformation_getIcon(arg0);
    D_80127090[6] = arg0;
    func_800D2748(0xCF, D_80127090[9]);
    func_800D2748(0xCD, D_80127090[9]);
}

// Redraws the health counter of the active transformation, popping it up when arg0 is set; HONEYKING hides it.
// func_800A1294
void player_updateHealthHud(s32 arg0)
{
    TransformationId activeTransformation;
    u32 maxHealth;

    if ((D_80127090[4] == 0) && (game_isMultiplayer() == 0)
        && (flag_getValue(FLAG2_6B6_TOWER_OF_TRAGEDY_QUIZ_ACTIVE) == 0)
        && (cheat_isActive(9U) == 0) && (D_80127090[7] == 0))
    {
        activeTransformation = activePlayer_getTransformation();
        maxHealth = transformation_getMaxHealth(activeTransformation);
        if (maxHealth != 0)
        {
            if (arg0 != 0)
            {
                func_800D2498(0xCF, transformation_getCurrentHealth(activeTransformation), maxHealth);
                return;
            }
            func_800D24E8(0xCF, transformation_getCurrentHealth(activeTransformation), maxHealth);
        }
    }
}

void func_800A1364(void)
{
    D_80127090[1] = 0;
    D_80127090[0] = 0;
    transformation_setAllMaxHealth();
    func_800A1240(func_8009E958());
}

void func_800A13A0(void) {
    D_80127090[0] = 1;
}

void func_800A13B0(s32 arg0)
{
    D_80127090[2] = _gcsectionDll_entrypoint_3(_gcsectionDll_entrypoint_2(arg0), 0x1000);
    D_80127090[1] = 0;
    if (func_800F8B64() != 0)
    {
        D_80127090[1] = 1;
        D_80127090[3] = 1;
    }
    if (func_800F99E8() != 0)
    {
        D_80127090[1] = 1;
    }
    D_80127090[4] = 1;
    if (_gcsectionDll_entrypoint_3(_gcsectionDll_entrypoint_2(arg0), 0x1000) != 0) {
        D_80127090[5] = 1;
        return;
    }
    D_80127090[5] = 0;
}

void func_800A1450(void)
{
    s32 updateHealth;
    s32 health;
    s32 hidden;

    updateHealth = FALSE;
    if (D_80127090[3] != 0)
    {
        func_800D5034(0, activePlayer_getTransformation());
        D_80127090[3] = 0;
    }
    if (D_80127090[0] != 0)
    {
        if ((func_80090128() != 0) && (D_80127090[2] == 0))
        {
            D_80127090[1] = 1;
        }
        D_80127090[0] = 0;
    }
    if (D_80127090[4] != 0)
    {
        func_800A1240(activePlayer_getTransformation());
        D_80127090[4] = 0;
    }
    if (D_80127090[1] != 0)
    {
        if (func_800C95D4() != 0)
        {
            updateHealth = TRUE;
            D_80127090[1] = 0;
        }
    }
    else
    {
        health = transformation_getCurrentHealth(activePlayer_getTransformation());
        if ((health != 0) && (health < 3))
        {
            updateHealth = TRUE;
        }
    }
    if (D_80127090[7] != 0)
    {
        updateHealth = FALSE;
        func_800A1624(0);
        func_800CE864(1);
        hudtimer_showAirMeter(0);
        hidden = func_800D2820(0xCF) || func_800D2820(0xCD);
        if (D_80127090[8] != 0x11)
        {
            func_800D284C(0xC9);
            hidden |= func_800D2820(0xC9);
        }
        if (!hidden)
        {
            s32 state = D_80127090[7];

            D_80127090[7] = 0;
            if (state == 1)
            {
                func_800A1240(D_80127090[8]);
                player_updateHealthHud(1);
                D_80127090[8] = 0;
            }
            else
            {
                D_80127090[6] = 0;
            }
        }
    }
    if ((func_80090128() != 0) && updateHealth && (D_80127090[5] == 0))
    {
        player_updateHealthHud(0);
    }
}

void func_800A1618(s32 arg0) {
    D_80127090[2] = arg0;
}

void func_800A1624(s32 arg0)
{
    if (arg0 != 0)
    {
        player_updateHealthHud(0);
        return;
    }
    func_800D284C(0xCF);
}

void func_800A1658(s32 arg0)
{
    if ((arg0 != D_80127090[6]) || ((D_80127090[8] != 0) && (arg0 != D_80127090[8])))
    {
        D_80127090[7] = 1;
        D_80127090[8] = arg0;
    }
}

void func_800A1694(void)
{
    D_80127090[7] = 2;
}

u8 func_800A16A4(void) {
    return D_80127090[7];
}

u8 func_800A16B0(void) {
    return D_80127090[9];
}

void func_800A16BC(s32 arg0)
{
    if (arg0 != 0)
    {
        D_80127090[5]++;
        return;
    }
    D_80127090[5]--;
}

void func_800A16F4(PlayerState* self)
{
    _batimer_set(self, 0xE, 3.0f);
}

s32 player_getCurrentHealth(PlayerState* self)
{
    if (self->deathmatch != NULL)
    {
        return func_800F9F04(self->unk184);
    }
    return transformation_getCurrentHealth(player_getTransformation(self));
}
s32 player_getMaxHealth(PlayerState* self)
{
    if (self->deathmatch != NULL)
    {
        return func_800F9F18(self->unk184);
    }
    return transformation_getMaxHealth(player_getTransformation(self));
}

void player_affectCurrentHealth(PlayerState* self, s32 arg1)
{
    TransformationId currentTransform;

    if (self->deathmatch != NULL)
    {
        func_800F9EC0(self->unk184, arg1);
        return;
    }
    currentTransform = player_getTransformation(self);
    if ((arg1 >= 0) || (D_80127090[2] == 0))
    {
        if (transformation_getMaxHealth(currentTransform))
        {
            if (cheat_isActive(9U))
            {
                arg1 = transformation_getMaxHealth(currentTransform);
            }
            transformation_affectCurrentHealth(currentTransform, arg1);
            player_updateHealthHud(0);
            if (cheat_isActive(4U))
            {
                _batimer_set(self, 0xE, 3.0f);
            }
        }
    }
}

void player_setCurrentHealth(PlayerState* self, s32 arg1)
{
    if (self->deathmatch != NULL)
    {
        func_800F9F2C(self->unk184, arg1);
        return;
    }
    transformation_setCurrentHealth(player_getTransformation(self), arg1);
    player_updateHealthHud(1);
}

void func_800A18C8(PlayerState* self, s32 arg1) {
    func_800F9F74(self->unk184, arg1);
}

void func_800A18E8(PlayerState* self)
{
    TransformationId transformation;
    u32 health;

    if (_batimer_decrement(self, 0xE))
    {
        transformation = player_getTransformation(self);
        health = transformation_getCurrentHealth(transformation);
        if ((health != 0) && ((s32)health < transformation_getMaxHealth(transformation)))
        {
            func_800FC660(8);
            player_affectCurrentHealth(self, 1);
        }
    }
}
