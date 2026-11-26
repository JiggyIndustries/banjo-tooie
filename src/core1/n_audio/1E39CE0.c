#include "core1/1E39CE0.h"

extern AudioSynth* D_800411F4;
s32 D_8007EA50[32];

void func_80024A5C(SeqPlayer* seqp, SeqEvent* event);
void func_80024C9C(ALEventQueue* evtq, ALEventListItem* item);
void func_80024D90(SeqPlayer* seqp, f32 tempo);
void func_80024DD8(SeqPlayer* seqp);

void func_80022D1C(SeqPlayer *player);
void func_80023008(SeqPlayer *player, SeqEvent *evt);

ALMicroTime func_8002241C(SeqPlayer *arg);

void func_800221B0(SeqPlayer* seqp, ALSeqpConfig* c) {
    s32 i;
    ALEventListItem* items;
    SeqVoiceState* vs;
    SeqVoiceState* voices;
    ALHeap* hp = c->heap;

    seqp->bank = NULL;
    seqp->unk18 = NULL;
    seqp->drvr = D_800411F4;
    func_80026100(seqp);
    seqp->unk24 = 488;
    seqp->nextDelta = 0;
    seqp->state = AL_STOPPED;
    seqp->vol = 0x7FFF;
    seqp->debugFlags = c->debugFlags;
    seqp->frameTime = AL_USEC_PER_FRAME;
    seqp->curTime = 0;
    seqp->initOsc = c->initOsc;
    seqp->updateOsc = c->updateOsc;
    seqp->stopOsc = c->stopOsc;
    seqp->unk7C = 0.0f;
    seqp->unk80 = 1.0f;
    seqp->unk84 = NULL;
    seqp->unk89 = 0;
    seqp->unk88 = c->maxVoices;
    seqp->nextEvent.type = AL_SEQP_API_EVT;
    seqp->channelCount = c->maxChannels;
    seqp->channels = func_80020EE4(NULL, 0, hp, c->maxChannels, sizeof(SeqChannelState));
    func_8002A0CC(seqp);
    voices = func_80020EE4(NULL, 0, hp, c->maxVoices, sizeof(SeqVoiceState));
    seqp->vFreeList = NULL;
    for (i = 0; i < c->maxVoices; i++) {
        vs = &voices[i];
        vs->next = seqp->vFreeList;
        seqp->vFreeList = vs;
    }
    seqp->vAllocHead = NULL;
    seqp->vAllocTail = NULL;
    items = func_80020EE4(NULL, 0, hp, c->maxEvents, sizeof(ALEventListItem));
    func_800263C0(&seqp->evtq, items, c->maxEvents);
    seqp->node.next = NULL;
    seqp->node.handler = (ALVoiceHandler) func_8002241C;
    seqp->node.clientData = seqp;
    func_80026860(&seqp->node);
}

