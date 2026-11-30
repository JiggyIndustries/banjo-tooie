#include "core1/n_audio/n_reverb.h"

Acmd* _n_loadOutputBuffer(ReverbFx* r, ReverbDelay* d, s32 chan, s32 buff, Acmd* p);
Acmd* _n_loadBuffer(ReverbFx* r, s32 chan, s16* curr_ptr, s32 buff, s32 count, Acmd* p);
Acmd* __n_saveBuffer(ReverbFx* r, s32 chan, s16* curr_ptr, s32 buff, Acmd* p);
Acmd* __n_filterBuffer(PoleFilter* lp, s32 chan, s32 buff, Acmd* p);
f32 _n_doModFunc(ReverbDelay* d, s32 count);
void _n_init_lpfilter(PoleFilter* lp);

extern AudioSynth* n_syn;
extern u8 gFxBusStereo[];
#ifdef AVOID_UB
#define gFxBusInverted (gFxBusStereo + 1)
#else
extern u8 gFxBusInverted[];
#endif

// func_800272B0
Acmd* n_alFxPull(s32 sampleOffset, Acmd* cmdList, s32 bus) {
    Acmd* ptr = cmdList;
    ReverbFx* r = n_syn->auxBus[bus].fx;
    s16 i;
    s16 buff1;
    s16 buff2;
    s16 input;
    s16 output;
    s16* in_ptr;
    s16* out_ptr;
    s16* prev_out_ptr = NULL;
    ReverbDelay* d;
    s32 count = 1;
    u32 j;

    ptr = n_alAuxBusPull(sampleOffset, cmdList, bus, &count);
    input = 0x7C0;
    output = 0x930;
    buff1 = 0;
    buff2 = 0x170;
    if (!gFxBusStereo[bus]) {
        aMix(ptr++, 0, 0xC000, 0x7C0, input);
        aMix(ptr++, 0, 0x4000, 0x930, input);
    }
    ptr = __n_saveBuffer(r, 0, r->input[0], input, ptr);
    if (gFxBusStereo[bus]) {
        ptr = __n_saveBuffer(r, 1, r->input[1], 0x930, ptr);
    }
    for (j = 0; j <= gFxBusStereo[bus]; j++) {
        aClearBuffer(ptr++, output, 0xB8 << 1);
        for (i = 0; i < r->section_count; i++) {
            d = &r->delay[i];
            in_ptr = &r->input[j][-d->input];
            out_ptr = &r->input[j][-d->output];
            if (gFxBusInverted[bus] && gFxBusStereo[bus]) {
                d->ffcoef = -d->ffcoef;
                d->fbcoef = -d->fbcoef;
            }
            if (in_ptr == prev_out_ptr) {
                s16 t = buff2;
                buff2 = buff1;
                buff1 = t;
            } else {
                ptr = _n_loadBuffer(r, j, in_ptr, buff1, 0xB8, ptr);
            }
            ptr = _n_loadOutputBuffer(r, d, j, buff2, ptr);
            if (d->ffcoef) {
                aMix(ptr++, 0, (u16)d->ffcoef, buff1, buff2);
                if (!d->rs && !d->lp) {
                    ptr = __n_saveBuffer(r, j, out_ptr, buff2, ptr);
                }
            }
            if (d->fbcoef) {
                aMix(ptr++, 0, (u16)d->fbcoef, buff2, buff1);
                ptr = __n_saveBuffer(r, j, in_ptr, buff1, ptr);
            }
            if (d->lp) {
                ptr = __n_filterBuffer(d->lp, j, buff2, ptr);
            }
            if (!d->rs) {
                ptr = __n_saveBuffer(r, j, out_ptr, buff2, ptr);
            }
            if (d->gain) {
                if (gFxBusStereo[bus]) {
                    aMix(ptr++, 0, (u16)d->gain, buff2, output);
                } else {
                    u32 gain = d->gain * 1.4142f;

                    if (gain > 0x7FFF) {
                        gain = 0x7FFF;
                    }
                    aMix(ptr++, 0, (u16)gain, buff2, output);
                }
            }
            prev_out_ptr = &r->input[j][d->output];
        }
        if (gFxBusStereo[bus] && j == 0) {
            ptr = _n_loadBuffer(r, 1, r->input[1], input, 0xB8, ptr);
            if (gFxBusInverted[bus]) {
                aMix(ptr++, 0, 0x5A82, output, 0x650);
            } else {
                aMix(ptr++, 0, 0x5A82, output, 0x4E0);
            }
        } else {
        }
        aDMEMMove(ptr++, output, 0x7C0, 0xB8 << 1);
        r->input[j] += 0xB8;
        if (r->input[j] > &r->base[j][r->length]) {
            r->input[j] -= r->length;
        }
    }
    return ptr;
}

