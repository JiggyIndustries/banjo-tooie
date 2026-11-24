#include "core1/1E2D890.h"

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
extern unkD_800799C0 D_800799C0[4];
extern unkD_800799E0 D_800799E0[4];
extern unkD_80079AF8 D_80079AF8[4];
extern unkD_800799E0 D_80079AC0; /* all controllers combined */

// si_mesg
extern OSMesg D_80079B38;
// joy_mesg
extern OSMesg D_80079B3C;
// controllers
extern OSContPad D_80079B40[4];
// another contpad?
extern OSContPad D_80079B58;
// si_mesg_queue
extern OSMesgQueue D_80079B60;
// joy_mesg_queue
extern OSMesgQueue D_80079B78;
// controller_statuses
extern OSContStatus D_80079B90[4];
extern volatile s32 D_80079BA0;
extern OSThread D_80079BA8;

// This should be much larger than 0x10 bytes. Maybe they had a second struct for threads that don't use
// SR_FR, since those will never save or load the odd float register values on context switch.
extern __OSThreadOddFpStorage D_80079D58;

// bitpattern
extern u8 D_80079D68;
extern u8 D_80079D69;
extern u8 D_80079D6C[];
// joy_thread_stack
extern u64 D_80079D70[JOY_THREAD_STACK_SIZE / sizeof(u64)];

extern OSMesgQueue D_80079F70;
extern OSMesg D_80079F88[6];

void func_800165F0(void);
void func_80016934(s32 arg0);
void func_80016A48(void);
void func_80016864(void);
void func_800169B4(void);
void func_80016A04(void);

// .data
s32 D_8003F5F0 = 0;

