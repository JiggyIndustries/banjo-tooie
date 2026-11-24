#include "core1/1E39740.h"

typedef struct OscState {
    /* 0x00 */ struct OscState* next;
    /* 0x04 */ u8 type;
    /* 0x05 */ u8 pad5[0x22 - 0x5];
    /* 0x22 */ u16 unk22;
    /* 0x24 */ u16 unk24;
    /* 0x28 */ union {
        struct {
            u8 unk0;
            u8 unk1;
        } type1;
        struct {
            f32 cents;
        } type80;
    } unk28;
} OscState;

extern OscState* D_8007EA40;
extern OscState* D_8007EA44;

// Pow by squaring: 1.030993f ** exponent (cents to pitch ratio).
f32 func_80021C10(u8 exponent)
{
    f32 base;
    f32 ratio;

    base = 1.030993f;
    ratio = 1.0f;

    while (exponent) {
        if (exponent & 1)
            ratio *= base;
        base *= base;
        exponent >>= 1;
    }

    return ratio;
}

ALMicroTime func_80021C8C(void** oscState, f32* initVal, u8 oscType, u8 oscRate, u8 oscDepth, u8 oscDelay) {
    OscState* state;
    ALMicroTime result = 0;

    if (oscDelay == 0) {
        return 0;
    }
    if (D_8007EA40 != NULL) {
        state = D_8007EA40;
        D_8007EA40 = D_8007EA40->next;
        state->type = oscType;
        *oscState = state;
        result = oscDelay << 14;
        switch (oscType) {
            case 1:
                state->unk24 = 0;
                state->unk22 = 259 - oscRate;
                state->unk28.type1.unk0 = oscDepth >> 1;
                state->unk28.type1.unk1 = 127 - state->unk28.type1.unk0;
                *initVal = state->unk28.type1.unk1;
                break;
            case 0x80:
                state->unk28.type80.cents = func_80021C10(oscDepth);
                state->unk24 = 0;
                state->unk22 = 259 - oscRate;
                *initVal = 1.0f;
                break;
            default:
                break;
        }
    }
    return result;
}

ALMicroTime func_80021E1C(void* oscState, f32* updateVal) {
    f32 sp2C;
    OscState* state = oscState;
    ALMicroTime result = AL_USEC_PER_FRAME;

    switch (state->type) {
        case 1:
            state->unk24++;
            if (state->unk24 >= state->unk22) {
                state->unk24 = 0;
            }
            sp2C = (f32)state->unk24 / (f32)state->unk22;
            sp2C = func_8001395C(sp2C * 6.2831855f);
            sp2C = state->unk28.type1.unk0 * sp2C;
            *updateVal = state->unk28.type1.unk1 + sp2C;
            break;
        case 0x80:
            state->unk24++;
            if (state->unk24 >= state->unk22) {
                state->unk24 = 0;
            }
            sp2C = (f32)state->unk24 / (f32)state->unk22;
            sp2C = func_8001395C(sp2C * 6.2831855f) * state->unk28.type80.cents;
            *updateVal = func_80027170(sp2C);
            break;
        default:
            break;
    }
    return result;
}

void func_80022060(void* oscState) {
    ((OscState*)oscState)->next = D_8007EA40;
    D_8007EA40 = oscState;
}

void func_80022084(ALSeqpConfig* config, s32 count) {
    OscState* item;
    s32 i;

    D_8007EA44 = func_80020EE4(NULL, 0, config->heap, count, sizeof(OscState));
    D_8007EA40 = D_8007EA44;
    D_8007EA40 = D_8007EA44;
    item = D_8007EA44;
    for (i = 0; i < count - 1; i++) {
        item->next = &D_8007EA44[i + 1];
        item = item->next;
    }
    item->next = NULL;
    config->initOsc = func_80021C8C;
    config->updateOsc = func_80021E1C;
    config->stopOsc = func_80022060;
}
