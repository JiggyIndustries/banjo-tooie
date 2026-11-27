#include "core2/1E80A70.h"
#include "core2/1EE7920.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    f32 unk8;
    f32 unkC;
    s16 mapValue;
    u8 unk12;
    u8 entranceIndex;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    u8 unk18;
    s8 unk19;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
} D_80127630_unk;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
} Unk80127670;

extern u8 D_8012762C;

typedef struct
{
    Viewport* unk0;
    View *unk4;
    f32 unk8;
} unk_D_80127688;

// D_80127630
D_80127630_unk sGameState;
s32 D_80127650;
GraphicsBuffers D_80127658;
u8 D_80127664[0x4];
u8 D_80127668[0x8];
Unk80127670 D_80127670;
unk_D_80127688 D_80127688[6]; // [5] is never used


// Set once the button combo is entered; enables the crash screen.
// D_8011A3F0
s32 gCrashScreenEnabled = 0;
// Game frames left to enter the combo in.
// D_8011A3F4
s32 sCrashComboFramesLeft = 600;
// C_LEFT, D_UP, B, C_RIGHT, A, B, Z.
// D_8011A3F8
s32 sCrashCombo[8] = {2, 9, 1, 5, 0, 1, 6, -1};
// Buttons of the combo entered so far.
// D_8011A418
s32 sCrashComboStep = 0;
static u32 D_8011A418_rest[1] = {0x0};
s16 D_8011A420[10][4] = {{0, 0, 2, 2}, {0, 0, 2, 1}, {0, 1, 2, 1}, {0, 0, 1, 1}, {1, 0, 1, 1}, {0, 1, 1,
    1}, {1, 1, 1, 1}, {0, 0, 1, 2}, {1, 0, 1, 2}, {0, 0, 0, 0}};

GraphicsBuffers* graphics_getGraphicsBuffer(void)
{
    return &D_80127658;
}

void func_800A718C(void)
{
    viewport_setPosition_f3(0.0f, 0.0f, 0.0f);
    viewport_setRotation_f3(-30.0f, 30.0f, 0.0f);
    viewport_moveAlongZAxis(6e+03f);
    viewport_update();
}

void func_800A71E0(void)
{
    s32 i;

    func_800D58CC();
    func_8001A570();
    func_8001B840();
    for (i = 0; i < 0xF; i++)
    {
        func_8001B518(1);
        modelRender_defrag();
        _cosectionstor_entrypoint_2();
        func_800C9484();
        func_800B5E3C();
        func_800D58AC();
        func_800E4C7C();
        timedFuncQueue_defrag();
        comusic_defrag();
        func_800A9D00();
        func_800C9484();
        func_800B4380();
        animCache_defrag();
        func_800DA1E0();
        inventory_defrag();
    }
}

void func_800A72A4(s32 map, s32 exit, s32 arg2, s32 arg3)
{
    s32 level = D_8012762C;
    s32 newLevel = _gcsectionDll_entrypoint_4(map);

    func_800E96E0();
    _gcsectionDll_entrypoint_1(1);
    if (arg3 != 0 || arg2 != 0 || newLevel != level)
    {
        _gclevel_entrypoint_1();
        if (arg3 != 0)
        {
            _gcgame_entrypoint_1();
            _gcgame_entrypoint_0(1);
        }
        _gclevel_entrypoint_0(map, exit);
    }
    _gcsectionDll_entrypoint_0(map, exit);
    func_801101C0();
    func_800A8D70(map, exit);
    func_80081724();
    func_800EA0CC(map, exit, 0);
    func_800A718C();
}

void func_800A7380(s32 arg0)
{
    func_800EA0A8();
    func_800A8F68();
    func_800C2AB8();
    coMusicPlayer_update();
    core1_15B30_sendMesg3ToRenderThread();
    func_800D6C64();
    func_800D58CC();
    animCache_flushAll();
    func_80081724();
    if (arg0 != 0)
    {
        func_800A71E0();
    }
}