f32 func_80015D60(s32 x, s32 min, s32 max) {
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

void func_80015E80(s32 ctrl, s32 dst[6]) {
    dst[0] = D_800799E0[ctrl].unk0[0];
    dst[1] = D_800799E0[ctrl].unk0[1];
    dst[2] = D_800799E0[ctrl].unk0[2];
    dst[3] = D_800799E0[ctrl].unk0[3];
    dst[4] = D_800799E0[ctrl].unk0[4];
    dst[5] = D_800799E0[ctrl].unk0[5];
}

void func_80015ECC(s32 ctrl, s32 dst[6]) {
    dst[0] = D_80079AC0.unk0[0];
    dst[1] = D_80079AC0.unk0[1];
    dst[2] = D_80079AC0.unk0[2];
    dst[3] = D_80079AC0.unk0[3];
    dst[4] = D_80079AC0.unk0[4];
    dst[5] = D_80079AC0.unk0[5];
}

s32 func_80015F0C(s32 ctrl, s32 i) {
    return D_800799C0[ctrl].unk0[i];
}

void func_80015F28(s32 ctrl, s32 dst[3]) {
    dst[0] = D_800799E0[ctrl].unk0[6];
    dst[1] = D_800799E0[ctrl].unk0[7];
    dst[2] = D_800799E0[ctrl].unk0[8];
}

void func_80015F5C(s32 ctrl, s32 dst[3]) {
    dst[0] = D_80079AC0.unk0[6];
    dst[1] = D_80079AC0.unk0[7];
    dst[2] = D_80079AC0.unk0[8];
}

s32 func_80015F84(s32 ctrl) {
    return D_800799E0[ctrl].unk0[13];
}

s32 func_80015FA0(s32 ctrl) {
    s32 frames;

    if (D_80079D69 == 0 || D_80079B90[0].errno != 0) {
        return 0;
    }
    if (ctrl) {
        frames = D_800799E0[ctrl].unk0[13];
    } else {
        frames = D_80079AC0.unk0[13];
    }
    return frames;
}

void func_80015FFC(s32 ctrl, s32 dst[4]) {
    dst[0] = D_800799E0[ctrl].unk0[9];
    dst[1] = D_800799E0[ctrl].unk0[10];
    dst[2] = D_800799E0[ctrl].unk0[11];
    dst[3] = D_800799E0[ctrl].unk0[12];
}

void func_80016038(s32 ctrl, s32 dst[4]) {
    dst[0] = D_80079AC0.unk0[9];
    dst[1] = D_80079AC0.unk0[10];
    dst[2] = D_80079AC0.unk0[11];
    dst[3] = D_80079AC0.unk0[12];
}

void func_80016068(s32 ctrl, f32 dst[2]) {
    dst[0] = D_80079AF8[ctrl].unk8;
    dst[1] = D_80079AF8[ctrl].unkC;
}

// Per-frame pad update: copies pad 0 (with demo record/playback), then updates hold-frame
// counters, button masks and normalised stick values for all four pads.
// Matching: `register` on i, `^ 0` and the redundant `& 0xFFu` index are needed for the match.
void func_8001608C(void) {
    s32 j;
    register s32 i;
    s32 old_pri;
    s32 unk_0;
    old_pri = osGetThreadPri(&D_80079BA8);

    osSetThreadPri(&D_80079BA8, 0);

    D_80079B58.stick_x = D_80079B40[0].stick_x;

    D_80079B58.stick_y = D_80079B40[0].stick_y;

    D_80079B58.button = D_80079B40[0].button;

    if (func_800A9CAC()) {
        if (_glrecord_entrypoint_0(D_80079B40, &unk_0) == 0) {
            func_800A9CDC();
        } else {
            func_800D8FA0(unk_0);
        }
    }
    rand_f();
    for (i = 0; 3 >= i; ++i) {
        D_80079D6C[i] = (D_80079B40[i].errno & 8) ? 0 : 1;

        if ((D_80079B40[i].button & 0x20) && (D_80079B40[i].button & 0x10)) {
            D_800799C0[i].unk0[0] =
                (D_80079B40[i].button & 0x4000) ? (D_800799C0[i].unk0[0] + 1) : 0;
        } else {
            for (j = 0; 2 > j; ++j) {
                D_800799C0[i].unk0[j] = 0;
            }
        }
        D_800799E0[i].unk0[0] =
            (D_80079B40[i].button & 0x8000) ? (D_800799E0[i].unk0[0] + 1) : 0;
        D_800799E0[i].unk0[1] =
            (D_80079B40[i].button & (0x4000 ^ 0)) ? (D_800799E0[i].unk0[1] + 1) : 0;
        D_800799E0[i].unk0[2] =
            (D_80079B40[i].button & 0x2) ? (D_800799E0[i].unk0[2] + 1) : 0;
        D_800799E0[i].unk0[3] =
            (D_80079B40[i].button & 0x4) ? (D_800799E0[i].unk0[3] + 1) : 0;
        D_800799E0[i].unk0[4] =
            (D_80079B40[i].button & 0x8) ? (D_800799E0[i].unk0[4] + 1) : 0;
        D_800799E0[i].unk0[5] =
            (D_80079B40[i].button & 0x1) ? (D_800799E0[i].unk0[5] + 1) : 0;

        D_800799E0[i].unk0[6] =
            (D_80079B40[i].button & 0x2000) ? (D_800799E0[i].unk0[6] + 1) : 0;
        D_800799E0[i].unk0[7] =
            (D_80079B40[i].button & 0x20) ? (D_800799E0[i].unk0[7] + 1) : 0;

        D_800799E0[i].unk0[8] =
            (D_80079B40[i].button & 0x10) ? (D_800799E0[i].unk0[8] + 1) : 0;
        D_800799E0[i].unk0[9] =
            (D_80079B40[i].button & 0x800) ? (D_800799E0[i].unk0[9] + 1) : 0;
        D_800799E0[i].unk0[10] =
            (D_80079B40[i].button & 0x400) ? (D_800799E0[i].unk0[10] + 1) : 0;
        D_800799E0[i].unk0[11] =
            (D_80079B40[i].button & 0x200) ? (D_800799E0[i].unk0[11] + 1) : 0;
        D_800799E0[i].unk0[12] =
            (D_80079B40[i].button & 0x100) ? (D_800799E0[i].unk0[12] + 1) : 0;
        D_800799E0[i].unk0[13] =
            (D_80079B40[i].button & 0x1000) ? (D_800799E0[i].unk0[13] + 1) : 0;
        if (i == 0) {
            s32 buttons;
            buttons = D_80079B58.button;

            D_80079AC0.unk0[0] = (buttons & 0x8000) ? (D_80079AC0.unk0[0] + 1) : 0;
            D_80079AC0.unk0[1] = (buttons & 0x4000) ? (D_80079AC0.unk0[1] + 1) : 0;
            D_80079AC0.unk0[2] = (buttons & 0x2) ? (D_80079AC0.unk0[2] + 1) : 0;
            D_80079AC0.unk0[3] = (buttons & 0x4) ? (D_80079AC0.unk0[3] + 1) : 0;
            D_80079AC0.unk0[4] = (buttons & 0x8) ? (D_80079AC0.unk0[4] + 1) : 0;
            D_80079AC0.unk0[5] = (buttons & 0x1) ? ((D_80079AC0.unk0[5] ^ 0) + 1) : 0;
            D_80079AC0.unk0[6] =
                (buttons & 0x2000) ? (D_80079AC0.unk0[((6 & 0xFFu) & 0xFFu) & 0xFFu] + 1)
                                     : 0;
            D_80079AC0.unk0[7] = (buttons & 0x20) ? (D_80079AC0.unk0[7] + 1) : 0;
            D_80079AC0.unk0[8] = (buttons & 0x10) ? (D_80079AC0.unk0[8] + 1) : 0;
            D_80079AC0.unk0[9] = (buttons & 0x800) ? (D_80079AC0.unk0[9] + 1) : 0;
            D_80079AC0.unk0[10] = (buttons & 0x400) ? (D_80079AC0.unk0[10] + 1) : 0;
            D_80079AC0.unk0[11] = (buttons & 0x200) ? (D_80079AC0.unk0[11] + 1) : 0;
            D_80079AC0.unk0[12] = (buttons & 0x100) ? (D_80079AC0.unk0[12] + 1) : 0;
            D_80079AC0.unk0[13] = (buttons & 0x1000) ? (D_80079AC0.unk0[13] + 1) : 0;
            if ((buttons & 0x20) && (buttons & 0x10)) {
                D_800799C0[i].unk0[1] =
                    (buttons & 0x4000) ? (D_800799C0[i].unk0[1] + 1) : 0;
            }
        }
        D_80079AF8[i].unk2 = D_80079AF8[i].unk0;
        D_80079AF8[i].unk0 = D_80079B40[i].button;
        D_80079AF8[i].unk4 =
            (u16) (D_80079AF8[i].unk0 & ~D_80079AF8[i].unk2);
        D_80079AF8[i].unk6 =
            D_80079AF8[i].unk2 & ~D_80079AF8[i].unk0;
        D_80079AF8[i].unk8 = func_80015D60(D_80079B40[i].stick_x, 7, 0x3B);
        D_80079AF8[i].unkC = func_80015D60(D_80079B40[i].stick_y, 7, 0x3D);
    }

    D_80079D69 = 1;
    osSetThreadPri(&D_80079BA8, old_pri);
}

void func_800165F0(void) {
    func_80016934(0);
    if (D_80079B90[0].errno == 0) {
        osContGetReadData(D_80079B40);
    }
}

void func_8001662C(void) {
    while (TRUE) {
        osRecvMesg(&D_80079B60, NULL, OS_MESG_BLOCK);
        if (D_80079BA0 == 1) {
            func_800165F0();
        }
        else {
            osSendMesg(&D_80079B78, NULL, OS_MESG_NOBLOCK);
        }
    }
}

// joy_thread_entry
void func_800166DC(UNUSED void* arg0) {
    s32 eeprom_type = osEepromProbe(&D_80079B60);
    func_80016864();
    func_80014DC4();
    //EEPROM Check that causes the no controller error
    if (eeprom_type < EEPROM_TYPE_16K) {
        D_80079B90[0].errno = 8;
    }
    func_8001662C();
}

// joy_init
void func_80016734(void) {
    osCreateMesgQueue(&D_80079B60, &D_80079B38, 1);
    osCreateMesgQueue(&D_80079B78, &D_80079B3C, 1);
    func_8001DCB0(&D_80079BA8, &D_80079D58, THREAD_ID_JOY, func_800166DC, NULL, &D_80079D70[JOY_THREAD_STACK_SIZE / sizeof(u64)], JOY_THREAD_PRI);
    osSetEventMesg(OS_EVENT_SI, &D_80079B60, &D_80079B38);
    osContInit(&D_80079B60, &D_80079D68, D_80079B90);
    osStartThread(&D_80079BA8);
}

u8 controller_getError(void) {
    return D_80079B90[0].errno;
}

u8 func_80016800(s32 arg0) {
    return D_80079D6C[arg0];
}

void func_80016810(void) {
    if (MQ_GET_COUNT(&D_80079F70) == 1) {
        func_80016934(1);
        osStopThread(&D_80079BA8);
        osContStartReadData(&D_80079B60);
        osStartThread(&D_80079BA8);
    }
}

void func_80016864(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        D_80079AF8[i].unk0 = 0;
        D_80079AF8[i].unk2 = 0;
        D_80079AF8[i].unk4 = 0;
        D_80079AF8[i].unk6 = 0;
        D_80079AF8[i].unk8 = 0.0f;
        D_80079AF8[i].unkC = 0.0f;
        
        for (j = 0; j < (s32)ARRLEN(D_800799C0[i].unk0); j++) {
            D_800799C0[i].unk0[j] = 0;
        }
        
        for (j = 0; j < ARRLEN(D_800799E0[i].unk0); j++) {
            D_800799E0[i].unk0[j] = 0;
        }
    }
}