// Sequence player handler; processes queued events, returns ticks until the next one.
ALMicroTime func_8002241C(SeqPlayer *arg)
{
    SeqPlayer *player = arg;
    SeqEvent evt;
    SndHandle *hw_voice;
    s32 delay;
    SeqVoiceState *vstate;
    void *osc_state;
    f32 osc_value;
    u8 chan_idx;

    do {
        switch (player->nextEvent.type) {
            case 0:
                func_80022D1C(player);
                break;
            case 9:
                evt.type = 9;
                func_80026500(&player->evtq, &evt, player->frameTime, 1);
                break;
            case 5:
                hw_voice = player->nextEvent.msg.note.voice;
                func_80026FF0(hw_voice);
                func_80027090(hw_voice);
                vstate = hw_voice->clientPrivate;
                if (vstate->flags) {
                    func_8002A6A4(player, vstate);
                }
                func_80029670(player, hw_voice);
                break;
            case 6:
                hw_voice = player->nextEvent.msg.env.voice;
                vstate = hw_voice->clientPrivate;
                if (vstate->envPhase == 0) {
                    vstate->envPhase = 1;
                }
                delay = player->nextEvent.msg.env.delta;
                vstate->envEndTime = player->curTime + delay;
                vstate->envGain = player->nextEvent.msg.env.vol;
                func_80026BE0(hw_voice, func_80029D54(vstate, player), delay);
                break;
            case 22:
                vstate = player->nextEvent.msg.osc.vs;
                osc_state = player->nextEvent.msg.osc.oscState;
                delay = (*player->updateOsc)(osc_state, &osc_value);
                vstate->tremelo = (u8) osc_value;
                func_80026BE0(&vstate->voice, func_80029D54(vstate, player),
                              func_80029F5C(vstate, player->curTime));
                evt.type = 22;
                evt.msg.osc.vs = vstate;
                evt.msg.osc.oscState = osc_state;
                func_80026500(&player->evtq, &evt, delay, 0);
                break;
            case 23:
                vstate = player->nextEvent.msg.osc.vs;
                osc_state = player->nextEvent.msg.osc.oscState;
                chan_idx = player->nextEvent.msg.osc.chan;
                delay = (*player->updateOsc)(osc_state, &osc_value);
                vstate->vibrato = osc_value;
                func_80026E90(&vstate->voice, vstate->pitch * vstate->vibrato *
                                                   player->channels[chan_idx].pitchBend);
                if (player->channels[chan_idx].unk11) {
                    func_8002A7E0(&vstate->voice,
                                  (440.0f *
                                   func_80028B74((player->channels[chan_idx].unk12 +
                                                  (vstate->key - vstate->sound->keyMap.keyBase)) -
                                                 0x40) *
                                   player->channels[chan_idx].pitchBend) *
                                      vstate->vibrato);
                }
                evt.type = 23;
                evt.msg.osc.vs = vstate;
                evt.msg.osc.oscState = osc_state;
                evt.msg.osc.chan = chan_idx;
                func_80026500(&player->evtq, &evt, delay, 0);
                break;
            case 2:
            case 21:
                func_80023008(player, &player->nextEvent);
                break;
            case 7:
                func_80024A5C(player, &player->nextEvent);
                break;
            case 10:
                player->vol = player->nextEvent.msg.vol;
                for (vstate = player->vAllocHead; vstate != 0; vstate = vstate->next) {
                    func_80026BE0(&vstate->voice, func_80029D54(vstate, player),
                                  func_80029F5C(vstate, player->curTime));
                }
                break;
            case 24:
                player->unk7C = player->nextEvent.msg.pair.a;
                player->unk80 = player->nextEvent.msg.pair.b;
                for (vstate = player->vAllocHead; vstate != 0;) {
                    if (vstate->envPhase != 3) {
                        func_80026F40(&vstate->voice, func_80029E64(vstate, player));
                    }
                    vstate = vstate->next;
                }
                break;
            case 25:
                if (player->nextEvent.msg.fx.unk1 < 8) {
                    ReverbFx *unk_0 = func_8002A940(player->nextEvent.msg.fx.unk0);
                    if (unk_0) {
                        func_8002AA30(unk_0,
                                      (player->nextEvent.msg.fx.unk2 << 3) |
                                          (player->nextEvent.msg.fx.unk1 & 7),
                                      &player->nextEvent.msg.fx.unk4);
                    }
                } else {
                    PoleFilter *unk_1 = func_8002A9B8(player->nextEvent.msg.fx.unk0);
                    if (unk_1) {
                        func_8002AA74(unk_1, player->nextEvent.msg.fx.unk1,
                                      &player->nextEvent.msg.fx.unk4);
                    }
                }
                break;
            case 15:
                if (player->state != 1) {
                    player->state = 1;
                    func_80024DD8(player);
                }
                break;
            case 16:
                if (player->state == 2) {
                    for (vstate = player->vAllocHead; vstate != 0;
                         vstate = player->vAllocHead) {
                        func_80026FF0(&vstate->voice);
                        func_80027090(&vstate->voice);
                        if (vstate->flags) {
                            func_8002A6A4(player, vstate);
                        }
                        func_80029670(player, &vstate->voice);
                    }
                    player->state = 0;
                }
                break;
            case 17:
                if (player->state == 1) {
                    func_800266B0(&player->evtq, 0);
                    func_800266B0(&player->evtq, 21);
                    func_800266B0(&player->evtq, 2);
                    for (vstate = player->vAllocHead; vstate != 0; vstate = vstate->next) {
                        if (func_800298E4(player, &vstate->voice, 0xC350)) {
                            func_8002976C(player, &vstate->voice, 0xC350);
                        }
                    }
                    for (chan_idx = 0; chan_idx < 32; chan_idx++) {
                        player->channels[chan_idx].unk9 = player->channels[chan_idx].unkA;
                        if (player->channels[chan_idx].unk9 == 0) {
                            player->unk30 &= (1 << chan_idx) ^ -1;
                        } else {
                            player->unk30 |= 1 << chan_idx;
                        }
                    }
                    player->state = 2;
                    evt.type = 16;
                    func_80026500(&player->evtq, &evt, 0x7FFFFFFF, 0);
                }
                break;
            case 12:
                chan_idx = player->nextEvent.msg.priority.chan;
                player->channels[chan_idx].priority = player->nextEvent.msg.priority.priority;
                break;
            case 13:
                player->unk18 = player->nextEvent.msg.seq;
                player->unk30 = -1;
                func_8002A024(player, player->bank);
                goto switch_join;
            // Matching: these gotos are needed for the match.
            case 14:
                goto switch_join;
            case 1:
            case 3:
            case 4:
                goto switch_join;
        }
    switch_join:
        player->nextDelta = func_8002645C(&player->evtq, &player->nextEvent);
    } while (player->nextDelta == 0);

    player->curTime += player->nextDelta;
    return player->nextDelta;
}

