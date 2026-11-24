#include "core1/1E3CA10.h"

typedef struct {
    /* 0x00 */ u32 validTracks;
    /* 0x04 */ s32 lastTicks;
    /* 0x08 */ u32 lastDeltaTicks;
    /* 0x0C */ u8* curLoc[32];
    /* 0x8C */ u8* curBUPtr[32];
    /* 0x10C */ u8 curBULen[32];
    /* 0x12C */ u8 lastStatus[32];
    /* 0x14C */ u32 evtDeltaTicks[32];
} SeqMarker;

u32 func_80025224(Seq* seq, u32 track, SeqEvent* event, s32 arg3);
u8 func_80025BF0(Seq* seq, u32 track);
u32 func_80025DE4(Seq* seq, u32 track);

typedef struct {
    u32 validTracks;
    u32 lastTicks;
    u32 lastDeltaTicks;
    u8 *curLoc[32];
    u8 *curBUPtr[32];
    u8 curBULen[32];
    u8 lastStatus[32];
    u32 evtDeltaTicks[32];
} TTCSeqMarker;
typedef struct {
    u32 division;
    u32 nTracks;
    u32 trackOffset[32];
} TTCMidiHdr_8002597C;
typedef struct {
    TTCMidiHdr_8002597C *base;
    u32 validTracks;
    f32 qnpt;
    u32 lastTicks;
    u32 lastDeltaTicks;
    s32 deltaFlag;
    u8 *curLoc[32];
    u8 *curBUPtr[32];
    u8 curBULen[32];
    u8 lastStatus[32];
    u32 evtDeltaTicks[32];
} TTCSeq_8002597C;
typedef struct {
    s16 type;
    union {
        struct {
            s32 ticks;
            u8 status;
            u8 chan;
            u8 byte1;
            u8 byte2;
            s32 duration;
        } midi;
    } msg;
} TTEvent_8002597C;

void func_80024EE0(Seq* seq, u8* ptr) {
    u32 i, tmpOff, flagTmp;

    seq->base = (SeqHeader*)ptr;
    seq->validTracks = 0;
    seq->lastDeltaTicks = 0;
    seq->lastTicks = 0;
    seq->deltaFlag = 1;

    for (i = 0; i < seq->base->trackCount; i++) {
        seq->lastStatus[i] = 0;
        seq->curBUPtr[i] = NULL;
        seq->curBULen[i] = 0;
        tmpOff = seq->base->trackOffset[i];
        if (tmpOff) {
            flagTmp = 1 << i;
            seq->validTracks |= flagTmp;
            seq->curLoc[i] = (u8*)((u32)ptr + tmpOff);
            seq->evtDeltaTicks[i] = func_80025DE4(seq, i);
        } else {
            seq->curLoc[i] = NULL;
        }
    }

    seq->unk8 = 1.0f / seq->base->division;
}

void func_80025084(Seq* seq, SeqEvent* evt, s32 arg2) {
    u32 i;
    u32 firstTime = 0xFFFFFFFF;
    u32 firstTrack;
    u32 lastTicks = seq->lastDeltaTicks;

    for (i = 0; i < seq->base->trackCount; i++) {
        if ((seq->validTracks >> i) & 1) {
            if (seq->deltaFlag) {
                seq->evtDeltaTicks[i] -= lastTicks;
            }
            if (seq->evtDeltaTicks[i] < firstTime) {
                firstTime = seq->evtDeltaTicks[i];
                firstTrack = i;
            }
        }
    }

    func_80025224(seq, firstTrack, evt, arg2);

    evt->msg.ctl.ticks = firstTime;
    seq->lastTicks += firstTime;
    seq->lastDeltaTicks = firstTime;
    if (evt->type != AL_TRACK_END) {
        seq->evtDeltaTicks[firstTrack] += func_80025DE4(seq, firstTrack);
    }
    seq->deltaFlag = 1;
}

