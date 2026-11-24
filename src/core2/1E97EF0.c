#include "core2/1E97EF0.h"

extern MapSectsState D_801285B0;
extern s32 D_80128728;
extern s32 D_8012872C;
extern s32 D_80128760;

typedef struct {
    s32 collision, unk_4, unk_8, model;
    s32 vertex_sets[2];
    s32 unk_18, unk_1C, unk_20, unk_24;
    u8 unk_28, vertex_idx, collision_on, visible;
} MapRecord;
typedef struct {
    MapRecord record[2];
    u8 pad_58[0x1F];
    u8 sections_on;
    u8 pad_78[13];
    u8 env_r, env_g, env_b;
    u8 pad_88[0x128];
    s32 hit_model;
} MapState;
typedef struct {
    u8 pad_0[4];
    void *unk_4;
    void *unk_8;
    u8 pad_C[0xc];
    void *unk_18;
    void *unk_1C;
    u8 pad_20[0x10];
    void *unk_30;
    void *unk_34;
    u8 pad_38[0xc];
    void *unk_44;
    void *unk_48;
    u8 pad_4C[0x1c];
    void *unk_68;
    u8 pad_6C[0xb];
    u8 unk_77;
    u8 pad_78[0x100];
    void *unk_178;
    void *unk_17C;
    void *unk_180;
} D_801285B0_unk;
// TU-NOTE: D_801285B0 is reached through several views (MapState, flat byte/word
// arrays, D_801285B0_unk) so IDO emits the original addressing.
typedef union {
    MapState MapState;
    D_801285B0_unk D_801285B0_unk;
    s32 raw;
    struct {
        struct {
            s32 words[11];
        } rec[3];
        s8 unk_84;
    } BF8E4;
    s8 b[1];
    u8 u[1];
} Union_D_801285B0;

s32 _glid_entrypoint_5_raw();
s32 _glid_entrypoint_6_raw();
s32 _vpmodule_entrypoint_3_raw();
void func_800BF774_noarg();
s32 func_800DE448_raw();
void func_800DF428_raw(float param_0);
s32 func_800DF440_raw();
s32 func_800DF4B0_raw();
s32 func_800DF5D8_raw();
s32 func_800DF738_raw();
s32 func_800DF7DC_raw();
s32 func_800DF7E8_raw();
s32 func_800DF818_raw();
s32 func_800DF830_raw();
s32 func_800DF83C_raw();

f32 func_800BE600(f32 arg0[3], u32 arg1) {
    s32 phi_s2;
    f32 sp70[3];
    f32 sp64[3];
    f32 sp58[3];
    s32 temp_s1;
    s32 phi_s1;

    sp64[0] = arg0[0];
    sp64[1] = arg0[1];
    sp64[2] = arg0[2];
    sp64[1] += 200.0f;

    sp58[0] = arg0[0];
    sp58[1] = arg0[1];
    sp58[2] = arg0[2];
    sp58[1] -= 2000.0f;
    if (func_800BEF00(sp64, sp58, sp70, arg1)) {
        return sp58[1];
    }
    phi_s2 = 150;
    phi_s1 = 1000;
    do {
        sp64[0] = arg0[0];
        sp64[1] = arg0[1];
        sp64[2] = arg0[2];
        sp64[0] += rand_fBounded(-1.0f, 1.0f);
        sp64[1] += (f32)phi_s2;
        sp64[2] += rand_fBounded(-1.0f, 1.0f);
        sp58[0] = arg0[0];
        sp58[1] = arg0[1];
        sp58[2] = arg0[2];
        sp58[0] += rand_fBounded(-1.0f, 1.0f);
        sp58[1] -= (f32)phi_s1;
        sp58[2] += rand_fBounded(-1.0f, 1.0f);
        if (func_800BEF00(&sp64, &sp58, &sp70, arg1)) {
            return sp58[1];
        }
        phi_s1 += 2000;
        phi_s2 += 300;
    } while (phi_s1 != 51000);
    return 0.0f;
}

