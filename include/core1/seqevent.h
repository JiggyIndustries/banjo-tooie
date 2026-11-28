#ifndef __CORE1_SEQEVENT_H__
#define __CORE1_SEQEVENT_H__

#include "common.h"

struct AudioSynth;
struct ReverbFx;
struct Seq;
struct SeqVoiceState;
struct SndVoice;
struct SndWaveTable;

typedef struct {
    /* 0x0 */ s32 ticks;
    /* 0x4 */ u8 status;
    /* 0x5 */ u8 chan;
    /* 0x6 */ u8 ctrl;
    /* 0x7 */ u8 value;
    /* 0x8 */ u32 duration;
} SeqMidiEvent;

typedef struct {
    /* 0x0 */ s16 type;
    union {
        struct Seq *seq;
        s16 vol;
        SeqMidiEvent ctl;
        struct {
            f32 a;
            f32 b;
        } pair;
        struct {
            s32 ticks;
            u8 status;  /* 0xFF meta */
            u8 type;    /* 0x51 tempo */
            u8 len;
            u8 byte1;
            u8 byte2;
            u8 byte3;
        } tempo;
        struct {
            s32 ticks;
            u8 pad4[4];
            s32 unk8;
        } loop;
        struct {
            struct SndHandle* voice;
        } note;
        struct {
            struct SndHandle* voice;
            s32 delta;
            u8 vol;
        } env;
        struct {
            struct SeqVoiceState* vs;
            void* oscState;
            u8 chan;
        } osc;
        struct {
            u8 chan;
            u8 priority;
        } priority;
        struct {
            u8 unk0;
            u8 unk1;
            u8 unk2;
            s32 unk4;
        } fx;
        u8 pad[12];
    } msg;
} SeqEvent;

typedef struct {
    /* 0x00 */ u32 division;
    /* 0x04 */ u32 trackCount;
    /* 0x08 */ u32 trackOffset[32];
} SeqHeader;

typedef struct Seq {
    /* 0x00 */ SeqHeader* base;
    /* 0x04 */ u32 validTracks;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ u32 lastTicks;
    /* 0x10 */ u32 lastDeltaTicks;
    /* 0x14 */ u32 deltaFlag;
    /* 0x18 */ u8* curLoc[32];
    /* 0x98 */ u8* curBUPtr[32];
    /* 0x118 */ u8 curBULen[32];
    /* 0x138 */ u8 lastStatus[32];
    /* 0x158 */ u32 evtDeltaTicks[32];
} Seq;

typedef struct {
    /* 0x00 */ s16 bendRange;
    /* 0x02 */ u8 fxId;
    /* 0x03 */ u8 pan;
    /* 0x04 */ u8 priority;
    /* 0x05 */ u8 vol;
    /* 0x06 */ u8 fxmix;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ u8 sustain;
    /* 0x09 */ u8 fadeLevel;
    /* 0x0A */ u8 fadeTarget;
    /* 0x0B */ u8 fadeRate; // steps to the target; bit 7 doubles the speed when rising
    /* 0x0C */ f32 fadeStep;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 filterQ; // Q x 10, 0 for no filter
    /* 0x12 */ u8 filterCutoff; // semitones from the key, 0x40 for none
    /* 0x13 */ u8 distortion;
    /* 0x14 */ f32 pitchBend;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ u8 unk24;
    /* 0x25 */ u8 unk25;
    /* 0x26 */ u8 unk26;
    /* 0x27 */ s8 unk27;
    /* 0x28 */ u8 unk28;
    /* 0x29 */ u8 unk29;
    /* 0x2A */ u8 unk2A;
    /* 0x2B */ u8 unk2B;
    /* 0x2C */ u8 unk2C;
    /* 0x2D */ u8 unk2D;
    /* 0x2E */ u8 unk2E;
    /* 0x2F */ u8 unk2F;
    /* 0x30 */ u8 pad30;
    /* 0x31 */ u8 unk31;
    /* 0x32 */ u8 unk32;
    /* 0x33 */ u8 program;
    /* 0x34 */ u8 unk34;
    /* 0x35 */ u8 pad35[0x38 - 0x35];
} SeqChannelState;

