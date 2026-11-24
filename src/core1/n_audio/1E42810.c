#include "core1/1E42810.h"

Acmd* func_8002B7C8(void* filter, s16* inp, s16* outp, s32 outCount, Acmd* p);
s16 func_8002BAAC(f32 vol, f32 tgt, s32 count, u16* ratel);

extern AudioSynth* D_800411F4;
extern f32 D_80041D90;
extern u8 D_8007EA30;
extern u8 D_8007EA31;
extern u8 D_8007EA32;

typedef struct {
    u32 w0;
    u32 w1;
} TTAcmd;
typedef struct TTItemE_s {
    struct TTItemE_s *next;
    s32 time; // timestamp in samples
    union {
        s16 s;
        u16 u;
    } type; // event type
    s16 unk_A;
    union {
        void *p;
        f32 f;
        s32 i;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } arg;
    union {
        s32 i;
        struct {
            s16 h;
            u8 b12;
            u8 b13;
        } s;
    } arg2;
    u8 unk_14;
    u8 unk_15;
    u8 pad_16[2];
    f32 unk_18;
    s32 unk_1C;
    void *unk_20;
} TTItemE;
typedef struct {
    u8 pad_0[0x44];
    f32 pitch;
    s32 unk_48;
    u8 pad_4C[0xC];
    s16 pan;
    s16 volume;
    s16 vol_l;
    s16 vol_r;
    s16 dry;
    s16 wet;
    u16 rate_frac_l;
    s16 rate_l;
    s16 target_l;
    u16 rate_frac_r;
    s16 rate_r;
    s16 target_r;
    s32 ramp_pos;
    s32 ramp_len;
    s32 vol_dirty;
    TTItemE *events; // update queue head
    s32 events_tail;
    s32 active;
    u8 pad_88[4];
    u8 delay;
    u8 pad_8D[3];
    s16 unk_90;
    s16 unk_92;
    u8 pad_94[0x24];
    s32 unk_B8;
} TTVceE;
typedef struct {
    u8 pad_0[0x88];
    s32 unk_88;
} TTHdlE;
extern s16 D_8004138E[];
s16 func_8002BCBC();

TTAcmd *func_8002AD60(TTVceE *voice_in, void *start_time, TTAcmd *cmd_in);

s16 D_80041290[128] = {32767, 32764, 32757, 32744, 32727, 32704, 32677, 32644, 32607, 32564, 32517, 32464,
    32407, 32344, 32277, 32205, 32127, 32045, 31958, 31866, 31770, 31668, 31561,
    31450, 31334, 31213, 31087, 30957, 30822, 30682, 30537, 30388, 30234, 30075,
    29912, 29744, 29572, 29395, 29214, 29028, 28838, 28643, 28444, 28241, 28033,
    27821, 27605, 27385, 27160, 26931, 26698, 26461, 26220, 25975, 25726, 25473,
    25216, 24956, 24691, 24423, 24151, 23875, 23596, 23313, 23026, 22736, 22442,
    22145, 21845, 21541, 21234, 20924, 20610, 20294, 19974, 19651, 19325, 18997,
    18665, 18331, 17993, 17653, 17310, 16965, 16617, 16266, 15913, 15558, 15200,
    14840, 14477, 14113, 13746, 13377, 13006, 12633, 12258, 11881, 11503, 11122,
    10740, 10357, 9971, 9584, 9196, 8806, 8415, 8023, 7630, 7235, 6839, 6442, 6044,
    5646, 5246, 4845, 4444, 4042, 3640, 3237, 2833, 2429, 2025, 1620, 1216, 810,
    405, 0};

void func_8002ACE0(void* seqp, s32 ticks, u8 status, u8 byte1, u8 byte2, u8 byte3) {
    SeqEvent evt;
    s32 deltaTime;

    evt.type = 2;
    evt.msg.ctl.ticks = 0;
    evt.msg.ctl.status = status;
    evt.msg.ctl.chan = byte1;
    evt.msg.ctl.ctrl = byte2;
    evt.msg.ctl.value = byte3;
    evt.msg.ctl.duration = 0;
    deltaTime = ticks;
    func_80026500(&((SeqPlayer*)seqp)->evtq, &evt, deltaTime, 0);
}

