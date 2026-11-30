#include "core1/pimanager.h"

typedef struct {
    /* 0x00 */ OSIoMesg ioMesg;
    /* 0x18 */ OSMesg mesg;
    /* 0x1C */ OSMesgQueue queue;
} RomDma;

s32 D_8003CC70 = 0;
static u32 D_8003CC70_rest[7] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 };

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
