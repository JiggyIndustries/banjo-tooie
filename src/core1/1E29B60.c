#include "core1/1E29B60.h"
#include "core1/idle.h"

extern s32 core1_BSS_END;
extern s32 core1_BSS_START;
extern u8* D_8007E994;

// Main loop state: 1 runs the game.
// D_80043380
s32 sMainLoopState;
// State requested for the end of the frame, plus one; 0 for none.
// D_80043384
s32 sNextMainLoopState;
// D_80043388
MainThreadStack sMainThreadStack;
// D_80045788
OSThread sMainThread;
__OSThreadOddFpStorage D_80045938;
// D_800459C8
s32 gGlobalTimer;
// D_800459CC
s32 gBootMap;
// RDRAM size.
// D_800459D0
s32 sRamSize;
s32 D_800459D4;
u64 D_800459D8;
// D_UP, C_UP, D_DOWN, C_DOWN, D_LEFT, C_LEFT, D_RIGHT, C_RIGHT, A, B, Z, START. Unused?
s32 D_8003C9D0[13] = {9, 4, 10, 3, 11, 2, 12, 5, 0, 1, 6, 13, -1};
// D_8003CA04
char gBuildIdentifier[20] = "HjunkDire:667812";
void *D_8003CA18[8] = {
    rom_read_word,
    sprintf,
    sqrtf,
    n_alSndpNew,
    guOrtho,
    osEepromLongRead,
    osEepromLongWrite,
    NULL,
};

// func_80012030
void core1_main(s32 arg0) {
    bzero(&core1_BSS_START, (u8 *) &core1_BSS_END - (u8 *) &core1_BSS_START);
    osWritebackDCacheAll();
    osInitialize();
    initThread_create();
}

void func_8001207C(void) 
{
    func_800D5E74();
}

// Changes the main loop state.
// func_8001209C
void mainLoop_setState(s32 arg0)
{
    core1_15B30_sendMesg3ToRenderThread();
    viMgr_clearFramebuffers();
    if (sMainLoopState == 1)
    {
        game_free();
    }
    func_8001207C();
    sMainLoopState = arg0;
    if (sMainLoopState == 1)
    {
        game_init(gBootMap);
    }
}

// func_8001210C
s32 globalTimer_getTimeMasked(s32 arg0) {
    return gGlobalTimer & arg0;
}

// func_8001211C
s32 globalTimer_getTime(void) 
{
    return gGlobalTimer;
}

// func_80012128
void globalTimer_reset(void) {
    gGlobalTimer = 0;
}

// Restarts the game at the default boot map.
void func_80012134(void)
{
    setBootMap(_cosection_entrypoint_1());
    mainLoop_requestState(1);
}

// Restarts the game at the other boot map.
// Nothing calls it.
void func_80012164(void) {
    setBootMap(_cosection_entrypoint_0());
    mainLoop_requestState(1);
}

// Bytes from the end of core2 to the heap.
s32 func_80012194(void)
{
    return D_8007E994 - core2_VRAM_END;
}

u8 *func_800121AC(void) {
    return (core2_VRAM_END - (intptr_t) &core1_main) + 0xFFF21DD0;
}

void func_800121D0(void)
{
    s32 sp1C;
    s32 var_v1;
    sp1C = func_80012194();
    if (0) {}
    var_v1 = heap_get_size() + sp1C;
    while (var_v1 & 0xF)
    {
        var_v1 -= 1;
    }

}


// func_80012214
void core1_init(void)
{
    sRamSize = osGetMemSize();
    func_8001DDF0();
    init_crc_check();
    viMgr_init();
    func_8001E7E8();
    rarezip_init();
    overlay_load(0, core2_VRAM, core2_VRAM_END, core2_ROM_START, core2_ROM_END, core2_TEXT_START,
                  core2_TEXT_END, core2_DATA_START, core2_RODATA_END, core2_BSS_START,
                  core2_BSS_END);
    heap_setup(1);
    framebuffer_init();
    sMainThreadStack.unk400 = 0x01020304;
    sMainThreadStack.unk404 = 0x05060708;
    D_800459D8 = 0x0102030405060708ULL;
    func_801168F0();
    func_800815CC();
    depthbuffer_init();
    core1_15B30_init();
    func_800121D0();
    joy_thread_init();
    baMotor_init();
    audioManager_init();
    graphicsCache_init();
    func_800D66AC();
    func_800D5D70();
    func_800E692C();
    _gcstatusDll_entrypoint_0();
    func_800C929C();
    sMainLoopState = 0;
    gGlobalTimer = 0;
    func_800A5BE0();
    func_800D740C();
    setBootMap(_cosection_entrypoint_1());
    mainLoop_setState(1);
}

// func_800123B0
s32 core1_getRamSize(void)
{
    return sRamSize;
}

void func_800123BC(void) 
{
    if (game_update() != 0)
    {
        game_draw(0);
    }
    func_800A5D1C();
}

// func_800123F4
void mainLoop(void)
{
    func_8001207C();
    if ((sMainLoopState != 1) || (getGameMode() != 4))
    {
        gGlobalTimer += 1;
    }
    if (mainLoop_getState() == 1)
    {
        func_800A7D30();
    }
    joy_update();
    func_80018444();
    
    if (sMainLoopState == 1)
    {
        //
        func_800123BC();
    }
    func_8008160C(1);
    func_8001E010();
    if (func_800D9004() <= 0.05f)
    {
        do_crc_check();
    }
    if (sNextMainLoopState != 0)
    {
        mainLoop_setState(sNextMainLoopState - 1);
        sNextMainLoopState = 0;
    }
}

// func_800124EC
void mainThread_entry(void *param_0)
{
    core1_init();
    while (1)
    {
        mainLoop();
    }

}

// func_80012520
void mainLoop_requestState(s32 arg0) {
    sNextMainLoopState = arg0 + 1;
}

// func_80012530
s32 mainLoop_getState(void)
{
    return sMainLoopState;
}

// func_8001253C
void setBootMap(s32 arg0) {
    gBootMap = arg0;
}

// func_80012548
void mainThread_create(void) {
    func_8001DD28(&sMainThread, &D_80045938, THREAD_ID_MAIN, mainThread_entry, NULL, &sMainThreadStack + 1, 20);
}

// func_80012598
OSThread *mainThread_get(void) { //matched by Zenpock
    return &sMainThread;
}

