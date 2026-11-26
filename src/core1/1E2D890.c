#include "core1/1E2D890.h"

extern u32 __osDisableInt(void);
extern void __osRestoreInt(u32);

/* anti-tamper word, 0xAD090010 on an intact ROM */
extern s32 D_8007DB54;

// .bss
typedef struct {
    s32 unk0[2];
} unkD_800799C0;

typedef struct {
    s32 unk0[14];
} unkD_800799E0;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    f32 unk8;
    f32 unkC;
} unkD_80079AF8;
typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
} unkD_80079AC0;
// D_800799C0
unkD_800799C0 sHeldFramesCombos[4];
// D_800799E0
unkD_800799E0 sHeldFrames[4];
// D_80079AC0
unkD_800799E0 sHeldFramesPrimary; /* counted from sInputsPrimary */
// D_80079AF8
unkD_80079AF8 sCachedInputs[4];
// D_80079B38
OSMesg sSiEventQueueBuf;
// D_80079B3C
OSMesg sSiReplyQueueBuf;
// D_80079B40
OSContPad sInputs[4];
// Pad 0's real input, before demo playback replaces it?
// D_80079B58
OSContPad sInputsPrimary;
// D_80079B60
OSMesgQueue sSiEventQueue;
// D_80079B78
OSMesgQueue sSiReplyQueue;
// D_80079B90
OSContStatus sOsContStatus[4];
// D_80079BA0
volatile s32 sJoyBusy;
// D_80079BA8
OSThread sJoyThread;
ThreadNoOddFpStorage D_80079D58;
// D_80079D68
u8 sOsContBitPattern;
u8 D_80079D69;
// D_80079D6C
u8 sControllerConnected[4];
// D_80079D70
u64 sJoyThreadStack[JOY_THREAD_STACK_SIZE / sizeof(u64)];
OSMesgQueue D_80079F70;
OSMesg D_80079F88[6];

void joy_readData(void);
void func_80016A48(void);
void func_800169B4(void);
void func_80016A04(void);

// .data
s32 D_8003F5F0 = 0;

// func_80015D60
f32 controller_clampAndNormaliseJoyAxis(s32 x, s32 min, s32 max) {
    f32 scale;
#if ANTI_TAMPER
    s32 bits;

    bits = 0xE955CCDD - D_8007DB54;
    scale = *(f32*)&bits;
#else
    scale = 1 / 80.f;
#endif
    if (x > 0) {
        x = (x > max) ? max : ((x < min) ? min : x);
        x = ((x - min) * 80) / (max - min);
    } else if (x < 0) {
        x = (x < -max) ? -max : ((x > -min) ? -min : x);
        x = ((x + min) * 80) / (max - min);
    }
    scale *= x;
    return scale;
}

// func_80015E80
void controller_copyFaceButtons(s32 ctrl, s32 dst[6]) {
    dst[0] = sHeldFrames[ctrl].unk0[0];
    dst[1] = sHeldFrames[ctrl].unk0[1];
    dst[2] = sHeldFrames[ctrl].unk0[2];
    dst[3] = sHeldFrames[ctrl].unk0[3];
    dst[4] = sHeldFrames[ctrl].unk0[4];
    dst[5] = sHeldFrames[ctrl].unk0[5];
}

// func_80015ECC
void controller_copyFaceButtonsPrimary(s32 ctrl, s32 dst[6]) {
    dst[0] = sHeldFramesPrimary.unk0[0];
    dst[1] = sHeldFramesPrimary.unk0[1];
    dst[2] = sHeldFramesPrimary.unk0[2];
    dst[3] = sHeldFramesPrimary.unk0[3];
    dst[4] = sHeldFramesPrimary.unk0[4];
    dst[5] = sHeldFramesPrimary.unk0[5];
}

// func_80015F0C
s32 controller_getHeldFramesForCombo(s32 ctrl, s32 i) {
    return sHeldFramesCombos[ctrl].unk0[i];
}

// func_80015F28
void controller_copySideButtons(s32 ctrl, s32 dst[3]) {
    dst[0] = sHeldFrames[ctrl].unk0[6];
    dst[1] = sHeldFrames[ctrl].unk0[7];
    dst[2] = sHeldFrames[ctrl].unk0[8];
}

// func_80015F5C
void controller_copySideButtonsPrimary(s32 ctrl, s32 dst[3]) {
    dst[0] = sHeldFramesPrimary.unk0[6];
    dst[1] = sHeldFramesPrimary.unk0[7];
    dst[2] = sHeldFramesPrimary.unk0[8];
}

// func_80015F84
s32 controller_getStartButton(s32 ctrl) {
    return sHeldFrames[ctrl].unk0[13];
}

