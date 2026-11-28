#include "core2/1E831D0.h"

typedef struct {
    /* 0x00 */ u8 state; // a DemoState, 0 when no demo runs
    /* 0x01 */ u8 nextState;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ u8 chained; // a demo was asked for while one ran, so the end keeps the state
    /* 0x06 */ s16 map;
    /* 0x08 */ s16 exit;
    /* 0x0A */ s16 returnMap;
    /* 0x0C */ s16 returnExit;
} DemoInfo;

// D_80127760
DemoInfo sDemoInfo;

u8 D_8011A470[7] = {ITEM_40_NORMAL_EGGS, ITEM_41_FIRE_EGGS, ITEM_42_ICE_EGGS, ITEM_43_GRENADE_EGGS, ITEM_44_CLOCKWORK_KAZOOIE_EGGS, ITEM_46_RED_FEATHER, ITEM_47_GOLD_FEATHER};
s16 D_8011A478[2] = {53, 1436};

void func_800A98E0(void) {
    switch (sDemoInfo.state) {
        case DEMO_1_JIGGYWIGGY:
            break;
        case DEMO_2_ATTRACT:
            _gsattract_entrypoint_3();
            break;
    }
    sDemoInfo.unk3 = 1;
}

// At the map change into a demo.
// func_800A9924
void demo_enter(s16 arg0, u8 arg1) {
    sDemoInfo.state = sDemoInfo.nextState;
    sDemoInfo.nextState = 0;
    gameState_requestPutAside();
    switch (sDemoInfo.state) {
        case DEMO_1_JIGGYWIGGY:
        case DEMO_2_ATTRACT:
            _glrecord_entrypoint_3(sDemoInfo.map, sDemoInfo.exit);
            break;
    }
    func_800A9D08();
    joy_update();
}

// As demo mode starts.
// func_800A9998
void demo_begin(void) {
    switch (sDemoInfo.state) {
        case DEMO_1_JIGGYWIGGY:
            pictureBuffer_alloc();
            break;
        case DEMO_2_ATTRACT:
            _gsattract_entrypoint_0();
            break;
    }
    if (sDemoInfo.chained) {
        sDemoInfo.chained = 0;
    }
    func_800A1618(1);
}

// func_800A9A14
void demo_update(void) {
    globalTimer_getTime();
    _gcgoto_entrypoint_14(1);
    if (sDemoInfo.unk2 && !sDemoInfo.unk3) {
        func_800A98E0();
    }
    switch (sDemoInfo.state) {
        case DEMO_1_JIGGYWIGGY:
            pictureBuffer_setTarget();
            break;
        case DEMO_2_ATTRACT:
            _gsattract_entrypoint_1();
            break;
    }
}

// func_800A9AA4
void demo_draw(Gfx** arg0) {
    switch (sDemoInfo.state) {
        case DEMO_1_JIGGYWIGGY:
            func_800E817C(arg0);
            break;
        case DEMO_2_ATTRACT:
            _gsattract_entrypoint_2(arg0);
            break;
    }
}

// As demo mode ends.
// func_800A9AF8
void demo_end(void) {
    switch (sDemoInfo.state) {
        case DEMO_1_JIGGYWIGGY:
            pictureBuffer_free();
            break;
        case DEMO_2_ATTRACT:
            break;
    }
    if (!sDemoInfo.chained) {
        gameState_requestBringBack();
        sDemoInfo.state = 0;
        _glrecord_entrypoint_4();
    }
    sDemoInfo.unk2 = sDemoInfo.unk3 = 0;
    func_800A1618(0);
}

void func_800A9B84(void) {
}

// func_800A9B8C
void demo_setReturnMap(s32 arg0, s32 arg1) {
    sDemoInfo.returnMap = arg0;
    sDemoInfo.returnExit = arg1;
}

// func_800A9BA0
void demo_playDemo(DemoState arg0, MapId arg1, s32 arg2) {
    sDemoInfo.nextState = arg0;
    if (sDemoInfo.state) {
        sDemoInfo.chained = 1;
    }
    sDemoInfo.map = arg1;
    sDemoInfo.exit = arg2;
    map_setTarget(arg1, arg2);
    map_setTransition(1);
    map_activateTransition(3);
}

// func_800A9BFC
void demo_playDemoReturningHere(DemoState arg0, MapId arg1, s32 arg2) {
    func_800A9B84();
    demo_setReturnMap(map_getCurrent(), map_getCurrentExit());
    demo_playDemo(arg0, arg1, arg2);
}

// func_800A9C50
void demo_leave(void) {
    if (!game_isMapChangeRequested()) {
        map_setTarget(sDemoInfo.returnMap, sDemoInfo.returnExit);
        map_setTransition(1);
        map_activateTransition(1);
    }
}

// func_800A9C98
s32 demo_isActive(void) {
    return sDemoInfo.state != 0;
}

// Same as demo_isActive. The pad and rumble code in core1 calls this one.
// func_800A9CAC
s32 demo_isActive2(void) {
    return sDemoInfo.state ? TRUE : FALSE;
}

// func_800A9CD0
DemoState demo_getState(void) {
    return sDemoInfo.state;
}

void func_800A9CDC(void) {
    if (!sDemoInfo.unk2) {
        sDemoInfo.unk2 = 1;
    }
}

void func_800A9D00(void) {
}

void func_800A9D08(void) {
    s32 i;

    gameState_newSetupCommands();
    gameState_queueGameType(0);
    gameState_queueGiveAllAbilities();
    for (i = 0; i < sizeof(D_8011A470); i++) {
        gameState_queueSetItemToMax(D_8011A470[i]);
    }
    for (i = 0; i < 2; i++) {
        gameState_queueSetFlag(D_8011A478[i]);
    }
}
