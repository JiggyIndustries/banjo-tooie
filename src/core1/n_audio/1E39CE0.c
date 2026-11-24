#include "core1/1E39CE0.h"

extern AudioSynth* D_800411F4;
extern s32 D_8007EA50[];

void func_80024A5C(SeqPlayer* seqp, SeqEvent* event);
void func_80024C9C(ALEventQueue* evtq, ALEventListItem* item);
void func_80024D90(SeqPlayer* seqp, f32 tempo);
void func_80024DD8(SeqPlayer* seqp);

typedef struct {
    u8 pad0[0x14];
    u8 keyBase;
} Sound;
typedef struct {
    u8 pad0[0x10];
    void *clientPrivate;
    u8 pad14[8];
} HardwareVoice;
typedef struct VoiceState {
    struct VoiceState *next;
    HardwareVoice voice;
    Sound *sound;
    s16 unk24;
    s16 unk26;
    s32 envEndTime;
    f32 pitch;
    f32 vibrato;
    u8 envGain;
    u8 channel;
    u8 key;
    u8 velocity;
    u8 envPhase;
    u8 phase;
    u8 tremelo;
    u8 flags;
    void *oscState;
    void *oscState2;
} VoiceState;
typedef struct {
    u8 pad0[9];
    u8 unk9;
    u8 unkA;
    u8 padB[6];
    u8 enabled11;
    u8 tuning12;
    u8 pad13;
    f32 pitchBend;
    u8 pad18[0x38 - 0x18];
} ChannelState;
typedef struct {
    s16 type;
    u8 pad2[2];
    union {
        struct {
            HardwareVoice *voice;
        } note;
        struct {
            HardwareVoice *voice;
            s32 delta;
            u8 vol;
        } vol;
        struct {
            VoiceState *vs;
            void *oscState;
            u8 chan;
        } osc;
        struct {
            s16 vol;
        } spvol;
        struct {
            f32 unk0;
            f32 unk4;
        } evt18;
        struct {
            u8 unk0;
            u8 unk1;
            u8 unk2;
            u8 pad3;
            s32 param;
        } evt19;
        struct {
            void *seq;
        } spseq;
        struct {
            void *bank;
        } spbank;
    } msg;
} Event_8002241C;
typedef struct {
    u8 opaque[0x14];
} EventQueue_8002241C;
typedef struct {
    u8 pad0[0x18];
    void *target;
    s32 curTime;
    void *bank;
    s32 uspt;
    s32 nextDelta;
    s32 state;
    s32 chanMask;
    s16 vol;
    u8 pad36[2];
    Event_8002241C nextEvent;
    EventQueue_8002241C evtq;
    s32 frameTime;
    ChannelState *chanState;
    VoiceState *vAllocHead;
    u8 pad68[0x74 - 0x68];
    s32 (*updateOsc)(void *, f32 *);
    u8 pad78[4];
    f32 unk7C;
    f32 unk80;
} SeqPlayer_8002241C;
typedef struct {
    s16 type;
    u8 pad2[0xE];
} TTEvtD;
typedef struct {
    u8 pad0[0x18];
    void *unk18;
    u8 pad1C[0x10];
    s32 unk2C;
    u8 pad30[0x18];
    u8 evtq48;
} TTSeqD;
typedef struct {
    s16 type;
    u8 pad2[2];
    void *unk4;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } msg;
    u8 chan;
    u8 padD[3];
} SEvt;
typedef struct {
    u8 pad0[0x10];
    s32 samplesLeft;
    u8 pad14[8];
    s32 curTime;
    u8 pad20[4];
    s32 uspt;
    u8 pad28[4];
    s32 state;
    s32 chanMask;
    u8 pad34[0x50];
    s32 queue;
} TSeqP;
typedef struct {
    u8 pad0[4];
    u8 status;
    u8 type;
    u8 byte1;
    u8 byte2;
    s32 duration;
} TMidi;
typedef struct {
    u8 pad0[4];
    u8 priority;
    u8 pad5[2];
    u8 fxBus;
    u8 sustain;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    f32 unkC;
    u8 flags10;
    u8 enabled11;
    u8 tuning12;
    u8 param13;
    f32 pitchBend;
    s32 attackTime;
    s32 decayTime;
    s32 releaseTime;
    u8 custom24;
    u8 attackVolume;
    u8 decayVolume;
    s8 detune;
    u8 tremType;
    u8 tremRate;
    u8 tremDepth;
    u8 tremDelay;
    u8 vibType;
    u8 vibRate;
    u8 vibDepth;
    u8 vibDelay;
    u8 pad30;
    u8 oscParam31;
    u8 program32;
    u8 unk33;
    u8 unk34;
    u8 pad35[3];
} TChan;
typedef struct {
    s32 attackTime;
    s32 decayTime;
    u8 pad8[4];
    u8 attackVolume;
    u8 decayVolume;
    u8 padE[6];
    u8 keyBase;
    s8 detune;
    u8 pad16[2];
    u8 wavetable[1];
} TSound;
typedef struct TVoice {
    struct TVoice *next;
    u8 voice[0x1C];
    TSound *sound;
    s16 unk24;
    s16 unk26;
    s32 envEndTime;
    f32 pitch;
    f32 vibrato;
    u8 envGain;
    u8 channel;
    u8 key;
    u8 velocity;
    u8 envPhase;
    u8 phase;
    u8 tremelo;
    u8 flags;
    void *oscState;
    void *oscState2;
} TVoice;
void func_80022D1C(TTSeqD *player);
void func_80023008(u8 *player, u8 *evt);

