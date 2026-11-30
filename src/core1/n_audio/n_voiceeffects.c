#include "core1/n_audio/n_voiceeffects.h"

// func_8002D030
Acmd* n_alVoiceEffectsPull(SndVoice* voice, s16* arg1, s32 arg2, Acmd* cmdList) {
    Acmd* ptr = cmdList;
    f32 ratio;

    ptr = n_alResamplePull(voice, arg1, cmdList);
    if (voice->distortion != 0 && voice->distortion < 0x40) {
        if (voice->distortion >= 6) {
            ratio = 26755.0f / sqrtf(voice->distortion + 1.0f);
        } else {
            ratio = 65536.0f / (voice->distortion + 1.0f);
        }
        if (ratio < 7723.0f) {
            ratio = 7723.0f;
        }
        // Opcode 0, distortion: the voice's buffer times the count, saturating, then times ratio / 65536.
        {
            Acmd* _a = ptr++;
            _a->words.w0 = *arg1 & 0xFFFF;
            _a->words.w1 = (((u32)ratio & 0xFFFF) << 16) | ((voice->distortion + 1) & 0xFFFF);
        }
    }
    if (voice->filter.q > 0) {
        if (voice->filter.flags) {
            _init_resonantLpfilter((PoleFilter *) &voice->filter, 22050.0f);
        }
        // Loads the coefficients as the POLEF table. With coef[0] or coef[1] set, POLEF is a biquad on the buffer at
        // the low half of w0.
        {
            Acmd* _a = ptr++;
            _a->words.w0 = 0x0B000020;
            _a->words.w1 = osVirtualToPhysical(voice->filter.coef);
        }
        if (voice->filter.flags == 2) {
            voice->filter.flags = 0;
        }
        {
            Acmd* _a = ptr++;
            _a->words.w0 = 0x0E000000 | ((voice->filter.flags & 0xFF) << 16) | (*arg1 & 0xFFFF);
            _a->words.w1 = osVirtualToPhysical(voice->filter.state) & 0xFFFFFF & 0xFFFFFF;
        }
        voice->filter.flags = 0;
    }
    return ptr;
}

// func_8002D328
s32 n_alVoiceEffectsParam(SndVoice* voice, s32 paramID, void* param) {
    f32* value = (f32*)&param;

    switch (paramID) {
        case 4:
            voice->filter.q = 0;
            n_alLoadParam(voice, 4, param);
            break;
        case 0x12:
            voice->filter.q = (s32)param;
            voice->filter.flags |= 2;
            break;
        case 0x13:
            voice->filter.cutoff = *value;
            voice->filter.flags |= 2;
            break;
        case 0x11:
            voice->distortion = (s32)param;
            break;
        default:
            n_alLoadParam(voice, paramID, param);
            break;
    }
    return 0;
}
