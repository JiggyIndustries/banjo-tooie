#include "core2/1EC6180.h"

s16 D_80123580[8] = {176, 1300, 400, 16, 0, 0, 800, 8};

void func_800EC890(s32 arg0) 
{
}
void func_800EC898(unkStruct800EC898* arg0, s32 arg1, s32 arg2, s32 arg3) {
    unkStruct800EC898_var_t0* var_t0;
    unkStruct800EC898_var_t0* var_t7;
    s32 var_v1;
    s32 temp_lo;
    s32 temp_v0;
    s16 temp_v0_2;
    int new_var;

    temp_v0 = map_getCurrent();
    var_t0 = (unkStruct800EC898_var_t0*) D_80123580;
    var_t7 = (unkStruct800EC898_var_t0*) D_80123580;
    while (var_t0->unk0 != 0) {
        if ((temp_v0 != var_t0->unk0) || (arg3 != var_t0->unk2)) {
        }
        else { 
            break; 
        }
        var_t0++;
    }
    arg0->unk14 = 2048.0f / ((f32)(var_t0->unk4));
    arg0->unkC = (f32)((var_t0->unk6 << 6));
    _glidmake_entrypoint_2(arg2, arg3, arg0, (s32)(((u8*)arg0) + 6));
    temp_lo = arg1 / 10;
    do {
    } while (0);
    if (temp_lo & 1) {
        arg0->unk1A = 0;
    } else {
        arg0->unk1A = 1;
    }
    if (temp_lo & 2) {
        arg0->unk1B = 0;
    } else {
        arg0->unk1B = 1;
    }
    if (temp_lo & 4) {
        arg0->unk1C = 0;
    } else {
        arg0->unk1C = 1;
    }
    temp_v0_2 = arg0->unk18;
    if (temp_v0_2 == 0) {
        arg0->unk1C = (new_var = 0);
        return;
    }
    arg0->unk10 = (f32)(50.0f / ((f32)temp_v0_2));
}

void func_800EC9E0(s32 arg0, s32 arg1, s32 arg2) {
}

void func_800EC9F0(s32 arg0, Vtx* src, Vtx* dst, s32 count, unkStruct800ECD60* arg4) {
    Vtx* end;
    f32 d[4];
    f32 t;

    t = arg4->unk70 / arg4->unk74;
    d[0] = (arg4->unk60[0] - arg4->unk50[0]) * t;
    d[1] = (arg4->unk60[1] - arg4->unk50[1]) * t;
    d[2] = (arg4->unk60[2] - arg4->unk50[2]) * t;
    d[3] = (arg4->unk60[3] - arg4->unk50[3]) * t;
    for (end = src + count; src < end; src++, dst++) {
        dst->v.cn[0] = (arg4->unk50[0] + d[0]) * src->v.cn[0];
        dst->v.cn[1] = (arg4->unk50[1] + d[1]) * src->v.cn[1];
        dst->v.cn[2] = (arg4->unk50[2] + d[2]) * src->v.cn[2];
        dst->v.cn[3] = (arg4->unk50[3] + d[3]) * src->v.cn[3];
    }
}

void func_800ECD60(s32 arg0, unkStruct800ECD60_var1 *arg1, unkStruct800ECD60_var1 *arg2, s32 arg3, unkStruct800ECD60 *arg4) {
    unkStruct800ECD60_var1 *end;
    f32 sp28[3];
    f32 temp_f0;

    temp_f0 = arg4->unk44 / arg4->unk48;
    temp_f0 = temp_f0 * temp_f0 * temp_f0 * temp_f0;

    func_800EFE50(
        sp28,
        &arg4->unk2C,
        &arg4->unk38,
        temp_f0
    );

    end = (unkStruct800ECD60_var1 *)((arg3 * 0x10) + (u8 *)arg1);

    if (arg1 < end) {
        do {
            arg2->unk0 = (s16)((f32)arg1->unk0 + sp28[0]);
            arg2->unk2 = (s16)((f32)arg1->unk2 + sp28[1]);
            arg2->unk4 = (s16)((f32)arg1->unk4 + sp28[2]);

            arg1 = (unkStruct800ECD60_var1 *)((u8 *)arg1 + 0x10);
            arg2 = (unkStruct800ECD60_var1 *)((u8 *)arg2 + 0x10);
        } while (arg1 < end);
    }
}

