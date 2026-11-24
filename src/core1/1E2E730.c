#include "core1/1E2E730.h"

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

void func_80017244(void);
int func_80017778(s32 index);

typedef struct {
    u8 pad_0[2];
    u8 pending;
    u8 unk_3;
    u8 timer;
    u8 unk_5;
    u8 pad_6[0x1DA];
    u8 player[0x8E];
    s16 pending_track;
    u8 pad_270[4];
} Struct_9FA0;
typedef struct {
    s32 max_voices;
    s32 max_events;
    u8 max_channels;
    u8 pad_9[3];
    s32 heap;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
} Struct_AE58;
typedef struct {
    s16 volume;
    u8 pending;
    u8 unk_3;
    u8 timer;
    u8 unk_5;
    u8 pad_6[0x206];
    s32 player_state;
    u8 pad_210[0x5C];
    s16 track;
    u8 pad_26E[6];
} Struct80016ED0;
typedef struct {
    u8 pad_0[0x1F8];
    s32 unk_1F8;
    u8 pad_1FC[0x10];
    s32 player_state;
    u8 pad_210[0x5C];
    s16 track;
    u8 pad_26E[6];
} Struct1713C;
typedef union {
    Struct_9FA0 base;
    Struct80016ED0 start_view;
    Struct1713C switch_view;
    u8 raw[0x274];
} Union80079FA0;

void func_8001713C(u8 index, s32 track);
void func_80017404(u8 index, s16 volume);
void func_800175F0(void);

MusicSlot D_80079FA0[6];
ALSeqpConfig D_8007AE58;
s32 D_8007AE74[1];
u16 D_8007AE78;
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
void func_80016C00(void)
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
    *(s16 *) ((u16 *)&D_8007AE78) = i - 0x1DDC;
    (*(Struct_AE58 *) ((u8 *)&D_8007AE58)).max_voices = 0x18;
    (*(Struct_AE58 *) ((u8 *)&D_8007AE58)).max_events = 0x78;
    (*(Struct_AE58 *) ((u8 *)&D_8007AE58)).max_channels = 0x20;
    (*(Struct_AE58 *) ((u8 *)&D_8007AE58)).heap = func_80012EDC();
    (*(Struct_AE58 *) ((u8 *)&D_8007AE58)).unk_10 = 0;
    (*(Struct_AE58 *) ((u8 *)&D_8007AE58)).unk_14 = 0;
    (*(Struct_AE58 *) ((u8 *)&D_8007AE58)).unk_18 = 0;
    func_80022084((Struct_AE58 *) ((u8 *)&D_8007AE58), 0x30);
    for (i = 0; i < 6; i++) {
        func_800221B0(((Union80079FA0 *)&D_80079FA0)[i].base.player, (Struct_AE58 *) ((u8 *)&D_8007AE58));
    }
    for (i = 0; i < 6; i++) {
        ((Union80079FA0 *)&D_80079FA0)[i].base.pending = 0;
        ((Union80079FA0 *)&D_80079FA0)[i].base.unk_3 = 0;
        ((Union80079FA0 *)&D_80079FA0)[i].base.pending_track = 0;
        ((Union80079FA0 *)&D_80079FA0)[i].base.timer = 0;
        ((Union80079FA0 *)&D_80079FA0)[i].base.unk_5 = 0;
    }
    func_80017244();
}

