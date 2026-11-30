#include "core1/bamotor.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ OSPfs pfs;
} MotorState;

u8 D_8007AE80[32];
s32 D_8007AEA0[6];
s32 D_8007AEB8[6];
s32 D_8007AED0[6];
u8 D_8007AEE8[6];
OSMesgQueue D_8007AEF0;
OSMesg D_8007AF08;
OSMesgQueue* D_8007AF0C;
OSThread D_8007AF10;
ThreadNoOddFpStorage D_8007B0C0;
u64 D_8007B0D0[0x40];
MotorState D_8007B2D0[4];

// TU-NOTE: the .rodata of this file starts with these constants; each is a 16-byte object whose zero words belong
// to it, as the alignment in the ROM shows.
const struct { f32 x; f32 pad[3]; } D_80041720 = { 1e+06f };
const struct { f32 x; f32 pad[3]; } D_80041730 = { 0.1f };

void baMotor_entry(void*);

#ifdef NON_MATCHING
// The ROM pads it to 16 bytes with two nops: it ends a file the decomp has not split off.
// Does nothing.
void func_80017840(void) {
}
#else
#pragma GLOBAL_ASM("src/core1/bamotor_head.inc")
#endif

void func_80017850(s32 index) {
    D_8007AEE8[index] = TRUE;
}

void func_80017864(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        D_8007AE80[i] = 0xFF;
    }
    for (i = 0; i < 6; i++) {
        D_8007AEE8[i] = TRUE;
    }
}

s32 func_800178C4(s32 index, s32 mask, f32 arg2) {
    SeqPlayer* seqp;
    s32 i;
    s32 j;
    u32 tempo;
    u32 ticks;
    s32 value;
    s32 pad[7]; // Matching: unused, keeps the stack layout.

    seqp = musicSlot_getCSeqp(index);
    if (seqp == NULL) {
        return 0;
    }
    if (seqp->unk18 != NULL) {
        tempo = func_800260B0(seqp);
        ticks = arg2 * D_80041720.x * seqp->unk18->base->division / tempo;
        if (ticks == 0) {
            for (i = 0; i < seqp->unk18->base->trackCount; i++) {
                if (D_8007AEE8[index] || (mask & (1U << i)) != (D_8007AED0[index] & (1U << i))) {
                    if (mask & (1U << i)) {
                        chanFade_setLevel(seqp, i, D_8007AE80[i]);
                    } else {
                        chanFade_setLevel(seqp, i, 0);
                    }
                }
            }
            D_8007AED0[index] = mask;
        } else {
            for (i = 0; i < seqp->unk18->base->trackCount; i++) {
                if (D_8007AEE8[index] || (mask & (1U << i)) != (D_8007AED0[index] & (1U << i))) {
                    if (mask & (1U << i)) {
                        value = D_8007AE80[i];
                    } else {
                        value = 0;
                    }
                    seqp->channels[i].fadeRate = arg2 * 10.0f;
                    chanFade_fadeTo(seqp, i, value, 0);
                }
            }
            D_8007AED0[index] = mask;
        }
        for (j = 0; j < seqp->unk18->base->trackCount; j++) {
            D_8007AE80[j] = 0xFF;
        }
        return 1;
    }
    for (j = 0; j < 32; j++) {
        if (D_8007AEE8[index] || (mask & (1U << j)) != (D_8007AED0[index] & (1U << j))) {
            if (mask & (1U << j)) {
                chanFade_setLevel(seqp, j, D_8007AE80[j]);
            } else {
                chanFade_setLevel(seqp, j, 0);
            }
        }
    }
    D_8007AED0[index] = mask;
    for (j = 0; j < 32; j++) {
        D_8007AE80[j] = 0xFF;
    }
    return 0;
}

s32 func_80017D74(s32 index, s32 tempo, f32 time) {
    SeqPlayer* seqp;
    s32 cur;
    s32 diff;

    seqp = musicSlot_getCSeqp(index);
    if (seqp->unk18 != NULL) {
        if (tempo == -1) {
            D_8007AEA0[index] = -1;
            D_8007AEB8[index] = 0;
            if (1) {} // Matching: needed for the match.
            return 1;
        }
        if (tempo != D_8007AEA0[index]) {
            cur = func_800260B0(seqp);
            if (time == 0.0f) {
                func_80026330(seqp, tempo);
                D_8007AEA0[index] = tempo;
                return 1;
            }
            if (cur < tempo) {
                diff = tempo - cur;
            } else {
                diff = cur - tempo;
            }
            D_8007AEA0[index] = tempo;
            D_8007AEB8[index] = diff / (time * 30.0f);
        }
        return 1;
    }
    D_8007AEA0[index] = -1;
    D_8007AEB8[index] = 0;
    if (index) {} // Matching: needed for the match.
    return 0;
}

