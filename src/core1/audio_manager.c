#include "core1/audio_manager.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x04 */ struct AudioInfo* info;
} AudioReplyMesg;

typedef struct AudioInfo {
    /* 0x00 */ s16* data;
    /* 0x04 */ s16 frameSamples;
    /* 0x08 */ AudioReplyMesg reply;
} AudioInfo;

typedef struct {
    /* 0x00 */ Acmd* cmdList[2];
    /* 0x08 */ AudioInfo* info[3];
} AudioBuffers;

typedef struct {
    /* 0x00 */ ALLink link;
    /* 0x08 */ u32 addr;
    /* 0x0C */ u32 frame;
    /* 0x10 */ u8* buffer;
} AudioDmaBuffer;

typedef struct {
    /* 0x00 */ u8 initialized;
    /* 0x04 */ AudioDmaBuffer* used;
    /* 0x08 */ AudioDmaBuffer* free;
} AudioDmaState;

typedef struct {
    /* 0x0 */ s16 speakerMode;
    /* 0x2 */ s16 fxBusMode[2];
} UnkD_8006A1CC;

typedef struct {
    /* 0x00 */ OSIoMesg ioMesg;
    /* 0x18 */ OSMesg mesg;
    /* 0x1C */ OSMesgQueue queue;
} RomDma;

// D_800459E0
AudioBuffers audioManager;
// D_800459F8
OSThread sAudioThread;
ThreadNoOddFpStorage D_80045BA8;
// D_80045BB8
OSMesgQueue audioFrameMsgQ;
// D_80045BD0
OSMesg audioFrameMsgBuf[8];
// D_80045BF0
OSMesgQueue audioReplyMsgQ;
// D_80045C08
OSMesg audioReplyMsgBuf[8];
// D_80045C28
u8 sAudioThreadStack[0xE50];
// D_80046A78
ALHeap sALHeapInfo;
// D_80046A88
u8 sALHeapBuffer[0x22A00];
// D_80069488
OSMesgQueue audioDMANotifyMsgQ;
// D_800694A0
OSMesg audioDMANotifyMsgBuf[50];
// D_80069568
OSIoMesg sExtraDMAMesg;
// D_80069580
OSIoMesg sDMAMesgBlocks[50];
// D_80069A30
AudioDmaState sDMAState;
// D_80069A40
AudioDmaBuffer sDMAStateData[90];
// D_8006A148
s32 sAudioInfoID;
// D_8006A14C
s32 sNumDMATransfers;
// D_8006A150
u32 sCmdBufferIndex;
// D_8006A158
AudioSynth sn_alGlobals;
// D_8006A1A8
ALSynConfig sn_alConfig;
UnkD_8006A1CC D_8006A1CC;
u8 D_8006A1D2;
Acmd D_8006A1D8[2][0x9C4];
s16 D_80073E18[3][0x730];
extern s32 osViClock;

void audioManager_create(void);
void audioManagerThread_entry(void* arg);
void audioManager_handleDoneMsg(AudioInfo *arg0);
ALDMAproc audioManager_DMAInitProc(AudioDmaState** state);
void audioManager_startThread(void);

extern Acmd *n_alAudioFrame(Acmd *, s32 *, s16 *, s32);

s32 audioManager_handleFrameMsg(AudioInfo *frame, AudioInfo *prev_buf);
void audioManager_clearDMABuffers(void);

// D_8003CA40
s32 sAudioManagerThreadStarted = 0;
// D_8003CA44
s32 sEffectsChain[134] = {8, 6720, 0, 192, 9830, -9830, 0, 0, 0, 0, 192, 392, 9830, -9830, 11140, 0, 0, 0,
    880, 2816, 16384, -16384, 4587, 0, 0, 0, 1056, 2112, 8192, -8192, 0, 0, 0, 0,
    3528, 6168, 16384, -16384, 4587, 0, 0, 0, 3704, 5288, 8192, -8192, 0, 0, 0, 0,
    5288, 5952, 8192, -8192, 0, 0, 0, 0, 0, 6520, 13000, -13000, 0, 380, 10, 0, 0,
    1, 2640, 0, 2200, 13108, 0, 29493, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
AudioReplyMesg* D_8003CC5C = NULL;
// D_8003CC60
AudioInfo* sPrevFinishedAudioInfo = NULL;
s32 D_8003CC64 = 1;
static u32 D_8003CC64_rest[2] = { 0x0, 0x0 };
s32 D_8003CC70 = 0;
static u32 D_8003CC70_rest[7] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 };