void func_800ECEEC(s32 arg0, unkStruct800ECD60_var1 *arg1, unkStruct800ECD60_var1 *arg2, s32 arg3, unkStruct800ECD60 *arg4) {
    unkStruct800ECD60_var1 *end;
    f32 sp28[3];
    f32 temp_f0;

    temp_f0 = arg4->unk44 / arg4->unk48;

    func_800EFE50(
        sp28,
        &arg4->unk2C,
        &arg4->unk38,
        temp_f0
    );

    end = (unkStruct800ECD60_var1 *)((arg3 * 0x10) + (u8 *)arg1);

    if (arg1 < end) {
        do {
            arg2->unk0 = (s16)((f32)arg1->unk0 + sp28[0]);
            arg2->unk2 = (s16)((f32)arg1->unk2 + sp28[1]);
            arg2->unk4 = (s16)((f32)arg1->unk4 + sp28[2]);

            arg1 = (unkStruct800ECD60_var1 *)((u8 *)arg1 + 0x10);
            arg2 = (unkStruct800ECD60_var1 *)((u8 *)arg2 + 0x10);
        } while (arg1 < end);
    }
}

void func_800ED064(s32 arg0, Vtx* src, Vtx* dst, s32 count, unkStruct800ECD60* arg4) {
    Vtx* end;
    s16 offset;

    offset = arg4->unk4 + (arg4->unk44 / arg4->unk48) * (arg4->unk8 - arg4->unk4);
    for (end = src + count; src < end; src++, dst++) {
        dst->v.ob[1] = src->v.ob[1] + offset;
    }
}

void func_800ED0D4(s32 arg0, Vtx* src, Vtx* dst, s32 count, unkStruct800ECD60* arg4) {
    Vtx* end;
    s16 offset;

    offset = arg4->unk4 + (arg4->unk44 / arg4->unk48) * (arg4->unk8 - arg4->unk4);
    for (end = src + count; src < end; src++, dst++) {
        dst->v.ob[2] = src->v.ob[2] + offset;
    }
}

void func_800ED144(s32 arg0, Vtx* src, Vtx* dst, s32 count, unkStruct800ECD60* arg4) {
    Vtx* end;
    f32 d[4];
    f32 t;

    t = arg4->unk98 / arg4->unk9C;
    d[0] = (arg4->unk88 - arg4->unk78) * t;
    d[1] = (arg4->unk8C - arg4->unk7C) * t;
    d[2] = (arg4->unk90 - arg4->unk80) * t;
    d[3] = (arg4->unk94 - arg4->unk84) * t;
    for (end = src + count; src < end; src++, dst++) {
        dst->v.cn[0] = d[0] + arg4->unk78;
        dst->v.cn[1] = d[1] + arg4->unk7C;
        dst->v.cn[2] = d[2] + arg4->unk80;
        dst->v.cn[3] = d[3] + arg4->unk84;
    }
}

void func_800ED424(s32 arg0, Vtx* src, Vtx* dst, s32 count, unkStruct800ECD60* arg4) {
    Vtx* end;
    f32 d[4];
    f32 t;

    t = arg4->unk98 / arg4->unk9C;
    d[0] = (((arg4->unk88 - arg4->unk78) * t) + arg4->unk78) / 255.0f;
    d[1] = (((arg4->unk8C - arg4->unk7C) * t) + arg4->unk7C) / 255.0f;
    d[2] = (((arg4->unk90 - arg4->unk80) * t) + arg4->unk80) / 255.0f;
    d[3] = (((arg4->unk94 - arg4->unk84) * t) + arg4->unk84) / 255.0f;
    for (end = src + count; src < end; src++, dst++) {
        dst->v.cn[0] = src->v.cn[0] * d[0];
        dst->v.cn[1] = src->v.cn[1] * d[1];
        dst->v.cn[2] = src->v.cn[2] * d[2];
        dst->v.cn[3] = src->v.cn[3] * d[3];
    }
}

void func_800ED79C(s32 arg0, Vtx* src, Vtx* dst, s32 count, unkStruct800ECD60* arg4) {
    Vtx* end;
    f32 t;
    s32 alpha;

    t = arg4->unk98 / arg4->unk9C;
    alpha = ((arg4->unk94 - arg4->unk84) * t) + arg4->unk84;
    for (end = src + count; src < end; src++, dst++) {
        dst->v.cn[3] = alpha;
    }
}

