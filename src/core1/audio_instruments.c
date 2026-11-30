#include "core1/audio_instruments.h"

typedef struct {
    /* 0x000 */ s16 volume;
    /* 0x002 */ u8 unk2;
    /* 0x003 */ u8 unk3;
    /* 0x004 */ u8 unk4;
    /* 0x005 */ u8 unk5;
    /* 0x008 */ Seq seq;
    /* 0x1E0 */ SeqPlayer seqp;
    /* 0x26C */ s16 trackId;
    /* 0x26E */ s16 nextTrackId;
    /* 0x270 */ u8 pad270[0x4];
} MusicSlot;

void func_8001713C(u8 index, s32 track);
void musicSlot_setVolume(u8 index, s16 volume);
void func_800175F0(void);

// D_80079FA0
MusicSlot sMusicSlots[6];
ALSeqpConfig D_8007AE58;
s32 D_8007AE74[1];
// D_8007AE78
u16 sNumMIDIAssets;
// Default volume per music track.
u16 D_8003F600[168] = {0x3A98, 0x61A8, 0x3A98, 0x61A8, 0x61A8, 0x6D60, 0x6D60, 0x3A98, 0x6D60, 0x3A98,
    0x55F0, 0x4E20, 0x4E20, 0x6D60, 0x6D60, 0x7D00, 0x7D00, 0x3A98, 0x3A98, 0x3A98,
    0x3A98, 0x3A98, 0x4E20, 0x4E20, 0x3A98, 0x3A98, 0x4A38, 0x61A8, 0x3A98, 0x3A98,
    0x3A98, 0x6D60, 0x6D60, 0x3A98, 0x3A98, 0x61A8, 0x3A98, 0x7D00, 0x7D00, 0x7D00,
    0x4E20, 0x61A8, 0x3A98, 0x6D60, 0x61A8, 0x4E20, 0x6D60, 0x4E20, 0x4E20, 0x4E20,
    0x3A98, 0x3A98, 0x3A98, 0x3A98, 0x3A98, 0x3A98, 0x4650, 0x4E20, 0x3A98, 0x4E20,
    0x3A98, 0x3A98, 0x4E20, 0x4E20, 0x4E20, 0x5DC0, 0x4A38, 0x3A98, 0x4E20, 0x4E20,
    0x4E20, 0x3A98, 0x4E20, 0x4E20, 0x4E20, 0x4E20, 0x4E20, 0x4E20, 0x6590, 0x3A98,
    0x3A98, 0x4E20, 0x55F0, 0x59D8, 0x7D00, 0x59D8, 0x61A8, 0x55F0, 0x5DC0, 0x4E20,
    0x4E20, 0x4E20, 0x4E20, 0x4E20, 0x61A8, 0x4650, 0x6D60, 0x4E20, 0x55F0, 0x4A38,
    0x4E20, 0x4E20, 0x4E20, 0x4E20, 0x4E20, 0x61A8, 0x61A8, 0x61A8, 0x61A8, 0x61A8,
    0x61A8, 0x61A8, 0x61A8, 0x61A8, 0x55F0, 0x55F0, 0x4E20, 0x4E20, 0x55F0, 0x4E20,
    0x61A8, 0x61A8, 0x55F0, 0x6978, 0x6978, 0x55F0, 0x55F0, 0x4E20, 0x6D60, 0x6D60,
    0x55F0, 0x55F0, 0x3A98, 0x4A38, 0x4A38, 0x5208, 0x5208, 0x5208, 0x5208, 0x5208,
    0x5208, 0x7D00, 0x5208, 0x5208, 0x5208, 0x5208, 0x6D60, 0x5208, 0x5208, 0x5208,
    0x5208, 0x5208, 0x59D8, 0x5DC0, 0x5208, 0x61A8, 0x61A8, 0x61A8, 0x61A8, 0x61A8,
    0x61A8, 0, 0, 0, 0, 0, 0, 0};

// Counts the music assets, sets up the six sequence players and stops them.
// func_80016C00
void musicInstruments_init(void)
{
    s32 i;

    func_800E9574();
    i = 0x1ED7;
    if (func_800D738C(0x1ED7) == 4) {
        do {
            i--;
            if (i < 0x1DDE) {
                break;
            }
        } while (func_800D738C(i) == 4);
    }
    sNumMIDIAssets = i - 0x1DDC;
    D_8007AE58.maxVoices = 0x18;
    D_8007AE58.maxEvents = 0x78;
    D_8007AE58.maxChannels = 0x20;
    D_8007AE58.heap = audioManager_getALHeapInfo();
    D_8007AE58.initOsc = NULL;
    D_8007AE58.updateOsc = NULL;
    D_8007AE58.stopOsc = NULL;
    func_80022084(&D_8007AE58, 0x30);
    for (i = 0; i < 6; i++) {
        func_800221B0(&sMusicSlots[i].seqp, &D_8007AE58);
    }
    for (i = 0; i < 6; i++) {
        sMusicSlots[i].unk2 = 0;
        sMusicSlots[i].unk3 = 0;
        sMusicSlots[i].nextTrackId = 0;
        sMusicSlots[i].unk4 = 0;
        sMusicSlots[i].unk5 = 0;
    }
    musicSlot_stopAll();
}