void func_8001690C(s32 arg0, s32 arg1) {
    D_800799E0[arg0].unk0[6] = arg1;
}

OSMesgQueue* func_80016928(void) {
    return &D_80079B78;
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
        D_80079BA0 = arg0;
    }
    __osRestoreInt(temp_a0);
}

OSContPad* func_800169A8(void) {
    return &D_80079B58;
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

void func_80016A48() {
    osSendMesg(&D_80079F70, NULL, OS_MESG_NOBLOCK);
}

s32 func_80016A74(s32 ctrl, f32* magnitude) {
    f32 stick[2];
    f32 mag;
    f32 angle;

    angle = -1.0f;
    func_80016068(ctrl, stick);
    mag = sqrtf(stick[0] * stick[0] + stick[1] * stick[1]);
    if (mag != 0.0f) {
        angle = func_80013B70(stick[1], stick[0], mag);
    }
    if (magnitude != NULL) {
        *magnitude = (1.0f < mag) ? 1.0f : mag;
    }
    return angle;
}

s32 func_80016B30(s32 ctrl, s32 button) {
    return D_800799E0[ctrl].unk0[button];
}

s32 func_80016B54(s32 ctrl, s32 button) {
    return D_800799E0[ctrl].unk0[button + 6];
}

s32 func_80016B78(s32 ctrl, s32 button) {
    return D_800799E0[ctrl].unk0[button + 9];
}

s32 func_80016B9C(s32 ctrl, u16 mask) {
    return D_80079AF8[ctrl].unk0 & mask;
}

s32 func_80016BBC(s32 ctrl, u16 mask) {
    return D_80079AF8[ctrl].unk4 & mask;
}

void func_80016BDC(s32 ch) {
    osContSetCh(ch);
}
