#include "core2/1E995C0.h"

unkD_80128770 D_80128770;

void func_800BFCD0(s32 arg0, s32 arg1) {
    D_80128770.unk30[arg0] = arg1;
    if (D_80128770.unk30[0] < arg0) {
        D_80128770.unk30[0] = arg0;
    }
}

void func_800BFD00(void) {
    s32 i;

    for (i = 1; i <= D_80128770.unk30[0]; i++) {
        modelRender_setAppendageVisibility(i, D_80128770.unk30[i]);
    }
}

void func_800BFD6C(GraphicsBuffers *gfx, s32 arg1) {
    s32 i;
    f32 position[3];
    f32 rotation[3];
    f32 sp58;
    f32 sp54;

    if (D_80128770.unk10[0] != NULL) {
        viewport_getNearAndFar(&sp58, &sp54);
        viewport_setNearAndFar(5.0f, D_80128770.unk130);
        viewport_getPosition_vec3f(position);
        viewport_setRenderPerspectiveMatrix(gfx);
        for (i = 0; i < 2; i++) {
            if (D_80128770.unk10[i] != NULL) {
                rotation[0] = 0.0f;
                rotation[1] = D_80128770.unk120[i] * D_80128770.unk134;
                rotation[2] = 0.0f;
                func_800BFD00();
                modelRender_setRefPoints(D_80128770.unk0[i]);
                modelRender_setTextureList(D_80128770.unk18[i]);
                modelRender_setVertexList(D_80128770.unk20[i][D_80128770.unk138[i]]);
                func_800DF4B0(2);
                func_800DE448(position, rotation, D_80128770.unk128[i], NULL, D_80128770.unk10[i]);
                if (D_80128770.unk20[i][1] != 0 && func_800EA340()) {
                    if (D_80128770.unk8[i] != NULL) {
                        _glid_entrypoint_6(D_80128770.unk8[i], D_80128770.unk20[i][D_80128770.unk138[i]]);
                    }
                    D_80128770.unk138[i] ^= 1;
                    if (D_80128770.unk8[i] != NULL) {
                        _glid_entrypoint_5(D_80128770.unk8[i], D_80128770.unk20[i][D_80128770.unk138[i]]);
                    }
                }
            }
        }
        viewport_setNearAndFar(sp58, sp54);
    }
}

void func_800BFF28(void)
{
    _gcskyDll_entrypoint_0(&D_80128770);
}

void func_800BFF4C(void)
{
    _gcskyDll_entrypoint_1(&D_80128770);
}

void func_800BFF70(void) {
    D_80128770.unk134 += time_getDelta();
}

GlIdMake *func_800BFFA0(s32 arg0) {
    return D_80128770.unk8[arg0];
}

s32 func_800BFFB4(s32 arg0, s32 arg1, f32 *arg2) {
    if (D_80128770.unk0[arg0] != NULL) {
        func_800DBEFC(D_80128770.unk0[arg0], arg1, arg2);
        return TRUE;
    }
    return FALSE;
}

void func_800BFFF4(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (D_80128770.unk8[i] != NULL) {
            D_80128770.unk8[i] = func_800EE5D8(D_80128770.unk8[i]);
        }
        if (D_80128770.unk0[i] != NULL) {
            D_80128770.unk0[i] = func_800DC060(D_80128770.unk0[i]);
        }
    }
}

void func_800C0064(s32 arg0) {
    _gcskyDll_entrypoint_2(&D_80128770, arg0);
}