// Pulls the next event from the cseq parser and dispatches it.
void func_80022D1C(SeqPlayer *player)
{
    SeqEvent evt;

    if (player->unk18 == 0)
        return;

    func_80025084(player->unk18, &evt, 1);

    switch (evt.type) {
        case 1:
            func_80023008(player, &evt);
            func_80024DD8(player);
            break;

        case 3:
            func_80024A5C(player, &evt);
            func_80024DD8(player);
            break;

        case 4:
            player->state = 2;
            evt.type = 0x10;
            func_80026500(&player->evtq, &evt, 0x7FFFFFFF, 0);
            break;

        case 0x12:
        case 0x13:
        case 0x14:
            func_80024DD8(player);
            break;

        default:
            break;
    }
}

void func_80022E20(SeqPlayer* seqp, u8 chan) {
    SeqVoiceState* vs;
    s16 vol;

    for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
        if ((vs->channel == chan) && (vs->envPhase != AL_PHASE_RELEASE)) {
            vol = func_80029D54(vs, seqp);
            func_80026BE0(&vs->voice, vol, func_80029F5C(vs, seqp->curTime));
        }
    }
}

void func_80022ECC(SeqPlayer* seqp, u8 chan) {
    SeqVoiceState* vs;
    s16 value;
    s8 offset;
    f32 bend;

    offset = (s8)seqp->channels[chan].unk12 - 0x40;
    bend = seqp->channels[chan].pitchBend;
    for (vs = seqp->vAllocHead; vs != NULL; vs = vs->next) {
        if (vs->channel == chan) {
            value = seqp->channels[chan].unk11;
            func_8002A890(&vs->voice, value);
            if (value != 0) {
                func_8002A7E0(&vs->voice, func_80028B74(vs->key - vs->sound->keyMap.keyBase + offset) * 440.0f * bend);
            }
        }
    }
}