// Draws the scene once per viewport, then HUD and writeback.
// func_800A73F4
void game_drawScene(s32 unk_0, s32 unk_1)
{
    Mtx *start_4;
    Vtx *start_8;
    start_4 = D_80127658.mtx;
    start_8 = D_80127658.vtx;
    func_800A8670();
    func_800A9378();
    func_800F5184();
    func_800A8BA8(&D_80127658.gfx, unk_1);
    if (func_800A8BD4(&D_80127658.gfx, -1, unk_1) != 0) {
        do {
            func_800E9F20(func_800A89F8(), unk_1);
        } while (func_800A8BD4(&D_80127658.gfx, -1, unk_1) != 0);
    }
    func_800A8CCC(&D_80127658.gfx, unk_1);
    if (sGameState.unk2 == 5) {
        demo_draw(&D_80127658.gfx);
    }
    if (gsworld_getEnableDraw() != 0) {
        func_800EB51C(3, &D_80127658);
    }
    pauseMenu_draw(&D_80127658);
    func_800C9358(&D_80127658, unk_1);
    func_800C0130(&D_80127658);
    if (gsworld_getEnableDraw() != 0) {
        func_800EB51C(4, &D_80127658);
    }
    func_800FA508(&D_80127658);
    func_800B7448(&D_80127658);
    func_800C940C(&D_80127658, unk_1);
    func_800E7EF4(&D_80127658.gfx);
    osWritebackDCache(start_4, (D_80127658.mtx - start_4) * sizeof(Mtx));
    osWritebackDCache(start_8, (D_80127658.vtx - start_8) * sizeof(Vtx));
    func_800F51A8();
    func_800D36A8();
    func_800FFC90();
    // Matching: the "* 0" argument is needed for the match.
    func_800A89BC((((intptr_t) (D_80127658.vtx - (intptr_t) start_8) >> 4) * 0x10) * 0);
}

void func_800A7584(s32 arg0, s32 arg1)
{
    sGameState.unk1A = arg0 + 1;
    sGameState.unk1B = arg1;
}

// func_800A759C
void game_setMode(s32 mode, s32 arg1)
{
    s32 prevMode = sGameState.unk2;

    if ((sGameState.unk2 == 3 && mode != 4) || (sGameState.unk2 == 4 && mode != 3))
    {
        func_800C9B84();
    }
    if (sGameState.unk2 == 4 && mode != 4)
    {
        func_800C0920();
    }
    if (sGameState.unk2 == 5)
    {
        demo_end();
    }
    sGameState.unk2 = mode;
    switch (sGameState.unk2)
    {
        case 2:
            func_800EA148(3);
            break;
        case 5:
            demo_begin();
        case 3:
            if (prevMode != 4)
            {
                func_800EA148(2);
            }
            if (arg1 != 0 && sGameState.unk17 == 0)
            {
                func_800C9598();
            }
            sGameState.unkC = 0.0f;
            break;
        case 4:
            func_800EA334(0);
            joy_update();
            func_800C08F8();
            break;
    }
}

// func_800A76F4
void game_changeMap(s32 mode)
{
    s32 unk16;
    s32 unk15;
    s32 transition;
    s32 map;
    s32 exit;
    s32 prevMode;

    coMusicPlayer_update();
    _glintrosyncDll_entrypoint_0(sGameState.mapValue);
    core1_15B30_sendMesg3ToRenderThread();
    unk16 = sGameState.unk16;
    unk15 = sGameState.unk15;
    transition = sGameState.unk14;
    map = sGameState.mapValue;
    exit = sGameState.entranceIndex;
    prevMode = sGameState.unk0;
    sGameState.unk16 = 0;
    sGameState.unk15 = 0;
    sGameState.unk14 = 0;
    sGameState.mapValue = 0;
    sGameState.entranceIndex = 0;
    game_setMode(2, 0);
    sGameState.unk1C = mode;
    func_800A5CF0(0);
    if ((flag_getAndSetValue(FLAG2_647_UNK, 0) == 0 || _gcsectionDll_entrypoint_4(sGameState.mapValue) == D_8012762C) && flag_getValue(FLAG2_650_UNK) == 0)
    {
        _cosectionstor_entrypoint_3(map_getCurrent());
    }
    func_800A7380(1);
    func_800A72A4(map, exit, unk15, unk16);
    func_800A5CF0(1);
    func_800A5C94();
    func_80081724();
    _glintrosyncDll_entrypoint_1();
    sGameState.unk0 = prevMode;
    sGameState.unk1C = 2;
    game_setMode(mode, transition);
    viMgr_skipNextSwap();
}