// func_80016DA0
void musicTrack_load(s32 track, s32 arg1) {
    s32 id = track + 0x1DDD;

    if (!func_800D73CC(id)) {
        if (arg1) {
            func_800D5B24();
        }
        asset_load(id);
        func_800D70D0(1);
        func_800D71F4(1);
    }
}

// func_80016DF8
void musicTrack_release(s32 track) {
    s32 i;

    if (func_800D73CC(track + 0x1DDD)) {
        for (i = 0; i < 6; i++) {
            if (sMusicSlots[i].trackId == track) {
                return;
            }
        }
        func_800D721C(track + 0x1DDD, 0);
        func_800D70F8(track + 0x1DDD, 0);
        func_800D6CEC(track + 0x1DDD);
    }
}

// func_80016E7C
void musicTrack_releaseAll(void) {
    s32 i;

    for (i = 0; i < sNumMIDIAssets; i++) {
        musicTrack_release(i);
    }
}

// func_80016ED0
void musicSlot_loadTrack(u8 index, s32 track) {
    volatile OSTime time;

    if (track == -1) {
        if (track != sMusicSlots[index].trackId) {
            func_80024E90(&sMusicSlots[index].seqp);
        }
        sMusicSlots[index].trackId = track;
    } else {
        if (sMusicSlots[index].trackId != -1) {
            musicSlot_loadTrack(index, -1);
        }
        time = osGetTime();
        while (sMusicSlots[index].seqp.state != AL_STOPPED) {
            osGetTime();
        }
        sMusicSlots[index].unk2 = FALSE;
        sMusicSlots[index].unk3 = FALSE;
        sMusicSlots[index].trackId = track;
        sMusicSlots[index].unk5 = FALSE;
        musicTrack_load(sMusicSlots[index].trackId, 1);
        n_alCSeqNew(&sMusicSlots[index].seq, asset_load(sMusicSlots[index].trackId + 0x1DDD));
        func_80025E80(&sMusicSlots[index].seqp, &sMusicSlots[index].seq);
        func_80017850(index);
        if (sMusicSlots[index].trackId != -1) {
            func_800178C4(index, func_800FCDB4(sMusicSlots[index].trackId), 0.0f);
        }
        func_80017D74(index, -1, 0.0f);
        func_80025ED0(&sMusicSlots[index].seqp, sMusicSlots[index].volume);
        func_80025F20(&sMusicSlots[index].seqp);
        sMusicSlots[index].unk4 = 2;
    }
}

s32 func_80017070(u8 index) {
    Seq* seq = sMusicSlots[index].seqp.unk18;

    if (seq == NULL) {
        return -1;
    }
    return (u32)-1 << (32 - seq->base->trackCount) >> (32 - seq->base->trackCount);
}

s32 func_800170D4(u8 index) {
    return sMusicSlots[index].seqp.unk30;
}

// func_80017108
s32 musicSlot_getTrack(u8 index) {
    return sMusicSlots[index].trackId;
}

// Changes the slot's track, releasing the old one.
void func_8001713C(u8 index, s32 track) {
    s32 current;
    volatile OSTime time;

    current = sMusicSlots[index].trackId;
    if (track == current || current == -1) {
        musicSlot_loadTrack(index, track);
    } else {
        musicSlot_loadTrack(index, -1);
        time = osGetTime();
        while (sMusicSlots[index].seqp.state != AL_STOPPED) {
            osGetTime();
        }
        sMusicSlots[index].seqp.unk18 = NULL;
        musicTrack_release(current);
        musicSlot_loadTrack(index, track);
    }
}

// func_80017210
s32 musicSlot_getSlotSeqpState(u8 index) {
    return sMusicSlots[index].seqp.state;
}

// func_80017244
void musicSlot_stopAll(void) {
    s32 i;
    s32 running;
    volatile OSTime time;

    for (i = 0; i < 6; i++) {
        musicSlot_loadTrack(i, -1);
    }
    time = osGetTime();
    do {
        running = 0;
        for (i = 0; i < 6; i++) {
            if (musicSlot_getSlotSeqpState(i) != AL_STOPPED) {
                running++;
            }
        }
        osGetTime();
    } while (running);
}

// Queues a track change at the track's default volume.
void func_800172D4(u8 index, s32 track) {
    sMusicSlots[index].nextTrackId = track;
    sMusicSlots[index].unk2 = TRUE;
    sMusicSlots[index].unk5 = TRUE;
    sMusicSlots[index].unk3 = FALSE;
    sMusicSlots[index].volume = D_8003F600[track];
}