void func_800ED7F8(s32 arg0, Vtx* src, Vtx* dst, s32 count, unkStruct800ECD60* arg4) {
    f32 center[3];
    f32 vec[3];
    Vtx* end;
    f32 angle;

    angle = arg4->unk4 + (arg4->unk44 / arg4->unk48) * (arg4->unk8 - arg4->unk4);
    center[0] = (arg4->unk14[0] + arg4->unk1A[0]) * 0.5f;
    center[1] = (arg4->unk14[1] + arg4->unk1A[1]) * 0.5f;
    center[2] = 0.0f;
    for (end = src + count; src < end; src++, dst++) {
        ml_vec3f_assign_value(vec, src->v.ob[0] - center[0], src->v.ob[1] - center[1], 0.0f);
        func_800EF9A8(vec, vec, angle);
        dst->v.ob[0] = center[0] + vec[0];
        dst->v.ob[1] = center[1] + vec[1];
    }
}

void func_800ED964(unkStruct800ECD60* arg0) {
    if (arg0->unk48 == 0.0f) {
        arg0->unk48 = 0.00001f;
    }

    if (arg0->unkC != NULL) {
        arg0->unkC(arg0);
    }
}

void func_800ED9B4(unkStruct800ECD60* arg0, f32 arg1[3], f32 arg2[3], f32 arg3, s32 arg4) {
    arg0->unk2C = arg1[0];
    arg0->unk30 = arg1[1];
    arg0->unk34 = arg1[2];
    arg0->unk38 = arg2[0];
    arg0->unk3C = arg2[1];
    arg0->unk40 = arg2[2];
    arg0->unk29 = 1;
    arg0->unk4C = 0;
    arg0->unk48 = arg3;
    arg0->unk44 = 0.0f;
    arg0->unk4E = arg4;
    func_800ED964(arg0);
}

s32 func_800EDA24(unkStruct800ECD60* arg0) {
    return arg0->unk4C;
}

int func_800EDA2C(unkStruct800ECD60* arg0, f32 arg1[3]) {
    return (arg0->unk14[0] <= arg1[0]) && (arg1[0] < arg0->unk1A[0])
        && (arg0->unk14[2] <= arg1[2]) && (arg1[2] < arg0->unk1A[2]);
}

void func_800EDAF4(unkStruct800ECD60* arg0) {
    if (arg0->unk0 != 0) {
        func_800C2FDC(arg0->unk0);
    }
}

void func_800EDB20(unkStruct800ECD60* arg0, s32 arg1, GlIdMake* arg2, s32 arg3) {
    arg0->unk0 = 0;
    arg0->unkC = NULL;
    arg0->unk10 = NULL;
    arg0->unk29 = 0;
    arg0->unk28 = 0;
    arg0->unk4C = 0;
    arg0->unk4E = 0;
    arg0->unk70 = 0.0f;
    arg0->unk74 = 0.0f;
    arg0->unk9C = 0.0f;
    arg0->unk98 = 0.0f;
    arg0->unk44 = 0;
    arg0->unk48 = 0;
    _glidmake_entrypoint_2(arg2, arg3, arg0->unk14, arg0->unk1A);
}

void func_800EDBA0(unkStruct800ECD60* arg0, f32 arg1[3], f32 arg2[3], f32 arg3, s32 arg4) {
    arg0->unk2C = arg1[0];
    arg0->unk30 = arg1[1];
    arg0->unk34 = arg1[2];
    arg0->unk38 = arg2[0];
    arg0->unk3C = arg2[1];
    arg0->unk40 = arg2[2];
    arg0->unk29 = 2;
    arg0->unk4C = 0;
    arg0->unk48 = arg3;
    arg0->unk44 = 0.0f;
    arg0->unk4E = arg4;
    func_800ED964(arg0);
}

void func_800EDC10(unkStruct800ECD60* arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    arg0->unk29 = 3;
    arg0->unk4 = arg1;
    arg0->unk48 = arg3;
    arg0->unk44 = 0.0f;
    arg0->unk8 = arg2;
    arg0->unk4C = 0;
    arg0->unk4E = arg4;
    func_800ED964(arg0);
}

void func_800EDC64(unkStruct800ECD60* arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    arg0->unk29 = 7;
    arg0->unk4 = arg1;
    arg0->unk48 = arg3;
    arg0->unk44 = 0.0f;
    arg0->unk8 = arg2;
    arg0->unk4C = 0;
    arg0->unk4E = arg4;
    func_800ED964(arg0);
}