s32 func_8002241C(void *arg);
s32 func_80022E20_raw();
s32 func_80022ECC_raw();
void func_800266B0_raw();
void func_80026BE0_raw();
void func_80026CB0_raw(u8 *, s32, f32, s32, s32, s32, s32, f32, s32, s32);
s32 func_80026DE0_raw();
void func_80026F40_raw();
s32 func_800298E4_raw(SeqPlayer_8002241C *, HardwareVoice *, s32);
s32 func_80029A04_raw();
s32 func_80029B18_raw();
s32 func_80029BA0_raw();
s32 func_80029FA0_raw();
s32 func_8002A940_raw();
s32 func_8002A9B8_raw();
void func_8002AA30_raw(s32, s32, s32 *);
void func_8002AA74_raw();
s32 func_8002AB30_raw();
s32 func_800E9048_noarg();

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
    seqp->node.handler = func_8002241C;
    seqp->node.clientData = seqp;
    func_80026860(&seqp->node);
}

// Sequence player handler; processes queued events, returns ticks until the next one.
s32 func_8002241C(void *arg)
{
    SeqPlayer_8002241C *player = (SeqPlayer_8002241C *) arg;
    Event_8002241C evt;
    HardwareVoice *hw_voice;
    s32 delay;
    VoiceState *vstate;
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
                vstate = (VoiceState *) hw_voice->clientPrivate;
                if (vstate->flags) {
                    func_8002A6A4(player, vstate);
                }
                func_80029670(player, hw_voice);
                break;
            case 6:
                hw_voice = player->nextEvent.msg.vol.voice;
                vstate = (VoiceState *) hw_voice->clientPrivate;
                if (vstate->envPhase == 0) {
                    vstate->envPhase = 1;
                }
                delay = player->nextEvent.msg.vol.delta;
                vstate->envEndTime = player->curTime + delay;
                vstate->envGain = player->nextEvent.msg.vol.vol;
                func_80026BE0_raw(hw_voice, func_80029D54(vstate, player), delay);
                break;
            case 22:
                vstate = player->nextEvent.msg.osc.vs;
                osc_state = player->nextEvent.msg.osc.oscState;
                delay = (*player->updateOsc)(osc_state, &osc_value);
                vstate->tremelo = (u8) osc_value;
                func_80026BE0_raw(&vstate->voice, func_80029D54(vstate, player),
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
                                                   player->chanState[chan_idx].pitchBend);
                if (player->chanState[chan_idx].enabled11) {
                    func_8002A7E0(&vstate->voice,
                                  (440.0f *
                                   func_80028B74((player->chanState[chan_idx].tuning12 +
                                                  (vstate->key - vstate->sound->keyBase)) -
                                                 0x40) *
                                   player->chanState[chan_idx].pitchBend) *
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
                player->vol = player->nextEvent.msg.spvol.vol;
                for (vstate = player->vAllocHead; vstate != 0; vstate = vstate->next) {
                    func_80026BE0_raw(&vstate->voice, func_80029D54(vstate, player),
                                  func_80029F5C(vstate, player->curTime));
                }
                break;
            case 24:
                player->unk7C = player->nextEvent.msg.evt18.unk0;
                player->unk80 = player->nextEvent.msg.evt18.unk4;
                for (vstate = player->vAllocHead; vstate != 0;) {
                    if (vstate->envPhase != 3) {
                        func_80026F40_raw(&vstate->voice, func_80029E64(vstate, player));
                    }
                    vstate = vstate->next;
                }
                break;
            case 25:
                if (player->nextEvent.msg.evt19.unk1 < 8) {
                    s32 unk_0 = func_8002A940_raw(player->nextEvent.msg.evt19.unk0);
                    if (unk_0) {
                        func_8002AA30_raw(unk_0,
                                      (player->nextEvent.msg.evt19.unk2 << 3) |
                                          (player->nextEvent.msg.evt19.unk1 & 7),
                                      &player->nextEvent.msg.evt19.param);
                    }
                } else {
                    s32 unk_1 = func_8002A9B8_raw(player->nextEvent.msg.evt19.unk0);
                    if (unk_1) {
                        func_8002AA74_raw(unk_1, player->nextEvent.msg.evt19.unk1,
                                      &player->nextEvent.msg.evt19.param);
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
                    func_800266B0_raw(&player->evtq, 0);
                    func_800266B0_raw(&player->evtq, 21);
                    func_800266B0_raw(&player->evtq, 2);
                    for (vstate = player->vAllocHead; vstate != 0; vstate = vstate->next) {
                        if (func_800298E4_raw(player, &vstate->voice, 0xC350)) {
                            func_8002976C(player, &vstate->voice, 0xC350);
                        }
                    }
                    for (chan_idx = 0; chan_idx < 32; chan_idx++) {
                        player->chanState[chan_idx].unk9 = player->chanState[chan_idx].unkA;
                        if (player->chanState[chan_idx].unk9 == 0) {
                            player->chanMask &= (1 << chan_idx) ^ -1;
                        } else {
                            player->chanMask |= 1 << chan_idx;
                        }
                    }
                    player->state = 2;
                    evt.type = 16;
                    func_80026500(&player->evtq, &evt, 0x7FFFFFFF, 0);
                }
                break;
            case 12:
                chan_idx = player->nextEvent.msg.evt19.unk0;
                player->chanState[chan_idx].pad0[4] = player->nextEvent.msg.evt19.unk1;
                break;
            case 13:
                player->target = player->nextEvent.msg.spseq.seq;
                player->chanMask = -1;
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
void func_80022D1C(TTSeqD *player)
{
    TTEvtD evt;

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
            player->unk2C = 2;
            evt.type = 0x10;
            func_80026500(&player->evtq48, &evt, 0x7FFFFFFF, 0);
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
void func_80023008(u8 *player, u8 *evt)
{
    u8 *hw_voice;
    TVoice *it;
    s32 cmd;
    u8 midi_chan;
    u8 note;
    u8 vel;
    u8 ctrl;
    u8 value;
    TMidi *midi;
    s16 volume;
    SEvt out_evt;
    s32 delay;
    TVoice *vs;
    u8 pan;
    TChan *chan_state;
    s32 unk_0;
    ALVoiceConfig voice_cfg;
    TSound *snd;
    s16 note_cents;
    f32 pitch_mul;
    f32 osc_value;
    u8 unk_1;
    u8 enabled;
    f32 freq;
    s32 osc_state;
    u8 *prog_def;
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
    midi = (TMidi *) (evt + 4);
    cmd = midi->status & 0xF0;
    midi_chan = midi->type;
    ctrl = (note = midi->byte1);
    value = (vel = midi->byte2);
    switch (cmd) {
        case 0x90:
            if (vel != 0) {
                osc_state = 0;
                if ((*(s32 *) ((s8 *) player + 0x2C) != 1) ||
                    !(*(s32 *) ((s8 *) player + 0x30) & (1 << midi_chan))) {
                    if (midi->duration != 0) {
                        out_evt.type = 0x15;
                        out_evt.msg.b.b0 = 0x80;
                        out_evt.msg.b.b1 = midi_chan;
                        out_evt.msg.b.b2 = note;
                        out_evt.msg.b.b3 = 0;
                        delay = ((TSeqP *) player)->uspt * midi->duration;
                        D_8007EA50[midi_chan] = delay;
                        func_80026500(player + 0x48, &out_evt, delay, 0);
                    }
                    goto dummy_label_257363;
                }
                chan_state = (TChan *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38));
                snd = func_80029BA0_raw(player, note, vel, midi_chan);
                if (snd == 0) {
                    return;
                }
                voice_cfg.priority = (s16) *(u8 *) ((s8 *) chan_state + 4);
                voice_cfg.fxBus = (s16) *(u8 *) ((s8 *) chan_state + 7);
                voice_cfg.unityPitch = 0;
                vs = func_80029A04_raw(player, note, vel, midi_chan, snd);
                if (vs == 0) {
                    return;
                }
                hw_voice = vs->voice;
                func_800268D0(hw_voice, &voice_cfg);
                *(s16 *) ((s8 *) vs + 0x26) =
                    (s16) *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0x33);
                *(s16 *) ((s8 *) vs + 0x24) =
                    (s16) *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0x34);
                *(u8 **) ((s8 *) vs + 0x20) = snd;
                *(s8 *) ((s8 *) vs + 0x38) = 0;
                if ((s32) *(u8 *) ((s8 *) chan_state + 8) >= 0x40) {
                    *(u8 *) ((s8 *) vs + 0x39) = 2U;
                } else {
                    *(u8 *) ((s8 *) vs + 0x39) = 0U;
                }
                note_cents =
                    *(s8 *) ((s8 *) snd + 0x15) + ((note - *(u8 *) ((s8 *) snd + 0x14)) * 0x64);
                if (chan_state->custom24 != 0) {
                    note_cents += chan_state->detune;
                }
                *(f32 *) ((s8 *) vs + 0x2C) = func_80027170(note_cents);
                if (chan_state->custom24 != 0) {
                    *(u8 *) ((s8 *) vs + 0x34) = chan_state->attackVolume;
                    *(s32 *) ((s8 *) vs + 0x28) = ((TSeqP *) player)->curTime + chan_state->attackTime;
                } else {
                    *(u8 *) ((s8 *) vs + 0x34) = snd->attackVolume;
                    *(s32 *) ((s8 *) vs + 0x28) = ((TSeqP *) player)->curTime + snd->attackTime;
                }
                *(u8 *) ((s8 *) vs + 0x3B) = 0U;
                if (*(u8 *) ((s8 *) chan_state + 0x24) != 0) {
                    unk_0 = (s32) *(u8 *) ((s8 *) chan_state + 0x28);
                } else {
                    prog_def = func_800E93AC(
                        *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0x33));
                    unk_0 = (s32) *(u8 *) ((s8 *) prog_def + 4);
                }
                osc_value = 127.0f;
                if ((unk_0 != 0) &&
                    (*(s32(**)(s32 *, f32 *, u8, u8, s32, s32, s32))((s8 *) player + 0x70) != 0)) {
                    if (*(u8 *) ((s8 *) chan_state + 0x24) != 0) {
                        delay =
                            (*(s32(**)(s32 *, f32 *, u8, u8, s32, s32, s32))((s8 *) player + 0x70))(
                                &osc_state, &osc_value, *(u8 *) ((s8 *) chan_state + 0x28),
                                *(u8 *) ((s8 *) chan_state + 0x29), (s32) *(u8 *) ((s8 *) chan_state + 0x2A),
                                (s32) *(u8 *) ((s8 *) chan_state + 0x2B),
                                (s32) *(u8 *) ((s8 *) chan_state + 0x31));
                    } else {
                        delay =
                            (*(s32(**)(s32 *, f32 *, u8, u8, s32, s32, s32))((s8 *) player + 0x70))(
                                &osc_state, &osc_value, *(u8 *) ((s8 *) prog_def + 4), *(u8 *) ((s8 *) prog_def + 5),
                                (s32) *(u8 *) ((s8 *) prog_def + 6), (s32) *(u8 *) ((s8 *) prog_def + 7),
                                (s32) *(u8 *) ((s8 *) chan_state + 0x31));
                    }
                    if (delay != 0) {
                        out_evt.type = 0x16;
                        out_evt.unk4 = vs;
                        out_evt.msg.w = osc_state;
                        func_80026500(player + 0x48, &out_evt, delay, 0);
                        *(u8 *) ((s8 *) vs + 0x3B) = (u8) (*(u8 *) ((s8 *) vs + 0x3B) | 1);
                        *(s32 *) ((s8 *) vs + 0x3C) = osc_state;
                    }
                }
                *(s8 *) ((s8 *) vs + 0x3A) = (s8) (u32) osc_value;
                osc_value = 1.0f;
                if (*(u8 *) ((s8 *) chan_state + 0x24) != 0) {
                    unk_0 = (s32) *(u8 *) ((s8 *) chan_state + 0x2C);
                } else {
                    unk_0 = (s32) *(u8 *) ((s8 *) prog_def + 8);
                }
                if ((unk_0 != 0) &&
                    (*(s32(**)(s32 *, f32 *, u8, u8, s32, s32, s32))((s8 *) player + 0x70) != 0)) {
                    if (*(u8 *) ((s8 *) chan_state + 0x24) != 0) {
                        delay =
                            (*(s32(**)(s32 *, f32 *, u8, u8, s32, s32, s32))((s8 *) player + 0x70))(
                                &osc_state, &osc_value, *(u8 *) ((s8 *) chan_state + 0x2C),
                                *(u8 *) ((s8 *) chan_state + 0x2D), (s32) *(u8 *) ((s8 *) chan_state + 0x2E),
                                (s32) *(u8 *) ((s8 *) chan_state + 0x2F),
                                (s32) *(u8 *) ((s8 *) chan_state + 0x31));
                    } else {
                        delay =
                            (*(s32(**)(s32 *, f32 *, u8, u8, s32, s32, s32))((s8 *) player + 0x70))(
                                &osc_state, &osc_value, *(u8 *) ((s8 *) prog_def + 8), *(u8 *) ((s8 *) prog_def + 9),
                                (s32) *(u8 *) ((s8 *) prog_def + 0xA),
                                (s32) *(u8 *) ((s8 *) prog_def + 0xB),
                                (s32) *(u8 *) ((s8 *) chan_state + 0x31));
                    }
                    if (delay != 0) {
                        out_evt.type = 0x17;
                        out_evt.unk4 = vs;
                        out_evt.msg.w = osc_state;
                        out_evt.chan = midi_chan;
                        func_80026500(player + 0x48, &out_evt, delay, 0);
                        *(u8 *) ((s8 *) vs + 0x3B) = (u8) (*(u8 *) ((s8 *) vs + 0x3B) | 2);
                        *(s32 *) ((s8 *) vs + 0x40) = osc_state;
                    }
                }
                *(f32 *) ((s8 *) vs + 0x30) = osc_value;
                pitch_mul = vs->pitch * chan_state->pitchBend * vs->vibrato;
                unk_1 = func_80029E64(vs, player);
                enabled = *(u8 *) ((s8 *) chan_state + 0x11);
                if (enabled != 0) {
                    freq =
                        440 * func_80028B74((note_cents / 100) + chan_state->tuning12 - 0x40) * chan_state->pitchBend;
                } else {
                    freq = 127.0f;
                }
                pan = func_80029FA0_raw(vs, player);
                volume = func_80029D54(vs, player);
                if (*(u8 *) ((s8 *) chan_state + 0x24) != 0) {
                    delay = *(s32 *) ((s8 *) chan_state + 0x18);
                } else {
                    delay = *(s32 *) ((s8 *) snd + 0);
                }
                // Matching: the `^ 0` on the pan argument is needed for the match.
                func_80026CB0_raw(hw_voice, snd->wavetable, pitch_mul, volume, (s32) pan ^ 0, (s32) unk_1,
                              (s32) enabled, freq, (s32) *(u8 *) ((s8 *) chan_state + 0x13), delay);
                out_evt.type = 6;
                out_evt.unk4 = hw_voice;
                if (*(u8 *) ((s8 *) chan_state + 0x24) != 0) {
                    out_evt.chan = *(u8 *) ((s8 *) chan_state + 0x26);
                    out_evt.msg.w = *(s32 *) ((s8 *) chan_state + 0x1C);
                } else {
                    out_evt.chan = *(u8 *) ((s8 *) snd + 0xD);
                    out_evt.msg.w = *(s32 *) ((s8 *) snd + 4);
                }
                func_80026500(player + 0x48, &out_evt, delay, 0);
                if (midi->duration != 0) {
                    out_evt.type = 0x15;
                    out_evt.msg.b.b0 = 0x80;
                    out_evt.msg.b.b1 = midi_chan;
                    out_evt.msg.b.b2 = note;
                    out_evt.msg.b.b3 = 0;
                    delay = ((TSeqP *) player)->uspt * midi->duration;
                    D_8007EA50[midi_chan] = delay;
                    func_80026500(player + 0x48, &out_evt, delay, 0);
                }
                if ((chan_state->flags10 & 1) && (((TSeqP *) player)->queue != 0)) {
                    osSendMesg(((TSeqP *) player)->queue,
                               (D_8007EA50[midi_chan] & ~0xFF) | (chan_state->flags10 >> 2), 0);
                }
                goto dummy_label_257363;
            }

        case 0x80:
            vs = func_80029B18_raw(player, note, midi_chan);

            if (vs == 0) {
                return;
            }
            chan_state = (TChan *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38));
            if (*(u8 *) ((s8 *) vs + 0x39) == 2) {
                *(u8 *) ((s8 *) vs + 0x39) = 4U;
            } else {
                *(u8 *) ((s8 *) vs + 0x39) = 3U;
                if (chan_state->custom24 != 0) {
                    func_8002976C(player, vs->voice, chan_state->releaseTime);
                } else {
                    func_8002976C(player, vs->voice,
                                  *(s32 *) ((s8 *) *(u8 **) ((s8 *) vs + 0x20) + 8));
                }
            }
            if ((chan_state->flags10 & 2) && (((TSeqP *) player)->queue != 0)) {
                osSendMesg(((TSeqP *) player)->queue, ((note << 0x10) | 8) | (chan_state->flags10 >> 2), 0);
            }
            goto dummy_label_257363;

        case 0xA0:
            vs = func_80029B18_raw(player, note, midi_chan);
            if (vs == 0) {
                return;
            }
            *(u8 *) ((s8 *) vs + 0x37) = value;
            func_80026BE0_raw(vs->voice, func_80029D54(vs, player),
                          func_80029F5C(vs, *(s32 *) ((s8 *) player + 0x1C)));
            goto dummy_label_257363;

        case 0xD0:
            for (it = *(TVoice **) ((s8 *) player + 0x64); it != 0; it = it->next) {
                if (it->channel == midi_chan) {
                    it->velocity = ctrl;
                    func_80026BE0_raw(it->voice, func_80029D54(it, player),
                                  func_80029F5C(it, *(s32 *) ((s8 *) player + 0x1C)));
                }
            }

            goto dummy_label_257363;

        case 0xB0:
            switch ((s32) ctrl) {
                case 0xA:
                    *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 3) = value;
                    for (it = *(u8 **) ((s8 *) player + 0x64); it != 0;
                         it = *(u8 **) ((s8 *) it + 0)) {
                        if (*(u8 *) ((s8 *) it + 0x35) == midi_chan) {
                            pan = func_80029FA0_raw(it, player);
                            func_80026DE0_raw(it->voice, pan);
                        }
                    }

                    break;

                case 0xFD:
                    *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0xB) = value;
                    break;

                case 0xFF:
                    if (*(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0xB) ==
                        0) {
                        *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0xB) =
                            0x88;
                    }
                    if (*(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0xA) !=
                        value) {
                        fade_diff =
                            (f32) (value -
                                   *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) +
                                            9));
                        fade_step =
                            fade_diff /
                            (f32) (*(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) +
                                            0xB) &
                                   0x7F);
                        if (fade_step < 0.0f) {
                            fade_step = -fade_step;
                        }
                        *(f32 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0xC) =
                            fade_step;
                        if (*(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) +
                                     0xA) ==
                            *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 9)) {
                            *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0xA) =
                                value;
                        } else {
                            *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0xA) =
                                value;
                            break;
                        }
                    } else {
                        break;
                    }
                    midi->byte1 = 0xFEU;

                case 0xFE:
                    cur_vol = *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 9);
                    target_vol = *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0xA);
                    fade_speed = *(f32 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0xC);
                    vel = *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0xB);
                    change = target_vol - cur_vol;
                    if (change > 0) {
                        if (*(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0xB) &
                            0x80) {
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
                    *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 9) = cur_vol;
                    if (cur_vol != target_vol) {
                        func_80026500(player + 0x48, evt,
                                      (s32) ((f32) (((TSeqP *) player)->uspt * 0x64) * interval), 0);
                    }
                    if (cur_vol != 0) {
                        ((TSeqP *) player)->chanMask |= 1 << midi_chan;
                    } else {
                        ((TSeqP *) player)->chanMask &= ~(1 << midi_chan);
                    }
                    func_80022E20_raw(player, midi_chan);
                    break;

                case 0xFC:
                    *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 9) = value;
                    *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0xA) = value;
                    if (value == 0) {
                        ((TSeqP *) player)->chanMask &= (1 << midi_chan) ^ -1;
                    } else {
                        ((TSeqP *) player)->chanMask |= 1 << midi_chan;
                    }
                    func_80022E20_raw(player, midi_chan);
                    break;

                case 0x21:
                    *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0x11) = value;
                    func_80022ECC_raw(player, midi_chan);
                    break;

                case 0x22:
                    *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0x12) = value;
                    func_80022ECC_raw(player, midi_chan);
                    break;

                case 0x23:
                    *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0x13) = value;
                    for (it = *(u8 **) ((s8 *) player + 0x64); it != 0;
                         it = *(u8 **) ((s8 *) it + 0)) {
                        if (*(u8 *) ((s8 *) it + 0x35) == midi_chan) {
                            func_8002AB30_raw(it->voice, value);
                        }
                    }

                    break;

                case 0x1E:
                    if (((TSeqP *) player)->queue != 0) {
                        osSendMesg(((TSeqP *) player)->queue,
                                   ((value & 7) | 0x10) |
                                       ((((TSeqP *) player)->samplesLeft << 5) & ~0xFF),
                                   0);
                    }
                    break;

                case 0x7:
                    *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 5) = value;
                    for (it = *(u8 **) ((s8 *) player + 0x64); it != 0;
                         it = *(u8 **) ((s8 *) it + 0)) {
                        if ((*(u8 *) ((s8 *) it + 0x35) == midi_chan) &&
                            (*(u8 *) ((s8 *) it + 0x38) != 3)) {
                            volume = func_80029D54(it, player);
                            func_80026BE0_raw(it->voice, volume,
                                          func_80029F5C(it, *(s32 *) ((s8 *) player + 0x1C)));
                        }
                    }

                    break;

                case 0x10:
                    *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 4) = value;
                    break;

                case 0x40:
                    *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 8) = value;
                    for (it = *(u8 **) ((s8 *) player + 0x64); it != 0;
                         it = *(u8 **) ((s8 *) it + 0)) {
                        if ((*(u8 *) ((s8 *) it + 0x35) == midi_chan) &&
                            (*(u8 *) ((s8 *) it + 0x39) != 3)) {
                            if ((s32) value >= 0x40) {
                                if (*(u8 *) ((s8 *) it + 0x39) == 0) {
                                    *(u8 *) ((s8 *) it + 0x39) = 2U;
                                }
                            } else if (*(u8 *) ((s8 *) it + 0x39) == 2) {
                                *(u8 *) ((s8 *) it + 0x39) = 0U;
                            } else if (*(u8 *) ((s8 *) it + 0x39) == 4) {
                                *(u8 *) ((s8 *) it + 0x39) = 3U;
                                if (*(u8 *) ((s8 *) chan_state + 0x24) != 0) {
                                    func_8002976C(
                                        player, it->voice,
                                        (0x3E80 > *(s32 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) +
                                                                    (midi_chan * 0x38)) +
                                                            0x20))
                                            ? 0x3E80
                                            : *(s32 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) +
                                                                (midi_chan * 0x38)) +
                                                        0x20));
                                } else {
                                    func_8002976C(
                                        player, it->voice,
                                        (0x3E80 >
                                         *(s32 *) ((s8 *) *(u8 **) ((s8 *) vs + 0x20) + 8))
                                            ? 0x3E80
                                            : *(s32 *) ((s8 *) *(u8 **) ((s8 *) vs + 0x20) + 8));
                                }
                            }
                        }
                    }

                    break;

                case 0x5B:
                    *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 6) =
                        (u8) ((*(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) +
                                        6) &
                               0x80) |
                              value);
                    value =
                        (u8) ((s32) *
                                  (u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) +
                                          6) >>
                              7);

                case 0x41:
                    *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 6) =
                        (u8) ((*(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) +
                                        6) &
                               0x7F) |
                              (value << 7));
                    for (it = *(u8 **) ((s8 *) player + 0x64); it != 0;
                         it = *(u8 **) ((s8 *) it + 0)) {
                        if ((*(u8 *) ((s8 *) it + 0x35) == midi_chan) &&
                            (*(u8 *) ((s8 *) it + 0x38) != 3)) {
                            func_80026F40_raw(
                                it->voice,
                                *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) +
                                         6));
                        }
                    }

                    break;

                case 0x5C:
                    if ((s32) value < *(s32 *) ((s8 *) (u8 *) D_800411F4 + 0x3C)) {
                        *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 7) = value;
                    }
                    break;

                case 0x1A:
                    break;

                case 0x20:
                    *(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0x32) = value;
                    break;

                case 0x29:
                    unk_2 = (s32) ((f32) *(s32 *) ((s8 *) player + 0x24) /
                                  *(f32 *) ((s8 *) *(u8 **) ((s8 *) player + 0x18) + 8));
                    unk_2 = 0x03938700 / unk_2;
                    unk_2 = (unk_2 + (value & 0xFFFFFFFFu)) - 0x40;
                    func_80024D90(player, (f32) (0x03938700 / unk_2));
                    break;

                default:
                    break;
            }

            goto dummy_label_257363;

        case 0xC0:
            unk_0 = (*(u8 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0x32) << 7) +
                   note;
            // Matching: the empty else block is needed for the match.
            if (unk_0 < func_800E9048_noarg()) {
                func_8002A318(player, unk_0, midi_chan);
            } else {
            }
            goto dummy_label_257363;

        case 0xE0:
            bend_raw = ((value << 7) + ctrl) - 0x2000;
            bend_cents = (s32) (*(s16 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0) *
                          bend_raw) /
                   8192;
            bend_ratio = func_80027170(bend_cents);
            *(f32 *) ((s8 *) (*(s32 *) ((s8 *) player + 0x60) + (midi_chan * 0x38)) + 0x14) = bend_ratio;
            for (it = *(TVoice **) ((s8 *) player + 0x64); it != 0; it = it->next) {
                if (it->channel == midi_chan) {
                    func_80026E90(it->voice, it->pitch * bend_ratio * it->vibrato);
                    if (((TChan *) *(s32 *) ((s8 *) player + 0x60))[midi_chan].enabled11 != 0) {
                        func_8002A7E0(
                            it->voice,
                            440 *
                                func_80028B74(
                                    (it->key - it->sound->keyBase) +
                                    ((TChan *) *(s32 *) ((s8 *) player + 0x60))[midi_chan].tuning12 -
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