void func_80016DA0(s32 track, s32 arg1) {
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

void func_80016DF8(s32 track) {
    s32 i;

    if (func_800D73CC(track + 0x1DDD)) {
        for (i = 0; i < 6; i++) {
            if (D_80079FA0[i].trackId == track) {
                return;
            }
        }
        func_800D721C(track + 0x1DDD, 0);
        func_800D70F8(track + 0x1DDD, 0);
        func_800D6CEC(track + 0x1DDD);
    }
}

void func_80016E7C(void) {
    s32 i;

    for (i = 0; i < D_8007AE78; i++) {
        func_80016DF8(i);
    }
}

void func_80016ED0(u8 index, s32 track) {
    volatile OSTime time;

    if (track == -1) {
        if (track != D_80079FA0[index].trackId) {
            func_80024E90(&D_80079FA0[index].seqp);
        }
        D_80079FA0[index].trackId = track;
    } else {
        if (D_80079FA0[index].trackId != -1) {
            func_80016ED0(index, -1);
        }
        time = osGetTime();
        while (D_80079FA0[index].seqp.state != AL_STOPPED) {
            osGetTime();
        }
        D_80079FA0[index].unk2 = FALSE;
        D_80079FA0[index].unk3 = FALSE;
        D_80079FA0[index].trackId = track;
        D_80079FA0[index].unk5 = FALSE;
        func_80016DA0(D_80079FA0[index].trackId, 1);
        func_80024EE0(&D_80079FA0[index].seq, asset_load(D_80079FA0[index].trackId + 0x1DDD));
        func_80025E80(&D_80079FA0[index].seqp, &D_80079FA0[index].seq);
        func_80017850(index);
        if (D_80079FA0[index].trackId != -1) {
            func_800178C4(index, func_800FCDB4(D_80079FA0[index].trackId), 0.0f);
        }
        func_80017D74(index, -1, 0.0f);
        func_80025ED0(&D_80079FA0[index].seqp, D_80079FA0[index].volume);
        func_80025F20(&D_80079FA0[index].seqp);
        D_80079FA0[index].unk4 = 2;
    }
}

s32 func_80017070(u8 index) {
    Seq* seq = D_80079FA0[index].seqp.unk18;

    if (seq == NULL) {
        return -1;
    }
    return (u32)-1 << (32 - seq->base->trackCount) >> (32 - seq->base->trackCount);
}

s32 func_800170D4(u8 index) {
    return D_80079FA0[index].seqp.unk30;
}

s32 func_80017108(u8 index) {
    return D_80079FA0[index].trackId;
}

void func_8001713C(u8 index, s32 track) {
    s32 current;
    volatile OSTime time;

    current = D_80079FA0[index].trackId;
    if (track == current || current == -1) {
        func_80016ED0(index, track);
    } else {
        func_80016ED0(index, -1);
        time = osGetTime();
        while (D_80079FA0[index].seqp.state != AL_STOPPED) {
            osGetTime();
        }
        D_80079FA0[index].seqp.unk18 = NULL;
        func_80016DF8(current);
        func_80016ED0(index, track);
    }
}

s32 func_80017210(u8 index) {
    return D_80079FA0[index].seqp.state;
}

void func_80017244(void) {
    s32 i;
    s32 running;
    volatile OSTime time;

    for (i = 0; i < 6; i++) {
        func_80016ED0(i, -1);
    }
    time = osGetTime();
    do {
        running = 0;
        for (i = 0; i < 6; i++) {
            if (func_80017210(i) != AL_STOPPED) {
                running++;
            }
        }
        osGetTime();
    } while (running);
}

void func_800172D4(u8 index, s32 track) {
    D_80079FA0[index].nextTrackId = track;
    D_80079FA0[index].unk2 = TRUE;
    D_80079FA0[index].unk5 = TRUE;
    D_80079FA0[index].unk3 = FALSE;
    D_80079FA0[index].volume = D_8003F600[track];
}

void func_80017330(u8 index) {
    s32 track = D_80079FA0[index].trackId;

    if (track == 0x10 || track == 0x18) {
        D_80079FA0[index].unk2 = TRUE;
        D_80079FA0[index].unk3 = FALSE;
        D_80079FA0[index].nextTrackId = D_80079FA0[index].trackId;
    } else {
        D_80079FA0[index].nextTrackId = -1;
        D_80079FA0[index].unk3 = TRUE;
        D_80079FA0[index].unk2 = TRUE;
        D_80079FA0[index].unk5 = TRUE;
        D_80079FA0[index].volume = 0;
    }
}

void func_800173B0(u8 index, s16 volume) {
    D_80079FA0[index].unk3 = TRUE;
    D_80079FA0[index].unk2 = TRUE;
    D_80079FA0[index].unk5 = TRUE;
    D_80079FA0[index].volume = volume;
    D_80079FA0[index].nextTrackId = D_80079FA0[index].trackId;
}

void func_80017404(u8 index, s16 volume) {
    D_80079FA0[index].volume = volume;
    func_80025ED0(&D_80079FA0[index].seqp, volume);
    if (D_80079FA0[index].unk3 && volume) {
        func_800173B0(index, volume);
    } else if (!D_80079FA0[index].unk3 && volume == 0) {
        if (!func_80017778(index)) {
            func_80017330(index);
        }
    }
}

void func_800174C0(u8 index, s32 arg1) {
    if (!func_80017778(index)) {
        if (!D_80079FA0[index].unk2) {
            func_80017D74(index, arg1, 0.0f);
        }
    }
}

void func_80017534(u8 index, f32 arg1, f32 arg2) {
    if (!func_80017778(index)) {
        func_80025FE0(&D_80079FA0[index].seqp, arg1, arg2);
    }
}

s32 func_800175A0(u8 index) {
    return func_80025668(&D_80079FA0[index].seq);
}

// Per-frame update of all slots: handles queued starts, stops and timers.
void func_800175F0(void)
{
    s8 *slot;
    s32 state;
    s32 i;
    u8 timer;
    u8 timer2;

    func_800E96B0(0);
    slot = (s8 *) ((Union80079FA0 *)&D_80079FA0);
    i = 0;
    do {
        state = *(s32 *) (slot + 0x20C);
        switch (state) {
            case 2:
                break;
            case 1:
                if (*(u8 *) (slot + 2) != 0 && *(u8 *) (slot + 5) == 0 &&
                    *(u8 *) (slot + 4) == 0) {
                    func_80024E90(slot + 0x1E0);
                    if (*(u8 *) (slot + 3) != 0) {
                        *(u8 *) (slot + 2) = 0U;
                    }
                } else {
                    *(u8 *) (slot + 5) = 0U;
                }
                timer = *(u8 *) (slot + 4);
                if ((s32) timer > 0) {
                    *(u8 *) (slot + 4) = (u8) (timer - 1);
                }
                break;
            case 0:
                if (*(u8 *) (slot + 2) != 0 && *(u8 *) (slot + 4) == 0 &&
                    *(s32 *) (slot + 0x238) == 0) {
                    if (*(u8 *) (slot + 3) != 0) {
                        func_80025F20(slot + 0x1E0);
                        *(u8 *) (slot + 4) = 2U;
                    } else {
                        func_8001713C((u8) i, *(s16 *) (slot + 0x26E));
                    }
                    *(u8 *) (slot + 3) = 0U;
                    *(u8 *) (slot + 2) = 0U;
                    *(u8 *) (slot + 5) = 0U;
                    func_80017404((u8) i, *(s16 *) (slot + 0));
                }
                timer2 = *(u8 *) (slot + 4);
                if ((s32) timer2 > 0) {
                    // Matching: u16 temporary needed for the match.
                    u16 new_timer = timer2 - 1;
                    *(u8 *) (slot + 4) = (u8) new_timer;
                }
        }
        i += 1;
        slot += 0x274;
    } while (i != 6);
}

u16 func_80017764(s32 track) {
    return D_8003F600[track];
}

int func_80017778(s32 index) {
    return D_80079FA0[index].seqp.state == AL_STOPPED && !D_80079FA0[index].unk3;
}

int func_800177C4(s32 index) {
    return D_80079FA0[index].seqp.state == AL_STOPPED && D_80079FA0[index].unk3;
}

SeqPlayer* func_80017810(s32 index) {
    return &D_80079FA0[index].seqp;
}
