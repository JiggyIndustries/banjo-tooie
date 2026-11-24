#include "core1/1E2C940.h"

extern u16* D_80078F88;
extern s32 D_8007913C;
extern OSMesgQueue D_80079010;

extern OSMesgQueue D_80078FD0;
extern OSMesgQueue D_80079030;
extern volatile s32 D_80079138;
extern s32 D_80078F70[3]; /* heap blocks behind the framebuffers */
extern u16* D_80078F80[3]; /* 64-byte aligned framebuffers */
extern OSViMode* D_80078F68;
extern s16 D_80078F60;
extern s16 D_80078F62;
extern u8 D_80079710[8];
extern Viewport D_80079718[8];
extern s16 D_80079778[32]; /* Vp slots: 0 free, 1 in use this frame, -1 claimed */
extern Vp D_800797B8[32];
extern OSMesg D_80078FE8[10];
extern OSMesg D_80079028[1];
extern OSMesg D_80079048[60];
extern OSThread D_80079140;
extern __OSThreadOddFpStorage D_800792F0;
extern s32 D_80079700;

s32 func_80014F38(void);
s16 func_80014F58(void);
void func_80015860(s32);
s32 func_80015828(void);
void func_8001546C(void*);

extern s32 D_80079704;

void func_800151BC(s32 wait_signal);

OSViMode D_8003F4E0 = {0, {0x320E, 0x130, 0x3E52239, 0x20D, 0xC15, 0xC150C15, 0x8002E0, 0x200, 0}, {{0x260,
    0x400, 0x2F01F5, 0xE0204, 2}, {0x260, 0x400, 0x2F01F5, 0xE0204, 2}}};
void *D_8003F530 = (void *) 0x1C000000;
static u32 D_8003F530_rest[39] = {
    0x320E, 0x130,    0x4651E39, 0x20D, 0x40C11,  0xC190C1A, 0x8002E0, 0x200,   0x0, 0x260,
    0x400,  0x2F01F5, 0xE0204,   0x2,   0x260,    0x400,     0x2F01F5, 0xE0204, 0x2, 0xE000000,
    0x320E, 0x130,    0x4541E3A, 0x271, 0x170C69, 0xC6F0C6D, 0x9002F0, 0x200,   0x0, 0x260,
    0x400,  0x3F0259, 0x9026B,   0x2,   0x260,    0x400,     0x3F0259, 0x9026B, 0x2};
s32 D_8003F5D0 = 1;
static u32 D_8003F5D0_rest[3] = {0x0, 0x0, 0x0};
s16 D_8003F5E0 = -1;

s32 func_80014E10(s32 i, s32 size) {
    s32 mem;
    s32 fb;

    mem = (s32)heap_alloc_sided(size + 0x40, 1);
    D_80078F70[i] = mem;
    fb = mem;
    while (fb & 0x3F) {
        fb++;
    }
    return fb;
}

extern u16* D_80078F84;

void func_80014E6C(void) {
    D_80078F80[0] = (u16*)func_80014E10(0, 0x21D80);
    D_80078F84 = (u16*)func_80014E10(1, 0x21D80);
    D_80078F88 = (u16*)func_80014E10(2, 0x10EC0);
}


// get_framebuffer_size_bytes
u32 func_80014EC8() {
    return FRAMEBUFFER_SIZE_BYTES;
}

s32 func_80014ED4(void) {
    return (s32)D_80078F80[func_80014F38()];
}

s32 func_80014F00(void) {
    return (s32)D_80078F80[func_80014F58() ^ D_80078F62];
}

s32 func_80014F38(void) {
    return D_80078F60 ^ 1;
}


extern s16 D_80078F64;

s16 func_80014F4C(void) {
    return D_80078F64;
}



s16 func_80014F58(void) {
    return D_80078F60;
}


typedef struct {
    OSMesgQueue* queue;
    OSMesg mesg;
} ViEventHandler;

extern ViEventHandler D_80078F90[8];

// register_vi_handler
void func_80014F64(OSMesgQueue* queue, OSMesg mesg) {
    s32 i;
    for (i = 0; i < ARRLEN(D_80078F90); i++) {
        if (D_80078F90[i].queue == NULL) {
            D_80078F90[i].queue = queue;
            D_80078F90[i].mesg = mesg;
            return;
        }
    }
}