// A frozen frame is not submitted, and one frozen beforehand reuses the last buffer set.
// func_800A7840
void game_draw(s32 arg0)
{
    Gfx* gfxStart;
    Gfx* gfxEnd;

    graphicscache_swapAndGetStacks(&D_80127658);
    if (sGameState.unk4 != 0)
    {
        graphicscache_swapAndGetStacks(&D_80127658);
    }
    gfxStart = D_80127658.gfx;
    game_drawScene(getActiveFramebuffer(), arg0);
    if (sGameState.unk4 == 0)
    {
        gfxEnd = D_80127658.gfx;
        viMgr_endFrameWaitingForDrawn();
        if (D_80127650 == 0 && func_8001BD50(0.4f) != 0)
        {
            game_defrag();
        }
        func_800E82EC();
        core1_15B30_addF3DEXTaskData_40000000(gfxStart, gfxEnd);
    }
    func_80015878();
    func_800E4628();
    sGameState.unk4 = 0;
    D_80127650 = 0;
}

// func_800A791C
void game_transitionToMapResettingLevel(s32 arg0, s32 arg1, s32 arg2)
{
    game_setNextMapResettingLevel(arg0, arg1);
    game_setMapTransition(arg2);
    game_setMapChangeRequest(1U);
}

void func_800A794C(s32 map, s32 exit, s32 transition)
{
    func_800FE8EC(map);
    func_800A7A18(map, exit);
    game_setMapTransition(transition);
    game_setMapChangeRequest(1);
}

// func_800A7990
void transitionToMap(s32 map, s32 exit, s32 transition)
{
    func_800FE8EC(map);
    game_setNextMap(map, exit);
    game_setMapTransition(transition);
    game_setMapChangeRequest(1);
}

// func_800A79D4
void game_setNextMapResettingLevel(s32 map, s32 exit)
{
    func_800FE4E4();
    sGameState.unk16 = 1;
    sGameState.unk15 = 0;
    sGameState.mapValue = map;
    sGameState.entranceIndex = exit;
}

void func_800A7A18(s32 map, s32 exit)
{
    func_800FE8EC(map);
    sGameState.unk16 = 0;
    sGameState.unk15 = 1;
    sGameState.mapValue = map;
    sGameState.entranceIndex = exit;
}

void func_800A7A5C(void) 
{
    sGameState.unk18 = 1;
}

// func_800A7A6C
void game_setNextMap(s32 map, s32 exit)
{
    sGameState.unk16 = 0;
    sGameState.mapValue = map;
    sGameState.entranceIndex = exit;
    sGameState.unk15 = sGameState.unk18;
    sGameState.unk18 = 0;
}

// func_800A7A90
void game_setMapTransition(s32 transition)
{
    sGameState.unk14 = transition;
    sGameState.unk17 = 0;
    if (transition != 0 && func_800C9510() == 0)
    {
        func_800C9610();
    }
}

// func_800A7AD4
void game_setMapTransitionWithStyle(s32 transition, s32 style)
{
    sGameState.unk14 = transition;
    sGameState.unk17 = style;
    if (transition != 0 && func_800C9510() == 0)
    {
        func_800C964C(style);
    }
}

// func_800A7B18
void game_setMapChangeRequest(u32 warpVal)
{
    sGameState.unk12 = warpVal;
}

