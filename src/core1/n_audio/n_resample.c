#include "core1/n_audio/n_resample.h"

// func_8002D450
Acmd* n_alResamplePull(SndVoice* voice, s16* outp, Acmd* p) {
    Acmd* ptr = p;
    s16 inp;
    s32 inCount;
    s32 incr;
    f32 finCount;

    inp = 0x170;
    if (voice->rs_upitch) {
        ptr = n_alAdpcmPull(voice, &inp, 0xB8, p);
        aDMEMMove(ptr++, inp, *outp, 0x170);
    } else {
        if (voice->rs_ratio > 1.99996) {
            voice->rs_ratio = 1.99996f;
        }
        voice->rs_ratio = (s32)(voice->rs_ratio * 32768.0f);
        voice->rs_ratio = voice->rs_ratio / 32768.0f;
        finCount = voice->rs_delta + voice->rs_ratio * 184.0f;
        inCount = (s32)finCount;
        voice->rs_delta = finCount - (f32)inCount;
        ptr = n_alAdpcmPull(voice, &inp, inCount, p);
        incr = (s32)(voice->rs_ratio * 32768.0f);
        {
            Acmd* _a = ptr++;
            _a->words.w0 = _SHIFTL(A_RESAMPLE, 24, 8) | _SHIFTL(osVirtualToPhysical(voice->rs_state), 0, 24);
            _a->words.w1 = _SHIFTL(voice->rs_first, 30, 2) | _SHIFTL(incr, 14, 16) | _SHIFTL(inp, 2, 12);
        }
        voice->rs_first = 0;
    }
    return ptr;
}

s32 func_8002D694(SndVoice *arg0, s32 arg1, SndWaveTable *arg2) {
    n_alLoadParam(arg0, arg1, arg2);
    return 0;
}