// Envelope mixer: voice pull, parameter handler, volume ramp math, bus pull over voices.
// Drains the voice's timestamped update queue, emitting mixer commands per 184-sample sub-frame.
TTAcmd *func_8002AD60(TTVceE *voice_in, void *start_time, TTAcmd *cmd_in)
{
    TTAcmd *cmd = cmd_in;
    TTVceE *voice = voice_in;
    s16 dmem_off;
    s32 prev_time;
    s32 time = start_time;
    s32 delta;
    s16 out_pos;
    s32 new_vol;
    TTItemE *done;
    s32 remaining;
    TTItemE *start_evt;
    s32 start_vol;
    TTItemE *alt_start_evt;
    TTItemE *free_evt;

    out_pos = 0;
    remaining = 0xB8;
    dmem_off = 0;

    while (voice->events != 0) {
        prev_time = time;
        time = voice->events->time;

        delta = (time - prev_time + 0xB7) / 0xB8 * 0xB8;
        if (delta == 0)
            time = prev_time;

        if (delta > remaining)
            break;

        switch (voice->events->type.u) {
            case 0xD: // start voice
                start_evt = voice->events;
                if (start_evt->unk_A != 0)
                    voice->unk_48 = 1;

                func_8002CC9C(voice, 5, start_evt->unk_20);
                voice->active = 1;
                voice->vol_dirty = 1;
                voice->ramp_pos = 0;
                voice->ramp_len = (start_evt->unk_1C + 0xB7) / 0xB8 * 0xB8;

                start_vol = (start_evt->arg2.s.h + start_evt->arg2.s.h) / 2;
                voice->volume = start_vol;
                voice->pan = start_evt->arg2.s.b12;
                voice->dry = (D_80041290[start_evt->arg2.s.b13 & 0x7F] & 0xFFFE) | (start_evt->arg2.s.b13 >> 7);

                if (!D_8007EA30)
                    voice->dry = voice->dry & 0xFFFE;

                voice->wet = D_8004138E[-(start_evt->arg2.s.b13 & 0x7F)] & 0xFFFE;

                if (D_8007EA32)
                    voice->pan = (voice->pan >> 1) + 0x20;
                else if (D_8007EA31)
                    voice->pan = 0x40;

                if (start_evt->unk_1C != 0) {
                    voice->vol_l = 1;
                    voice->vol_r = 1;
                } else {
                    voice->vol_l = (D_80041290[voice->pan] * voice->volume) >> 15;
                    voice->vol_r = (D_8004138E[-voice->pan] * voice->volume) >> 15;
                }

                voice->pitch = start_evt->arg.f;
                voice->unk_92 = start_evt->unk_15;
                voice->unk_90 = (s32) start_evt->unk_18;
                voice->unk_B8 = 1;
                voice->delay = start_evt->unk_14;
                break;

            case 0xB: // set volume
            case 0xC: // set pan
            case 0x10: // set fxmix
                cmd = func_8002B7C8(voice, &dmem_off, &out_pos, delta, cmd);

                if (voice->ramp_pos >= voice->ramp_len) {
                    voice->target_l = (D_80041290[voice->pan] * voice->volume) >> 15;
                    voice->target_r = (D_8004138E[-voice->pan] * voice->volume) >> 15;
                    voice->ramp_pos = voice->ramp_len;
                    voice->vol_l = voice->target_l;
                    voice->vol_r = voice->target_r;
                } else {
                    voice->vol_l = func_8002BCBC(voice->vol_l, voice->ramp_pos, voice->rate_l, voice->rate_frac_l);
                    voice->vol_r = func_8002BCBC(voice->vol_r, voice->ramp_pos, voice->rate_r, voice->rate_frac_r);
                }

                if (voice->vol_l == 0)
                    voice->vol_l = 1;
                if (voice->vol_r == 0)
                    voice->vol_r = 1;

                if (voice->events->type.s == 0xC) {
                    if (D_8007EA32)
                        voice->pan = (voice->events->arg.h.lo >> 1) + 0x20;
                    else if (D_8007EA31)
                        voice->pan = 0x40;
                    else
                        voice->pan = voice->events->arg.i;
                }

                if (voice->events->type.s == 0xB) {
                    voice->ramp_pos = 0;
                    new_vol = voice->events->arg.i;
                    new_vol = (new_vol + new_vol) / 2;
                    voice->volume = new_vol;
                    voice->ramp_len = (voice->events->arg2.i + 0xB7) / 0xB8 * 0xB8;
                }

                if (voice->events->type.s == 0x10) {
                    if (((voice->dry ^ voice->wet) & 1) ^ ((voice->events->arg.i + 1) >> 7)) {
                        if (D_8007EA30) {
                            if (voice->pan > 0x40)
                                voice->dry = voice->dry ^ 1;
                            else
                                voice->wet = voice->wet ^ 1;
                        }
                    }
                    voice->dry = (D_80041290[voice->events->arg.i & 0x7F] & 0xFFFE) | (voice->dry & 1);
                    voice->wet = (D_8004138E[-(voice->events->arg.i & 0x7F)] & 0xFFFE) | (voice->wet & 1);
                }

                voice->vol_dirty = 1;
                break;

            case 0xE: // start voice
                alt_start_evt = voice->events;
                if (alt_start_evt->unk_A != 0)
                    voice->unk_48 = 1;

                func_8002CC9C(voice, 5, alt_start_evt->arg.p);
                voice->active = 1;
                break;

            case 0xF: // stop
                cmd = func_8002B7C8(voice, &dmem_off, &out_pos, delta, cmd);
                func_8002B684(voice, 4, 0);
                break;

            case 0x0: // free
                free_evt = voice->events;
                ((TTHdlE *) free_evt->arg.p)->unk_88 = 0;
                func_80021884(free_evt->arg.p);
                break;

            case 0x7: // set pitch
                cmd = func_8002B7C8(voice, &dmem_off, &out_pos, delta, cmd);
                voice->pitch = voice->events->arg.f;
                break;

            case 0x8: // unity pitch
                cmd = func_8002B7C8(voice, &dmem_off, &out_pos, delta, cmd);
                voice->unk_48 = 1;
                break;

            case 0x5:
                cmd = func_8002B7C8(voice, &dmem_off, &out_pos, delta, cmd);
                func_8002CC9C(voice, 5, voice->events->arg.p);
                break;

            default:
                cmd = func_8002B7C8(voice, &dmem_off, &out_pos, delta, cmd);
                func_8002B684(voice, voice->events->type.s, voice->events->arg.p);
                break;
        }

        out_pos += delta * 2;
        remaining = remaining - delta;

        done = voice->events;
        voice->events = voice->events->next;
        if (voice->events == 0)
            voice->events_tail = 0;

        func_800217F4(done);
    }

    cmd = func_8002B7C8(voice, &dmem_off, &out_pos, remaining, cmd);

    if (voice->ramp_pos > voice->ramp_len)
        voice->ramp_pos = voice->ramp_len;

    return cmd;
}