// func_800A7B24
void game_free(void)
{
    game_setMode(2, 0);
    defragthread_free();
    func_800B5DF4();
    timedFuncQueue_free();
    modelRender_free();
    func_800A7380(0);
    _gcsectionDll_entrypoint_1(0);
    _gclevel_entrypoint_1();
    _gcgame_entrypoint_1();
    animCache_free();
    coMusicPlayer_free();
    func_800C2A90();
    func_800A8710();
    viewport_free();
    _glcutDll_entrypoint_2();
}

// func_800A7BB8
void game_init(s32 map)
{
    func_800A5CF0(1);
    sGameState.unk12 = 0;
    sGameState.mapValue = sGameState.entranceIndex = sGameState.unk14 = sGameState.unk17 = sGameState.unk15 = sGameState.unk16 = 0;
    sGameState.unk1A = 0;
    sGameState.unk1B = 0;
    sGameState.unk4 = 0;
    func_800A8240();
    func_800DA238();
    func_800DA268();
    _glglobaldata_entrypoint_0();
    _glglobalsettings_entrypoint_1();
    _glgamedata_entrypoint_0();
    func_800D3970();
    viewport_init();
    func_800A861C();
    func_800C2A08();
    coMusicPlayer_init();
    _glcutDll_entrypoint_3();
    timedFuncQueue_init();
    func_800D34A0();
    func_800B5DD4();
    defragthread_init();
    modelRender_init();
    animCache_init();
    rand_setInitSeed();
    core1_15B30_primeFrameDrawn();
    time_reset();
    _gsattract_entrypoint_4();
    func_800EBB5C();
    _gcgame_entrypoint_0(0);
    sGameState.unk2 = 2;
    sGameState.unk8 = 0.0f;
    time_setDeltaReal_frames(0);
    _gclevel_entrypoint_0(map, 0);
    _gcsectionDll_entrypoint_0(map, 0);
    func_800A71E0();
    func_800A72A4(map, 0, 0, 0);
    sGameState.unk0 = 0;
    game_setMode(3, 1);
}

void func_800A7D30(void)
{
    if (sGameState.unk8 == 0.0f)
    {
        time_setDeltaReal_frames(0);
    }
    else
    {
        time_setDeltaReal_frames(viMgr_getLastFrameRetraces());
    }
}

// func_800A7D84
s32 game_update(void)
{
    s32 sp1C;
    s32 temp_v0;

    sGameState.unk8 += time_getDelta();

    if (func_800C9510() == 0)
    {

        temp_v0 = sGameState.unk12;
        sGameState.unk12 = 0U;
        if (temp_v0 != 0)
        {
            switch (temp_v0)
            {
            case 1:
                game_changeMap(3);
                return 0;
            case 2:
                game_changeMap(sGameState.unk2);
                return 0;
            case 3:
                demo_enter(sGameState.mapValue, sGameState.entranceIndex);
                game_changeMap(5);
                return 0;
            }
        }
        temp_v0 = sGameState.unk1A;
    }

    if (sGameState.unk1A != 0)
    {
        game_setMode(sGameState.unk1A - 1, sGameState.unk1B);
        sGameState.unk1A = 0U;
    }
    sp1C = func_800EA170();

    if ((sCrashComboFramesLeft != 0) && (gCrashScreenEnabled == 0))
    {
        game_updateCrashCombo();
    }
    func_800C7900();
    func_800C427C();
    coMusicPlayer_update();
    switch (sGameState.unk2)
    {
        case 5:
            demo_update();
            break;
        case 3:
            sGameState.unkC += time_getDelta();
            if ((0.6f < sGameState.unkC) && (func_800C0A34() != 0))
            {
                game_setMode(4, 0U);
            }
            else if (sp1C == 0)
            {
                game_setMode(3, 1U);
            }
            break;
        case 4:
            if (func_800C0948() != 0)
            {
                func_800EA334(1);
                gsworld_setEnableDraw(1);
                game_setMode(3, 0U);
                func_800FFC14();
                func_800F8850();
            }
    }
    if (func_800A819C() != 0)
    {
        timedFuncQueue_update();
    }
    func_800C92A8();
    return 1;

}

