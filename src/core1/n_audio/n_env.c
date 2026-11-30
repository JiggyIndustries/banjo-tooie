#include "core1/n_audio/n_env.h"

Acmd* __n_pullSubFrame(SndVoice *filter, s16* inp, s16* outp, s32 outCount, Acmd* p);
s16 __n_getRate(f32 vol, f32 tgt, s32 count, u16* ratel);

extern AudioSynth* n_syn;
extern const ConstF32 D_80041D90;
extern u8 gSoundModeSurround;
extern u8 gSoundModeMono;
extern u8 gSoundModeHeadphones;

s16 __n_getVol(s16 base, s32 steps, s16 delta, u16 frac);

Acmd *n_alEnvmixerPull(SndVoice *voice_in, s32 start_time, Acmd *cmd_in);

// D_80041290
s16 n_eqpower[128] = {32767, 32764, 32757, 32744, 32727, 32704, 32677, 32644, 32607, 32564, 32517, 32464,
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

// func_8002ACE0
void n_alSeqpSendMidi(void* seqp, s32 ticks, u8 status, u8 byte1, u8 byte2, u8 byte3) {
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
    n_alEvtqPostEvent(&((SeqPlayer*)seqp)->evtq, &evt, deltaTime, 0);
}

// Envelope mixer: voice pull, parameter handler, volume ramp math, bus pull over voices.
// Drains the voice's timestamped update queue, emitting mixer commands per 184-sample sub-frame.
// func_8002AD60
Acmd *n_alEnvmixerPull(SndVoice *voice_in, s32 start_time, Acmd *cmd_in)
{
    Acmd *cmd = cmd_in;
    SndVoice *voice = voice_in;
    s16 dmem_off;
    s32 prev_time;
    s32 time = start_time;
    s32 delta;
    s16 out_pos;
    s32 new_vol;
    SndEvent *done;
    s32 remaining;
    SndEvent *start_evt;
    s32 start_vol;
    SndEvent *alt_start_evt;
    SndEvent *free_evt;

    out_pos = 0;
    remaining = 0xB8;
    dmem_off = 0;

    while (voice->em_ctrlList != NULL) {
        prev_time = time;
        time = voice->em_ctrlList->time;

        delta = (time - prev_time + 0xB7) / 0xB8 * 0xB8;
        if (delta == 0)
            time = prev_time;

        if (delta > remaining)
            break;

        switch (voice->em_ctrlList->type) {
            case 0xD: // start voice
                start_evt = voice->em_ctrlList;
                if (start_evt->unkA != 0)
                    voice->rs_upitch = 1;

                n_alLoadParam(voice, 5, start_evt->unk20);
                voice->em_motion = 1;
                voice->em_first = 1;
                voice->em_delta = 0;
                voice->em_segEnd = (start_evt->unk1C + 0xB7) / 0xB8 * 0xB8;

                start_vol = (start_evt->unk10 + start_evt->unk10) / 2;
                voice->em_volume = start_vol;
                voice->em_pan = start_evt->unk12;
                voice->em_dryamt = (n_eqpower[start_evt->unk13 & 0x7F] & 0xFFFE) | (start_evt->unk13 >> 7);

                if (!gSoundModeSurround)
                    voice->em_dryamt = voice->em_dryamt & 0xFFFE;

                voice->em_wetamt = (&n_eqpower[127])[-(start_evt->unk13 & 0x7F)] & 0xFFFE;

                if (gSoundModeHeadphones)
                    voice->em_pan = (voice->em_pan >> 1) + 0x20;
                else if (gSoundModeMono)
                    voice->em_pan = 0x40;

                if (start_evt->unk1C != 0) {
                    voice->em_cvolL = 1;
                    voice->em_cvolR = 1;
                } else {
                    voice->em_cvolL = (n_eqpower[voice->em_pan] * voice->em_volume) >> 15;
                    voice->em_cvolR = ((&n_eqpower[127])[-voice->em_pan] * voice->em_volume) >> 15;
                }

                voice->rs_ratio = start_evt->value.f;
                voice->filter.q = start_evt->unk15;
                voice->filter.cutoff = (s32) start_evt->unk18;
                voice->filter.flags = 1;
                voice->distortion = start_evt->unk14;
                break;

            case 0xB: // set volume
            case 0xC: // set pan
            case 0x10: // set fxmix
                cmd = __n_pullSubFrame(voice, &dmem_off, &out_pos, delta, cmd);

                if (voice->em_delta >= voice->em_segEnd) {
                    voice->em_ltgt = (n_eqpower[voice->em_pan] * voice->em_volume) >> 15;
                    voice->em_rtgt = ((&n_eqpower[127])[-voice->em_pan] * voice->em_volume) >> 15;
                    voice->em_delta = voice->em_segEnd;
                    voice->em_cvolL = voice->em_ltgt;
                    voice->em_cvolR = voice->em_rtgt;
                } else {
                    voice->em_cvolL = __n_getVol(voice->em_cvolL, voice->em_delta, voice->em_lratm, voice->em_lratl);
                    voice->em_cvolR = __n_getVol(voice->em_cvolR, voice->em_delta, voice->em_rratm, voice->em_rratl);
                }

                if (voice->em_cvolL == 0)
                    voice->em_cvolL = 1;
                if (voice->em_cvolR == 0)
                    voice->em_cvolR = 1;

                if (voice->em_ctrlList->type == 0xC) {
                    if (gSoundModeHeadphones)
                        voice->em_pan = ((s16) voice->em_ctrlList->value.i >> 1) + 0x20;
                    else if (gSoundModeMono)
                        voice->em_pan = 0x40;
                    else
                        voice->em_pan = voice->em_ctrlList->value.i;
                }

                if (voice->em_ctrlList->type == 0xB) {
                    voice->em_delta = 0;
                    new_vol = voice->em_ctrlList->value.i;
                    new_vol = (new_vol + new_vol) / 2;
                    voice->em_volume = new_vol;
                    voice->em_segEnd = (voice->em_ctrlList->unk10w + 0xB7) / 0xB8 * 0xB8;
                }

                if (voice->em_ctrlList->type == 0x10) {
                    if (((voice->em_dryamt ^ voice->em_wetamt) & 1) ^ ((voice->em_ctrlList->value.i + 1) >> 7)) {
                        if (gSoundModeSurround) {
                            if (voice->em_pan > 0x40)
                                voice->em_dryamt = voice->em_dryamt ^ 1;
                            else
                                voice->em_wetamt = voice->em_wetamt ^ 1;
                        }
                    }
                    voice->em_dryamt = (n_eqpower[voice->em_ctrlList->value.i & 0x7F] & 0xFFFE) | (voice->em_dryamt & 1);
                    voice->em_wetamt = ((&n_eqpower[127])[-(voice->em_ctrlList->value.i & 0x7F)] & 0xFFFE) | (voice->em_wetamt & 1);
                }

                voice->em_first = 1;
                break;

            case 0xE: // start voice
                alt_start_evt = voice->em_ctrlList;
                if (alt_start_evt->unkA != 0)
                    voice->rs_upitch = 1;

                n_alLoadParam(voice, 5, (void *) alt_start_evt->value.i);
                voice->em_motion = 1;
                break;

            case 0xF: // stop
                cmd = __n_pullSubFrame(voice, &dmem_off, &out_pos, delta, cmd);
                n_alEnvmixerParam(voice, 4, NULL);
                break;

            case 0x0: // free
                free_evt = voice->em_ctrlList;
                free_evt->value.p->delay = 0;
                _n_freePVoice(free_evt->value.p);
                break;

            case 0x7: // set pitch
                cmd = __n_pullSubFrame(voice, &dmem_off, &out_pos, delta, cmd);
                voice->rs_ratio = voice->em_ctrlList->value.f;
                break;

            case 0x8: // unity pitch
                cmd = __n_pullSubFrame(voice, &dmem_off, &out_pos, delta, cmd);
                voice->rs_upitch = 1;
                break;

            case 0x5:
                cmd = __n_pullSubFrame(voice, &dmem_off, &out_pos, delta, cmd);
                n_alLoadParam(voice, 5, (void *) voice->em_ctrlList->value.i);
                break;

            default:
                cmd = __n_pullSubFrame(voice, &dmem_off, &out_pos, delta, cmd);
                n_alEnvmixerParam(voice, voice->em_ctrlList->type, (void *) voice->em_ctrlList->value.i);
                break;
        }

        out_pos += delta * 2;
        remaining = remaining - delta;

        done = voice->em_ctrlList;
        voice->em_ctrlList = voice->em_ctrlList->next;
        if (voice->em_ctrlList == NULL)
            voice->em_ctrlTail = NULL;

        __n_freeParam(done);
    }

    cmd = __n_pullSubFrame(voice, &dmem_off, &out_pos, remaining, cmd);

    if (voice->em_delta > voice->em_segEnd)
        voice->em_delta = voice->em_segEnd;

    return cmd;
}

// func_8002B684
s32 n_alEnvmixerParam(SndVoice *filter, s32 paramID, void *param) {
    SndVoice* e = filter;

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
            e->rs_delta = 0.0f;
            e->rs_first = 1;
            e->rs_upitch = 0;
            n_alVoiceEffectsParam(e, 4, param);
            break;
        case 9:
            e->em_motion = 1;
            break;
        default:
            n_alVoiceEffectsParam(e, paramID, param);
            break;
    }
    return 0;
}