typedef struct SeqPlayer {
    /* 0x00 */ ALPlayer node;
    /* 0x14 */ struct AudioSynth *drvr;
    /* 0x18 */ Seq* unk18;
    /* 0x1C */ s32 curTime;
    /* 0x20 */ void* bank;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 nextDelta;
    /* 0x2C */ s32 state;
    /* 0x30 */ s32 unk30; // the channel mask
    /* 0x34 */ s16 vol;
    /* 0x36 */ u8 channelCount;
    /* 0x37 */ u8 debugFlags;
    /* 0x38 */ SeqEvent nextEvent;
    /* 0x48 */ ALEventQueue evtq;
    /* 0x5C */ s32 frameTime;
    /* 0x60 */ SeqChannelState* channels;
    /* 0x64 */ struct SeqVoiceState* vAllocHead;
    /* 0x68 */ struct SeqVoiceState* vAllocTail;
    /* 0x6C */ struct SeqVoiceState* vFreeList;
    /* 0x70 */ s32 (*initOsc)(void**, f32*, u8, u8, u8, u8, u8);
    /* 0x74 */ ALOscUpdate updateOsc;
    /* 0x78 */ ALOscStop stopOsc;
    /* 0x7C */ f32 unk7C;
    /* 0x80 */ f32 unk80;
    /* 0x84 */ OSMesgQueue* unk84;
    /* 0x88 */ u8 unk88;
    /* 0x89 */ u8 unk89;
} SeqPlayer;


typedef struct {
    /* 0x0 */ u8 pad0[0x4];
    /* 0x4 */ Acmd* (*handler)(s32, Acmd*, s32);
} AudioSynthBus;

typedef struct AudioSynth {
    /* 0x00 */ ALPlayer* head;
    /* 0x04 */ ALLink unk4;
    /* 0x0C */ ALLink unkC;
    /* 0x14 */ ALLink unk14;
    /* 0x1C */ s32 time;
    /* 0x20 */ s32 curSamples;
    /* 0x24 */ ALDMANew dma;
    /* 0x28 */ ALHeap* heap;
    /* 0x2C */ struct SndEvent* paramList;
    /* 0x30 */ AudioSynthBus* unk30;
    /* 0x34 */ struct AudioAuxBus* auxBus;
    /* 0x38 */ s32 numPVoices;
    /* 0x3C */ s32 maxAuxBusses;
    /* 0x40 */ s32 outputRate;
    /* 0x44 */ s32 maxOutSamples;
    /* 0x48 */ s16 *outputBuffer;
    /* 0x4C */ s32 unk4C;
} AudioSynth;

typedef struct {
    /* 0x00 */ u8 pad0[0x4];
    /* 0x04 */ s32 maxPVoices;
    /* 0x08 */ s32 maxUpdates;
    /* 0x0C */ s32 maxFXbusses;
    /* 0x10 */ void* dmaproc;
    /* 0x14 */ ALHeap* heap;
    /* 0x18 */ s32 outputRate;
    /* 0x1C */ ALFxId fxType[4];
    /* 0x20 */ s32* params[4];
} AudioSynthConfig;

typedef struct SndEvent {
    /* 0x00 */ struct SndEvent* next;
    /* 0x04 */ s32 time;
    /* 0x08 */ s16 type;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ union {
        s32 i;
        f32 f;
        struct SndVoice *p;
    } value;
    union {
        /* 0x10 */ s32 unk10w;
        struct {
            /* 0x10 */ s16 unk10;
            /* 0x12 */ u8 unk12;
            /* 0x13 */ u8 unk13;
        };
    };
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ struct SndWaveTable *unk20;
} SndEvent;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ u8 pad4[0x8 - 0x4];
    /* 0x08 */ s16 coef[16]; // POLEF table: biquad a0, a1 at 0-1, b1, b2 at 8-9; pole filter decay at 8-15
    /* 0x28 */ s32 flags;
    /* 0x2C */ void* stateL;
    /* 0x30 */ void* stateR;
} PoleFilter;