// Group: map model state and rendering (layer draw, getters, flags, bounds, hooks, defrag).
// Draws one map layer (0 opaque, 1 translucent) and flips its vertex set.
void func_800BE7F8(GraphicsBuffers* actor, s32 layer)
{
    s32 layer_id;
    s32 hook;
    s32 unk_0;
    s32 base;
    MapRecord *rec;

    rec = &(*(Union_D_801285B0 *)&D_801285B0).MapState.record[layer];
    if ((rec->model != 0) && (rec->visible != 0)) {
        func_800BF774_noarg();
        func_800DF738_raw((*(s32 *)&D_80128728));
        if (rec == &(*(Union_D_801285B0 *)&D_801285B0).MapState.record[0]) {
            func_800DF83C_raw((*(s32 *)&D_8012872C));
        }
        if (rec != &(*(Union_D_801285B0 *)&D_801285B0).MapState.record[0]) {
            layer_id = 2;
        } else {
            layer_id = 1;
        }
        func_800DF830_raw(layer_id);
        unk_0 = rec->unk_28;
        if (unk_0 != 0) {
            func_800DF7E8_raw(unk_0);
        }
        // Matching: base goes through an s32 cast.
        base = (s32) (MapState *) &(*(Union_D_801285B0 *)&D_801285B0).raw;
        func_800DF5D8_raw(*(u8 *) (base + 0x85), *(u8 *) (base + 0x86), *(u8 *) (base + 0x87),
                      0xFF);
        func_800DF7DC_raw(rec->unk_24);
        func_800DF818_raw(rec->vertex_sets[rec->vertex_idx]);
        func_800DF428_raw(29999.0f);
        func_800DF440_raw(0);
        func_800DF4B0_raw(1);
        func_800DE448_raw(0, 0, 0x3F800000, 0, rec->model);
        hook = rec->unk_1C;
        if (hook != 0) {
            _vpmodule_entrypoint_3_raw(hook, rec->unk_18,
                                   rec->vertex_sets[rec->vertex_idx]);
        }
        if ((rec->vertex_sets[1] != 0) && (func_800EA340() != 0)) {
            if (rec->unk_4 != 0) {
                _glid_entrypoint_6_raw(rec->unk_4, rec->vertex_sets[rec->vertex_idx]);
            }
            rec->vertex_idx ^= 1;
            if (rec->unk_4 != 0) {
                _glid_entrypoint_5_raw(rec->unk_4, rec->vertex_sets[rec->vertex_idx]);
            }
        }
    }
}

void func_800BE9B0(void)
{
    if (D_801285B0.unk77) {
        _gcmapsects_entrypoint_17(&D_801285B0);
    }
}

void func_800BE9E4(GraphicsBuffers* gfx)
{
    func_800BE7F8(gfx, 0);
    if (D_801285B0.unk77) {
        _gcmapsects_entrypoint_18(&D_801285B0, gfx);
    }
}

void func_800BEA24(GraphicsBuffers* gfx)
{
    func_800BE7F8(gfx, 1);
    if (D_801285B0.unk77) {
        _gcmapsects_entrypoint_19(&D_801285B0, gfx);
    }
}

void func_800BEA64(f32 arg0[3])
{
    func_800BE600(arg0, 0x20020);
}

s32 func_800BEA88(s32 idx)
{
    return D_801285B0.unk0[idx].unk4;
}

s32 func_800BEAAC(f32 arg0[3], f32* arg1)
{
    if (D_801285B0.unk77) {
        return _gcmapsects_entrypoint_6(&D_801285B0, arg0, arg1);
    }
    return 0;
}

void func_800BEAF4(void)
{
    if (D_801285B0.unk77) {
        _gcmapsects_entrypoint_8(&D_801285B0);
    }
}

void* func_800BEB28(s32 idx)
{
    return D_801285B0.unk0[idx].unkC;
}

s32 func_800BEB4C()
{
    return D_80128760;
}

void func_800BEB58(void* arg0)
{
    D_801285B0.unk1B0 = arg0;
}

void* func_800BEB64(s32 idx)
{
    return D_801285B0.unk0[idx].unk10[D_801285B0.unk0[idx].unk29];
}

s32 func_800BEB98(s32 idx)
{
    return (D_801285B0.unk0[idx].unk10[1] != NULL) ? 2 : 1;
}

void* func_800BEBD4(s32 idx)
{
    return func_800B27A0(D_801285B0.unk0[idx].unkC);
}

s32 func_800BEC10()
{
    return D_80128728;
}

s32 func_800BEC1C()
{
    return D_8012872C;
}

s32 func_800BEC28(s32 idx)
{
    return D_801285B0.unk0[idx].unk20;
}

void func_800BEC4C(s32 min[3], s32 max[3], s32 ratio)
{
    s32 i;

    func_800BECE0(min, max);
    func_800E37E8(min, max, ratio);
    for (i = 0; i < 3; i++) {
        min[i] += D_801285B0.unk5E[i];
        max[i] += D_801285B0.unk61[i];
    }
}

f32 func_800BECCC(void)
{
    return D_801285B0.unk180[1];
}