// func_8002B7C8
Acmd* __n_pullSubFrame(SndVoice *filter, s16* inp, s16* outp, s32 outCount, Acmd* p) {
    Acmd* ptr = p;
    SndVoice* e = filter;

    if (e->em_motion != 1 || !outCount) {
        return ptr;
    }

    ptr = n_alVoiceEffectsPull(e, inp, outCount, p);

    if (e->em_first) {
        e->em_first = 0;

        e->em_ltgt = (e->em_volume * n_eqpower[e->em_pan]) >> 15;
        e->em_lratm = __n_getRate(e->em_cvolL, e->em_ltgt, e->em_segEnd, &e->em_lratl);
        e->em_rtgt = (e->em_volume * n_eqpower[0x7F - e->em_pan]) >> 15;
        e->em_rratm = __n_getRate(e->em_cvolR, e->em_rtgt, e->em_segEnd, &e->em_rratl);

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

// func_8002BAAC
s16 __n_getRate(f32 vol, f32 tgt, s32 count, u16* ratel) {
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
// func_8002BCBC
s16 __n_getVol(s16 base, s32 steps, s16 delta, u16 frac)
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

// func_8002BD40
Acmd* n_alAuxBusPull(s32 sampleOffset, Acmd* p, s32 bus, s32* count) {
    Acmd* ptr = p;
    AudioAuxBus* m = &n_syn->auxBus[bus];
    SndVoice** sources = m->sources;
    u32 i;
    s32 n = 0;
    u32 max = 1;
    u32 ratio;

    aClearBuffer(ptr++, 0x7C0, 0x2E0);
    *count = 0;
    for (i = 0; i < m->sourceCount; i++) {
        if (sources[i]->vvoice != NULL && sources[i]->vvoice->unk18 == bus && sources[i]->vvoice->voice != NULL
            && sources[i]->vvoice->voice->distortion >= 0x40) {
            ptr = n_alEnvmixerPull(sources[i], sampleOffset, ptr);
            (*count)++;
            n++;
            if (sources[i]->vvoice->voice->distortion > max) {
                max = sources[i]->vvoice->voice->distortion;
            }
        }
    }
    // Opcode 0, distortion, on main L and R for the voices pulled above. If each of them was restarted while
    // being pulled, max is still 1 and wraps here, and the ratio comes out 0.
    if (n != 0) {
        max -= 0x3E;
        if (max >= 7) {
            ratio = D_80041D90.x / sqrtf(max);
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
             && (sources[i]->vvoice->voice == NULL || sources[i]->vvoice->voice->distortion < 0x40))
            || (sources[i]->vvoice == NULL && bus == 0)) {
            Acmd* prev = ptr;

            ptr = n_alEnvmixerPull(sources[i], sampleOffset, ptr);
            if (ptr != prev) {
                (*count)++;
            }
        }
    }
    return ptr;
}
