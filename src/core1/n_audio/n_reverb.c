#include "core1/n_audio/n_reverb.h"

Acmd* _n_loadOutputBuffer(ReverbFx* r, ReverbDelay* d, s32 chan, s32 buff, Acmd* p);
Acmd* _n_loadBuffer(ReverbFx* r, s32 chan, s16* curr_ptr, s32 buff, s32 count, Acmd* p);
Acmd* __n_saveBuffer(ReverbFx* r, s32 chan, s16* curr_ptr, s32 buff, Acmd* p);
Acmd* __n_filterBuffer(PoleFilter* lp, s32 chan, s32 buff, Acmd* p);
f32 _n_doModFunc(ReverbDelay* d, s32 count);
void _n_designLowpass(f32 rate, f32 freq, f32 q, f32* a, f32* b);
void _n_init_lpfilter(PoleFilter* lp);

extern AudioSynth* n_syn;
extern const ConstF32 D_80041D10;
extern const ConstF32 D_80041D14;
extern const ConstF32 D_80041D18;
extern const ConstF32 D_80041D1C;
extern const ConstF32 D_80041D20;
extern const ConstF32 D_80041D24;
extern const ConstF32 D_80041D28;
extern u8 gFxBusStereo[];
#ifdef AVOID_UB
#define gFxBusInverted (gFxBusStereo + 1)
#else
extern u8 gFxBusInverted[];
#endif

