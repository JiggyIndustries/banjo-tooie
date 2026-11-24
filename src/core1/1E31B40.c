#include "core1/1E31B40.h"

typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 unk4;      /* payload: a float for type 1 */
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
} GfxCommand;

extern void* D_8007BCC0;          /* z-buffer allocation */
extern Gfx* D_8007BCD0[2];        /* default display lists, 0x76C0 bytes each */
extern Mtx* D_8007BCD8[2];        /* default matrices, 0x12C00 bytes each */
extern Vtx* D_8007BCE0[2];        /* vertices, 0x1AE0 bytes each */
extern Gfx* D_8007BCE8[2];        /* larger display lists from func_8001A578 */
extern Mtx* D_8007BCF0[2];
extern GfxCommand D_8007BCF8[20];
extern s16 D_8007BED8;            /* next command */
extern s16 D_8007BEDA;            /* buffer set in use */
extern OSMesgQueue D_8007BEE0;
extern OSMesg D_8007BEF8;

void func_8001A0F0(void);
void func_8001A11C(void);
void func_8001A1E0(s32, s32, f32);
void func_8001A570(void);
void func_8001A63C(void);

extern s32 D_8007BCC4;

void func_8001A010(void) {
}

u16* func_8001A018(s32 size) {
    u16* zbuf;

    zbuf = D_8007BCC0 = heap_alloc(size + 0x40);
    while ((s32)zbuf % 64) {
        zbuf++;
    }
    return zbuf;
}

void func_8001A080(void) {
    D_8007BCC4 = (s32)func_8001A018(304 * 228 * 2);
}

void* func_8001A0A8()
{
    return (void*)D_8007BCC4;
}

s32 func_8001A0B4(void) {
    return 304 * 228 * 2;
}

s32 func_8001A0C0(s32 x, s32 y) {
    return ((u16*)D_8007BCC4)[y * 304 + x];
}

void func_8001A0F0(void) {
    osRecvMesg(&D_8007BEE0, NULL, OS_MESG_BLOCK);
}

void func_8001A11C(void) {
    osSendMesg(&D_8007BEE0, NULL, OS_MESG_BLOCK);
}

void func_8001A148(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    GfxCommand* cmd;

    func_8001A0F0();
    cmd = &D_8007BCF8[D_8007BED8];
    D_8007BED8 = (D_8007BED8 + 1) % 20;
    func_8001A11C();
    cmd->type = 0;
    cmd->unk8 = arg0;
    cmd->unkC = arg1;
    cmd->unk10 = arg2;
    cmd->unk14 = arg3;
    func_80013D10(cmd);
}

void func_8001A1E0(s32 arg0, s32 arg1, f32 arg2) {
    GfxCommand* cmd;

    func_8001A0F0();
    cmd = &D_8007BCF8[D_8007BED8];
    D_8007BED8 = (D_8007BED8 + 1) % 20;
    func_8001A11C();
    cmd->type = 1;
    cmd->unk4 = *(s32*)&arg2;
    cmd->unk8 = arg0;
    cmd->unkC = arg1;
    func_80013D10(cmd);
}

void func_8001A270(s32 arg0, s32 arg1) {
    func_8001A1E0(arg0, arg1, 2.0f);
}

void func_8001A290()
{
    func_80015190();
}

void func_8001A2B0()
{
    func_80013D10(0x3);
}

void func_8001A2D0(void) {
    D_8007BED8 = 0;
    osCreateMesgQueue(&D_8007BEE0, &D_8007BEF8, 1);
    osSendMesg(&D_8007BEE0, NULL, OS_MESG_BLOCK);
    func_80014C40();
}

void func_8001A324(void) {
    if (D_8007BCD0[0] != NULL) {
        heap_free(D_8007BCD0[0]);
        heap_free(D_8007BCD0[1]);
        heap_free(D_8007BCD8[0]);
        heap_free(D_8007BCD8[1]);
        heap_free(D_8007BCE0[0]);
        heap_free(D_8007BCE0[1]);
        D_8007BCD0[0] = NULL;
    }
    func_8001A63C();
}

void func_8001A3A0(void) {
    if (D_8007BCD0[0] == NULL) {
        D_8007BCD0[0] = heap_alloc(0x76C0);
        D_8007BCD0[1] = heap_alloc(0x76C0);
        D_8007BCD8[0] = heap_alloc(0x12C00);
        D_8007BCD8[1] = heap_alloc(0x12C00);
        D_8007BCE0[0] = heap_alloc(0x1AE0);
        D_8007BCE0[1] = heap_alloc(0x1AE0);
        func_8001A570();
    }
    D_8007BEDA = 0;
    func_800A9800();
}

void func_8001A440(s32 fb) {
    GfxCommand* cmd;

    func_8001A0F0();
    func_80015430(fb);
    cmd = &D_8007BCF8[D_8007BED8];
    D_8007BED8 = (D_8007BED8 + 1) % 20;
    func_8001A11C();
    cmd->type = 7;
    func_80013D10(cmd);
}

void func_8001A4B8(GraphicsBuffers* out) {
    D_8007BEDA = 1 - D_8007BEDA;
    if (D_8007BCE8[0] != NULL) {
        out->gfx = D_8007BCE8[D_8007BEDA];
    } else {
        out->gfx = D_8007BCD0[D_8007BEDA];
    }
    if (D_8007BCF0[0] != NULL) {
        out->mtx = D_8007BCF0[D_8007BEDA];
    } else {
        out->mtx = D_8007BCD8[D_8007BEDA];
    }
    out->vtx = D_8007BCE0[D_8007BEDA];
}

void func_8001A570(void) {
}

void func_8001A578(s32 n) {
    Gfx* gfx0;
    Gfx* gfx1;
    Mtx* mtx0;
    Mtx* mtx1;
    s32 gfxCount;
    s32 mtxCount;

    if (func_800D3948()) {
        if (n) {
            gfxCount = n * 3584;
            mtxCount = n * 475;
        } else {
            gfxCount = 5000;
            mtxCount = 0;
        }
        if (gfxCount) {
            gfx0 = heap_alloc(gfxCount * sizeof(Gfx));
            gfx1 = heap_alloc(gfxCount * sizeof(Gfx));
            D_8007BCE8[0] = gfx0;
            D_8007BCE8[1] = gfx1;
        }
        if (mtxCount) {
            mtx0 = heap_alloc(mtxCount * sizeof(Mtx));
            mtx1 = heap_alloc(mtxCount * sizeof(Mtx));
            D_8007BCF0[0] = mtx0;
            D_8007BCF0[1] = mtx1;
        }
    }
}

void func_8001A63C(void) {
    Gfx* gfx;
    Mtx* mtx;

    gfx = D_8007BCE8[0];
    mtx = D_8007BCF0[0];
    if (gfx != NULL) {
        heap_free(gfx);
        heap_free(D_8007BCE8[1]);
        D_8007BCE8[0] = NULL;
    }
    if (mtx != NULL) {
        heap_free(D_8007BCF0[0]);
        heap_free(D_8007BCF0[1]);
        D_8007BCF0[0] = NULL;
    }
}
