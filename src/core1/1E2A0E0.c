#include "core1/1E2A0E0.h"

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
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2[2];
} UnkD_8006A1CC;

typedef struct {
    /* 0x00 */ OSIoMesg ioMesg;
    /* 0x18 */ OSMesg mesg;
    /* 0x1C */ OSMesgQueue queue;
} RomDma;

AudioBuffers D_800459E0;
OSThread D_800459F8;
ThreadNoOddFpStorage D_80045BA8;
OSMesgQueue D_80045BB8;
OSMesg D_80045BD0[8];
OSMesgQueue D_80045BF0;
OSMesg D_80045C08[8];
u8 D_80045C28[0xE50];
// D_80046A78
ALHeap sALHeapInfo;
u8 D_80046A88[0x22A00];
// D_80069488
OSMesgQueue audioDMANotifyMsgQ;
OSMesg D_800694A0[50];
// D_80069568
OSIoMesg sExtraDMAMesg;
OSIoMesg D_80069580[50];
AudioDmaState D_80069A30;
AudioDmaBuffer D_80069A40[90];
// D_8006A148
s32 sAudioInfoID;
s32 D_8006A14C;
u32 D_8006A150;
AudioSynth D_8006A158;
ALSynConfig D_8006A1A8;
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

extern Acmd *func_80021574(Acmd *, s32 *, s16 *, s32);

s32 audioManager_handleFrameMsg(AudioInfo *frame, AudioInfo *prev_buf);
void func_80012D84(void);

// D_8003CA40
s32 sAudioManagerThreadStarted = 0;
s32 D_8003CA44[134] = {8, 6720, 0, 192, 9830, -9830, 0, 0, 0, 0, 192, 392, 9830, -9830, 11140, 0, 0, 0,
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
    bzero(D_80046A88, sizeof(D_80046A88));
    sALHeapInfo.base = D_80046A88;
    sALHeapInfo.len = sizeof(D_80046A88);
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
    func_80016C00();
    func_80012F0C(4);
    func_80012F34(0, 4);
    func_80012F34(1, 4);
    audioManager_startThread();
}

// func_8001268C
void audioManager_create(void) {
    s32 i;

    osCreateMesgQueue(&audioDMANotifyMsgQ, D_800694A0, 50);
    osCreateMesgQueue(&D_80045BF0, D_80045C08, 8);
    osCreateMesgQueue(&D_80045BB8, D_80045BD0, 8);
    D_8006A1D2 = 0;
    D_8006A1A8.maxVVoices = 24;
    D_8006A1A8.maxPVoices = 24;
    D_8006A1A8.maxUpdates = 128;
    D_8006A1A8.maxFXbusses = 1;
    D_8006A1A8.dmaproc = audioManager_DMAInitProc;
    D_8006A1A8.fxType = AL_FX_CUSTOM;
    D_8006A1A8.params = D_8003CA44;
    D_8006A1A8.heap = &sALHeapInfo;
    D_8006A1A8.outputRate = osAiSetFrequency(22050);
    func_80020D80(&D_8006A158, &D_8006A1A8);
    D_80069A40[0].link.prev = NULL;
    D_80069A40[0].link.next = NULL;
    for (i = 0; i < 89; i++) {
        func_80020E40(&D_80069A40[i + 1].link, &D_80069A40[i].link);
        D_80069A40[i].buffer = func_80020EE4(NULL, 0, D_8006A1A8.heap, 1, 0x200);
    }
    D_80069A40[i].buffer = func_80020EE4(NULL, 0, D_8006A1A8.heap, 1, 0x200);
    for (i = 0; i < 2; i++) {
        D_800459E0.cmdList[i] = D_8006A1D8[i];
    }
    for (i = 0; i < 3; i++) {
        D_800459E0.info[i] = func_80020EE4(NULL, 0, D_8006A1A8.heap, 1, sizeof(AudioInfo));
        D_800459E0.info[i]->reply.unk0 = 0;
        D_800459E0.info[i]->reply.info = D_800459E0.info[i];
        D_800459E0.info[i]->data = D_80073E18[i];
    }
    thread_create(&D_800459F8, (__OSThreadOddFpStorage *) &D_80045BA8, THREAD_ID_AUDIO, audioManagerThread_entry, NULL, &sALHeapInfo, 50);
}