// func_800125B0
void audioManager_init(void) {
    bzero(sALHeapBuffer, sizeof(sALHeapBuffer));
    sALHeapInfo.base = sALHeapBuffer;
    sALHeapInfo.len = sizeof(sALHeapBuffer);
    sALHeapInfo.cur = sALHeapInfo.base;
    sALHeapInfo.count = 0;
    switch (osTvType) {
        case OS_TV_PAL:
        case OS_TV_NTSC:
            osViClock = VI_NTSC_CLOCK;
            break;
        case OS_TV_MPAL:
            osViClock = VI_MPAL_CLOCK;
            break;
    }
    audioManager_create();
    func_800DC380();
    musicInstruments_init();
    audioManager_setSpeakerMode(4);
    audioManager_setFxBusMode(0, 4);
    audioManager_setFxBusMode(1, 4);
    audioManager_startThread();
}

// func_8001268C
void audioManager_create(void) {
    s32 i;

    osCreateMesgQueue(&audioDMANotifyMsgQ, audioDMANotifyMsgBuf, 50);
    osCreateMesgQueue(&audioReplyMsgQ, audioReplyMsgBuf, 8);
    osCreateMesgQueue(&audioFrameMsgQ, audioFrameMsgBuf, 8);
    D_8006A1D2 = 0;
    sn_alConfig.maxVVoices = 24;
    sn_alConfig.maxPVoices = 24;
    sn_alConfig.maxUpdates = 128;
    sn_alConfig.maxFXbusses = 1;
    sn_alConfig.dmaproc = audioManager_DMAInitProc;
    sn_alConfig.fxType = AL_FX_CUSTOM;
    sn_alConfig.params = sEffectsChain;
    sn_alConfig.heap = &sALHeapInfo;
    sn_alConfig.outputRate = osAiSetFrequency(22050);
    n_alInit(&sn_alGlobals, &sn_alConfig);
    sDMAStateData[0].link.prev = NULL;
    sDMAStateData[0].link.next = NULL;
    for (i = 0; i < 89; i++) {
        n_alLink(&sDMAStateData[i + 1].link, &sDMAStateData[i].link);
        sDMAStateData[i].buffer = n_alHeapDBAlloc(NULL, 0, sn_alConfig.heap, 1, 0x200);
    }
    sDMAStateData[i].buffer = n_alHeapDBAlloc(NULL, 0, sn_alConfig.heap, 1, 0x200);
    for (i = 0; i < 2; i++) {
        audioManager.cmdList[i] = D_8006A1D8[i];
    }
    for (i = 0; i < 3; i++) {
        audioManager.info[i] = n_alHeapDBAlloc(NULL, 0, sn_alConfig.heap, 1, sizeof(AudioInfo));
        audioManager.info[i]->reply.unk0 = 0;
        audioManager.info[i]->reply.info = audioManager.info[i];
        audioManager.info[i]->data = D_80073E18[i];
    }
    thread_create(&sAudioThread, (__OSThreadOddFpStorage *) &D_80045BA8, THREAD_ID_AUDIO, audioManagerThread_entry, NULL, &sALHeapInfo, 50);
}

// func_800128C0
void audioManagerThread_entry(void* arg) {
    s32 skip = 1;

    while (TRUE) {
        osRecvMesg(&audioFrameMsgQ, NULL, OS_MESG_BLOCK);
        if (audioManager_handleFrameMsg(audioManager.info[sAudioInfoID % 3], sPrevFinishedAudioInfo)) {
            if (skip == 0) {
                osRecvMesg(&audioReplyMsgQ, (OSMesg*)&D_8003CC5C, OS_MESG_BLOCK);
                audioManager_handleDoneMsg(D_8003CC5C->info);
                sPrevFinishedAudioInfo = D_8003CC5C->info;
            } else {
                skip--;
            }
        }
        func_800E96B0(1);
    }
}