void func_800A7FB4(s32 arg0, s32 arg1)
{
    func_800A7584(arg0,arg1);
}

void func_8001B84C(void);
void defragment_overlays(void);
void func_801015C8(void);
void func_80017840(void);
void pem_defragAll(void);
void func_800F86D8(void);
void func_800F91EC(void);
void func_800B562C(void);
void func_800CCFEC(void);
void func_800C075C(void);
void func_800C08C0(void);
void func_801005B8(void);
void func_80100E54(void);
void func_800C9074(void);
void func_800E8B3C(void);
void func_800A86D8(void);
void func_800EE670(void);
void func_800ABA20(void);
void func_800FA608(void);
void func_800E8A20(void);
void func_800EB7A8(void);
void func_800D88C0(void);
s32 func_8001B858(void);

// func_800A7FD4
void game_defrag(void) {
    D_80127650 = 1;
    func_8001B84C();
    func_8001B840();
    defragment_overlays();
    func_8001B518(0);
    func_801015C8();
    func_80017840();
    func_800D8674();
    animCache_defrag();
    pem_defragAll();
    func_800A5654();
    modelRender_defrag();
    func_800A95C4();
    func_800F86D8();
    func_800F91EC();
    func_800B562C();
    func_800BF58C();
    func_800BD600();
    func_800CCFEC();
    func_800A5D6C();
    func_800B5E3C();
    func_800DA1E0();
    inventory_defrag();
    func_8010E030();
    func_800C075C();
    if (sGameState.unk2 == 4) {
        func_800C08C0();
    }
    func_801005B8();
    func_800D6D68();
    func_80100E54();
    func_800BFFF4();
    func_800C9074();
    AnimTextureListCache_defrag();
    func_800E8B3C();
    func_800A86D8();
    func_800EE670();
    func_800ABA20();
    func_800FA608();
    func_800E8A20();
    func_800A9D00();
    func_800C9484();
    func_800B4380();
    func_800EB7A8();
    func_800D88C0();
    func_800FFE08();
    func_8001B858();
}

// Freezes this frame (game_is_frozen).
// func_800A8168
void game_skipFrameSubmit(void) {
    sGameState.unk4 = 1;
}

// func_800A8178
s16 game_is_frozen(void) {
    return sGameState.unk4;
}

// func_800A8184
s16 getGameMode(void) {
    return sGameState.unk2;
}

u8 func_800A8190(void) {
    return sGameState.unk1C;
}

int func_800A819C(void) {
    return sGameState.unk2 == 3 || sGameState.unk2 == 5;
}

int func_800A81C4(void) {
    s32 a, b;
    if (sGameState.mapValue == 0) {
        return 0;
    }
    a = _gcsectionDll_entrypoint_4(sGameState.mapValue);
    b = _gcsectionDll_entrypoint_4(map_getCurrent());
    return b != a && sGameState.unk6 == 0;
}

void func_800A8230(void) {
    sGameState.unk6 = 1;
}

void func_800A8240(void) {
    sGameState.unk6 = 0;
}

s16 func_800A824C(void) {
    return sGameState.unk6;
}

f32 func_800A8258(void) {
    return sGameState.unk8;
}

// func_800A8264
int game_isMapChangeRequested(void) {
    return sGameState.unk12 != 0;
}

// Advances the crash screen combo on pad 0's presses.
// func_800A8278
void game_updateCrashCombo(void)
{
    s32 i;
    s32 next;
    s32 buttons[14];

    sCrashComboFramesLeft--;
    controller_copyFaceButtons(0, buttons);
    controller_copySideButtons(0, &buttons[6]);
    controller_copyDpadButtons(0, &buttons[9]);
    buttons[13] = controller_getStartButton(0);
    next = sCrashCombo[sCrashComboStep];
    if (buttons[next] == 1)
    {
        sCrashComboStep++;
    }
    for (i = 0; i < 14; i++)
    {
        if (i != next && buttons[i] == 1)
        {
            sCrashComboStep = 0;
            break;
        }
    }
    if (sCrashCombo[sCrashComboStep] == -1)
    {
        gCrashScreenEnabled = 1;
    }
}