// alFxParam: set one delay line parameter; low 3 bits of param select it, the rest the delay line
// func_80027AF0
s32 n_alFxParamHdl(ReverbFx *fx, s32 param, void *value_ptr)
{
    ReverbFx *effect = fx;
    s32 type = param & 7;
    s32 section = param >> 3;
    s32 value = *(s32 *) value_ptr;
    f32 unk_0;

    if (section >= effect->section_count) {
        return 0;
    }

    switch (type) {
        case 0:
            effect->delay[section].input =
                ((s32) value * n_syn->outputRate / 1000) & 0xFFFFFFF8;
            break;
        case 1:
            effect->delay[section].output =
                ((s32) value * n_syn->outputRate / 1000) & 0xFFFFFFF8;
            break;
        case 2:
            effect->delay[section].fbcoef = (s16) value;
            break;
        case 3:
            effect->delay[section].ffcoef = (s16) value;
            break;
        case 4:
            effect->delay[section].gain = (s16) value;
            break;
        case 5:
            effect->delay[section].rsinc =
                (((f32) value / 1000.0f) * 2.0f) / n_syn->outputRate;
            break;
        case 6:
            unk_0 = value;
            break;
        case 7:
            if (effect->delay[section].lp) {
                effect->delay[section].lp->unk0 = (s16) value;
                _n_init_lpfilter(effect->delay[section].lp);
            }
            break;
    }

    if (effect->delay[section].input >= effect->length - 16) {
        effect->delay[section].input = effect->length - 16;
    }
    if (effect->delay[section].input >= effect->length - 8) {
        effect->delay[section].input = effect->length - 8;
    }
    if (effect->delay[section].input >= effect->delay[section].output) {
        effect->delay[section].output = effect->delay[section].input + 8;
    }

    if (effect->delay[section].rs) {
        if (type != 6) {
            if ((effect->delay[section].output - effect->delay[section].input) != 0) {
                unk_0 = effect->delay[section].rsgain /
                          (effect->delay[section].output - effect->delay[section].input) *
                          173123.404906676f;
            } else {
                unk_0 = 0;
            }
        }
        effect->delay[section].rsgain =
            (effect->delay[section].output - effect->delay[section].input) *
            (unk_0 / 173123.404906676f);
    }
    return 0;
}

// func_80028010
Acmd* _n_loadOutputBuffer(ReverbFx* r, ReverbDelay* d, s32 chan, s32 buff, Acmd* p) {
    Acmd* ptr = p;
    s32 ratio;
    s32 count;
    s32 rbuff = 0x2E0;
    s16* out_ptr;
    f32 fincount;
    f32 fratio;
    f32 delta;
    s32 ramalign = 0;
    s32 length;
    s32 inCount = 0xB8;
    s16 tmp;

    if (d->rs) {
        length = d->output - d->input;
        delta = _n_doModFunc(d, inCount);
        delta /= length;
        delta = (s32)(delta * 0x8000);
        delta = delta / 0x8000;
        fratio = 1.0f - delta;
        fincount = d->rs->delta + (fratio * (f32)inCount);
        count = (s32)fincount;
        d->rs->delta = fincount - (f32)count;
        out_ptr = &r->input[chan][-(d->output - d->rsdelta)];
        ramalign = ((s32)out_ptr & 0x7) >> 1;
        ptr = _n_loadBuffer(r, chan, out_ptr - ramalign, rbuff, count + ramalign, ptr);
        ratio = (s32)(fratio * 0x8000);
        tmp = buff >> 8;
        {
            Acmd* _a = ptr++;

            _a->words.w0 = _SHIFTL(A_RESAMPLE, 24, 8) | _SHIFTL(osVirtualToPhysical(d->rs->state[chan]), 0, 24);
            _a->words.w1 = _SHIFTL(d->rs->first, 30, 2) | _SHIFTL(ratio, 14, 16) | _SHIFTL(rbuff + (ramalign << 1), 2, 12) | _SHIFTL(tmp, 0, 2);
        }
        d->rs->first = 0;
        d->rsdelta += count - inCount;
    } else {
        out_ptr = &r->input[chan][-d->output];
        ptr = _n_loadBuffer(r, chan, out_ptr, buff, 0xB8, ptr);
    }
    return ptr;
}

