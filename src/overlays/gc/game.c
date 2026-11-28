#include "gc/game.h"

void gcgame_entrypoint_0(s32 arg0) 
{
    joy_reset();
    rand_setInitSeed();
    func_800EBB5C();
    globalTimer_reset();
    flag_initBlock1();
    flag_initBlock2();
    bs_multiCharSetup();
    func_8009E8D4();
    func_800D2438();
    inventory_setup();
    itemscore_timeScores_clear();
    _gccollectDll_entrypoint_2();
    func_800CB618();
    minigameRecords_clear();
    hudtimer_clearSavedAir();
    func_800C7170();
    if (arg0 != 0) {
        //Load Save Data
        gameState_load();
        _gcgamefix_entrypoint_0();
    }
    func_800A1364();
    cheat_applyItemMaxCounts(0);
    inventory_updateHud();
}

void gcgame_entrypoint_1(void)
{
    func_800FE4E4();
    func_800CB610();
    _gccollectDll_entrypoint_3();
    inventory_free();
    //Do Nothing
    func_8009E8B4();
    func_800F8DD8();
    flag_freeBlocks();
}