void func_800BECE0(s32 min[3], s32 max[3])
{
    ml_vec3i_copy(min, D_801285B0.unk180);
    ml_vec3i_copy(max, D_801285B0.unk18C);
}

void func_800BED18(s32 arg0[3], s32 arg1[3])
{
    ml_vec3i_copy(arg0, D_801285B0.unk198);
    ml_vec3i_copy(arg1, D_801285B0.unk1A4);
}

void func_800BED50(f32 arg0[3])
{
    func_800BE600(arg0,0x1F00);
}

s32 func_800BED70(f32* arg0, f32* arg1, void* arg2, s32 arg3, f32 arg4)
{
    f32 vec[3];
    s32 hit;

    if (D_801285B0.unk0[0].unk2A) {
        ml_vec3f_clear(vec);
        hit = func_800AD2C8(D_801285B0.unk0[0].unk0, D_801285B0.unk0[0].unk10[D_801285B0.unk0[0].unk29], arg0, arg1, vec, arg2, arg3, arg4);
        if (hit) {
            return hit;
        }
    }
    if (D_801285B0.unk77) {
        return _gcmapsects_entrypoint_20(&D_801285B0, arg0, arg1, arg2, arg3, arg4);
    }
    return 0;
}

s32 func_800BEE40(f32* arg0, f32* arg1, f32* arg2, f32 arg3)
{
    s32 pad;
    f32 vec[3];

    if (D_801285B0.unk0[0].unk2A) {
        ml_vec3f_clear(vec);
        if (func_800AD894(D_801285B0.unk0[0].unk0, D_801285B0.unk0[0].unk10[D_801285B0.unk0[0].unk29], arg0, arg1, arg2, vec, arg3)) {
            return TRUE;
        }
    }
    if (D_801285B0.unk77) {
        return _gcmapsects_entrypoint_21(&D_801285B0, arg0, arg1, arg2, arg3);
    }
    return FALSE;
}

s32 func_800BEF00(f32 arg0[3], f32 arg1[3], f32 arg2[3], s32 arg3)
{
    s32 hit;
    s32 hit2;

    hit = 0;
    D_801285B0.unk1B0 = NULL;
    if (D_801285B0.unk0[1].unk2A) {
        if ((arg3 & 0x1F00) != 0x1F00) {
            if (D_801285B0.unk77) {
                hit = _gcmapsects_entrypoint_22(&D_801285B0, arg0, arg1, arg2, arg3);
            }
            if (!hit && D_801285B0.unk0[0].unk2A) {
                hit = func_800AB0BC(D_801285B0.unk0[0].unk0, D_801285B0.unk0[0].unk10[D_801285B0.unk0[0].unk29], arg0, arg1, arg2, arg3);
            }
        }
        hit2 = func_800AB0BC(D_801285B0.unk0[1].unk0, D_801285B0.unk0[1].unk10[D_801285B0.unk0[1].unk29], arg0, arg1, arg2, arg3);
        if (hit2) {
            D_801285B0.unk1B0 = D_801285B0.unk0[1].unkC;
            return hit2;
        }
        if (D_801285B0.unk77) {
            hit2 = _gcmapsects_entrypoint_22(&D_801285B0, arg0, arg1, arg2, arg3);
            if (hit2) {
                return hit2;
            }
        }
        if (hit) {
            D_801285B0.unk1B0 = D_801285B0.unk0[0].unkC;
        }
        return hit;
    }
    if (D_801285B0.unk77) {
        hit = _gcmapsects_entrypoint_22(&D_801285B0, arg0, arg1, arg2, arg3);
    }
    if (!hit && D_801285B0.unk0[0].unk2A) {
        hit = func_800AB0BC(D_801285B0.unk0[0].unk0, D_801285B0.unk0[0].unk10[D_801285B0.unk0[0].unk29], arg0, arg1, arg2, arg3);
    }
    if (hit) {
        D_801285B0.unk1B0 = D_801285B0.unk0[0].unkC;
        return hit;
    }
    return 0;
}

s32 func_800BF0E0(f32* arg0, f32* arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    s32 hit;
    s32 hit2;

    hit = 0;
    D_801285B0.unk1B0 = NULL;
    if (D_801285B0.unk77) {
        hit = _gcmapsects_entrypoint_23(&D_801285B0, arg0, arg1, arg2, arg3, arg4, arg5);
    }
    if (!hit && D_801285B0.unk0[0].unk2A) {
        hit = func_800AC638(D_801285B0.unk0[0].unk0, D_801285B0.unk0[0].unk10[D_801285B0.unk0[0].unk29], arg0, arg1, arg2, arg3, arg4, arg5);
    }
    if (hit) {
        D_801285B0.unk1B0 = D_801285B0.unk0[0].unkC;
    }
    if (!D_801285B0.unk0[1].unk2A) {
        return hit;
    }
    hit2 = func_800AC638(D_801285B0.unk0[1].unk0, D_801285B0.unk0[1].unk10[D_801285B0.unk0[1].unk29], arg0, arg1, arg2, arg3, arg4, arg5);
    if (hit2) {
        D_801285B0.unk1B0 = D_801285B0.unk0[1].unkC;
        return hit2;
    }
    return hit;
}