s32 func_80015FA0(s32 ctrl) {
    s32 frames;

    if (D_80079D69 == 0 || sOsContStatus[0].errno != 0) {
        return 0;
    }
    if (ctrl) {
        frames = sHeldFrames[ctrl].unk0[13];
    } else {
        frames = sHeldFramesPrimary.unk0[13];
    }
    return frames;
}

// func_80015FFC
void controller_copyDpadButtons(s32 ctrl, s32 dst[4]) {
    dst[0] = sHeldFrames[ctrl].unk0[9];
    dst[1] = sHeldFrames[ctrl].unk0[10];
    dst[2] = sHeldFrames[ctrl].unk0[11];
    dst[3] = sHeldFrames[ctrl].unk0[12];
}

void func_80016038(s32 ctrl, s32 dst[4]) {
    dst[0] = sHeldFramesPrimary.unk0[9];
    dst[1] = sHeldFramesPrimary.unk0[10];
    dst[2] = sHeldFramesPrimary.unk0[11];
    dst[3] = sHeldFramesPrimary.unk0[12];
}

// func_80016068
void controller_copyJoystick(s32 ctrl, f32 dst[2]) {
    dst[0] = sCachedInputs[ctrl].unk8;
    dst[1] = sCachedInputs[ctrl].unkC;
}