s32 func_800A8380(s32 index)
{
    s32 base;

    if (D_80127670.unk8 == 0)
    {
        base = 1;
    }
    else
    {
        base = 7;
    }
    switch (D_80127670.unk0)
    {
        case 2:
            return base + index;
        case 3:
            if (base == 1)
            {
                return (index != 0) ? index + 4 : base;
            }
            return (index != 0) ? (index + 1) * 2 : base;
        case 4:
            return index + 3;
    }
    return 0;
}

void func_800A8424(s32 layout, s32* x, s32* y, s32* w, s32* h)
{
    *x = D_8011A420[layout][0] * D_80127670.unkC;
    if (D_8011A420[layout][0] == 1)
    {
        *x += 1;
    }
    *y = D_8011A420[layout][1] * D_80127670.unk10;
    if (D_8011A420[layout][1] != 0)
    {
        *y += 1;
    }
    *w = D_8011A420[layout][2] * D_80127670.unkC;
    if (D_8011A420[layout][2] == 1)
    {
        *w -= 1;
    }
    *h = D_8011A420[layout][3] * D_80127670.unk10;
    if (D_8011A420[layout][3] == 1)
    {
        *h -= 1;
    }
}

void func_800A84EC(s32 index, s32 layout)
{
    s32 x;
    s32 y;
    s32 w;
    s32 h;

    if (D_80127688[index].unk0 != NULL)
    {
        func_800158E4(D_80127688[index].unk0);
    }
    func_800A8424(layout, &x, &y, &w, &h);
    D_80127688[index].unk0 = func_8001592C(x, y, w, h);
    D_80127688[index].unk8 = 40.0f;
    if (D_80127688[index].unk4 != NULL)
    {
        func_80015CE8(D_80127688[index].unk0, D_80127688[index].unk4);
    }
    func_800C54CC(index, 40.0f, 1.0f);
}

void func_800A85A8(void)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        if (D_80127688[i].unk0 != NULL)
        {
            func_800A84EC(i, func_800A8380(i));
        }
    }
    func_800A84EC(4, 0);
}

void func_800A861C(void)
{
    D_80127670.unk8 = 0;
    D_80127688[4].unk4 = view_new();
    viewport_setView(D_80127688[4].unk4);
    func_800A84EC(4, 0);
    func_800C5464();
    func_800A89BC(4);
}

void func_800A8670(void)
{
    s32 i;

    for (i = 0; i < 5; i++)
    {
        if (D_80127688[i].unk0 != NULL && D_80127688[i].unk4 != NULL)
        {
            func_800C54F0(i);
        }
    }
}

void func_800A86D8(void)
{
    if (D_80127688[4].unk4 != NULL)
    {
        D_80127688[4].unk4 = view_defrag(D_80127688[4].unk4);
    }
}

void func_800A8710(void)
{
    s32 i;

    view_free(D_80127688[4].unk4);
    D_80127688[4].unk4 = NULL;
    for (i = 0; i < 5; i++)
    {
        if (D_80127688[i].unk0 != NULL)
        {
            func_800158E4(D_80127688[i].unk0);
            D_80127688[i].unk0 = NULL;
        }
    }
}

s32 func_800A877C(s32 index)
{
    if (D_80127688[index].unk0 != NULL)
    {
        return TRUE;
    }
    if (index >= D_80127670.unk0)
    {
        D_80127670.unk0 = index + 1;
        func_800A85A8();
    }
    func_800A84EC(index, func_800A8380(index));
    return TRUE;
}

s32 func_800A87FC(s32 index)
{
    s32 i;

    if (D_80127688[index].unk0 == NULL)
    {
        return FALSE;
    }
    func_800158E4(D_80127688[index].unk0);
    D_80127688[index].unk0 = NULL;
    D_80127688[index].unk4 = NULL;
    if (index + 1 == D_80127670.unk0)
    {
        D_80127670.unk0 = 0;
        for (i = 0; i < 4; i++)
        {
            if (D_80127688[index].unk0 != NULL)
            {
                D_80127670.unk0++;
            }
        }
        func_800A85A8();
    }
    if (D_80127670.unk0 == 0)
    {
        viewport_setView(D_80127688[4].unk4);
    }
    return TRUE;
}