s32 func_800BF228(f32* arg0, f32 arg1, f32* arg2, s32 arg3)
{
    s32 hit;
    s32 hit2;

    hit = 0;
    D_801285B0.unk1B0 = NULL;
    if (D_801285B0.unk77) {
        hit = _gcmapsects_entrypoint_26(&D_801285B0, arg0, arg1, arg2, arg3);
    }
    if (!hit && D_801285B0.unk0[0].unk2A) {
        hit = func_800AC978(D_801285B0.unk0[0].unk0, D_801285B0.unk0[0].unk10[D_801285B0.unk0[0].unk29], arg0, arg1, arg2, arg3);
    }
    if (hit) {
        D_801285B0.unk1B0 = D_801285B0.unk0[0].unkC;
    }
    if (!D_801285B0.unk0[1].unk2A) {
        return hit;
    }
    hit2 = func_800AC978(D_801285B0.unk0[1].unk0, D_801285B0.unk0[1].unk10[D_801285B0.unk0[1].unk29], arg0, arg1, arg2, arg3);
    if (hit2) {
        D_801285B0.unk1B0 = D_801285B0.unk0[1].unkC;
        return hit2;
    }
    return hit;
}

s32 func_800BF340(f32 arg0[3], f32 arg1[3], f32 arg2[3], s32 arg3, f32 arg4)
{
    f32 diff[3];
    f32 to[3];
    s32 hit;

    ml_vec3f_copy(to, arg1);
    ml_getdiff_vec3f(diff, to, arg0);
    ml_vec3f_set_length(diff, arg4);
    ml_vec3f_add(to, diff);
    hit = func_800BEF00(arg0, to, arg2, arg3);
    if (hit == 0) {
        return 0;
    }
    ml_vec3f_subtract(to, diff);
    ml_vec3f_copy(arg1, to);
    return hit;
}

int func_800BF3E4(void)
{
    return (D_801285B0.unk5A != 0 || D_801285B0.unk77 != 0) && D_801285B0.unk5C != 0;
}

void func_800BF420()
{
    _gcmapDll_entrypoint_4(&D_801285B0);
}

void func_800BF444(void)
{
    _gcmapDll_entrypoint_3(&D_801285B0);
    func_800C6A28(func_800BEF00, func_800BF0E0, func_800BF228, func_800BEB4C);
}

void func_800BF48C(s32 arg0, s32 arg1, s32 arg2)
{
    D_801285B0.unk85 = arg0;
    D_801285B0.unk86 = arg1;
    D_801285B0.unk87 = arg2;
}

void func_800BF4A4(s32 idx, s32 arg1)
{
    MapSectsModel* model;

    model = &D_801285B0.unk0[idx];
    if (model->unk0 != NULL) {
        model->unk2A = arg1;
    }
}

void func_800BF4DC(s32 idx, s32 arg1)
{
    if (arg1 != D_801285B0.unk0[idx].unk2B && D_801285B0.unk0[idx].unk4 != 0) {
        _idworldmake_entrypoint_5(D_801285B0.unk0[idx].unk4, arg1);
    }
    D_801285B0.unk0[idx].unk2B = arg1;
}

void func_800BF544(s32 idx, s32 arg1, s32 mask)
{
    if (D_801285B0.unk0[idx].unk4 != 0) {
        _idworldmake_entrypoint_6(D_801285B0.unk0[idx].unk4, arg1, mask);
    }
}