// Queues a stop, or a restart for tracks 0x10 and 0x18.
void func_80017330(u8 index) {
    s32 track = sMusicSlots[index].trackId;

    if (track == 0x10 || track == 0x18) {
        sMusicSlots[index].unk2 = TRUE;
        sMusicSlots[index].unk3 = FALSE;
        sMusicSlots[index].nextTrackId = sMusicSlots[index].trackId;
    } else {
        sMusicSlots[index].nextTrackId = -1;
        sMusicSlots[index].unk3 = TRUE;
        sMusicSlots[index].unk2 = TRUE;
        sMusicSlots[index].unk5 = TRUE;
        sMusicSlots[index].volume = 0;
    }
}

// Queues a resume at a volume.
void func_800173B0(u8 index, s16 volume) {
    sMusicSlots[index].unk3 = TRUE;
    sMusicSlots[index].unk2 = TRUE;
    sMusicSlots[index].unk5 = TRUE;
    sMusicSlots[index].volume = volume;
    sMusicSlots[index].nextTrackId = sMusicSlots[index].trackId;
}

// func_80017404
void musicSlot_setVolume(u8 index, s16 volume) {
    sMusicSlots[index].volume = volume;
    func_80025ED0(&sMusicSlots[index].seqp, volume);
    if (sMusicSlots[index].unk3 && volume) {
        func_800173B0(index, volume);
    } else if (!sMusicSlots[index].unk3 && volume == 0) {
        if (!musicSlot_hasStopped(index)) {
            func_80017330(index);
        }
    }
}

// musicSlot_setTempo?
void func_800174C0(u8 index, s32 arg1) {
    if (!musicSlot_hasStopped(index)) {
        if (!sMusicSlots[index].unk2) {
            func_80017D74(index, arg1, 0.0f);
        }
    }
}

void func_80017534(u8 index, f32 arg1, f32 arg2) {
    if (!musicSlot_hasStopped(index)) {
        func_80025FE0(&sMusicSlots[index].seqp, arg1, arg2);
    }
}

// func_800175A0
s32 musicSlot_getCSeqTicks(u8 index) {
    return n_alCSeqGetTicks(&sMusicSlots[index].seq);
}

// Per-frame update of all slots: handles queued starts, stops and timers.
// Updates every music slot: stops, restarts and track changes.
void func_800175F0(void)
{
    s32 state;
    s32 i;
    u8 timer;
    u8 timer2;

    func_800E96B0(0);
    for (i = 0; i < 6; i++) {
        state = sMusicSlots[i].seqp.state;
        switch (state) {
            case 2:
                break;
            case 1:
                if (sMusicSlots[i].unk2 != 0 && sMusicSlots[i].unk5 == 0 &&
                    sMusicSlots[i].unk4 == 0) {
                    func_80024E90(&sMusicSlots[i].seqp);
                    if (sMusicSlots[i].unk3 != 0) {
                        sMusicSlots[i].unk2 = 0U;
                    }
                } else {
                    sMusicSlots[i].unk5 = 0U;
                }
                timer = sMusicSlots[i].unk4;
                if ((s32) timer > 0) {
                    sMusicSlots[i].unk4 = (u8) (timer - 1);
                }
                break;
            case 0:
                if (sMusicSlots[i].unk2 != 0 && sMusicSlots[i].unk4 == 0 &&
                    sMusicSlots[i].seqp.evtq.eventCount == 0) {
                    if (sMusicSlots[i].unk3 != 0) {
                        func_80025F20(&sMusicSlots[i].seqp);
                        sMusicSlots[i].unk4 = 2U;
                    } else {
                        func_8001713C((u8) i, sMusicSlots[i].nextTrackId);
                    }
                    sMusicSlots[i].unk3 = 0U;
                    sMusicSlots[i].unk2 = 0U;
                    sMusicSlots[i].unk5 = 0U;
                    musicSlot_setVolume((u8) i, sMusicSlots[i].volume);
                }
                timer2 = sMusicSlots[i].unk4;
                if ((s32) timer2 > 0) {
                    // Matching: u16 temporary needed for the match.
                    u16 new_timer = timer2 - 1;
                    sMusicSlots[i].unk4 = (u8) new_timer;
                }
        }
    }
}

// func_80017764
u16 gcMusic_getDefaultVolumeForTrack(s32 track) {
    return D_8003F600[track];
}

// func_80017778
int musicSlot_hasStopped(s32 index) {
    return sMusicSlots[index].seqp.state == AL_STOPPED && !sMusicSlots[index].unk3;
}

int func_800177C4(s32 index) {
    return sMusicSlots[index].seqp.state == AL_STOPPED && sMusicSlots[index].unk3;
}

// func_80017810
SeqPlayer* musicSlot_getCSeqp(s32 index) {
    return &sMusicSlots[index].seqp;
}

// Does nothing.
void func_80017840(void) {
}