// Queues the previous frame buffer, picks the sample count for the next frame, builds the command list and submits the audio task.
// Returns 0 if nothing was submitted.
// func_800129FC
s32 audioManager_handleFrameMsg(AudioInfo *frame, AudioInfo *prev_buf)
{
    // D_80076938
    static s32 sFrameSizeHold;
    u32 phys;
    Acmd *cmd_end;
    s32 cmd_len;
    s32 len;
#ifdef AVOID_UB
    s32 ret = 0;
#else
    // Matching: self-referencing initializer is needed for the match.
    s32 ret = ret * 0;
#endif

    phys = osVirtualToPhysical(frame->data);
    audioManager_clearDMABuffers();
    len = osAiGetLength() >> 2;
    if (prev_buf != 0) {
        ret = osAiSetNextBuffer(prev_buf->data, prev_buf->frameSamples << 2);
    }
    if (ret == -1) {
        return 0;
    }
    if (len < 0x5C && sFrameSizeHold == 0) {
        frame->frameSamples = 0x398;
        sFrameSizeHold = 2;
    } else if (len >= 0x115 && sFrameSizeHold == 0) {
        frame->frameSamples = 0x228;
        sFrameSizeHold = 2;
    } else {
        frame->frameSamples = 0x2E0;
        if (sFrameSizeHold != 0) {
            sFrameSizeHold--;
        }
    }
    cmd_end = n_alAudioFrame(audioManager.cmdList[sCmdBufferIndex], &cmd_len, (s16 *) phys, frame->frameSamples);
    if (cmd_len == 0) {
        return 0;
    }
    core1_15B30_addAudioTaskData(audioManager.cmdList[sCmdBufferIndex], cmd_end, &audioReplyMsgQ, (OSMesg) &frame->reply);
    sCmdBufferIndex ^= 1;
    return 1;
}

// func_80012B74
void audioManager_handleDoneMsg(AudioInfo *arg0) {
    int new_var;
    new_var = 0;
    if (((osAiGetLength() >> 2) == new_var) && (D_8003CC64 == new_var)) {
        D_8003CC64 = new_var;
    }
}

// func_80012BB4
s32 audioManager_DMACallback(s32 addr, s32 len, void* state) {
    u8* dest;
    intptr_t temp;
    s32 end;
    AudioDmaBuffer* buf;
    AudioDmaBuffer* first;
    AudioDmaBuffer* prev;

    first = sDMAState.used;
    prev = NULL;
    for (buf = first; buf != NULL; buf = (AudioDmaBuffer*)buf->link.next) {
        end = buf->addr + 0x200;
        if (buf->addr > addr) {
            break;
        }
        prev = buf;
        if ((addr + len) <= end) {
            buf->frame = sAudioInfoID;
            temp = (intptr_t) buf->buffer + addr - buf->addr;
            return osVirtualToPhysical((void *) temp);
        }
    }
    buf = sDMAState.free;
    if (buf == NULL) {
        return osVirtualToPhysical(first);
    }
    sDMAState.free = (AudioDmaBuffer*)buf->link.next;
    n_alUnlink(&buf->link);
    if (prev != NULL) {
        n_alLink(&buf->link, &prev->link);
    } else {
        first = sDMAState.used;
        if (first != NULL) {
            sDMAState.used = buf;
            buf->link.next = (ALLink*)first;
            buf->link.prev = NULL;
            first->link.prev = (ALLink*)buf;
        } else {
            sDMAState.used = buf;
            buf->link.next = NULL;
            buf->link.prev = NULL;
        }
    }
    dest = buf->buffer;
    temp = addr & 1;
    addr -= temp;
    buf->addr = addr;
    buf->frame = sAudioInfoID;
    osPiStartDma(&sDMAMesgBlocks[sNumDMATransfers++], OS_MESG_PRI_HIGH, OS_READ, addr, dest, 0x200, &audioDMANotifyMsgQ);
    return osVirtualToPhysical(dest) + temp;
}

// func_80012D4C
ALDMAproc audioManager_DMAInitProc(AudioDmaState** state) {
    if (!sDMAState.initialized) {
        sDMAState.used = NULL;
        sDMAState.free = sDMAStateData;
        sDMAState.initialized = TRUE;
    }
    *state = &sDMAState;
    return audioManager_DMACallback;
}

// func_80012D84
void audioManager_clearDMABuffers(void) {
    u32 i;
    OSMesg mesg = NULL;
    AudioDmaBuffer* next;
    AudioDmaBuffer* buf;

    for (i = 0; i < sNumDMATransfers; i++) {
        osRecvMesg(&audioDMANotifyMsgQ, &mesg, OS_MESG_NOBLOCK);
    }
    buf = sDMAState.used;
    while (buf != NULL) {
        next = (AudioDmaBuffer*)buf->link.next;
        if (buf->frame + 1 < sAudioInfoID) {
            if (buf == sDMAState.used) {
                sDMAState.used = (AudioDmaBuffer*)buf->link.next;
            }
            n_alUnlink(&buf->link);
            if (sDMAState.free != NULL) {
                n_alLink(&buf->link, &sDMAState.free->link);
            } else {
                sDMAState.free = buf;
                buf->link.next = NULL;
                buf->link.prev = NULL;
            }
        }
        buf = next;
    }
    sNumDMATransfers = 0;
    sAudioInfoID++;
}

