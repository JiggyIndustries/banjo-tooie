#include "core2/particle/particledraw.h"

Gfx D_8011A730[6] = {{{0xE7000000, 0}}, {{0xE3000800, 0}}, {{0xE3000A01, 0x300000}}, {{0xE200001C, 0}},
    {{0xDF000000, 0}}, {{0, 0}}};

void func_800BBD60(Emitter* emitter, GraphicsBuffers* gfx)
{
    unkStruct800BA198Entry* p;
    f32 position[3];
    ModelBin *model;

    model = asset_load(emitter->unk2);
    for (p = (unkStruct800BA198Entry*)emitter->unk8C; p < (unkStruct800BA198Entry*)emitter->unk90; p++) {
        position[0] = p->unk6[0] + emitter->unkC[0];
        position[1] = p->unk6[1] + emitter->unkC[1];
        position[2] = p->unk6[2] + emitter->unkC[2];
        modelRender_setEnvColor(emitter->unk80[0], emitter->unk80[1], emitter->unk80[2], emitter->unk80[3] * p->unkC);
        modelRender_setDepthMode(emitter->unk53);
        p->unk38_7 |= (func_800DE448(position, p->unk10, p->unk30 * 0.00390625f, NULL, model) != NULL) ? TRUE : FALSE;
    }
}

void func_800BBED8(Emitter* emitter, f32 arg1, f32 scale[3])
{
    s32 i;
    f32 half;
    f32 tmp;

    half = emitter->unk5C * 0.5f;
    for (i = 0; i < 3; i++) {
        if (0.0f != emitter->unk6C[i]) {
            tmp = ml_remainder_f(emitter->unk60[i] + arg1, emitter->unk5C);
            tmp = mlAbsF(tmp - half);
            tmp = ml_map_f(tmp, 0.0f, half, 1.0f - emitter->unk6C[i], emitter->unk6C[i] + 1.0f);
            scale[i] *= tmp;
        }
    }
}

void func_800BBFDC(Emitter* emitter, GraphicsBuffers* gfx)
{
    unkStruct800BA198Entry* p;
    f32 position[3];
    f32 rotation[3];
    f32 scale[3];
    ImageStruct *sprite;
    s32 flag;

    sprite = asset_load(emitter->unk2);
    flag = (emitter->flags & 0x800) ? TRUE : FALSE;
    if (!(emitter->flags & 0x20) && (emitter->unk80[0] != 0xFF || emitter->unk80[1] != 0xFF || emitter->unk80[2] != 0xFF || emitter->unk80[3] != 0xFF)) {
        func_800E2588(emitter->unk53);
        func_800E24F8(emitter->unk80[0], emitter->unk80[1], emitter->unk80[2]);
        func_800E2440((emitter->unk80[0] < 8) ? 0 : emitter->unk80[0] - 8,
                      (emitter->unk80[1] < 8) ? 0 : emitter->unk80[1] - 8,
                      (emitter->unk80[2] < 8) ? 0 : emitter->unk80[2] - 8);
        func_800E24B4(0);
    } else {
        func_800E2588(emitter->unk53 ? 2 : 0);
    }
    func_800E24D8((emitter->flags & 0x200) ? TRUE : FALSE);
    func_800E2594(gfx, sprite);
    if (emitter->flags & 1) {
        ml_vec3f_assign_value(rotation, 90.0f, 0.0f, 0.0f);
    }
    for (p = (unkStruct800BA198Entry*)emitter->unk8C; p < (unkStruct800BA198Entry*)emitter->unk90; p++) {
        position[0] = p->unk6[0] + emitter->unkC[0];
        position[1] = p->unk6[1] + emitter->unkC[1];
        position[2] = p->unk6[2] + emitter->unkC[2];
        scale[0] = scale[1] = scale[2] = p->unk30 * 0.00390625f;
        if (0.0f != emitter->unk5C) {
            func_800BBED8(emitter, p->unk1C, scale);
        }
        if (emitter->flags & 1) {
            p->unk38_7 |= func_800E28A4(gfx, p->unk2C >> 8, flag, position, rotation, scale, emitter->unk80[3] * p->unkC);
        } else {
            func_800E2530(p->unk10[2]);
            p->unk38_7 |= func_800E2720(gfx, p->unk2C >> 8, flag, position, scale, emitter->unk80[3] * p->unkC);
        }
    }
    func_800E2A14(gfx);
}

void func_800BC358(Emitter* emitter, GraphicsBuffers* gfx, s32 arg2)
{
    if ((emitter->flags & 4) ^ arg2) {
        return;
    }
    switch (emitter->unkA) {
        case 0:
            func_800BBD60(emitter, gfx);
            break;
        case 7:
            func_800BBFDC(emitter, gfx);
            break;
    }
}

void func_800BC3B8(Emitter* emitter, GraphicsBuffers* gfx)
{
    func_800BC358(emitter, gfx, 4);
    func_800BC358(emitter, gfx, 0);
}

FxStep *func_800BC3F0(FxStep *arg0)
{
    return defrag(arg0);
}

void func_800BC410(Gfx** gfx, s32 r, s32 g, s32 b)
{
    s32 scissor[4];

    func_800E7FCC(scissor);
    func_800BC474(gfx, scissor[0], scissor[1], scissor[2], scissor[3], r, g, b);
}

void func_800BC474(Gfx** gfx, s32 x, s32 y, s32 w, s32 h, s32 r, s32 g, s32 b)
{
    gSPDisplayList((*gfx)++, OS_K0_TO_PHYSICAL(D_8011A730));
    gDPSetFillColor((*gfx)++, GPACK_RGBA5551(r, g, b, 1) << 16 | GPACK_RGBA5551(r, g, b, 1));
    gDPFillRectangle((*gfx)++, (x > 0) ? x : 0, (y > 0) ? y : 0, (x + w - 1 > 0) ? x + w - 1 : 0, (y + h - 1 > 0) ? y + h - 1 : 0);
}

void func_800BC580(Gfx** gfx, s32 x, s32 y, s32 w, s32 h)
{
    func_800BC474(gfx, x, y, w, h, 0, 0, 0);
}

void func_800BC5B0(Gfx** gfx, s32 x, s32 y, s32 w, s32 h)
{
    gSPDisplayList((*gfx)++, OS_K0_TO_PHYSICAL(D_8011A730));
    gDPSetFillColor((*gfx)++, 0xFFFCFFFC);
    gDPFillRectangle((*gfx)++, (x > 0) ? x : 0, (y > 0) ? y : 0, (x + w - 1 > 0) ? x + w - 1 : 0, (y + h - 1 > 0) ? y + h - 1 : 0);
}