void func_800BF58C(void)
{
    if (D_801285B0.unk178 != NULL) {
        D_801285B0.unk178 = func_800DC060(D_801285B0.unk178);
    }
    if (D_801285B0.unk17C != NULL) {
        D_801285B0.unk17C = defrag(D_801285B0.unk17C);
    }
    if (D_801285B0.unk0[0].unk4 != 0) {
        D_801285B0.unk0[0].unk4 = func_800EE5D8(D_801285B0.unk0[0].unk4);
    }
    if (D_801285B0.unk0[1].unk4 != 0) {
        D_801285B0.unk0[1].unk4 = func_800EE5D8(D_801285B0.unk0[1].unk4);
    }
    if (D_801285B0.unk0[0].unk1C != NULL) {
        D_801285B0.unk0[0].unk1C = func_800F9F90(D_801285B0.unk0[0].unk1C, D_801285B0.unk0[0].unk18);
    }
    if (D_801285B0.unk0[1].unk1C != NULL) {
        D_801285B0.unk0[1].unk1C = func_800F9F90(D_801285B0.unk0[1].unk1C, D_801285B0.unk0[1].unk18);
    }
    if (D_801285B0.unk0[0].unk8 != NULL) {
        D_801285B0.unk0[0].unk8 = defrag(D_801285B0.unk0[0].unk8);
    }
    if (D_801285B0.unk0[1].unk8 != NULL) {
        D_801285B0.unk0[1].unk8 = defrag(D_801285B0.unk0[1].unk8);
    }
    if (D_801285B0.unk77) {
        D_801285B0.unk68 = defrag(D_801285B0.unk68);
    }
}

void func_800BF68C(void)
{
    _gcmapDll_entrypoint_1(&D_801285B0);
    D_801285B0.unk84 = -1;
}

s32 func_800BF6B8(void)
{
    if (D_801285B0.unk77) {
        if (_gcmapsects_entrypoint_24(&D_801285B0)) {
            return 2;
        }
        return 1;
    }
    return 0;
}

void* func_800BF704(void)
{
    return &D_801285B0;
}

void func_800BF710(void)
{
    if (D_801285B0.unk77) {
        _gcmapsects_entrypoint_9(&D_801285B0);
    }
}

void func_800BF744(s32 arg0, s32 arg1)
{
    D_801285B0.unk88[arg0] = arg1;
    if (D_801285B0.unk88[0] < arg0) {
        D_801285B0.unk88[0] = arg0;
    }
}

void func_800BF774(void)
{
    s32 i;

    for (i = 1; i <= D_801285B0.unk88[0]; i++) {
        func_800DF744(i, D_801285B0.unk88[i]);
    }
}

void func_800BF7E0(void)
{
    if (D_801285B0.unk0[0].unk8 != NULL) {
        _rtlight_entrypoint_2(D_801285B0.unk0[0].unk8, func_800BEB64(0), func_800BEBD4(0), func_800BEB98(0));
    }
    if (D_801285B0.unk0[1].unk8 != NULL) {
        _rtlight_entrypoint_2(D_801285B0.unk0[1].unk8, func_800BEB64(1), func_800BEBD4(1), func_800BEB98(1));
    }
    if (D_801285B0.unk0[0].unk1C != NULL) {
        _vpmodule_entrypoint_2(D_801285B0.unk0[0].unk1C, D_801285B0.unk0[0].unk18);
    }
    if (D_801285B0.unk0[1].unk1C != NULL) {
        _vpmodule_entrypoint_2(D_801285B0.unk0[1].unk1C, D_801285B0.unk0[1].unk18);
    }
}

s32 func_800BF8B0(void)
{
    return D_801285B0.unk77;
}

void func_800BF8BC(s32 map)
{
    _gcmapDll_entrypoint_6(&D_801285B0, map);
}

s32 func_800BF8E4(void)
{
    s32 i;

    if (D_801285B0.unk84 == -1) {
        D_801285B0.unk84 = 0;
        for (i = 0; i < 2; i++) {
            if (D_801285B0.unk0[i].unk8 != NULL) {
                D_801285B0.unk84 = 1;
            }
            if (D_801285B0.unk0[i].unk1C != NULL && _dbvpl_entrypoint_0(D_801285B0.unk0[i].unk18, 0) != NULL) {
                D_801285B0.unk84 = 2;
            }
        }
    }
    return D_801285B0.unk84;
}

void func_800BF99C(s32 idx, s32 arg1, s32 arg2)
{
    if (D_801285B0.unk0[idx].unk1C != NULL) {
        _vpmodule_entrypoint_4(D_801285B0.unk0[idx].unk1C, D_801285B0.unk0[idx].unk18, arg1, arg2);
    }
    if (D_801285B0.unk0[idx].unk4 != 0) {
        _idworldmake_entrypoint_7(D_801285B0.unk0[idx].unk4, arg1, arg2);
    }
}

s32 func_800BFA1C(f32 pos[3])
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (pos[i] < D_801285B0.unk180[i] - 100) {
            return FALSE;
        }
        if (D_801285B0.unk18C[i] + 100 < pos[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

s32 func_800BFAA4(void)
{
    return ((MapSectsState*)func_800BF704())->unk77;
}
