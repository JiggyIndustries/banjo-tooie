#include "core1/1E44F80.h"

Acmd* func_8002D450(SndVoice* voice, s16* outp, Acmd* p) {
    Acmd* ptr = p;
    s16 inp;
    s32 inCount;
    s32 incr;
    f32 finCount;

    inp = 0x170;
    if (voice->unk48) {
        ptr = func_8002C5F8(voice, &inp, 0xB8, p);
        aDMEMMove(ptr++, inp, *outp, 0x170);
    } else {
        if (voice->unk44 > 1.99996) {
            voice->unk44 = 1.99996f;
        }
        voice->unk44 = (s32)(voice->unk44 * 32768.0f);
        voice->unk44 = voice->unk44 / 32768.0f;
        finCount = voice->unk4C + voice->unk44 * 184.0f;
        inCount = (s32)finCount;
        voice->unk4C = finCount - (f32)inCount;
        ptr = func_8002C5F8(voice, &inp, inCount, p);
        incr = (s32)(voice->unk44 * 32768.0f);
        {
            Acmd* _a = ptr++;
            _a->words.w0 = _SHIFTL(A_RESAMPLE, 24, 8) | _SHIFTL(osVirtualToPhysical(voice->unk40), 0, 24);
            _a->words.w1 = _SHIFTL(voice->unk50, 30, 2) | _SHIFTL(incr, 14, 16) | _SHIFTL(inp, 2, 12);
        }
        voice->unk50 = 0;
    }
    return ptr;
}

s32 func_8002D694(SndVoice *arg0, s32 arg1, SndWaveTable *arg2) {
    func_8002CC9C(arg0, arg1, arg2);
    return 0;
}