// Per-frame pad update: copies pad 0 (with demo record/playback), then updates hold-frame
// counters, button masks and normalised stick values for all four pads.
// Matching: `register` on i, `^ 0` and the redundant `& 0xFFu` index are needed for the match.
// func_8001608C
void joy_update(void) {
    s32 j;
    register s32 i;
    s32 old_pri;
    s32 unk_0;
    old_pri = osGetThreadPri(&sJoyThread);

    osSetThreadPri(&sJoyThread, 0);

    sInputsPrimary.stick_x = sInputs[0].stick_x;

    sInputsPrimary.stick_y = sInputs[0].stick_y;

    sInputsPrimary.button = sInputs[0].button;

    if (func_800A9CAC()) {
        if (_glrecord_entrypoint_0(sInputs, &unk_0) == 0) {
            func_800A9CDC();
        } else {
            time_setDeltaReal_frames(unk_0);
        }
    }
    rand_f();
    for (i = 0; 3 >= i; ++i) {
        sControllerConnected[i] = (sInputs[i].errno & 8) ? 0 : 1;

        if ((sInputs[i].button & 0x20) && (sInputs[i].button & 0x10)) {
            sHeldFramesCombos[i].unk0[0] =
                (sInputs[i].button & 0x4000) ? (sHeldFramesCombos[i].unk0[0] + 1) : 0;
        } else {
            for (j = 0; 2 > j; ++j) {
                sHeldFramesCombos[i].unk0[j] = 0;
            }
        }
        sHeldFrames[i].unk0[0] =
            (sInputs[i].button & 0x8000) ? (sHeldFrames[i].unk0[0] + 1) : 0;
        sHeldFrames[i].unk0[1] =
            (sInputs[i].button & 0x4000) ? (sHeldFrames[i].unk0[1] + 1) : 0;
        sHeldFrames[i].unk0[2] =
            (sInputs[i].button & 0x2) ? (sHeldFrames[i].unk0[2] + 1) : 0;
        sHeldFrames[i].unk0[3] =
            (sInputs[i].button & 0x4) ? (sHeldFrames[i].unk0[3] + 1) : 0;
        sHeldFrames[i].unk0[4] =
            (sInputs[i].button & 0x8) ? (sHeldFrames[i].unk0[4] + 1) : 0;
        sHeldFrames[i].unk0[5] =
            (sInputs[i].button & 0x1) ? (sHeldFrames[i].unk0[5] + 1) : 0;

        sHeldFrames[i].unk0[6] =
            (sInputs[i].button & 0x2000) ? (sHeldFrames[i].unk0[6] + 1) : 0;
        sHeldFrames[i].unk0[7] =
            (sInputs[i].button & 0x20) ? (sHeldFrames[i].unk0[7] + 1) : 0;

        sHeldFrames[i].unk0[8] =
            (sInputs[i].button & 0x10) ? (sHeldFrames[i].unk0[8] + 1) : 0;
        sHeldFrames[i].unk0[9] =
            (sInputs[i].button & 0x800) ? (sHeldFrames[i].unk0[9] + 1) : 0;
        sHeldFrames[i].unk0[10] =
            (sInputs[i].button & 0x400) ? (sHeldFrames[i].unk0[10] + 1) : 0;
        sHeldFrames[i].unk0[11] =
            (sInputs[i].button & 0x200) ? (sHeldFrames[i].unk0[11] + 1) : 0;
        sHeldFrames[i].unk0[12] =
            (sInputs[i].button & 0x100) ? (sHeldFrames[i].unk0[12] + 1) : 0;
        sHeldFrames[i].unk0[13] =
            (sInputs[i].button & 0x1000) ? (sHeldFrames[i].unk0[13] + 1) : 0;
        if (i == 0) {
            s32 buttons;
            buttons = sInputsPrimary.button;

            sHeldFramesPrimary.unk0[0] = (buttons & 0x8000) ? (sHeldFramesPrimary.unk0[0] + 1) : 0;
            sHeldFramesPrimary.unk0[1] = (buttons & 0x4000) ? (sHeldFramesPrimary.unk0[1] + 1) : 0;
            sHeldFramesPrimary.unk0[2] = (buttons & 0x2) ? (sHeldFramesPrimary.unk0[2] + 1) : 0;
            sHeldFramesPrimary.unk0[3] = (buttons & 0x4) ? (sHeldFramesPrimary.unk0[3] + 1) : 0;
            sHeldFramesPrimary.unk0[4] = (buttons & 0x8) ? (sHeldFramesPrimary.unk0[4] + 1) : 0;
            sHeldFramesPrimary.unk0[5] = (buttons & 0x1) ? (sHeldFramesPrimary.unk0[5] + 1) : 0;
            sHeldFramesPrimary.unk0[6] =
                (buttons & 0x2000) ? (sHeldFramesPrimary.unk0[((6 & 0xFFu) & 0xFFu) & 0xFFu] + 1)
                                     : 0;
            sHeldFramesPrimary.unk0[7] = (buttons & 0x20) ? (sHeldFramesPrimary.unk0[7] + 1) : 0;
            sHeldFramesPrimary.unk0[8] = (buttons & 0x10) ? (sHeldFramesPrimary.unk0[8] + 1) : 0;
            sHeldFramesPrimary.unk0[9] = (buttons & 0x800) ? (sHeldFramesPrimary.unk0[9] + 1) : 0;
            sHeldFramesPrimary.unk0[10] = (buttons & 0x400) ? (sHeldFramesPrimary.unk0[10] + 1) : 0;
            sHeldFramesPrimary.unk0[11] = (buttons & 0x200) ? (sHeldFramesPrimary.unk0[11] + 1) : 0;
            sHeldFramesPrimary.unk0[12] = (buttons & 0x100) ? (sHeldFramesPrimary.unk0[12] + 1) : 0;
            sHeldFramesPrimary.unk0[13] = (buttons & 0x1000) ? (sHeldFramesPrimary.unk0[13] + 1) : 0;
            if ((buttons & 0x20) && (buttons & 0x10)) {
                sHeldFramesCombos[i].unk0[1] =
                    (buttons & 0x4000) ? (sHeldFramesCombos[i].unk0[1] + 1) : 0;
            }
        }
        sCachedInputs[i].unk2 = sCachedInputs[i].unk0;
        sCachedInputs[i].unk0 = sInputs[i].button;
        sCachedInputs[i].unk4 =
            (u16) (sCachedInputs[i].unk0 & ~sCachedInputs[i].unk2);
        sCachedInputs[i].unk6 =
            sCachedInputs[i].unk2 & ~sCachedInputs[i].unk0;
        sCachedInputs[i].unk8 = controller_clampAndNormaliseJoyAxis(sInputs[i].stick_x, 7, 0x3B);
        sCachedInputs[i].unkC = controller_clampAndNormaliseJoyAxis(sInputs[i].stick_y, 7, 0x3D);
    }

    D_80079D69 = 1;
    osSetThreadPri(&sJoyThread, old_pri);
}

// func_800165F0
void joy_readData(void) {
    func_80016934(0);
    if (sOsContStatus[0].errno == 0) {
        osContGetReadData(sInputs);
    }
}

// func_8001662C
void joy_main(void) {
    while (TRUE) {
        osRecvMesg(&sSiEventQueue, NULL, OS_MESG_BLOCK);
        if (sJoyBusy == 1) {
            joy_readData();
        }
        else {
            osSendMesg(&sSiReplyQueue, NULL, OS_MESG_NOBLOCK);
        }
    }
}

// joy_thread_entry
void func_800166DC(UNUSED void* arg0) {
    s32 eeprom_type = osEepromProbe(&sSiEventQueue);
    joy_reset();
    thread5_enableControllerTimer();
    //EEPROM Check that causes the no controller error
    if (eeprom_type < EEPROM_TYPE_16K) {
        sOsContStatus[0].errno = 8;
    }
    joy_main();
}