// Handles one MIDI message: note on/off, aftertouch, controllers, program change, pressure, pitch bend.
void func_80023008(SeqPlayer *player, SeqEvent *evt)
{
    SndHandle *hw_voice;
    SeqVoiceState *it;
    s32 cmd;
    u8 midi_chan;
    u8 note;
    u8 vel;
    u8 ctrl;
    u8 value;
    SeqMidiEvent *midi;
    s16 volume;
    SeqEvent out_evt;
    s32 delay;
    SeqVoiceState *vs;
    u8 pan;
    SeqChannelState *chan_state;
    s32 unk_0;
    ALVoiceConfig voice_cfg;
    unkStruct800E9320 *snd;
    s16 note_cents;
    f32 pitch_mul;
    f32 osc_value;
    u8 unk_1;
    u8 enabled;
    f32 freq;
    void *osc_state;
    InstrumentEntry *prog_def;
    f32 fade_diff;
    f32 fade_step;
    u8 cur_vol;
    u8 target_vol;
    s32 change;
    s32 max_change;
    f32 fade_speed;
    f32 interval;
    s32 unk_2;
    s32 bend_raw;
    f32 bend_ratio;
    s32 bend_cents;
    midi = &evt->msg.ctl;
    cmd = midi->status & 0xF0;
    midi_chan = midi->chan;
    ctrl = (note = midi->ctrl);
    value = (vel = midi->value);
    switch (cmd) {
        case 0x90:
            if (vel != 0) {
                osc_state = NULL;
                if ((player->state != 1) ||
                    !(player->unk30 & (1 << midi_chan))) {
                    if (midi->duration != 0) {
                        out_evt.type = 0x15;
                        out_evt.msg.ctl.status = 0x80;
                        out_evt.msg.ctl.chan = midi_chan;
                        out_evt.msg.ctl.ctrl = note;
                        out_evt.msg.ctl.value = 0;
                        delay = player->unk24 * midi->duration;
                        D_8007EA50[midi_chan] = delay;
                        func_80026500(&player->evtq,&out_evt, delay, 0);
                    }
                    goto dummy_label_257363;
                }
                chan_state = &player->channels[midi_chan];
                snd = func_80029BA0(player, note, vel, midi_chan);
                if (snd == 0) {
                    return;
                }
                voice_cfg.priority = (s16) chan_state->priority;
                voice_cfg.fxBus = (s16) chan_state->unk7;
                voice_cfg.unityPitch = 0;
                vs = func_80029A04(player, note, vel, midi_chan, snd);
                if (vs == 0) {
                    return;
                }
                hw_voice = &vs->voice;
                func_800268D0(hw_voice, &voice_cfg);
                vs->unk26 = player->channels[midi_chan].program;
                vs->unk24 = player->channels[midi_chan].unk34;
                vs->sound = snd;
                vs->envPhase = 0;
                if ((s32) chan_state->sustain >= 0x40) {
                    vs->phase = 2U;
                } else {
                    vs->phase = 0U;
                }
                note_cents =
                    ((note - snd->keyMap.keyBase) * 0x64) + snd->keyMap.detune;
                if (chan_state->unk24 != 0) {
                    note_cents += chan_state->unk27;
                }
                vs->pitch = func_80027170(note_cents);
                if (chan_state->unk24 != 0) {
                    vs->envGain = chan_state->unk25;
                    vs->envEndTime = player->curTime + chan_state->unk18;
                } else {
                    vs->envGain = snd->unkC;
                    vs->envEndTime = player->curTime + snd->unk0;
                }
                vs->flags = 0U;
                if (chan_state->unk24 != 0) {
                    unk_0 = (s32) chan_state->unk28;
                } else {
                    prog_def = func_800E93AC(
                        player->channels[midi_chan].program);
                    unk_0 = (s32) prog_def->unk4;
                }
                osc_value = 127.0f;
                if ((unk_0 != 0) &&
                    (player->initOsc != 0)) {
                    if (chan_state->unk24 != 0) {
                        delay =
                            (*player->initOsc)(
                                &osc_state, &osc_value, chan_state->unk28,
                                chan_state->unk29, chan_state->unk2A,
                                chan_state->unk2B,
                                chan_state->unk31);
                    } else {
                        delay =
                            (*player->initOsc)(
                                &osc_state, &osc_value, prog_def->unk4, prog_def->unk5,
                                prog_def->unk6, prog_def->unk7,
                                chan_state->unk31);
                    }
                    if (delay != 0) {
                        out_evt.type = 0x16;
                        out_evt.msg.osc.vs = vs;
                        out_evt.msg.osc.oscState = osc_state;
                        func_80026500(&player->evtq,&out_evt, delay, 0);
                        vs->flags = (u8) (vs->flags | 1);
                        vs->unk3C = osc_state;
                    }
                }
                vs->tremelo = (u8) osc_value;
                osc_value = 1.0f;
                if (chan_state->unk24 != 0) {
                    unk_0 = (s32) chan_state->unk2C;
                } else {
                    unk_0 = (s32) prog_def->unk8;
                }
                if ((unk_0 != 0) &&
                    (player->initOsc != 0)) {
                    if (chan_state->unk24 != 0) {
                        delay =
                            (*player->initOsc)(
                                &osc_state, &osc_value, chan_state->unk2C,
                                chan_state->unk2D, chan_state->unk2E,
                                chan_state->unk2F,
                                chan_state->unk31);
                    } else {
                        delay =
                            (*player->initOsc)(
                                &osc_state, &osc_value, prog_def->unk8, prog_def->unk9,
                                prog_def->unkA,
                                prog_def->unkB,
                                chan_state->unk31);
                    }
                    if (delay != 0) {
                        out_evt.type = 0x17;
                        out_evt.msg.osc.vs = vs;
                        out_evt.msg.osc.oscState = osc_state;
                        out_evt.msg.osc.chan = midi_chan;
                        func_80026500(&player->evtq,&out_evt, delay, 0);
                        vs->flags = (u8) (vs->flags | 2);
                        vs->unk40 = osc_state;
                    }
                }
                vs->vibrato = osc_value;
                pitch_mul = vs->pitch * chan_state->pitchBend * vs->vibrato;
                unk_1 = func_80029E64(vs, player);
                enabled = chan_state->unk11;
                if (enabled != 0) {
                    freq =
                        440 * func_80028B74((note_cents / 100) + chan_state->unk12 - 0x40) * chan_state->pitchBend;
                } else {
                    freq = 127.0f;
                }
                pan = func_80029FA0(vs, player);
                volume = func_80029D54(vs, player);
                if (chan_state->unk24 != 0) {
                    delay = chan_state->unk18;
                } else {
                    delay = snd->unk0;
                }
                func_80026CB0(hw_voice, &snd->unk18, pitch_mul, volume, (s32) pan, (s32) unk_1,
                              (s32) enabled, freq, (s32) chan_state->unk13, delay);
                out_evt.type = 6;
                out_evt.msg.env.voice = hw_voice;
                if (chan_state->unk24 != 0) {
                    out_evt.msg.env.vol = chan_state->unk26;
                    out_evt.msg.env.delta = chan_state->unk1C;
                } else {
                    out_evt.msg.env.vol = snd->unkD;
                    out_evt.msg.env.delta = snd->unk4;
                }
                func_80026500(&player->evtq,&out_evt, delay, 0);
                if (midi->duration != 0) {
                    out_evt.type = 0x15;
                    out_evt.msg.ctl.status = 0x80;
                    out_evt.msg.ctl.chan = midi_chan;
                    out_evt.msg.ctl.ctrl = note;
                    out_evt.msg.ctl.value = 0;
                    delay = player->unk24 * midi->duration;
                    D_8007EA50[midi_chan] = delay;
                    func_80026500(&player->evtq,&out_evt, delay, 0);
                }
                if ((chan_state->unk10 & 1) && (player->unk84 != 0)) {
                    osSendMesg(player->unk84,
                               (OSMesg) ((D_8007EA50[midi_chan] & ~0xFF) | (chan_state->unk10 >> 2)), 0);
                }
                goto dummy_label_257363;
            }

        case 0x80:
            vs = func_80029B18(player, note, midi_chan);

            if (vs == 0) {
                return;
            }
            chan_state = &player->channels[midi_chan];
            if (vs->phase == 2) {
                vs->phase = 4U;
            } else {
                vs->phase = 3U;
                if (chan_state->unk24 != 0) {
                    func_8002976C(player, &vs->voice, chan_state->unk20);
                } else {
                    func_8002976C(player, &vs->voice,
                                  vs->sound->unk8);
                }
            }
            if ((chan_state->unk10 & 2) && (player->unk84 != 0)) {
                osSendMesg(player->unk84, (OSMesg) (((note << 0x10) | 8) | (chan_state->unk10 >> 2)), 0);
            }
            goto dummy_label_257363;

        case 0xA0:
            vs = func_80029B18(player, note, midi_chan);
            if (vs == 0) {
                return;
            }
            vs->velocity = value;
            func_80026BE0(&vs->voice, func_80029D54(vs, player),
                          func_80029F5C(vs, player->curTime));
            goto dummy_label_257363;

        case 0xD0:
            for (it = player->vAllocHead; it != 0; it = it->next) {
                if (it->channel == midi_chan) {
                    it->velocity = ctrl;
                    func_80026BE0(&it->voice, func_80029D54(it, player),
                                  func_80029F5C(it, player->curTime));
                }
            }

            goto dummy_label_257363;

        case 0xB0:
            switch ((s32) ctrl) {
                case 0xA:
                    player->channels[midi_chan].pan = value;
                    for (it = player->vAllocHead; it != 0;
                         it = it->next) {
                        if (it->channel == midi_chan) {
                            pan = func_80029FA0(it, player);
                            func_80026DE0(&it->voice, pan);
                        }
                    }

                    break;

                case 0xFD:
                    player->channels[midi_chan].unkB = value;
                    break;

                case 0xFF:
                    if (player->channels[midi_chan].unkB == 0) {
                        player->channels[midi_chan].unkB = 0x88;
                    }
                    if (player->channels[midi_chan].unkA != value) {
                        fade_diff = (f32) (value - player->channels[midi_chan].unk9);
                        fade_step = fade_diff / (f32) (player->channels[midi_chan].unkB & 0x7F);
                        if (fade_step < 0.0f) {
                            fade_step = -fade_step;
                        }
                        player->channels[midi_chan].unkC = fade_step;
                        if (player->channels[midi_chan].unkA == player->channels[midi_chan].unk9) {
                            player->channels[midi_chan].unkA = value;
                        } else {
                            player->channels[midi_chan].unkA = value;
                            break;
                        }
                    } else {
                        break;
                    }
                    midi->ctrl = 0xFEU;

                case 0xFE:
                    cur_vol = player->channels[midi_chan].unk9;
                    target_vol = player->channels[midi_chan].unkA;
                    fade_speed = player->channels[midi_chan].unkC;
                    vel = player->channels[midi_chan].unkB;
                    change = target_vol - cur_vol;
                    if (change > 0) {
                        if (player->channels[midi_chan].unkB & 0x80) {
                            fade_speed *= 2.0f;
                        }
                        max_change = (s32) fade_speed;
                        if (max_change == 0) {
                            max_change = 1;
                            interval = 1.0f / fade_speed;
                        } else {
                            interval = (f32) max_change / fade_speed;
                        }
                        if (change > max_change) {
                            change = max_change;
                        }
                    } else {
                        max_change = (s32) fade_speed;
                        if (max_change == 0) {
                            max_change = 1;
                            interval = fade_speed;
                        } else {
                            interval = (f32) max_change / fade_speed;
                        }
                        max_change = -max_change;
                        if (change < max_change) {
                            change = max_change;
                        }
                    }
                    cur_vol += change;
                    player->channels[midi_chan].unk9 = cur_vol;
                    if (cur_vol != target_vol) {
                        func_80026500(&player->evtq,evt,
                                      (s32) ((f32) (player->unk24 * 0x64) * interval), 0);
                    }
                    if (cur_vol != 0) {
                        player->unk30 |= 1 << midi_chan;
                    } else {
                        player->unk30 &= ~(1 << midi_chan);
                    }
                    func_80022E20(player, midi_chan);
                    break;

                case 0xFC:
                    player->channels[midi_chan].unk9 = value;
                    player->channels[midi_chan].unkA = value;
                    if (value == 0) {
                        player->unk30 &= (1 << midi_chan) ^ -1;
                    } else {
                        player->unk30 |= 1 << midi_chan;
                    }
                    func_80022E20(player, midi_chan);
                    break;

                case 0x21:
                    player->channels[midi_chan].unk11 = value;
                    func_80022ECC(player, midi_chan);
                    break;

                case 0x22:
                    player->channels[midi_chan].unk12 = value;
                    func_80022ECC(player, midi_chan);
                    break;

                case 0x23:
                    player->channels[midi_chan].unk13 = value;
                    for (it = player->vAllocHead; it != 0;
                         it = it->next) {
                        if (it->channel == midi_chan) {
                            func_8002AB30(&it->voice, value);
                        }
                    }

                    break;

                case 0x1E:
                    if (player->unk84 != 0) {
                        osSendMesg(player->unk84,
                                   (OSMesg) (((value & 7) | 0x10) |
                                       ((player->node.samplesLeft << 5) & ~0xFF)),
                                   0);
                    }
                    break;

                case 0x7:
                    player->channels[midi_chan].vol = value;
                    for (it = player->vAllocHead; it != 0;
                         it = it->next) {
                        if ((it->channel == midi_chan) &&
                            (it->envPhase != 3)) {
                            volume = func_80029D54(it, player);
                            func_80026BE0(&it->voice, volume,
                                          func_80029F5C(it, player->curTime));
                        }
                    }

                    break;

                case 0x10:
                    player->channels[midi_chan].priority = value;
                    break;

                case 0x40:
                    player->channels[midi_chan].sustain = value;
                    for (it = player->vAllocHead; it != 0;
                         it = it->next) {
                        if ((it->channel == midi_chan) &&
                            (it->phase != 3)) {
                            if ((s32) value >= 0x40) {
                                if (it->phase == 0) {
                                    it->phase = 2U;
                                }
                            } else if (it->phase == 2) {
                                it->phase = 0U;
                            } else if (it->phase == 4) {
                                it->phase = 3U;
                                // BUG: chan_state and vs are whatever an earlier note-on left them.
#ifdef AVOID_UB
                                chan_state = &player->channels[midi_chan];
                                vs = it;
#endif
                                if (chan_state->unk24 != 0) {
                                    func_8002976C(
                                        player, &it->voice,
                                        (0x3E80 > player->channels[midi_chan].unk20)
                                            ? 0x3E80
                                            : player->channels[midi_chan].unk20);
                                } else {
                                    func_8002976C(
                                        player, &it->voice,
                                        (0x3E80 >
                                         vs->sound->unk8)
                                            ? 0x3E80
                                            : vs->sound->unk8);
                                }
                            }
                        }
                    }

                    break;

                case 0x5B:
                    player->channels[midi_chan].fxmix =
                        (u8) ((player->channels[midi_chan].fxmix & 0x80) | value);
                    value = (u8) ((s32) player->channels[midi_chan].fxmix >> 7);

                case 0x41:
                    player->channels[midi_chan].fxmix =
                        (u8) ((player->channels[midi_chan].fxmix & 0x7F) | (value << 7));
                    for (it = player->vAllocHead; it != 0;
                         it = it->next) {
                        if ((it->channel == midi_chan) &&
                            (it->envPhase != 3)) {
                            func_80026F40(&it->voice, player->channels[midi_chan].fxmix);
                        }
                    }

                    break;

                case 0x5C:
                    if ((s32) value < D_800411F4->unk3C) {
                        player->channels[midi_chan].unk7 = value;
                    }
                    break;

                case 0x1A:
                    break;

                case 0x20:
                    player->channels[midi_chan].unk32 = value;
                    break;

                case 0x29:
                    unk_2 = (s32) ((f32) player->unk24 / player->unk18->unk8);
                    unk_2 = 0x03938700 / unk_2;
                    unk_2 = (unk_2 + (value & 0xFFFFFFFFu)) - 0x40;
                    func_80024D90(player, (f32) (0x03938700 / unk_2));
                    break;

                default:
                    break;
            }

            goto dummy_label_257363;

        case 0xC0:
            unk_0 = (player->channels[midi_chan].unk32 << 7) + note;
            // Matching: the empty else block is needed for the match.
            if (unk_0 < func_800E9048()) {
                func_8002A318(player, unk_0, midi_chan);
            } else {
            }
            goto dummy_label_257363;

        case 0xE0:
            bend_raw = ((value << 7) + ctrl) - 0x2000;
            bend_cents = (player->channels[midi_chan].bendRange * bend_raw) / 8192;
            bend_ratio = func_80027170(bend_cents);
            player->channels[midi_chan].pitchBend = bend_ratio;
            for (it = player->vAllocHead; it != 0; it = it->next) {
                if (it->channel == midi_chan) {
                    func_80026E90(&it->voice, it->pitch * bend_ratio * it->vibrato);
                    if (player->channels[midi_chan].unk11 != 0) {
                        func_8002A7E0(
                            &it->voice,
                            440 *
                                func_80028B74(
                                    (it->key - it->sound->keyMap.keyBase) +
                                    player->channels[midi_chan].unk12 -
                                    0x40) *
                                bend_ratio * it->vibrato);
                    }
                }
            }

            goto dummy_label_257363;

        default:
            break;
    }

dummy_label_257363:;
}

