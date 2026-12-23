#include "gc/gamefix.h"

void gcgamefix_entrypoint_0(void)
{
    func_808000D0_gcgamefix();
    func_8080011C_gcgamefix();
    func_80800164_gcgamefix();
    inventory_setValueWithHud(ITEM_4B_BURGER, 0, 0);
    inventory_setValueWithHud(ITEM_4C_FRIES, 0, 0);
}

void gcgamefix_entrypoint_1(s32 arg0)
{
    u32 i;

    for (i = 0; i < 9; i++) 
    {
        //Get the number of Jinjos collected for a certain type
        if (collectable_getNumJinjoCollectedColor(i) == collectable_getNumJinjoOfColor(i))
        {
            //Check if we've collected the associated jiggy
            if (collectable_isCollected(i + JIGGY_51_IOH_JV_JINJO_FAMILY_WHITE, TYPE_1_JIGGY) == 0)
            {
                //Set Jiggy Collected
                collectable_setJiggySpawnedAndCollected(i + JIGGY_51_IOH_JV_JINJO_FAMILY_WHITE, TYPE_1_JIGGY, 1U);
            }
        }
    }
}

void func_808000D0_gcgamefix(void)
{
    //If canary Mary has been freed
    if (flag_getValue(FLAG_066_GGM_CANARY_MARY_FREED) != 0)
    {
        //Set Canary Mary Ready to Race Flag
        flag_setValueTrue(FLAG_507_GGM_CANARY_MARY_FREED_READY_TO_RACE);
    }
    //Check if the cheato page from Canary Mary Race 2 was spawned
    if (collectable_isSpawned(CHEATO_PAGE_4_GGM_CANARY_MARY, TYPE_4_CHEATO) != 0)
    {
        //Set Canary Mary In CCL
        flag_setValueTrue(FLAG_504_CCL_CANARY_MARY_ARRIVED);
    }
}

void func_8080011C_gcgamefix(void)
{
    if (flag_getValue(FLAG_4FC_MUMBO_MAGIC_LEVITATE_GGM_JIGGY_BOULDER) != 0)
    {
        flag_setValueTrue(FLAG_4FD_GGM_JIGGY_BOULDER_IN_CRUSHING_SHED);
    }
    if (flag_getValue(FLAG_4FF_GGM_JIGGY_BOULDER_CRUSHED) != 0)
    {
        flag_setValueTrue(FLAG_500_GGM_CRUSHED_BOULDER_OUT_OF_CHUTE_CUTSCENE);
    }
}

void func_80800164_gcgamefix(void)
{
    //Check if we've given dippy water but didnt get the reward
    if ((flag_getValue(FLAG_327_TDL_DIPPYS_POOL_FULL) != 0) && (collectable_isCollected(JIGGY_2A_TDL_DIPPY, TYPE_1_JIGGY) == 0))
    {
        //Give the dippy reward
        collectable_setJiggySpawnedAndCollected(JIGGY_2A_TDL_DIPPY, TYPE_1_JIGGY, 1);
    }
}