// func_80016734
void joy_thread_init(void) {
    osCreateMesgQueue(&sSiEventQueue, &sSiEventQueueBuf, 1);
    osCreateMesgQueue(&sSiReplyQueue, &sSiReplyQueueBuf, 1);
    thread_create(&sJoyThread, (__OSThreadOddFpStorage *) &D_80079D58, THREAD_ID_JOY, func_800166DC, NULL, &sJoyThreadStack[JOY_THREAD_STACK_SIZE / sizeof(u64)], JOY_THREAD_PRI);
    osSetEventMesg(OS_EVENT_SI, &sSiEventQueue, &sSiEventQueueBuf);
    osContInit(&sSiEventQueue, &sOsContBitPattern, sOsContStatus);
    osStartThread(&sJoyThread);
}

u8 controller_getError(void) {
    return sOsContStatus[0].errno;
}

// func_80016800
u8 controller_isConnected(s32 arg0) {
    return sControllerConnected[arg0];
}

// func_80016810
void joy_getStartReadData(void) {
    if (MQ_GET_COUNT(&D_80079F70) == 1) {
        func_80016934(1);
        osStopThread(&sJoyThread);
        osContStartReadData(&sSiEventQueue);
        osStartThread(&sJoyThread);
    }
}

// func_80016864
void joy_reset(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        sCachedInputs[i].unk0 = 0;
        sCachedInputs[i].unk2 = 0;
        sCachedInputs[i].unk4 = 0;
        sCachedInputs[i].unk6 = 0;
        sCachedInputs[i].unk8 = 0.0f;
        sCachedInputs[i].unkC = 0.0f;
        
        for (j = 0; j < ARRLEN(sHeldFramesCombos[i].unk0); j++) {
            sHeldFramesCombos[i].unk0[j] = 0;
        }
        
        for (j = 0; j < ARRLEN(sHeldFrames[i].unk0); j++) {
            sHeldFrames[i].unk0[j] = 0;
        }
    }
}

// func_8001690C
void joy_setHeldFramesForZ(s32 arg0, s32 arg1) {
    sHeldFrames[arg0].unk0[6] = arg1;
}

// func_80016928
OSMesgQueue* si_getReplyQueue(void) {
    return &sSiReplyQueue;
}

void func_80016934(s32 arg0) {
    s32 temp_a0;

    if (arg0 == 0) {
        func_80016A48();
    } else {
        func_80016A04();
    }
    temp_a0 = __osDisableInt();
    if (arg0 != 0 || MQ_GET_COUNT(&D_80079F70) == 1) {
        sJoyBusy = arg0;
    }
    __osRestoreInt(temp_a0);
}

// func_800169A8
OSContPad* joy_getInputsPrimary(void) {
    return &sInputsPrimary;
}

void func_800169B4(void) {
    D_8003F5F0 = 1;
    osCreateMesgQueue(&D_80079F70, D_80079F88, ARRLEN(D_80079F88));
    osSendMesg(&D_80079F70, NULL, OS_MESG_NOBLOCK);
}

void func_80016A04(void) {
    if (D_8003F5F0 == 0) {
        func_800169B4();
    }
    osRecvMesg(&D_80079F70, NULL, OS_MESG_BLOCK);
}

void func_80016A48(void) {
    osSendMesg(&D_80079F70, NULL, OS_MESG_NOBLOCK);
}

s32 func_80016A74(s32 ctrl, f32* magnitude) {
    f32 stick[2];
    f32 mag;
    f32 angle;

    angle = -1.0f;
    controller_copyJoystick(ctrl, stick);
    mag = sqrtf(stick[0] * stick[0] + stick[1] * stick[1]);
    if (mag != 0.0f) {
        angle = func_80013B70(stick[1], stick[0], mag);
    }
    if (magnitude != NULL) {
        *magnitude = (1.0f < mag) ? 1.0f : mag;
    }
    return angle;
}

// func_80016B30
s32 controller_getHeldFrames(s32 ctrl, s32 button) {
    return sHeldFrames[ctrl].unk0[button];
}

s32 func_80016B54(s32 ctrl, s32 button) {
    return sHeldFrames[ctrl].unk0[button + 6];
}

s32 func_80016B78(s32 ctrl, s32 button) {
    return sHeldFrames[ctrl].unk0[button + 9];
}

s32 func_80016B9C(s32 ctrl, u16 mask) {
    return sCachedInputs[ctrl].unk0 & mask;
}

s32 func_80016BBC(s32 ctrl, u16 mask) {
    return sCachedInputs[ctrl].unk4 & mask;
}

// func_80016BDC
void joy_setControllerCount(s32 ch) {
    osContSetCh(ch);
}
