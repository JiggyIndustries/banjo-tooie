#include "core2/reflection.h"

typedef struct {
    /* 0x00 */ s16 map;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ f32 unk8[3];
    /* 0x14 */ f32 unk14[3];
} Struct_8011A760;

typedef struct {
    /* 0x00 */ Gfx* unk0[2];
    /* 0x08 */ Gfx* unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ MtxF unk14;
    /* 0x58 */ Mtx unk58;
    /* 0x98 */ f32 unk98[3];
    /* 0xA4 */ f32 unkA4[3];
    /* 0xB0 */ f32 unkB0[3];
    /* 0xBC */ f32 unkBC[3];
    /* 0xC8 */ Gfx unkC8[2][6];
} Struct_801282E0;

Struct_801282E0 D_801282E0;

Struct_8011A760 D_8011A760[3] = {{337, ASSET_861_MODEL_JIGGYWIGGY_TEMPLE_FLOOR, 255, 1, {0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}}, {259, ASSET_860_MODEL_GI_WORKERS_QUARTERS_MIRROR, 255, 0,
    {1.05e+03f, 0.0f, 0.0f}, {-1.0f, 0.0f, 0.0f}}, {350, ASSET_857_MODEL_CK_GATEHOUSE_FLOOR, 255, 1, {0.0f, 0.0f,
    0.0f}, {0.0f, 1.0f, 0.0f}}};

void func_800BC690(void)
{
    MapId map;
    s32 i;
    f32 n[3];

    map = map_getCurrent();
    for (i = 0; i < 3; i++) {
        if (map == D_8011A760[i].map) {
            break;
        }
    }
    if (i == 3) {
        return;
    }
    if (D_8011A760[i].unk6 != 0) {
        func_800B5680(D_8011A760[i].unk8[1]);
    }
    D_801282E0.unk10 = D_801282E0.unkD = TRUE;
    D_801282E0.unkF = D_801282E0.unkE = FALSE;
    D_801282E0.unk12 = D_8011A760[i].unk2;
    D_801282E0.unk11 = D_8011A760[i].unk4;
    D_801282E0.unk0[0] = heap_alloc(3000 * sizeof(Gfx));
    D_801282E0.unk0[1] = heap_alloc(3000 * sizeof(Gfx));
    ml_vec3f_getNormalized(n, D_8011A760[i].unk14);
    D_801282E0.unk14.m[0][0] = 1.0f - 2.0f * n[0] * n[0];
    D_801282E0.unk14.m[1][0] = 2.0f * -n[1] * n[0];
    D_801282E0.unk14.m[2][0] = 2.0f * -n[2] * n[0];
    D_801282E0.unk14.m[0][1] = 2.0f * -n[0] * n[1];
    D_801282E0.unk14.m[1][1] = 1.0f - 2.0f * n[1] * n[1];
    D_801282E0.unk14.m[2][1] = 2.0f * -n[2] * n[1];
    D_801282E0.unk14.m[0][2] = 2.0f * -n[0] * n[2];
    D_801282E0.unk14.m[1][2] = 2.0f * -n[1] * n[2];
    D_801282E0.unk14.m[2][2] = 1.0f - 2.0f * n[2] * n[2];
    D_801282E0.unk14.m[0][3] = D_801282E0.unk14.m[1][3] = D_801282E0.unk14.m[2][3] = 0.0f;
    ml_getScaledVec3f(D_801282E0.unk14.m[3], n, 2.0f * ml_vec3f_dot_product(D_8011A760[i].unk8, n));
    D_801282E0.unk14.m[3][3] = 1.0f;
    guMtxF2L(D_801282E0.unk14.m, &D_801282E0.unk58);
    ml_vec3f_copy(D_801282E0.unkA4, n);
    ml_vec3f_copy(D_801282E0.unk98, D_8011A760[i].unk8);
}