void func_80024A5C(SeqPlayer* seqp, SeqEvent* event) {
    ALTempoEvent* tevt = (ALTempoEvent*)&event->msg.tempo;
    s32 tempo;
    s32 oldUspt;
    u32 ticks;
    s32 tempDelta;
    s32 curDelta = 0;
    ALEventListItem* thisNode;
    ALEventListItem* nextNode;
    ALEventListItem* firstTemp = NULL;

    if (event->msg.tempo.status == AL_MIDI_Meta) {
        if (event->msg.tempo.type == AL_MIDI_META_TEMPO) {
            oldUspt = seqp->unk24;
            tempo = (tevt->byte1 << 16) | (tevt->byte2 << 8) | (tevt->byte3 << 0);
            func_80024D90(seqp, (f32)tempo);

            thisNode = (ALEventListItem*)seqp->evtq.allocList.next;
            while (thisNode) {
                curDelta += thisNode->delta;
                nextNode = (ALEventListItem*)thisNode->node.next;
                if (thisNode->evt.type == AL_CSP_NOTEOFF_EVT) {
                    func_80020E74((ALLink*)thisNode);
                    if (firstTemp) {
                        func_80020E40((ALLink*)thisNode, (ALLink*)firstTemp);
                    } else {
                        thisNode->node.next = NULL;
                        thisNode->node.prev = NULL;
                        firstTemp = thisNode;
                    }
                    tempDelta = curDelta;
                    if (nextNode) {
                        curDelta -= thisNode->delta;
                        nextNode->delta += thisNode->delta;
                    }
                    thisNode->delta = tempDelta;
                }
                thisNode = nextNode;
            }

            thisNode = firstTemp;
            while (thisNode) {
                nextNode = (ALEventListItem*)thisNode->node.next;
                ticks = thisNode->delta / oldUspt;
                thisNode->delta = ticks * seqp->unk24;
                func_80024C9C(&seqp->evtq, thisNode);
                thisNode = nextNode;
            }
        }
    }
}

