#include "core1/musicstep.h"

u8 D_8007AE80[32];
s32 D_8007AEA0[6];
s32 D_8007AEB8[6];
s32 D_8007AED0[6];
u8 D_8007AEE8[6];

// TU-NOTE: the .rodata of this file starts with this constant; it is a 16-byte object whose zero words belong to
// it, as the alignment in the ROM shows.
const struct { f32 x; f32 pad[3]; } D_80041720 = { 1e+06f };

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
