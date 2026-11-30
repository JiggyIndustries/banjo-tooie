#include "core1/n_audio/n_drvrNew.h"

void _n_designLowpass(f32 rate, f32 freq, f32 q, f32* a, f32* b);
void _n_init_lpfilter(PoleFilter* lp);

const ConstF32 D_80041D10 = {3.1415927f};
const ConstF32 D_80041D14 = {1.4142137f};
const ConstF32 D_80041D18 = {1.0594631f};
const ConstF32 D_80041D1C = {0.9438743f};
const ConstF32 D_80041D20 = {26768.0f};
const ConstF32 D_80041D24 = {26768.0f};
const ConstF32 D_80041D28 = {173123.4f};

s32 D_80041200[26] = {
    // sections, length
    3, 2200,
    // input, output, feedback, feedforward, gain, chorus rate, chorus depth, low pass
    0, 1184, 9830, -9830, 0, 0, 0, 0,
    416, 832, 3276, -3276, 16383, 0, 0, 0,
    0, 1320, 5000, 0, 0, 0, 0, 20480,
};
s32 D_80041268[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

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