// func_80012EA0
void audioManager_startThread(void) {
    if (sAudioManagerThreadStarted == 0) {
        sAudioManagerThreadStarted = 1;
        osStartThread(&sAudioThread);
    }
}

// func_80012EDC
ALHeap* audioManager_getALHeapInfo(void) {
    return &sALHeapInfo;
}

// func_80012EE8
OSMesgQueue *audioManager_getDMANotifyMesgQueue(void) {
    return &audioDMANotifyMsgQ;
}

// func_80012EF4
OSIoMesg *audioManager_getExtraDMAMesg(void) {
    return &sExtraDMAMesg;
}

// func_80012F00
OSMesgQueue* audioManager_getFrameMesgQueue(void) {
    return &audioFrameMsgQ;
}

// func_80012F0C
void audioManager_setSpeakerMode(s32 arg0) {
    D_8006A1CC.speakerMode = arg0;
    n_alSetSpeakerMode(arg0);
}

// func_80012F34
void audioManager_setFxBusMode(s32 arg0, s32 arg1) {
    D_8006A1CC.fxBusMode[arg0] = arg1;
    n_alSetFxBusMode(arg0, arg1);
}

RomDma D_80076940;
OSMesg D_80076978[16];
OSMesgQueue D_800769B8;
void* D_800769D0[1];
s32 D_800769D4[1];

OSMesgQueue *func_80012F60(void) {
    return &D_80076940.queue;
}

OSIoMesg *func_80012F6C(void) {
    return &D_80076940.ioMesg;
}


void rom_dma_read(void* dst, s32 rom_addr, s32 size) {
    s32 blocks;
    s32 i;

    osWritebackDCache(dst, size);
    blocks = size / 0x20000;
    i = 0;
    while (i < blocks) {
        D_8003CC70++;
        osPiStartDma(&D_80076940.ioMesg, OS_MESG_PRI_NORMAL, OS_READ, rom_addr, dst, 0x20000, &D_80076940.queue);
        osRecvMesg(&D_80076940.queue, NULL, OS_MESG_BLOCK);
        rom_addr += 0x20000;
        dst = (u8*)dst + 0x20000;
        i++;
        D_8003CC70--;
    }
    D_8003CC70++;
    osPiStartDma(&D_80076940.ioMesg, OS_MESG_PRI_NORMAL, OS_READ, rom_addr, dst, size % 0x20000, &D_80076940.queue);
    osRecvMesg(&D_80076940.queue, NULL, OS_MESG_BLOCK);
    D_8003CC70--;
    osInvalDCache(dst, size);
}

void func_8001311C(void* arg0, u32 arg1) {
    osWritebackDCache(arg0, 0x1800);
    D_8003CC70 += 1;
    osPiStartDma(&D_80076940.ioMesg, 0, 0, arg1, arg0, 0x1800U, &D_80076940.queue);
    osRecvMesg(&D_80076940.queue, NULL, 1);
    D_8003CC70 -= 1;
    osInvalDCache(arg0, 0x1800);
}

// func_800131C0
void parallel_init(void) {
    osCreateMesgQueue(&D_80076940.queue, &D_80076940.mesg, 1);
    osCreateMesgQueue(&D_800769B8, D_80076978, 0x10);
    osCreatePiManager(0x96, &D_800769B8, D_80076978, 0x10);
}

void func_80013224(s32 rom_addr, void* dst, s32 size) {
    D_8003CC70++;
    D_800769D0[D_8003CC70 - 1] = dst;
    D_800769D4[D_8003CC70 - 1] = size;
    osWritebackDCache(dst, size);
    osPiStartDma(&D_80076940.ioMesg, OS_MESG_PRI_NORMAL, OS_READ, rom_addr, dst, size, &D_80076940.queue);
}

void func_800132BC(void) {
    osRecvMesg(&D_80076940.queue, NULL, OS_MESG_BLOCK);
    osInvalDCache(D_800769D0[D_8003CC70 - 1], D_800769D4[D_8003CC70 - 1]);
    D_8003CC70--;
}

void func_80013324(s32 rom_addr, void* dst, s32 size)
{
    func_80013224(rom_addr, dst, size);
    func_800132BC();
}

void func_8001334C(void) {
    while (D_8003CC70 > 0) {
        func_800132BC();
    }
}