void func_80024C9C(ALEventQueue* evtq, ALEventListItem* item) {
    OSIntMask mask;
    ALLink* node;
    ALEventListItem* nextItem;

    mask = osSetIntMask(OS_IM_NONE);
    for (node = &evtq->allocList; node != NULL; node = node->next) {
        if (!node->next) {
            func_80020E40((ALLink*)item, node);
            break;
        } else {
            nextItem = (ALEventListItem*)node->next;
            if (item->delta < nextItem->delta) {
                nextItem->delta -= item->delta;
                func_80020E40((ALLink*)item, node);
                break;
            }
            item->delta -= nextItem->delta;
        }
    }
    osSetIntMask(mask);
}

void func_80024D90(SeqPlayer* seqp, f32 tempo) {
    if (seqp->unk18) {
        seqp->unk24 = (s32)((f32)tempo * seqp->unk18->unk8);
    } else {
        seqp->unk24 = 488;
    }
}

void func_80024DD8(SeqPlayer* seqp) {
    SeqEvent evt;
    u32 deltaTicks;

    if (seqp->state != AL_PLAYING || seqp->unk18 == NULL) {
        return;
    }
    if (!func_8002ABE0(seqp->unk18, &deltaTicks)) {
        return;
    }
    evt.type = AL_SEQ_REF_EVT;
    func_80026500(&seqp->evtq, &evt, deltaTicks * seqp->unk24, 0);
}

void func_80024E70(SeqPlayer* seqp, u8 maxVoices) {
    seqp->unk88 = maxVoices;
}