s32 func_8002B684(void* filter, s32 paramID, void* param) {
    SndVoice* e = (SndVoice*)filter;

    switch (paramID) {
        case 3:
            if (e->em_ctrlTail != NULL) {
                e->em_ctrlTail->next = param;
            } else {
                e->em_ctrlList = param;
            }
            e->em_ctrlTail = param;
            break;
        case 4:
            e->em_first = 1;
            e->em_motion = 0;
            e->em_volume = 1;
            e->em_segEnd = 0;
            e->unk4C = 0.0f;
            e->unk50 = 1;
            e->unk48 = 0;
            func_8002D328(e, 4, param);
            break;
        case 9:
            e->em_motion = 1;
            break;
        default:
            func_8002D328(e, paramID, param);
            break;
    }
    return 0;
}

Acmd* func_8002B7C8(void* filter, s16* inp, s16* outp, s32 outCount, Acmd* p) {
    Acmd* ptr = p;
    SndVoice* e = (SndVoice*)filter;

    if (e->em_motion != 1 || !outCount) {
        return ptr;
    }

    ptr = func_8002D030(e, inp, outCount, p);

    if (e->em_first) {
        e->em_first = 0;

        e->em_ltgt = (e->em_volume * D_80041290[e->em_pan]) >> 15;
        e->em_lratm = func_8002BAAC(e->em_cvolL, e->em_ltgt, e->em_segEnd, &e->em_lratl);
        e->em_rtgt = (e->em_volume * D_80041290[0x7F - e->em_pan]) >> 15;
        e->em_rratm = func_8002BAAC(e->em_cvolR, e->em_rtgt, e->em_segEnd, &e->em_rratl);

        aSetVolume(ptr++, A_LEFT | A_VOL, e->em_cvolL, e->em_dryamt, e->em_wetamt);
        aSetVolume(ptr++, A_RIGHT | A_VOL, e->em_rtgt, e->em_rratm, e->em_rratl);
        aSetVolume(ptr++, A_RATE, e->em_ltgt, e->em_lratm, e->em_lratl);
        {
            Acmd* _a = ptr++;
            _a->words.w0 = _SHIFTL(A_ENVMIXER, 24, 8) | _SHIFTL(A_INIT | A_NOAUX, 16, 8) | _SHIFTL(e->em_cvolR, 0, 16);
            _a->words.w1 = osVirtualToPhysical(e->em_state);
        }
    } else {
        aEnvMixer(ptr++, A_CONTINUE | A_NOAUX, osVirtualToPhysical(e->em_state));
    }

    *inp += 0xB8 * 2;
    e->em_delta += 0xB8;

    return ptr;
}