void func_80017EC0(s32 index) {
    SeqPlayer* seqp;
    s32 tempo;

    seqp = musicSlot_getCSeqp(index);
    if (seqp != NULL && seqp->unk18 != NULL && D_8007AEB8[index] != 0 && !musicSlot_hasStopped(index)) {
        tempo = func_800260B0(seqp);
        if (tempo == D_8007AEA0[index]) {
            D_8007AEB8[index] = 0;
            return;
        }
        if (D_8007AEB8[index] + tempo < D_8007AEA0[index]) {
            tempo = (D_8007AEA0[index] < D_8007AEB8[index] + tempo) ? D_8007AEA0[index] : D_8007AEB8[index] + tempo;
        } else if (D_8007AEA0[index] < tempo - D_8007AEB8[index]) {
            tempo = (D_8007AEA0[index] > tempo - D_8007AEB8[index]) ? D_8007AEA0[index] : tempo - D_8007AEB8[index];
        } else {
            tempo = D_8007AEA0[index];
            D_8007AEB8[index] = 0;
        }
        func_80026330(seqp, tempo);
    }
}

void func_80017FC0(s32 index) {
    MotorState* motor = &D_8007B2D0[index];

    if (motor->unk4) {
        func_80016934(4);
        motor->unk4 = (osMotorStart(&motor->pfs) == 0);
        func_80016934(0);
    }
}

void func_80018028(s32 index) {
    MotorState* motor = &D_8007B2D0[index];

    if (motor->unk4) {
        func_80016934(4);
        motor->unk4 = (osMotorStop(&motor->pfs) == 0);
        func_80016934(0);
    }
}

void func_80018090(s32 index) {
    MotorState* motor = &D_8007B2D0[index];

    if (!motor->unk4) {
        func_80016934(4);
        motor->unk4 = (osMotorInit(D_8007AF0C, &motor->pfs, index) == 0);
        func_80016934(0);
    }
}

void func_80018108(s32 index) {
    MotorState* motor;

    if (controller_isConnected(index)) {
        func_80016934(4);
        motor = &D_8007B2D0[index];
        motor->unk0 = (osMotorInit(D_8007AF0C, &motor->pfs, index) == 0);
        func_80016934(0);
    }
}

// func_8001817C
void baMotor_entry(void* arg) {
    static s32 D_8007B4E0;
    MotorState* motor;
    s32 i;
    s32 prev;
    s32 period;
    f32 value;

    while (TRUE) {
        osRecvMesg(&D_8007AEF0, NULL, OS_MESG_BLOCK);
        D_8007B4E0++;
        if ((D_8007B4E0 & 0xF) == 0) {
            func_80018108((D_8007B4E0 >> 4) & 3);
        }
        for (i = 0; i < 4; i++) {
            motor = &D_8007B2D0[i];
            if (!motor->unk0) {
                continue;
            }
            if (!motor->unk4 && (D_8007B4E0 % 60) == 0) {
                func_80018090(i);
            }
            prev = motor->unk8;
            if (motor->unkC != motor->unk10) {
                value = ml_map_f(motor->unk10, 0.0f, motor->unkC, motor->unk14, motor->unk18);
                period = (1.0f - value) * 8.0f + 1;
                if (period < 2) {
                    motor->unk8 = period != 0 || value > 0.0f;
                } else {
                    motor->unk8 = (D_8007B4E0 % period) == 0;
                }
            } else {
                motor->unk8 = 0;
            }
            if (prev != motor->unk8 && !demo_isActive2()) {
                if (motor->unk8) {
                    func_80017FC0(i);
                } else {
                    func_80018028(i);
                }
            }
        }
    }
}

void func_800183D4(s32 index, s32 arg1, s32 arg2, s32 arg3) {
    f32 scale = 524288.0f;

    func_800187B4(index, arg1 / scale, arg2 / scale, arg3 / scale);
}