s32 D_80041200[26] = {
    // sections, length
    3, 2200,
    // input, output, feedback, feedforward, gain, chorus rate, chorus depth, low pass
    0, 1184, 9830, -9830, 0, 0, 0, 0,
    416, 832, 3276, -3276, 16383, 0, 0, 0,
    0, 1320, 5000, 0, 0, 0, 0, 20480,
};
s32 D_80041268[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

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

// func_800288C0
void _n_designLowpass(f32 rate, f32 freq, f32 q, f32* a, f32* b) {
    f32 w;
    f32 w2;
    f32 wq;

    if (freq >= rate - 200.0f) {
        freq = rate - 200.0f;
    }
    w = func_80013C48(freq * D_80041D10.x, rate);
    w2 = w * w;
    wq = (w * D_80041D14.x) / q;
    a[0] = w2 / (1.0f + w2 + wq);
    a[1] = a[0] * 2.0f;
    a[2] = a[0];
    b[1] = ((w2 - 1.0f) * 2.0f) / (1.0f + w2 + wq);
    b[2] = (1.0f + w2 - wq) / (1.0f + w2 + wq);
}

// func_80028A24
void _n_init_lpfilter(PoleFilter* lp) {
    s32 i;
    s32 temp;
    s16 fc;
    f32 ffc;
    f32 fcoef;
    f32 scale;

    temp = lp->unk0 * 16384.0f;
    fc = temp >> 15;
    lp->unk2 = 16384.0f - fc;
    lp->flags = 0;
    for (i = 0; i < 8; i++) {
        lp->coef[i] = 0;
    }
    lp->coef[i++] = fc;
    scale = 16384.0f;
    fcoef = ffc = fc / scale;
    for (; i < 16; i++) {
        fcoef *= ffc;
        lp->coef[i] = fcoef * scale;
    }
}

// Pitch ratio helper (power by squaring), used only by the sequence player.
// Semitone/cents ratio helper: raises a base constant to the power by repeated squaring
// func_80028B74
f32 alSemitones2Ratio(s32 power)
{
    f32 base;
    f32 result;

    result = 1.0f;
    if (power >= 0) {
        base = D_80041D18.x;
    } else {
        base = D_80041D1C.x;
        power = -power;
    }

    while (power != 0) {
        if (power & 1) {
            result = result * base;
        }
        base = base * base;
        power = power >> 1;
    }

    return result;
}

// func_80028C04
void _init_resonantLpfilter(PoleFilter* lp, f32 rate) {
    s32 i;
    f32 a[3];
    f32 b[3];

    if (lp->unk2 == 0) {
        return;
    }
    if (lp->unk2 < 10) {
        lp->unk2 = 10;
    }
    _n_designLowpass(rate, lp->unk0 + 10.0f, lp->unk2 / 10.0f, a, b);
    for (i = 3; i < 8; i++) {
        lp->coef[i] = 0;
    }
    lp->coef[0] = a[0] * (D_80041D20.x - lp->unk2 * 128.0f);
    lp->coef[1] = a[1] * (D_80041D24.x - lp->unk2 * 128.0f);
    lp->coef[2] = 0;
    lp->coef[8] = b[1] * -16384.0f;
    lp->coef[9] = b[2] * -16384.0f;
    for (i = 10; i < 16; i++) {
        lp->coef[i] = 0;
    }
}

// func_80028DF0
void n_alFxNew(ReverbFx** fx_ar, AudioSynthConfig* c, s16 bus, ALHeap* hp) {
    u16 i;
    u16 j;
    u16 k;
    s32* param = NULL;
    ReverbDelay* d;
    ReverbFx* r;

    *fx_ar = r = n_alHeapDBAlloc(NULL, 0, hp, 1, sizeof(ReverbFx));
    switch (c->fxType[bus]) {
        case AL_FX_CUSTOM:
            param = c->params[bus];
            break;
        default:
            param = D_80041268;
            break;
    }
    j = 0;
    r->section_count = param[j++];
    r->length = param[j++];
    r->delay = n_alHeapDBAlloc(NULL, 0, hp, r->section_count, sizeof(ReverbDelay));
    r->base[0] = n_alHeapDBAlloc(NULL, 0, hp, r->length, sizeof(s16));
    r->input[0] = r->base[0];
    r->base[1] = n_alHeapDBAlloc(NULL, 0, hp, r->length, sizeof(s16));
    r->input[1] = r->base[1];
    for (k = 0; k < r->length; k++) {
        r->base[0][k] = r->base[1][k] = 0;
    }
    for (i = 0; i < r->section_count; i++) {
        d = &r->delay[i];
        d->input = param[j++];
        d->output = param[j++];
        d->fbcoef = param[j++];
        d->ffcoef = param[j++];
        d->gain = param[j++];
        if (param[j]) {
            d->rsinc = (((f32)param[j++] / 1000.0f) * 2.0f) / c->outputRate;
            d->rsgain = ((f32)param[j++] / D_80041D28.x) * (d->output - d->input);
            d->rsval = 1.0f;
            d->rsdelta = 0;
            d->rs = n_alHeapDBAlloc(NULL, 0, hp, 1, sizeof(ReverbResampler));
            d->rs->state[0] = n_alHeapDBAlloc(NULL, 0, hp, 1, sizeof(RESAMPLE_STATE));
            d->rs->state[1] = n_alHeapDBAlloc(NULL, 0, hp, 1, sizeof(RESAMPLE_STATE));
            d->rs->delta = 0.0f;
            d->rs->first = 1;
        } else {
            d->rs = NULL;
            j++;
            j++;
        }
        if (param[j]) {
            d->lp = n_alHeapDBAlloc(NULL, 0, hp, 1, 0x38);
            d->lp->stateL = n_alHeapDBAlloc(NULL, 0, hp, 1, sizeof(POLEF_STATE));
            d->lp->stateR = n_alHeapDBAlloc(NULL, 0, hp, 1, sizeof(POLEF_STATE));
            d->lp->unk0 = param[j++];
            _n_init_lpfilter(d->lp);
        } else {
            d->lp = NULL;
            j++;
        }
    }
}

void func_800293B4(SndVoice* pv, ALDMANew dmaNew, ALHeap* hp) {
    pv->dc_state = n_alHeapDBAlloc(NULL, 0, hp, 1, sizeof(ADPCM_STATE));
    pv->dc_lstate = n_alHeapDBAlloc(NULL, 0, hp, 1, sizeof(ADPCM_STATE));
    pv->dc_dma = dmaNew(&pv->dc_dmaState);
    pv->dc_lastsam = 0;
    pv->dc_first = 1;
    pv->dc_memin = 0;
    pv->rs_state = n_alHeapDBAlloc(NULL, 0, hp, 1, sizeof(RESAMPLE_STATE));
    pv->rs_delta = 0.0f;
    pv->rs_first = 1;
    pv->rs_ratio = 1.0f;
    pv->rs_upitch = 0;
    pv->em_state = n_alHeapDBAlloc(NULL, 0, hp, 1, sizeof(ENVMIX_STATE));
    pv->em_first = 1;
    pv->em_motion = AL_STOPPED;
    pv->em_volume = 1;
    pv->em_ltgt = 1;
    pv->em_rtgt = 1;
    pv->em_cvolL = 1;
    pv->em_cvolR = 1;
    pv->em_dryamt = 0;
    pv->em_wetamt = 0;
    pv->em_lratm = 1;
    pv->em_lratl = 0;
    pv->em_lratm = 1;
    pv->em_lratl = 0;
    pv->em_delta = 0;
    pv->em_segEnd = 0;
    pv->em_pan = 0;
    pv->em_ctrlList = NULL;
    pv->em_ctrlTail = NULL;
    pv->distortion = 0;
    pv->filter.q = 0;
    pv->filter.cutoff = 0;
    pv->filter.state = n_alHeapDBAlloc(NULL, 0, hp, 1, sizeof(POLEF_STATE));
    pv->filter.flags = 0;
}