void func_80014FE8(void) {
    s32 i;

    osCreateViManager(OS_PRIORITY_VIMGR);
    switch (osTvType) {
        case OS_TV_PAL:
        case OS_TV_NTSC:
            D_80078F68 = &D_8003F4E0;
            break;
        case OS_TV_MPAL:
            D_80078F68 = &D_8003F530;
            break;
    }
    osViSetMode(D_80078F68);
    osViBlack(TRUE);
    D_80079700 = 1;
    osViSetSpecialFeatures(OS_VI_DITHER_FILTER_ON);
    osViSetSpecialFeatures(OS_VI_GAMMA_OFF);
    osViSetSpecialFeatures(OS_VI_DIVOT_OFF);
    osCreateMesgQueue(&D_80078FD0, D_80078FE8, ARRLEN(D_80078FE8));
    osCreateMesgQueue(&D_80079010, D_80079028, ARRLEN(D_80079028));
    osCreateMesgQueue(&D_80079030, D_80079048, ARRLEN(D_80079048));
    osViSetEvent(&D_80078FD0, NULL, 1);
    D_80078F60 = 0;
    D_80078F64 = 1;
    for (i = 0; i < ARRLEN(D_80078F90); i++) {
        D_80078F90[i].queue = NULL;
    }
    D_80079138 = 0;
    func_80015178(2);
    func_8001DCB0(&D_80079140, &D_800792F0, THREAD_ID_VI, func_8001546C, NULL, &D_80079700, 0x50);
    osStartThread(&D_80079140);
}

void func_80015178(s32 arg0) {
    D_8007913C = arg0;
}


s32 func_80015184()
{
    return D_8007913C;
}

void func_80015190(void) 
{
    osSendMesg(&D_80079010, NULL, 0);
}

// End-of-frame sync: waits for the retraces, swaps buffers and unblanks after the first frame.
void func_800151BC(s32 wait_signal)
{
    void *fb;
    s32 *late_ptr;
    osSetThreadPri(0, 0x7F);
    func_80013500(0x23);
    func_80013488();
    if (wait_signal != 0) {
        osRecvMesg(&D_80079010, 0, 1);
    }
    while (D_80079138 < (func_80015184() - D_80079704)) {
        osRecvMesg(&D_80079030, 0, 1);
    }

    while (*(s32 *) ((u8 *) &D_80079030 + 8) != 0) {
        osRecvMesg(&D_80079030, 0, 0);
    }

    if (*(volatile s16 *) &D_80078F62 == 0) {
        if (D_80079700 != 0) {
            D_80079700--;
            if (D_80079700 == 0) {
                osViBlack(0);
            }
        }
        D_80078F60 = func_80014F38();
        osViSwapBuffer((void *) (u32 *) D_80078F80[D_80078F60]);
        late_ptr = &D_80079704;
        D_80079704 = 0;
        if (!(osDpGetStatus() & 2)) {
            fb = osViGetCurrentFramebuffer();
            if (osViGetNextFramebuffer() != fb) {
                // Matching: needed for the match.
                if (!D_80079704) {
                }
                do {
                    osRecvMesg(&D_80079030, 0, 1);
                    D_80079704 = *late_ptr + 1;
                    if (osDpGetStatus() & 2) {
                        break;
                    }
                    fb = osViGetCurrentFramebuffer();
                } while (osViGetNextFramebuffer() != fb);
            }
        }
    } else {
        *(volatile s16 *) &D_80078F62 = 0;
    }
    D_80078F64 = D_80079138;
    D_80079138 = 0;
    func_800134C4();
    osSetThreadPri(0, 0x14);
    if ((func_80013474() == 0) && (func_80081D28() != 0)) {
        do {
            osYieldThread();
        } while ((func_80013474() == 0) && (func_80081D28() != 0));
    }
    func_80013500(0xA);
}

void func_80015410()
{
    func_800151BC(0x1);
}

void func_80015430(s32 fb) {
    D_80078F60 = fb;
    osViSwapBuffer(D_80078F80[D_80078F60]);
}