s16 func_8002BAAC(f32 vol, f32 tgt, s32 count, u16* ratel) {
    s16 s;
    s16 tmp;
    f32 invn;
    f32 a;
    f32 f;

    if (count == 0) {
        if (tgt >= vol) {
            *ratel = 0xFFFF;
            return 0x7FFF;
        } else {
            *ratel = 0;
            return -0x8000;
        }
    }

    invn = 1.0f / count;

    if (tgt < 1.0f) {
        tgt = 1.0f;
    }

    if (vol <= 0.0f) {
        vol = 1.0f;
    }

    a = (tgt - vol) * invn * 8.0f;
    s = a;

    f = a - s;
    s--;
    f += 1.0f;

    tmp = f;
    s += tmp;
    f -= tmp;

    *ratel = 65535.0f * f;

    return s;
}

// Interpolated volume after a number of ramp steps.
s16 func_8002BCBC(base, steps, delta, frac)
s16 base;
s32 steps;
s16 delta;
u16 frac;
{
    s32 inc;

    steps = steps >> 3;
    if (!steps)
        return base;

    inc = frac * steps;
    inc = inc >> 16;
    inc += delta * steps;
    base = base + inc;

    return base;
}

Acmd* func_8002BD40(s32 sampleOffset, Acmd* p, s32 bus, s32* count) {
    Acmd* ptr = p;
    AudioAuxBus* m = &D_800411F4->unk34[bus];
    SndVoice** sources = m->sources;
    u32 i;
    s32 n = 0;
    u32 max = 1;
    u32 ratio;

    aClearBuffer(ptr++, 0x7C0, 0x2E0);
    *count = 0;
    for (i = 0; i < m->sourceCount; i++) {
        if (sources[i]->vvoice != NULL && sources[i]->vvoice->unk18 == bus && sources[i]->vvoice->voice != NULL
            && sources[i]->vvoice->voice->unk8C >= 0x40) {
            ptr = func_8002AD60(sources[i], sampleOffset, ptr);
            (*count)++;
            n++;
            if (sources[i]->vvoice->voice->unk8C > max) {
                max = sources[i]->vvoice->voice->unk8C;
            }
        }
    }
    if (n != 0) {
        max -= 0x3E;
        if (max >= 7) {
            ratio = D_80041D90 / sqrtf(max);
        } else {
            ratio = 65536.0f / max;
        }
        {
            Acmd* _a = ptr++;
            _a->words.w0 = 0x4E0;
            _a->words.w1 = ((ratio & 0xFFFF) << 16) | (max & 0xFFFF);
        }
        {
            Acmd* _a = ptr++;
            _a->words.w0 = 0x650;
            _a->words.w1 = ((ratio & 0xFFFF) << 16) | (max & 0xFFFF);
        }
    }
    for (i = 0; i < m->sourceCount; i++) {
        if ((sources[i]->vvoice != NULL && sources[i]->vvoice->unk18 == bus
             && (sources[i]->vvoice->voice == NULL || sources[i]->vvoice->voice->unk8C < 0x40))
            || (sources[i]->vvoice == NULL && bus == 0)) {
            Acmd* prev = ptr;

            ptr = func_8002AD60(sources[i], sampleOffset, ptr);
            if (ptr != prev) {
                (*count)++;
            }
        }
    }
    return ptr;
}