typedef struct {
    /* 0x00 */ s16 cutoff; // Hz
    /* 0x02 */ s16 q; // Q x 10, 0 for off
    /* 0x04 */ u8 pad4[0x8 - 0x4];
    /* 0x08 */ s16 coef[16]; // see PoleFilter
    /* 0x28 */ s32 flags; // 1 clears the state, 2 recomputes the coefficients
    /* 0x2C */ void* state;
} VoicePoleFilter;

typedef struct SndWaveTable {
    /* 0x00 */ u8* base;
    /* 0x04 */ s32 len;
    /* 0x08 */ ALADPCMloop loop;
    /* 0x34 */ s32 order;
    /* 0x38 */ s16 book[64];
    /* 0xB8 */ s32 npredictors;
} SndWaveTable;

typedef struct SndVoice {
    /* 0x00 */ ALLink node;
    /* 0x08 */ struct SndHandle* vvoice;
    /* 0x0C */ ADPCM_STATE* dc_state;
    /* 0x10 */ ADPCM_STATE* dc_lstate;
    /* 0x14 */ ALRawLoop dc_loop;
    /* 0x20 */ SndWaveTable* dc_table;
    /* 0x24 */ s32 dc_bookSize;
    /* 0x28 */ ALDMAproc dc_dma;
    /* 0x2C */ void* dc_dmaState;
    /* 0x30 */ s32 dc_sample;
    /* 0x34 */ s32 dc_lastsam;
    /* 0x38 */ s32 dc_first;
    /* 0x3C */ s32 dc_memin;
    /* 0x40 */ void* rs_state;
    /* 0x44 */ f32 rs_ratio;
    /* 0x48 */ s32 rs_upitch;
    /* 0x4C */ f32 rs_delta;
    /* 0x50 */ s32 rs_first;
    /* 0x54 */ ENVMIX_STATE* em_state;
    /* 0x58 */ s16 em_pan;
    /* 0x5A */ s16 em_volume;
    /* 0x5C */ s16 em_cvolL;
    /* 0x5E */ s16 em_cvolR;
    /* 0x60 */ s16 em_dryamt;
    /* 0x62 */ s16 em_wetamt;
    /* 0x64 */ u16 em_lratl;
    /* 0x66 */ s16 em_lratm;
    /* 0x68 */ s16 em_ltgt;
    /* 0x6A */ u16 em_rratl;
    /* 0x6C */ s16 em_rratm;
    /* 0x6E */ s16 em_rtgt;
    /* 0x70 */ s32 em_delta;
    /* 0x74 */ s32 em_segEnd;
    /* 0x78 */ s32 em_first;
    /* 0x7C */ SndEvent* em_ctrlList;
    /* 0x80 */ SndEvent* em_ctrlTail;
    /* 0x84 */ s32 em_motion;
    /* 0x88 */ s32 delay;
    /* 0x8C */ u8 distortion; // 1-63 on this voice, 64 and up on its bus
    /* 0x90 */ VoicePoleFilter filter;
} SndVoice;

typedef struct AudioAuxBus {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ s32 sourceCount;
    /* 0x18 */ s32 maxSources;
    /* 0x1C */ SndVoice** sources;
    /* 0x20 */ struct ReverbFx *fx;
    /* 0x24 */ struct ReverbFx *unk24[8];
    /* 0x44 */ PoleFilter* filter;
} AudioAuxBus;

typedef struct SndHandle {
    /* 0x00 */ u8 pad0[0x8];
    /* 0x08 */ SndVoice* voice;
    /* 0x0C */ void* unkC;
    /* 0x10 */ struct SeqVoiceState *clientPrivate;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
} SndHandle;

#endif