// vi_thread_entry
void func_8001546C(void* arg) {
    s32 flag;
    OSMesg msg;
    s32 i;
    s32 atFrame600;
    s32 idle;

    do {
        osRecvMesg(&D_80078FD0, &msg, OS_MESG_BLOCK);
        func_80014A54();
        D_80079138++;
        atFrame600 = (D_80079138 == 600);
        idle = !func_8001E7C0();
        flag = D_8003F5D0;
        if (atFrame600 && idle && flag) {
            func_8001E5DC(2);
            D_8003F5D0 = 0;
        }
        osSendMesg(&D_80079030, NULL, OS_MESG_NOBLOCK);
        for (i = 0; i < ARRLEN(D_80078F90); i++) {
            if (D_80078F90[i].queue != NULL) {
                osSendMesg(D_80078F90[i].queue, D_80078F90[i].mesg, OS_MESG_NOBLOCK);
            }
        }
    } while (TRUE);
}

void func_8001559C(s32 black) {
    osViBlack(black);
}

void func_800155BC(void) {
    if (D_80078F80[0]) {
        aligned8_memset(D_80078F80[0], 0x10001, 0x21D80);
        osWritebackDCache(D_80078F80[0], 0x21D80);
    }
    if (D_80078F84) {
        aligned8_memset(D_80078F84, 0x10001, 0x21D80);
        osWritebackDCache(D_80078F84, 0x21D80);
    }
    if (D_80078F88) {
        aligned8_memset(D_80078F88, 0x10001, 0x10EC0);
        osWritebackDCache(D_80078F88, 0x10EC0);
    }
}

void func_80015670(s32 x, s32 y) {
    u32* vStart0;
    u32* vStart1;
    u16* hStart;
    u32 mask;
    u16* vStart;
    u16* vEnd;

    vStart0 = &D_80078F68->fldRegs[0].vStart;
    vStart1 = &D_80078F68->fldRegs[1].vStart;
    vStart = (u16*)&D_80078F68->fldRegs[0].vStart;
    hStart = (u16*)&D_80078F68->comRegs.hStart;
    vEnd = (u16*)&D_80078F68->fldRegs[0].vStart + 1;
    if (x < -32) {
        x = -32;
    } else if (x > 32) {
        x = 32;
    }
    if (y < -40) {
        y = -40;
    } else if (y > 24) {
        y = 24;
    }
    mask = osSetIntMask(OS_IM_VI);
    hStart[0] = x + 0x80;
    hStart[1] = x + 0x2E0;
    vStart[0] = y + 0x30;
    vEnd[0] = y + 0x1F4;
    *vStart1 = *vStart0;
    osSetIntMask(mask);
}

s32 func_8001575C()
{
    return (s32)D_80078F88;
}

void func_80015768(void) {
    D_80078F62 = 1;
}

void wait_one_frame(void) {
    while (osViGetCurrentLine() < 5) {
    }
    while (osViGetCurrentLine() > 5) { 
    }
}

void set_widescreen(s32 enabled) {
    widescreen_enabled = enabled;
}

void func_800157EC(Viewport* viewport, Gfx** gfx) {
    gSPViewport((*gfx)++, OS_PHYSICAL_TO_K0(&D_800797B8[viewport->vpIndex]));
}

/* with all 32 slots taken this writes past the end, into D_800797B8[0] */
s32 func_80015828(void) {
    s32 i;

    for (i = 0; i < ARRLEN(D_80079778); i++) {
        if (D_80079778[i] == 0) {
            break;
        }
    }
    D_80079778[i] = -1;
    return i;
}

void func_80015860(s32 i) {
    D_80079778[i] = 1;
}

void func_80015878(void) {
    s32 i;

    for (i = 0; i < ARRLEN(D_80079778); i++) {
        if (D_80079778[i] > 0) {
            D_80079778[i] = 0;
        }
    }
    D_8003F5E0 = -1;
}

void func_800158E4(Viewport* viewport) {
    func_80015860(viewport->vpIndex);
    D_80079710[viewport - D_80079718] = 0;
}