// func_800128C0
void audioManagerThread_entry(void* arg) {
    s32 skip = 1;

    while (TRUE) {
        osRecvMesg(&D_80045BB8, NULL, OS_MESG_BLOCK);
        if (audioManager_handleFrameMsg(D_800459E0.info[sAudioInfoID % 3], sPrevFinishedAudioInfo)) {
            if (skip == 0) {
                osRecvMesg(&D_80045BF0, (OSMesg*)&D_8003CC5C, OS_MESG_BLOCK);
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
    static s32 D_80076938;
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
    func_80012D84();
    len = osAiGetLength() >> 2;
    if (prev_buf != 0) {
        ret = osAiSetNextBuffer(prev_buf->data, prev_buf->frameSamples << 2);
    }
    if (ret == -1) {
        return 0;
    }
    if (len < 0x5C && D_80076938 == 0) {
        frame->frameSamples = 0x398;
        D_80076938 = 2;
    } else if (len >= 0x115 && D_80076938 == 0) {
        frame->frameSamples = 0x228;
        D_80076938 = 2;
    } else {
        frame->frameSamples = 0x2E0;
        if (D_80076938 != 0) {
            D_80076938--;
        }
    }
    cmd_end = func_80021574(D_800459E0.cmdList[D_8006A150], &cmd_len, (s16 *) phys, frame->frameSamples);
    if (cmd_len == 0) {
        return 0;
    }
    func_8001A148(D_800459E0.cmdList[D_8006A150], cmd_end, &D_80045BF0, (OSMesg) &frame->reply);
    D_8006A150 ^= 1;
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

s32 func_80012BB4(s32 addr, s32 len, void* state) {
    u8* dest;
    intptr_t temp;
    s32 end;
    AudioDmaBuffer* buf;
    AudioDmaBuffer* first;
    AudioDmaBuffer* prev;

    first = D_80069A30.used;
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
    buf = D_80069A30.free;
    if (buf == NULL) {
        return osVirtualToPhysical(first);
    }
    D_80069A30.free = (AudioDmaBuffer*)buf->link.next;
    func_80020E74(&buf->link);
    if (prev != NULL) {
        func_80020E40(&buf->link, &prev->link);
    } else {
        first = D_80069A30.used;
        if (first != NULL) {
            D_80069A30.used = buf;
            buf->link.next = (ALLink*)first;
            buf->link.prev = NULL;
            first->link.prev = (ALLink*)buf;
        } else {
            D_80069A30.used = buf;
            buf->link.next = NULL;
            buf->link.prev = NULL;
        }
    }
    dest = buf->buffer;
    temp = addr & 1;
    addr -= temp;
    buf->addr = addr;
    buf->frame = sAudioInfoID;
    osPiStartDma(&D_80069580[D_8006A14C++], OS_MESG_PRI_HIGH, OS_READ, addr, dest, 0x200, &audioDMANotifyMsgQ);
    return osVirtualToPhysical(dest) + temp;
}

// func_80012D4C
ALDMAproc audioManager_DMAInitProc(AudioDmaState** state) {
    if (!D_80069A30.initialized) {
        D_80069A30.used = NULL;
        D_80069A30.free = D_80069A40;
        D_80069A30.initialized = TRUE;
    }
    *state = &D_80069A30;
    return func_80012BB4;
}

void func_80012D84(void) {
    u32 i;
    OSMesg mesg = NULL;
    AudioDmaBuffer* next;
    AudioDmaBuffer* buf;

    for (i = 0; i < D_8006A14C; i++) {
        osRecvMesg(&audioDMANotifyMsgQ, &mesg, OS_MESG_NOBLOCK);
    }
    buf = D_80069A30.used;
    while (buf != NULL) {
        next = (AudioDmaBuffer*)buf->link.next;
        if (buf->frame + 1 < sAudioInfoID) {
            if (buf == D_80069A30.used) {
                D_80069A30.used = (AudioDmaBuffer*)buf->link.next;
            }
            func_80020E74(&buf->link);
            if (D_80069A30.free != NULL) {
                func_80020E40(&buf->link, &D_80069A30.free->link);
            } else {
                D_80069A30.free = buf;
                buf->link.next = NULL;
                buf->link.prev = NULL;
            }
        }
        buf = next;
    }
    D_8006A14C = 0;
    sAudioInfoID++;
}

// func_80012EA0
void audioManager_startThread(void) {
    if (sAudioManagerThreadStarted == 0) {
        sAudioManagerThreadStarted = 1;
        osStartThread(&D_800459F8);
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
    return &D_80045BB8;
}

void func_80012F0C(s32 arg0) {
    D_8006A1CC.unk0 = arg0;
    func_80021A00(arg0);
}

void func_80012F34(s32 arg0, s32 arg1) {
    D_8006A1CC.unk2[arg0] = arg1;
    func_80021AD0(arg0, arg1);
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