void func_800EDCB8(unkStruct800ECD60* arg0, f32 arg1) {
    func_800EDC10(arg0, arg1, arg1, 0.0f, 1);
}

void func_800EDCEC(unkStruct800ECD60* arg0, f32 arg1) {
    func_800EDC64(arg0, arg1, arg1, 0.0f, 1);
}

void func_800EDD20(unkStruct800ECD60* arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    func_800EE010(arg0);
    func_800EDC10(arg0, arg1, arg2, arg3, arg4);
}

void func_800EDD68(unkStruct800ECD60* arg0, f32 arg1[4], f32 arg2[4], f32 arg3) {
    arg0->unk50[0] = arg1[0];
    arg0->unk50[1] = arg1[1];
    arg0->unk50[2] = arg1[2];
    arg0->unk50[3] = arg1[3];
    arg0->unk60[0] = arg2[0];
    arg0->unk60[1] = arg2[1];
    arg0->unk60[2] = arg2[2];
    arg0->unk60[3] = arg2[3];
    arg0->unk70 = 0.0f;
    arg0->unk28 = 0;
    arg0->unk74 = (arg3 > 0.0f) ? arg3 : 0.001f;
}

void func_800EDDDC(unkStruct800ECD60* arg0, f32 arg1[4], f32 arg2[4], f32 arg3) {
    arg0->unk50[0] = arg1[0];
    arg0->unk50[1] = arg1[1];
    arg0->unk50[2] = arg1[2];
    arg0->unk50[3] = arg1[3];
    arg0->unk60[0] = arg2[0];
    arg0->unk60[1] = arg2[1];
    arg0->unk60[2] = arg2[2];
    arg0->unk60[3] = arg2[3];
    arg0->unk70 = 0.0f;
    arg0->unk28 = 0;
    arg0->unk74 = (arg3 > 0.0f) ? arg3 : 0.001f;
    arg0->unk29 = 6;
}

void func_800EDE54(unkStruct800EDE54_arg0* arg0, unkStruct800EDE54_arg1* arg1, unkStruct800EDE54_arg2* arg2, f32 arg3) {
    arg0->unk78 = arg1->unk0;
    arg0->unk7C = arg1->unk4;
    arg0->unk80 = arg1->unk8;
    arg0->unk84 = arg1->unkC;
    arg0->unk88 = arg2->unk0;
    arg0->unk8C = arg2->unk4;
    arg0->unk90 = arg2->unk8;
    arg0->unk94 = arg2->unkC;
    arg0->unk28 = 0;
    if (arg3 > 0.0f) {
        arg0->unk9C = arg3;
    } else {
        arg0->unk9C = 0.001000000047f;
    }
    arg0->unk98 = 0/*.0f*/;
}

void func_800EDF2C(unkStruct800EDF2C *arg0, s32 arg1, s32 arg2, f32 arg3)
{
    int new_var;
    new_var = 0;
    arg0->unk29 = 5;
    arg0->unk28 = new_var;
    arg0->unk84 = (f32) arg1;
    arg0->unk80 = 0.0f;
    arg0->unk7C = 0.0f;
    arg0->unk78 = 0.0f;
    arg0->unk94 = (f32) arg2;
    arg0->unk90 = 0.0f;
    arg0->unk8C = 0.0f;
    arg0->unk88 = 0.0f;
    if (arg3 > (0.0f * 0.0f))
    {
        arg0->unk9C = arg3;
    }
    else
    {
        arg0->unk9C = 0.001000000047f;
    }
    arg0->unk98 = 0.0f;
}


void func_800EDF98(unkStruct800EDF2C *arg0, s32 arg1) {
    func_800EDF2C(arg0, arg1, arg1, 0.0f);
}

void func_800EDFBC(unkStruct800ECD60* arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    arg0->unk29 = 4;
    arg0->unk4 = arg1;
    arg0->unk48 = arg3;
    arg0->unk44 = 0.0f;
    arg0->unk8 = arg2;
    arg0->unk4C = 0;
    arg0->unk4E = arg4;
    func_800ED964(arg0);
}

void func_800EE010(unkStruct800ECD60 *arg0) {
    func_800EE040(arg0, 0x3EC, 0.7f, 0.9f);
}