Viewport* func_8001592C(s32 x, s32 y, s32 w, s32 h) {
    s32 i;
    Viewport* viewport;
    s32 index;

    for (i = 0; i < ARRLEN(D_80079710); i++) {
        if (D_80079710[i] == 0) {
            break;
        }
    }
    D_80079710[i] = 1;
    viewport = &D_80079718[i];
    viewport->vpIndex = func_80015828();
    index = viewport->vpIndex;
    viewport->x = x;
    viewport->y = y;
    viewport->w = w;
    viewport->h = h;
    D_800797B8[index].vp.vscale[0] = w * 2;
    D_800797B8[index].vp.vscale[1] = h * 2;
    D_800797B8[index].vp.vscale[2] = 0x1FF;
    D_800797B8[index].vp.vscale[3] = 0;
    D_800797B8[index].vp.vtrans[0] = ((f32)x + w * 0.5f) * 4.0f;
    D_800797B8[index].vp.vtrans[1] = ((f32)y + h * 0.5f) * 4.0f;
    D_800797B8[index].vp.vtrans[2] = 0x1FF;
    D_800797B8[index].vp.vtrans[3] = 0;
    osWritebackDCache(&D_800797B8[index], sizeof(D_800797B8));
    return viewport;
}

void func_80015A70(Viewport* viewport, f32 sx, f32 sy, f32 tx, f32 ty) {
    Vp* vp;

    func_80015860(viewport->vpIndex);
    viewport->vpIndex = func_80015828();
    vp = &D_800797B8[viewport->vpIndex];
    vp->vp.vscale[0] = sx * 4.0f;
    vp->vp.vscale[1] = sy * 4.0f;
    vp->vp.vscale[2] = 0x1FF;
    vp->vp.vscale[3] = 0;
    vp->vp.vtrans[0] = tx * 4.0f;
    vp->vp.vtrans[1] = ty * 4.0f;
    vp->vp.vtrans[2] = 0x1FF;
    vp->vp.vtrans[3] = 0;
    osWritebackDCache(vp, sizeof(D_800797B8));
}

void func_80015B34(Viewport* viewport, s32 x, s32 y, s32 w, s32 h) {
    s32 index;
    s32 x2;
    s32 y2;

    func_80015860(viewport->vpIndex);
    viewport->vpIndex = func_80015828();
    index = viewport->vpIndex;
    x2 = x + w;
    y2 = y + h;
    if (x < 0) {
        x = 0;
    } else if (x > 304) {
        x = 304;
    }
    if (y < 0) {
        y = 0;
    } else if (y > 228) {
        y = 228;
    }
    if (x2 < 0) {
        x2 = 0;
    } else if (x2 > 304) {
        x2 = 304;
    }
    if (y2 < 0) {
        y2 = 0;
    } else if (y2 > 228) {
        y2 = 228;
    }
    w = x2 - x;
    h = y2 - y;
    viewport->x = x;
    viewport->y = y;
    viewport->w = w;
    viewport->h = h;
    D_800797B8[index].vp.vscale[0] = w * 2;
    D_800797B8[index].vp.vscale[1] = h * 2;
    D_800797B8[index].vp.vscale[2] = 0x1FF;
    D_800797B8[index].vp.vscale[3] = 0;
    D_800797B8[index].vp.vtrans[0] = ((f32)x + w * 0.5f) * 4.0f;
    D_800797B8[index].vp.vtrans[1] = ((f32)y + h * 0.5f) * 4.0f;
    D_800797B8[index].vp.vtrans[2] = 0x1FF;
    D_800797B8[index].vp.vtrans[3] = 0;
    osWritebackDCache(&D_800797B8[index], sizeof(D_800797B8));
}

void func_80015CC0(Viewport* viewport, s32* x, s32* y, s32* w, s32* h) {
    *x = viewport->x;
    *y = viewport->y;
    *w = viewport->w;
    *h = viewport->h;
}

void func_80015CE8(Viewport* viewport, void* arg1) {
    func_800CA510(arg1, func_80015D14(viewport));
}

f32 func_80015D14(Viewport* viewport) {
    f32 aspect;

    aspect = (f32)viewport->w / (f32)viewport->h;
    if (widescreen_enabled) {
        aspect *= 1.3333334f;
    }
    return aspect;
}