void func_80018444(void) {
    f32 dt = time_getDelta();
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_8007B2D0[i].unk0) {
            D_8007B2D0[i].unk10 = (D_8007B2D0[i].unkC < D_8007B2D0[i].unk10 + dt) ? D_8007B2D0[i].unkC : D_8007B2D0[i].unk10 + dt;
        }
    }
}

// Probes the four controller ports for rumble paks and starts the motor thread.
// func_800184E8
void baMotor_init(void) {
    s32 i;
    s32 status;

    func_80016934(4);
    D_8007AF0C = si_getReplyQueue();
    for (i = 0; i < 4; i++) {
        status = osPfsInit(D_8007AF0C, &D_8007B2D0[i].pfs, i);
        if (status == PFS_ERR_ID_FATAL || status == PFS_ERR_DEVICE) {
            status = osMotorInit(D_8007AF0C, &D_8007B2D0[i].pfs, i);
        }
        D_8007B2D0[i].unk0 = (status == 0);
        D_8007B2D0[i].unk4 = D_8007B2D0[i].unk0;
    }
    func_80016934(0);
    osCreateMesgQueue(&D_8007AEF0, &D_8007AF08, 1);
    thread_create(&D_8007AF10, (__OSThreadOddFpStorage *) &D_8007B0C0, THREAD_ID_MOTOR, baMotor_entry, NULL, &D_8007B0D0[0x40], 0x19);
    osStartThread(&D_8007AF10);
    viMgr_registerSignalMesg(&D_8007AEF0, NULL);
}

void func_8001862C(void) {
}

// func_80018634
void baMotor_forceStop(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        if (D_8007B2D0[i].unk4) {
            func_80016934(4);
            D_8007B2D0[i].unk4 = (osMotorInit(D_8007AF0C, &D_8007B2D0[i].pfs, i) == 0);
            for (j = 0; j < 3 && D_8007B2D0[i].unk4; j++) {
                D_8007B2D0[i].unk4 = (osMotorStop(&D_8007B2D0[i].pfs) == 0);
            }
            func_80016934(0);
        }
    }
}

void func_80018704(s32 index, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    MotorState* motor;

    if (arg3 != 0.0f) {
        motor = &D_8007B2D0[index];
        if (motor->unk0) {
            if (arg4 || !(D_80041730.x < motor->unkC - motor->unk10) || !(arg1 + arg2 < motor->unk18 + motor->unk14)) {
                motor->unkC = arg3;
                motor->unk14 = arg1;
                motor->unk10 = 0;
                motor->unk18 = arg2;
            }
        }
    }
}

void func_800187B4(s32 index, f32 arg1, f32 arg2, f32 arg3) {
    func_80018704(index, arg1, arg2, arg3, FALSE);
}

void func_800187E8(s32 index, f32 arg1, f32 arg2, f32 arg3) {
    func_80018704(index, arg1, arg2, arg3, TRUE);
}

void func_80018820(s32 index, f32 arg1, f32 arg2) {
    func_800187B4(index, arg1, arg1, arg2);
}

void func_80018854(s32 index, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    if (D_8007B2D0[index].unk0) {
        timedFunc_set_4(0.0f, func_800183D4, index, 0, (s32)(arg1 * 524288.0f), (s32)(arg3 * 524288.0f));
        timedFunc_set_4(arg3, func_800183D4, index, (s32)(arg1 * 524288.0f), (s32)(arg2 * 524288.0f), (s32)(arg4 * 524288.0f));
        timedFunc_set_4(arg3 + arg4, func_800183D4, index, (s32)(arg2 * 524288.0f), (s32)(arg2 * 524288.0f), (s32)(arg5 * 524288.0f));
        timedFunc_set_4(arg3 + arg4 + arg5, func_800183D4, index, (s32)(arg2 * 524288.0f), 0, (s32)(arg6 * 524288.0f));
    }
}

void func_800189A8(s32 index, Vec2f* entries, s16 count, f32 arg3, f32 arg4) {
    s32 i;
    f32 time;
    f32 nextTime;
    f32 value;
    f32 nextValue;

    if (D_8007B2D0[index].unk0) {
        for (i = 0; i < count - 1; i++) {
            time = entries[i].x * arg3;
            nextTime = entries[i + 1].x * arg3;
            value = entries[i].y * arg4;
            nextValue = entries[i + 1].y * arg4;
            timedFunc_set_4(time, func_800183D4, index, (s32)(value * 524288.0f), (s32)(nextValue * 524288.0f), (s32)((nextTime - time) * 524288.0f));
        }
    }
}
