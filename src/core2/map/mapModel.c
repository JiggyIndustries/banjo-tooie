#include "core2/map/mapModel.h"

// D_801285B0
static MapSects mapModel;


#ifdef AVOID_UB
#define func_800DF7E8_raw modelRender_setAnimatedTexturesCacheId
#else
// modelRender_setAnimatedTexturesCacheId taking and returning words.
s32 func_800DF7E8_raw(s32);
#endif

// func_800BE600
f32 mapModel_getFloorYWithFilter(f32 arg0[3], u32 arg1) {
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
    if (mapModel_intersectLine(sp64, sp58, sp70, arg1)) {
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
        if (mapModel_intersectLine(sp64, sp58, sp70, arg1)) {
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
    VpModule *hook;
    MapSectsModel *rec;

    rec = &mapModel.unk0[layer];
    if ((rec->unkC != 0) && (rec->unk2B != 0)) {
        func_800BF774();
        modelRender_setRefPoints(mapModel.unk178);
        if (layer == 0) {
            func_800DF83C(mapModel.unk17C);
        }
        modelRender_setDepthMode(layer ? 2 : 1);
        if (rec->unk28 != 0) {
            func_800DF7E8_raw(rec->unk28);
        }
        modelRender_setEnvColor(mapModel.unk85, mapModel.unk86, mapModel.unk87, 0xFF);
        modelRender_setTextureList(rec->unk24);
        modelRender_setVertexList(rec->unk10[rec->unk29]);
        func_800DF428(29999.0f);
        func_800DF440(0);
        func_800DF4B0(1);
        func_800DE448(0, 0, 1.0f, 0, rec->unkC);
        hook = rec->unk1C;
        if (hook != NULL) {
            _vpmodule_entrypoint_3(hook, rec->unk18,
                                   rec->unk10[rec->unk29]);
        }
        if ((rec->unk10[1] != 0) && (func_800EA340() != 0)) {
            if (rec->unk4 != NULL) {
                _glid_entrypoint_6(rec->unk4, rec->unk10[rec->unk29]);
            }
            rec->unk29 ^= 1;
            if (rec->unk4 != NULL) {
                _glid_entrypoint_5(rec->unk4, rec->unk10[rec->unk29]);
            }
        }
    }
}

void func_800BE9B0(void)
{
    if (mapModel.unk77) {
        _gcmapsects_entrypoint_17(&mapModel);
    }
}

// func_800BE9E4
void mapModel_opa_draw(GraphicsBuffers* gfx)
{
    func_800BE7F8(gfx, 0);
    if (mapModel.unk77) {
        _gcmapsects_entrypoint_18(&mapModel, gfx);
    }
}

// func_800BEA24
void mapModel_xlu_draw(GraphicsBuffers* gfx)
{
    func_800BE7F8(gfx, 1);
    if (mapModel.unk77) {
        _gcmapsects_entrypoint_19(&mapModel, gfx);
    }
}

void func_800BEA64(f32 arg0[3])
{
    mapModel_getFloorYWithFilter(arg0, 0x20020);
}

GlIdMake *func_800BEA88(s32 idx)
{
    return mapModel.unk0[idx].unk4;
}

s32 func_800BEAAC(f32 arg0[3], f32* arg1)
{
    if (mapModel.unk77) {
        return _gcmapsects_entrypoint_6(&mapModel, arg0, arg1);
    }
    return 0;
}

void func_800BEAF4(void)
{
    if (mapModel.unk77) {
        _gcmapsects_entrypoint_8(&mapModel);
    }
}

// func_800BEB28
ModelBin *mapModel_getModelBin(s32 idx)
{
    return mapModel.unk0[idx].unkC;
}

// func_800BEB4C
ModelBin *mapModel_getLastHitModel(void)
{
    return mapModel.unk1B0;
}

void func_800BEB58(ModelBin *arg0)
{
    mapModel.unk1B0 = arg0;
}

VertexList *func_800BEB64(s32 idx)
{
    return mapModel.unk0[idx].unk10[mapModel.unk0[idx].unk29];
}

s32 func_800BEB98(s32 idx)
{
    return (mapModel.unk0[idx].unk10[1] != NULL) ? 2 : 1;
}

void* func_800BEBD4(s32 idx)
{
    return func_800B27A0(mapModel.unk0[idx].unkC);
}

UNKfunc_800DBEB0_ARG0 *func_800BEC10(void)
{
    return mapModel.unk178;
}

u8 *func_800BEC1C(void)
{
    return mapModel.unk17C;
}

DbZone *func_800BEC28(s32 idx)
{
    return mapModel.unk0[idx].unk20;
}

// func_800BEC4C
void mapModel_getCubeBounds(s32 min[3], s32 max[3], s32 ratio)
{
    s32 i;

    func_800BECE0(min, max);
    coords_scale(min, max, ratio);
    for (i = 0; i < 3; i++) {
        min[i] += mapModel.unk58.unk6[i];
        max[i] += mapModel.unk58.unk9[i];
    }
}

// func_800BECCC
f32 mapModel_getMinY(void)
{
    return mapModel.unk180[1];
}

// mapModel_getBounds or mapModel_getOpaBounds?
void func_800BECE0(s32 min[3], s32 max[3])
{
    ml_vec3i_copy(min, mapModel.unk180);
    ml_vec3i_copy(max, mapModel.unk18C);
}

// mapModel_getBounds?
void func_800BED18(s32 arg0[3], s32 arg1[3])
{
    ml_vec3i_copy(arg0, mapModel.unk198);
    ml_vec3i_copy(arg1, mapModel.unk1A4);
}

// func_800BED50
f32 mapModel_getWaterSurfaceY(f32 arg0[3])
{
    return mapModel_getFloorYWithFilter(arg0,0x1F00);
}

s32 func_800BED70(f32* arg0, f32* arg1, void* arg2, s32 arg3, f32 arg4)
{
    f32 vec[3];
    s32 hit;

    if (mapModel.unk0[0].unk2A) {
        ml_vec3f_clear(vec);
        hit = func_800AD2C8(mapModel.unk0[0].unk0, mapModel.unk0[0].unk10[mapModel.unk0[0].unk29], arg0, arg1, vec, arg2, arg3, arg4);
        if (hit) {
            return hit;
        }
    }
    if (mapModel.unk77) {
        return _gcmapsects_entrypoint_20(&mapModel, arg0, arg1, arg2, arg3, arg4);
    }
    return 0;
}

s32 func_800BEE40(f32* arg0, f32* arg1, f32* arg2, f32 arg3)
{
    s32 pad;
    f32 vec[3];

    if (mapModel.unk0[0].unk2A) {
        ml_vec3f_clear(vec);
        if (func_800AD894(mapModel.unk0[0].unk0, mapModel.unk0[0].unk10[mapModel.unk0[0].unk29], arg0, arg1, arg2, vec, arg3)) {
            return TRUE;
        }
    }
    if (mapModel.unk77) {
        return _gcmapsects_entrypoint_21(&mapModel, arg0, arg1, arg2, arg3);
    }
    return FALSE;
}

// func_800BEF00
CollisionTri *mapModel_intersectLine(f32 arg0[3], f32 arg1[3], f32 arg2[3], s32 arg3)
{
    CollisionTri *hit;
    CollisionTri *hit2;

    hit = NULL;
    mapModel.unk1B0 = NULL;
    if (mapModel.unk0[1].unk2A) {
        if ((arg3 & 0x1F00) != 0x1F00) {
            if (mapModel.unk77) {
                hit = _gcmapsects_entrypoint_22(&mapModel, arg0, arg1, arg2, arg3);
            }
            if (!hit && mapModel.unk0[0].unk2A) {
                hit = func_800AB0BC(mapModel.unk0[0].unk0, mapModel.unk0[0].unk10[mapModel.unk0[0].unk29], arg0, arg1, arg2, arg3);
            }
        }
        hit2 = func_800AB0BC(mapModel.unk0[1].unk0, mapModel.unk0[1].unk10[mapModel.unk0[1].unk29], arg0, arg1, arg2, arg3);
        if (hit2) {
            mapModel.unk1B0 = mapModel.unk0[1].unkC;
            return hit2;
        }
        if (mapModel.unk77) {
            hit2 = _gcmapsects_entrypoint_22(&mapModel, arg0, arg1, arg2, arg3);
            if (hit2) {
                return hit2;
            }
        }
        if (hit) {
            mapModel.unk1B0 = mapModel.unk0[0].unkC;
        }
        return hit;
    }
    if (mapModel.unk77) {
        hit = _gcmapsects_entrypoint_22(&mapModel, arg0, arg1, arg2, arg3);
    }
    if (!hit && mapModel.unk0[0].unk2A) {
        hit = func_800AB0BC(mapModel.unk0[0].unk0, mapModel.unk0[0].unk10[mapModel.unk0[0].unk29], arg0, arg1, arg2, arg3);
    }
    if (hit) {
        mapModel.unk1B0 = mapModel.unk0[0].unkC;
        return hit;
    }
    return 0;
}

// func_800BF0E0
CollisionTri *mapModel_intersectMovingSphere(f32* arg0, f32* arg1, f32 arg2, f32 *arg3, s32 arg4, s32 arg5)
{
    CollisionTri *hit;
    CollisionTri *hit2;

    hit = NULL;
    mapModel.unk1B0 = NULL;
    if (mapModel.unk77) {
        hit = _gcmapsects_entrypoint_23(&mapModel, arg0, arg1, arg2, arg3, arg4, arg5);
    }
    if (!hit && mapModel.unk0[0].unk2A) {
        hit = func_800AC638(mapModel.unk0[0].unk0, mapModel.unk0[0].unk10[mapModel.unk0[0].unk29], arg0, arg1, arg2, arg3, arg4, arg5);
    }
    if (hit) {
        mapModel.unk1B0 = mapModel.unk0[0].unkC;
    }
    if (!mapModel.unk0[1].unk2A) {
        return hit;
    }
    hit2 = func_800AC638(mapModel.unk0[1].unk0, mapModel.unk0[1].unk10[mapModel.unk0[1].unk29], arg0, arg1, arg2, arg3, arg4, arg5);
    if (hit2) {
        mapModel.unk1B0 = mapModel.unk0[1].unkC;
        return hit2;
    }
    return hit;
}

// func_800BF228
CollisionTri *mapModel_intersectSphere(f32* arg0, f32 arg1, f32* arg2, s32 arg3)
{
    CollisionTri *hit;
    CollisionTri *hit2;

    hit = NULL;
    mapModel.unk1B0 = NULL;
    if (mapModel.unk77) {
        hit = _gcmapsects_entrypoint_26(&mapModel, arg0, arg1, arg2, arg3);
    }
    if (!hit && mapModel.unk0[0].unk2A) {
        hit = func_800AC978(mapModel.unk0[0].unk0, mapModel.unk0[0].unk10[mapModel.unk0[0].unk29], arg0, arg1, arg2, arg3);
    }
    if (hit) {
        mapModel.unk1B0 = mapModel.unk0[0].unkC;
    }
    if (!mapModel.unk0[1].unk2A) {
        return hit;
    }
    hit2 = func_800AC978(mapModel.unk0[1].unk0, mapModel.unk0[1].unk10[mapModel.unk0[1].unk29], arg0, arg1, arg2, arg3);
    if (hit2) {
        mapModel.unk1B0 = mapModel.unk0[1].unkC;
        return hit2;
    }
    return hit;
}

CollisionTri *func_800BF340(f32 arg0[3], f32 arg1[3], f32 arg2[3], s32 arg3, f32 arg4)
{
    f32 diff[3];
    f32 to[3];
    CollisionTri *hit;

    ml_vec3f_copy(to, arg1);
    ml_getdiff_vec3f(diff, to, arg0);
    ml_vec3f_set_length(diff, arg4);
    ml_vec3f_add(to, diff);
    hit = mapModel_intersectLine(arg0, to, arg2, arg3);
    if (hit == NULL) {
        return NULL;
    }
    ml_vec3f_subtract(to, diff);
    ml_vec3f_copy(arg1, to);
    return hit;
}

int func_800BF3E4(void)
{
    return (mapModel.unk58.model[0] != 0 || mapModel.unk77 != 0) && mapModel.unk58.model[1] != 0;
}

void func_800BF420(void)
{
    _gcmapDll_entrypoint_4(&mapModel);
}

void func_800BF444(void)
{
    _gcmapDll_entrypoint_3(&mapModel);
    func_800C6A28(mapModel_intersectLine, mapModel_intersectMovingSphere, mapModel_intersectSphere, mapModel_getLastHitModel);
}

void func_800BF48C(s32 arg0, s32 arg1, s32 arg2)
{
    mapModel.unk85 = arg0;
    mapModel.unk86 = arg1;
    mapModel.unk87 = arg2;
}

void func_800BF4A4(s32 idx, s32 arg1)
{
    MapSectsModel* model;

    model = &mapModel.unk0[idx];
    if (model->unk0 != NULL) {
        model->unk2A = arg1;
    }
}

void func_800BF4DC(s32 idx, s32 arg1)
{
    if (arg1 != mapModel.unk0[idx].unk2B && mapModel.unk0[idx].unk4 != NULL) {
        _idworldmake_entrypoint_5(mapModel.unk0[idx].unk4, arg1);
    }
    mapModel.unk0[idx].unk2B = arg1;
}

void func_800BF544(s32 idx, s32 arg1, s32 mask)
{
    if (mapModel.unk0[idx].unk4 != NULL) {
        _idworldmake_entrypoint_6(mapModel.unk0[idx].unk4, arg1, mask);
    }
}

void func_800BF58C(void)
{
    if (mapModel.unk178 != NULL) {
        mapModel.unk178 = func_800DC060(mapModel.unk178);
    }
    if (mapModel.unk17C != NULL) {
        mapModel.unk17C = defrag(mapModel.unk17C);
    }
    if (mapModel.unk0[0].unk4 != NULL) {
        mapModel.unk0[0].unk4 = func_800EE5D8(mapModel.unk0[0].unk4);
    }
    if (mapModel.unk0[1].unk4 != NULL) {
        mapModel.unk0[1].unk4 = func_800EE5D8(mapModel.unk0[1].unk4);
    }
    if (mapModel.unk0[0].unk1C != NULL) {
        mapModel.unk0[0].unk1C = func_800F9F90((Struct_800F9F90 *) mapModel.unk0[0].unk1C, (Struct_800F9F90_Info *) mapModel.unk0[0].unk18);
    }
    if (mapModel.unk0[1].unk1C != NULL) {
        mapModel.unk0[1].unk1C = func_800F9F90((Struct_800F9F90 *) mapModel.unk0[1].unk1C, (Struct_800F9F90_Info *) mapModel.unk0[1].unk18);
    }
    if (mapModel.unk0[0].unk8 != NULL) {
        mapModel.unk0[0].unk8 = defrag(mapModel.unk0[0].unk8);
    }
    if (mapModel.unk0[1].unk8 != NULL) {
        mapModel.unk0[1].unk8 = defrag(mapModel.unk0[1].unk8);
    }
    if (mapModel.unk77) {
        mapModel.unk68 = defrag(mapModel.unk68);
    }
}

void func_800BF68C(void)
{
    _gcmapDll_entrypoint_1(&mapModel);
    mapModel.unk84 = -1;
}

s32 func_800BF6B8(void)
{
    if (mapModel.unk77) {
        if (_gcmapsects_entrypoint_24(&mapModel)) {
            return 2;
        }
        return 1;
    }
    return 0;
}

MapSects *func_800BF704(void)
{
    return &mapModel;
}

void func_800BF710(void)
{
    if (mapModel.unk77) {
        _gcmapsects_entrypoint_9(&mapModel);
    }
}

void func_800BF744(s32 arg0, s32 arg1)
{
    mapModel.unk88[arg0] = arg1;
    if (mapModel.unk88[0] < arg0) {
        mapModel.unk88[0] = arg0;
    }
}

void func_800BF774(void)
{
    s32 i;

    for (i = 1; i <= mapModel.unk88[0]; i++) {
        modelRender_setAppendageVisibility(i, mapModel.unk88[i]);
    }
}

void func_800BF7E0(void)
{
    if (mapModel.unk0[0].unk8 != NULL) {
        _rtlight_entrypoint_2(mapModel.unk0[0].unk8, func_800BEB64(0), func_800BEBD4(0), func_800BEB98(0));
    }
    if (mapModel.unk0[1].unk8 != NULL) {
        _rtlight_entrypoint_2(mapModel.unk0[1].unk8, func_800BEB64(1), func_800BEBD4(1), func_800BEB98(1));
    }
    if (mapModel.unk0[0].unk1C != NULL) {
        _vpmodule_entrypoint_2(mapModel.unk0[0].unk1C, mapModel.unk0[0].unk18);
    }
    if (mapModel.unk0[1].unk1C != NULL) {
        _vpmodule_entrypoint_2(mapModel.unk0[1].unk1C, mapModel.unk0[1].unk18);
    }
}

s32 func_800BF8B0(void)
{
    return mapModel.unk77;
}

void func_800BF8BC(s32 map)
{
    _gcmapDll_entrypoint_6(&mapModel, map);
}

s32 func_800BF8E4(void)
{
    s32 i;

    if (mapModel.unk84 == -1) {
        mapModel.unk84 = 0;
        for (i = 0; i < 2; i++) {
            if (mapModel.unk0[i].unk8 != NULL) {
                mapModel.unk84 = 1;
            }
            if (mapModel.unk0[i].unk1C != NULL && _dbvpl_entrypoint_0(mapModel.unk0[i].unk18, 0) != NULL) {
                mapModel.unk84 = 2;
            }
        }
    }
    return mapModel.unk84;
}

void func_800BF99C(s32 idx, s32 arg1, s32 arg2)
{
    if (mapModel.unk0[idx].unk1C != NULL) {
        _vpmodule_entrypoint_4(mapModel.unk0[idx].unk1C, mapModel.unk0[idx].unk18, arg1, arg2);
    }
    if (mapModel.unk0[idx].unk4 != NULL) {
        _idworldmake_entrypoint_7(mapModel.unk0[idx].unk4, arg1, arg2);
    }
}

s32 func_800BFA1C(f32 pos[3])
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (pos[i] < mapModel.unk180[i] - 100) {
            return FALSE;
        }
        if (mapModel.unk18C[i] + 100 < pos[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

s32 func_800BFAA4(void)
{
    return func_800BF704()->unk77;
}