u32 func_80025224(Seq* seq, u32 track, SeqEvent* event, s32 arg3) {
    u32 offset;
    u8 status, loopCt, curLpCt, *tmpPtr;

    status = func_80025BF0(seq, track);

    if (status == AL_MIDI_Meta) {
        u8 type = func_80025BF0(seq, track);

        if (type == AL_MIDI_META_TEMPO) {
            event->type = AL_TEMPO_EVT;
            event->msg.tempo.status = status;
            event->msg.tempo.type = type;
            event->msg.tempo.byte1 = func_80025BF0(seq, track);
            event->msg.tempo.byte2 = func_80025BF0(seq, track);
            event->msg.tempo.byte3 = func_80025BF0(seq, track);
            seq->lastStatus[track] = 0;
        } else if (type == AL_MIDI_META_EOT) {
            u32 flagMask;

            flagMask = 1 << track;
            seq->validTracks = seq->validTracks ^ flagMask;

            if (seq->validTracks) {
                event->type = AL_TRACK_END;
            } else {
                event->type = AL_SEQ_END_EVT;
            }
        } else if (type == AL_CMIDI_LOOPSTART_CODE) {
            status = func_80025BF0(seq, track);
            event->msg.loop.unk8 = status << 8;
            status = func_80025BF0(seq, track);
            event->msg.loop.unk8 += status;
            seq->lastStatus[track] = 0;
            event->type = AL_CSP_LOOPSTART;
        } else if (type == AL_CMIDI_LOOPEND_CODE) {
            tmpPtr = seq->curLoc[track];
            loopCt = *tmpPtr++;
            curLpCt = *tmpPtr;
            if (curLpCt == 0 || !arg3) {
                *tmpPtr = loopCt;
                seq->curLoc[track] = tmpPtr + 5;
            } else {
                if (curLpCt != 0xFF) {
                    *tmpPtr = curLpCt - 1;
                }
                tmpPtr++;
                offset = (*tmpPtr++) << 24;
                offset += (*tmpPtr++) << 16;
                offset += (*tmpPtr++) << 8;
                offset += *tmpPtr++;
                seq->curLoc[track] = tmpPtr - offset;
            }
            seq->lastStatus[track] = 0;
            event->type = AL_CSP_LOOPEND;
        }
    } else {
        event->type = AL_SEQ_MIDI_EVT;
        if (status & 0x80) {
            event->msg.ctl.status = status & 0xF0;
            event->msg.ctl.chan = track;
            event->msg.ctl.ctrl = func_80025BF0(seq, track);
            seq->lastStatus[track] = event->msg.ctl.status;
        } else {
            event->msg.ctl.status = seq->lastStatus[track];
            event->msg.ctl.ctrl = status;
            event->msg.ctl.chan = track;
        }

        if (((event->msg.ctl.status & 0xF0) != AL_MIDI_ProgramChange) &&
            ((event->msg.ctl.status & 0xF0) != AL_MIDI_ChannelPressure)) {
            event->msg.ctl.value = func_80025BF0(seq, track);
            if ((event->msg.ctl.status & 0xF0) == AL_MIDI_NoteOn) {
                event->msg.ctl.duration = func_80025DE4(seq, track);
            }
        } else {
            event->msg.ctl.value = 0;
        }
    }
    return TRUE;
}

s32 func_80025668(Seq* seq) {
    return seq->lastTicks;
}

void func_80025680(Seq* seq, SeqMarker* m) {
    s32 i;

    seq->validTracks = m->validTracks;
    seq->lastTicks = m->lastTicks;
    seq->lastDeltaTicks = m->lastDeltaTicks;

    for (i = 0; i < seq->base->trackCount; i++) {
        seq->curLoc[i] = m->curLoc[i];
        seq->curBUPtr[i] = m->curBUPtr[i];
        seq->curBULen[i] = m->curBULen[i];
        seq->lastStatus[i] = m->lastStatus[i];
        seq->evtDeltaTicks[i] = m->evtDeltaTicks[i];
    }
}

void func_80025750(Seq* seq, SeqMarker* m) {
    s32 i;

    m->validTracks = seq->validTracks;
    m->lastTicks = seq->lastTicks;
    m->lastDeltaTicks = seq->lastDeltaTicks;

    for (i = 0; i < seq->base->trackCount; i++) {
        m->curLoc[i] = seq->curLoc[i];
        m->curBUPtr[i] = seq->curBUPtr[i];
        m->curBULen[i] = seq->curBULen[i];
        m->lastStatus[i] = seq->lastStatus[i];
        m->evtDeltaTicks[i] = seq->evtDeltaTicks[i];
    }
}