void func_800BC8A0(void)
{
    if (D_801282E0.unkD) {
        heap_free(D_801282E0.unk0[0]);
        heap_free(D_801282E0.unk0[1]);
        D_801282E0.unk0[1] = NULL;
        D_801282E0.unk0[0] = NULL;
        D_801282E0.unkD = FALSE;
    }
}

void func_800BC8F8(GraphicsBuffers* gfx)
{
    if (D_801282E0.unkD) {
        D_801282E0.unk8 = gfx->gfx;
        gfx->gfx = D_801282E0.unk0[D_801282E0.unkC];
        func_800E42E4(1);
    }
}

void func_800BC948(GraphicsBuffers* gfx)
{
    Gfx* dl;
    Gfx* dl2;

    if (!D_801282E0.unkD) {
        return;
    }
    D_801282E0.unk10 = FALSE;
    gSPEndDisplayList(gfx->gfx++);
    osWritebackDCache(D_801282E0.unk0[D_801282E0.unkC], (gfx->gfx - D_801282E0.unk0[D_801282E0.unkC]) * sizeof(Gfx));
    gfx->gfx = D_801282E0.unk8;
    func_800E42E4(0);
    dl = D_801282E0.unkC8[D_801282E0.unkC];
    func_800E4640(&dl);
    func_800BCC90(&dl);
    gSPEndDisplayList(dl++);
    dl2 = dl;
    func_800E4640(&dl);
    gSPEndDisplayList(dl++);
    osWritebackDCache(D_801282E0.unkC8[D_801282E0.unkC], (dl - D_801282E0.unkC8[D_801282E0.unkC]) * sizeof(Gfx));
    if (!D_801282E0.unkE || view_isBoundingBoxInFrustum(viewport_getView(), D_801282E0.unkB0, D_801282E0.unkBC)) {
        func_800E46E0(&gfx->gfx, D_801282E0.unkC8[D_801282E0.unkC]);
        func_800BCC90(&gfx->gfx);
        gSPClearGeometryMode(gfx->gfx++, G_CULL_BOTH);
        func_800E7FF8(&gfx->gfx, G_CULL_FRONT);
        gSPDisplayList(gfx->gfx++, OS_K0_TO_PHYSICAL(D_801282E0.unk0[D_801282E0.unkC]));
        func_800E4640(&gfx->gfx);
        gSPClearGeometryMode(gfx->gfx++, G_CULL_BOTH);
        func_800E7FF8(&gfx->gfx, G_CULL_BACK);
        if (D_801282E0.unk12 != 0) {
            ModelBin *model = asset_load(D_801282E0.unk12);
            s32 pad[2];

            if (!D_801282E0.unkF) {
                func_800B21CC(modelbin_getVtxList(model), D_801282E0.unkB0, D_801282E0.unkBC);
                D_801282E0.unkF = D_801282E0.unkE = TRUE;
            }
            func_800DF440(0);
            modelRender_setDepthMode(1);
            modelRender_setAlpha(D_801282E0.unk11);
            modelRender_draw(gfx, NULL, NULL, 1.0f, NULL, model);
        }
        D_801282E0.unk10 = TRUE;
    }
    func_800E46E0(&gfx->gfx, dl2);
    gSPDisplayList(gfx->gfx++, OS_K0_TO_PHYSICAL(D_801282E0.unk0[D_801282E0.unkC]));
    D_801282E0.unkC ^= 1;
}

void func_800BCC28(f32 dst[3], f32 src[3])
{
    func_800F23D0(&D_801282E0.unk14, dst, src);
}

int func_800BCC58(void)
{
    return D_801282E0.unkD && D_801282E0.unk10;
}

u8 func_800BCC84(void)
{
    return D_801282E0.unkD;
}

void func_800BCC90(Gfx** gfx)
{
    gSPMatrix((*gfx)++, OS_K0_TO_PHYSICAL(&D_801282E0.unk58), G_MTX_PROJECTION | G_MTX_MUL | G_MTX_NOPUSH);
}