View *func_800A88C4(s32 index, View *arg1)
{
    View *prev;

    if (D_80127688[index].unk0 == NULL)
    {
        return NULL;
    }
    prev = D_80127688[index].unk4;
    D_80127688[index].unk4 = arg1;
    func_80015CE8(D_80127688[index].unk0, arg1);
    if (index == D_80127670.unk4)
    {
        viewport_setView(D_80127688[index].unk4);
    }
    return prev;
}

View *func_800A8948(s32 arg0)
{
    View *temp_v0;

    if (D_80127688[arg0].unk0 == 0)
    {
        return 0;
    }
    temp_v0 = D_80127688[arg0].unk4;
    D_80127688[arg0].unk4 = 0;
    return temp_v0;
}

View *func_800A8984(s32 arg0)
{
    return D_80127688[arg0].unk4;
}

Viewport *func_800A89A0(s32 arg0) 
{
    return D_80127688[arg0].unk0;
}

void func_800A89BC(s32 arg0)
{
    D_80127670.unk4 = arg0;
    viewport_setView(D_80127688[arg0].unk4);
}

s32 func_800A89F8(void)
{
    return D_80127670.unk4;
}

void func_800A8A04(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4)
{
    func_80015CC0(D_80127688[arg0].unk0, arg1, arg2, arg3, arg4);
}

void func_800A8A44(s32 index, s32* x, s32* y, s32* w, s32* h)
{
    func_800A8424(func_800A8380(index), x, y, w, h);
}

void func_800A8A88(s32 index, f32 arg1)
{
    D_80127688[index].unk8 = arg1;
    if (D_80127688[index].unk4 != NULL)
    {
        view_setFOVy(D_80127688[index].unk4, arg1);
    }
}

f32 func_800A8AD4(s32 arg0) 
{
    return D_80127688[arg0].unk8;
}

f32 func_800A8AF0(s32 arg0)
{
    return func_80015D14(D_80127688[arg0].unk0);
}

void func_800A8B24(Gfx** gfx, s32 arg1)
{
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    Viewport* viewport = D_80127688[D_80127670.unk4].unk0;

    func_80015CC0(viewport, &x, &y, &w, &h);
    func_800E7FB0(x, y, w, h);
    func_800E7EC0(gfx);
    func_800157EC(viewport, gfx);
}

void func_800A8BA8(Gfx** arg0, s32 arg1)
{
    D_80127670.unk4 = -1;
    func_800E7E70(arg0);
}

s32 func_800A8BD4(Gfx** gfx, s32 arg1, s32 arg2)
{
    if (arg1 >= 0)
    {
        D_80127670.unk4 = arg1 - 1;
    }
    if (D_80127670.unk4 >= 0 && D_80127688[D_80127670.unk4].unk4 != NULL)
    {
        func_800C5668(D_80127670.unk4, gfx);
    }
    for (D_80127670.unk4++; D_80127670.unk4 < 4; D_80127670.unk4++)
    {
        if (D_80127688[D_80127670.unk4].unk0 != NULL)
        {
            break;
        }
    }
    if (D_80127670.unk4 >= 4)
    {
        return FALSE;
    }
    func_800A89BC(D_80127670.unk4);
    func_800A8B24(gfx, arg2);
    return TRUE;
}

void func_800A8CCC(Gfx** arg0, s32 arg1)
{
    func_800A89BC(4);
    func_800A8B24(arg0, arg1);
}

void func_800A8D00(s32 width, s32 height)
{
    if (width != D_80127670.unkC * 2 || height != D_80127670.unk10 * 2)
    {
        D_80127670.unkC = width / 2;
        D_80127670.unk10 = height / 2;
        func_800A85A8();
    }
}