void func_80025820(Seq* seq, SeqMarker* m, u32 ticks) {
    SeqEvent evt;
    Seq tempSeq;
    s32 i;

    func_80024EE0(&tempSeq, (u8*)seq->base);

    do {
        m->validTracks = tempSeq.validTracks;
        m->lastTicks = tempSeq.lastTicks;
        m->lastDeltaTicks = tempSeq.lastDeltaTicks;

        for (i = 0; i < seq->base->trackCount; i++) {
            m->curLoc[i] = tempSeq.curLoc[i];
            m->curBUPtr[i] = tempSeq.curBUPtr[i];
            m->curBULen[i] = tempSeq.curBULen[i];
            m->lastStatus[i] = tempSeq.lastStatus[i];
            m->evtDeltaTicks[i] = tempSeq.evtDeltaTicks[i];
        }

        func_80025084(&tempSeq, &evt, 0);

        if (evt.type == AL_SEQ_END_EVT) {
            break;
        }
    } while (tempSeq.lastTicks < ticks);
}

// Scan the sequence for loop-start events (id in [start, start + count)) and save a marker for each.
void func_8002597C(TTCSeq_8002597C *seq, TTCSeqMarker *markers, u32 count, u32 start)
{
    TTEvent_8002597C evt;
    TTCSeq_8002597C temp_seq;
    u32 i;
    s32 remaining;
    TTCSeqMarker m;

    func_80024EE0(&temp_seq, (u8 *) seq->base);

    for (remaining = 0; remaining < count; remaining++)
        markers[remaining].lastTicks = 0;

    do {
        m.validTracks = temp_seq.validTracks;
        m.lastTicks = temp_seq.lastTicks;
        m.lastDeltaTicks = temp_seq.lastDeltaTicks;

        for (i = 0; i < seq->base->nTracks; i++) {
            m.curLoc[i] = temp_seq.curLoc[i];
            m.curBUPtr[i] = temp_seq.curBUPtr[i];
            m.curBULen[i] = temp_seq.curBULen[i];
            m.lastStatus[i] = temp_seq.lastStatus[i];
            m.evtDeltaTicks[i] = temp_seq.evtDeltaTicks[i];
        }

        func_80025084(&temp_seq, &evt, 0);

        if (evt.type == 0x13) { // loop start
            if (((evt.msg.midi.duration >> 8) >= start) &&
                ((evt.msg.midi.duration >> 8) < start + count)) {
                if (markers[(evt.msg.midi.duration >> 8) - start].lastTicks == 0) {
                    markers[(evt.msg.midi.duration >> 8) - start] = m;
                    if (--remaining <= 0)
                        return;
                }
            }
        }
    } while (evt.type != 4); // sequence end
}

u8 func_80025BF0(Seq* seq, u32 track) {
    u8 theByte;

    if (seq->curBULen[track]) {
        theByte = *seq->curBUPtr[track];
        seq->curBUPtr[track]++;
        seq->curBULen[track]--;
    } else {
        theByte = *seq->curLoc[track];
        seq->curLoc[track]++;
        if (theByte == AL_CMIDI_BLOCK_CODE) {
            u8 loBackUp, hiBackUp, theLen, nextByte;
            u32 backup;

            nextByte = *seq->curLoc[track];
            seq->curLoc[track]++;
            if (nextByte != AL_CMIDI_BLOCK_CODE) {
                hiBackUp = nextByte;
                loBackUp = *seq->curLoc[track];
                seq->curLoc[track]++;
                theLen = *seq->curLoc[track];
                seq->curLoc[track]++;
                backup = (u32)hiBackUp;
                backup = backup << 8;
                backup += loBackUp;
                seq->curBUPtr[track] = seq->curLoc[track] - (backup + 4);
                seq->curBULen[track] = (u32)theLen;

                theByte = *seq->curBUPtr[track];
                seq->curBUPtr[track]++;
                seq->curBULen[track]--;
            }
        }
    }

    return theByte;
}

u32 func_80025DE4(Seq* seq, u32 track) {
    u32 value;
    u32 c;

    value = (u32)func_80025BF0(seq, track);
    if (value & 0x80) {
        value &= 0x7F;
        do {
            c = (u32)func_80025BF0(seq, track);
            value = (value << 7) + (c & 0x7F);
        } while (c & 0x80);
    }
    return value;
}