// func_80028328
Acmd* _n_loadBuffer(ReverbFx* r, s32 chan, s16* curr_ptr, s32 buff, s32 count, Acmd* p) {
    Acmd* ptr = p;
    s32 after_end;
    s32 before_end;
    s16* updated_ptr;
    s16* delay_end;

    delay_end = &r->base[chan][r->length];
    if (curr_ptr < r->base[chan]) {
        curr_ptr += r->length;
    }
    updated_ptr = curr_ptr + count;
    if (updated_ptr > delay_end) {
        after_end = updated_ptr - delay_end;
        before_end = delay_end - curr_ptr;
        {
            Acmd* _a = ptr++;

            _a->words.w0 = _SHIFTL(A_LOADBUFF, 24, 8) | _SHIFTL(before_end << 1, 12, 12) | _SHIFTL(buff, 0, 12);
            _a->words.w1 = osVirtualToPhysical(curr_ptr);
        }
        {
            Acmd* _a = ptr++;

            _a->words.w0 = _SHIFTL(A_LOADBUFF, 24, 8) | _SHIFTL(after_end << 1, 12, 12) | _SHIFTL(buff + (before_end << 1), 0, 12);
            _a->words.w1 = osVirtualToPhysical(r->base[chan]);
        }
    } else {
        Acmd* _a = ptr++;

        _a->words.w0 = _SHIFTL(A_LOADBUFF, 24, 8) | _SHIFTL(count << 1, 12, 12) | _SHIFTL(buff, 0, 12);
        _a->words.w1 = osVirtualToPhysical(curr_ptr);
    }
    return ptr;
}

// func_80028520
Acmd* __n_saveBuffer(ReverbFx* r, s32 chan, s16* curr_ptr, s32 buff, Acmd* p) {
    Acmd* ptr = p;
    s32 after_end;
    s32 before_end;
    s16* updated_ptr;
    s16* delay_end;

    delay_end = &r->base[chan][r->length];
    if (curr_ptr < r->base[chan]) {
        curr_ptr += r->length;
    }
    updated_ptr = curr_ptr + 0xB8;
    if (updated_ptr > delay_end) {
        after_end = updated_ptr - delay_end;
        before_end = delay_end - curr_ptr;
        {
            Acmd* _a = ptr++;

            _a->words.w0 = _SHIFTL(A_SAVEBUFF, 24, 8) | _SHIFTL(before_end << 1, 12, 12) | _SHIFTL(buff, 0, 12);
            _a->words.w1 = osVirtualToPhysical(curr_ptr);
        }
        {
            Acmd* _a = ptr++;

            _a->words.w0 = _SHIFTL(A_SAVEBUFF, 24, 8) | _SHIFTL(after_end << 1, 12, 12) | _SHIFTL(buff + (before_end << 1), 0, 12);
            _a->words.w1 = osVirtualToPhysical(r->base[chan]);
        }
    } else {
        Acmd* _a = ptr++;

        _a->words.w0 = _SHIFTL(A_SAVEBUFF, 24, 8) | _SHIFTL(0xB8 << 1, 12, 12) | _SHIFTL(buff, 0, 12);
        _a->words.w1 = osVirtualToPhysical(curr_ptr);
    }
    return ptr;
}

// func_800286FC
Acmd* __n_filterBuffer(PoleFilter* lp, s32 chan, s32 buff, Acmd* p) {
    Acmd* ptr = p;
    s16 tmp;

    tmp = buff >> 8;
    aLoadADPCM(ptr++, 32, osVirtualToPhysical(lp->coef));
    // With coef[0] and coef[1] clear, POLEF is the n_audio pole filter. The ucode takes bit 14 of the gain for A_INIT.
    {
        Acmd* _a = ptr++;

        _a->words.w0 = _SHIFTL(A_POLEF, 24, 8) | _SHIFTL(lp->flags, 16, 8) | _SHIFTL(lp->unk2, 0, 16);
        _a->words.w1 = _SHIFTL(tmp, 24, 8) | _SHIFTL(osVirtualToPhysical((&lp->stateL)[chan]), 0, 24);
    }
    lp->flags = 0;
    return ptr;
}

// func_800287FC
f32 _n_doModFunc(ReverbDelay* d, s32 count) {
    f32 val;

    d->rsval += d->rsinc * count;
    d->rsval = (d->rsval > 2.0f) ? d->rsval - 4.0f : d->rsval;
    val = d->rsval;
    val = (val < 0.0f) ? -val : val;
    val -= 1.0f;
    return d->rsgain * val;
}