void func_800EE040(unkStruct800ECD60* arg0, s32 arg1, f32 arg2, f32 arg3) {
    u8 var_a2;
    var_a2 = arg0->unk0;
    if (var_a2 == 0) {
        var_a2 = (arg0->unk0 = func_800C2E04());
        if (!arg0) {
        }
    }
    arg0->unk20 = arg2;
    arg0->unk24 = arg3;
    func_800C301C(var_a2, arg1);
    func_800C330C(arg0->unk0, 3);
    func_800C31DC(arg0->unk0, (arg2 + arg3) * 0.5f);
    func_800C3058(arg0->unk0, 0x7D00);
    func_800C3BDC(arg0->unk0);
}


void func_800EE0F0(unkStruct800EE0F0* arg0, s32 arg1) {
    arg0->unkC = arg1;
}

void func_800EE0F8(unkStruct800EE0F8* arg0, s32 arg1) {
    arg0->unk10 = arg1;
}

void func_800EE100(unkStruct800EE100 *arg0, s32 arg1) {
    arg0->unk4C = arg1;
}

void func_800EE108(unkStruct800ECD60* arg0, s32 arg1, s32 arg2) {
    f32 dt;
    f32 progress;
    f32 volume;
    s32 rate;

    dt = time_getDelta();
    if (arg0->unk74 > 0.0f) {
        arg0->unk70 += dt;
        if (arg0->unk74 <= arg0->unk70) {
            arg0->unk70 = arg0->unk74;
            if (arg0->unk28 == 0) {
                arg0->unk28 = 2;
            }
        }
        _glid_entrypoint_0(arg1, arg2, func_800EC9F0, arg0);
        if (arg0->unk28 != 0) {
            arg0->unk28--;
            if (arg0->unk28 == 0) {
                arg0->unk74 = 0.0f;
            }
        }
    }

    if (arg0->unk9C > 0.0f) {
        arg0->unk98 += dt;
        if (arg0->unk9C <= arg0->unk98) {
            arg0->unk98 = arg0->unk9C;
            if (arg0->unk28 == 0) {
                arg0->unk28 = 2;
            }
        }

        switch (arg0->unk29) {
            case 5:
                _glid_entrypoint_0(arg1, arg2, func_800ED79C, arg0);
                break;
            case 6:
                _glid_entrypoint_0(arg1, arg2, func_800ED424, arg0);
                break;
            default:
                _glid_entrypoint_0(arg1, arg2, func_800ED144, arg0);
                break;
        }

        if (arg0->unk28 != 0) {
            arg0->unk28--;
            if (arg0->unk28 == 0) {
                arg0->unk9C = 0.0f;
            }
        }
    }
    if ((arg0->unk29 == 0) || (arg0->unk29 == 5)) {
        return;
    }
    arg0->unk44 += dt;
    if (arg0->unk48 < arg0->unk44) {
        arg0->unk44 = arg0->unk48;
    }

    if (arg0->unk0 != 0) {
        progress = arg0->unk44 / arg0->unk48;
        volume = func_800C395C(arg0->unk0);
        rate = func_800C3920(arg0->unk0);

        volume += rand2_fBounded(-1.0f, 1.0f) * dt;
        volume = MAX(arg0->unk20, volume);
        volume = MIN(arg0->unk24, volume);

        rate += rand2_iBounded(-0xF, 0xF);
        rate = MIN(0x7FFF, rate);
        rate = MAX(31000, rate);
        if (0.85f <= progress) {
            rate = (1.0f - ((progress - 0.85f) / (1.0f - 0.85f))) * rate;
        }
        func_800C31DC(arg0->unk0, volume);
        func_800C3058(arg0->unk0, rate);
    }
    switch (arg0->unk29) {
        case 1:
            _glid_entrypoint_0(arg1, arg2, func_800ECD60, arg0);
            break;
        case 2:
            _glid_entrypoint_0(arg1, arg2, func_800ECEEC, arg0);
            break;
        case 3:
            _glid_entrypoint_0(arg1, arg2, func_800ED064, arg0);
            break;
        case 4:
            _glid_entrypoint_0(arg1, arg2, func_800ED7F8, arg0);
            break;
        case 7:
            _glid_entrypoint_0(arg1, arg2, func_800ED0D4, arg0);
            break;
    }
    if (arg0->unk48 <= arg0->unk44) {
        arg0->unk29 = 0;
        arg0->unk4C = arg0->unk4E;
        if (arg0->unk10 != NULL) {
            arg0->unk10(arg0);
        }
        if (arg0->unk0 != 0) {
            func_800C2FDC(arg0->unk0);
            arg0->unk0 = 0;
        }
    }
}
