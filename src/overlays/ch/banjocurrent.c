#include "ch/banjocurrent.h"

void func_808001D0_chbanjocurrent(Actor *actor);
void func_808005F4_chbanjocurrent(Actor *actor);

ActorData D_808007D0_chbanjocurrent = {MARKER_158_GENERIC, PROP_1D1_WATER_CURRENT_FLOW, 0, 2, NULL, func_808001D0_chbanjocurrent, func_80102EC0, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768,
    9730}}, NULL, NULL};
ActorData D_80800818_chbanjocurrent = {MARKER_158_GENERIC, PROP_1D6_WATER_CURRENT_RADIAL, 0, 1, NULL, func_808005F4_chbanjocurrent, func_80102EC0, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32768,
    9730}}, NULL, NULL};

s32 func_80800000_chbanjocurrent(void)
{
    return func_800F4C24(character_getActiveIndex());
}

ActorData* chbanjocurrent_entrypoint_0(void)
{
    return &D_808007D0_chbanjocurrent;
}

void func_80800034_chbanjocurrent(s32 order[3])
{
    s32 temp;

    temp = order[1];
    order[1] = order[2];
    order[2] = order[0];
    order[0] = temp;
}

void func_80800050_chbanjocurrent(CollisionTri *tri, f32 positions[3][3], f32 uv[3][2], s32 order[3])
{
    ModelBin *model;
    Vtx* verts;
    Vtx* vtx;
    s32 i;

    model = mapModel_getModelBin(1);
    if (model == NULL) {
        model = mapModel_getModelBin(0);
    }
    verts = modelbin_getVtxList(model)->vertices;
    for (i = 0; i < 3; i++) {
        vtx = &verts[tri->vertex[i]];
        ml_vec3s_to_vec3f(positions[i], vtx->v.ob);
        uv[i][0] = vtx->v.tc[0];
        uv[i][1] = vtx->v.tc[1];
        order[i] = i;
    }
    if (uv[order[2]][0] <= uv[order[1]][0]) {
        func_80800034_chbanjocurrent(order);
    }
    if (uv[order[2]][0] <= uv[order[1]][0]) {
        func_80800034_chbanjocurrent(order);
    }
}

// Kind 1: moves the player along the texture flow of its floor triangle.
void func_808001D0_chbanjocurrent(Actor *actor)
{
    f32 depth;
    f32 du;
    u32 player;
    f32 fade;
    f32 t;
    s32 state;
    f32 verts[3][3];
    f32 uvs[3][2];
    s32 order[3];
    f32 edge[3];
    f32 point[3];
    CollisionTri *tri;
    f32 dir[3];
    s32 i;
    s32 vert1;
    f32 normal[3];
    f32 move[3];
    if (!func_80800000_chbanjocurrent())
        return;
    player = character_getActiveIndex();
    state = func_8008FF94();
    if (!state)
        return;
    if (state == 2) {
        depth = func_800F5E7C(player) - character_getCoordVertical(player);
        if (depth >= 1000.0f)
            return;
        if (depth < 0)
            depth = 0;
        fade = 1.0f - depth * 0.001f;
    } else {
        fade = 1.0f;
    }
    tri = func_800F5E50(player);
    state = (tri->flags & 0x78000000) >> 27;
    if (!state)
        return;
    if (actor->rotation[1] != 0.0f && actor->rotation[1] != (t = state))
        return;
    func_80800050_chbanjocurrent(tri, verts, uvs, order);
    ml_getdiff_vec3f(edge, verts[order[2]], verts[order[1]]);
    du = uvs[order[2]][0] - uvs[order[1]][0];
    if (du != 0.0f) {
        t = (uvs[order[0]][0] - uvs[order[1]][0]) / du;
        for (i = 0; i < 3; i++) {
            point[i] = verts[order[1]][i] + (edge[i] * t);
        }
        ml_getdiff_vec3f(dir, point, verts[order[0]]);
        ml_vec3f_normalizeMagnitude(dir);
    } else {
        ml_vec3f_clear(dir);
    }
    ml_vec3f_subtract(verts[1], verts[0]);
    ml_vec3f_subtract(verts[2], verts[0]);
    ml_vec3f_cross_product(normal, verts[1], verts[2]);
    ml_vec3f_normalizeMagnitude(normal);
    ml_vec3f_apply_scale(dir, ml_acosf_deg(normal[1]) * 0.05f + 1.0f);
    func_80090794(move);
    ml_vec3f_translate_scale(move, dir, time_getDelta() * actor->unk74_7 * fade);
    if (actor->rotation[1] != 0.0f) {
        func_800907C0(move);
    }
}

ActorData* chbanjocurrent_entrypoint_1(void)
{
    return &D_80800818_chbanjocurrent;
}

f32 func_80800514_chbanjocurrent(f32 vec[3], f32 out[2], f32 offset)
{
    f32 dist;
    f32 ret;
    f32 scale;

    dist = ml_vec3f_magnitude(vec);
    ret = ml_sin2f_rad(ml_normalizeAngleRad_f((dist - offset) * 0.015707964f)) * 20.0f;
    scale = ml_cachedCos2f() * 20.0f * 0.015707964f;
    if (dist != 0.0f) {
        out[0] = vec[0] * (scale / dist);
        out[1] = vec[2] * (scale / dist);
    } else {
        out[0] = vec[0] * scale;
        out[1] = vec[2] * scale;
    }
    return ret;
}

// Kind 2: pushes the player radially from the map origin with a travelling sine wave.
void func_808005F4_chbanjocurrent(Actor *actor)
{
    // Matching: unused local, needed for the match.
    f64 unk_0;
    s32 player;
    f32 fade;
    f32 depth;
    s32 state;
    f32 pos[3];
    f32 push[2];
    if (!func_80800000_chbanjocurrent())
        return;
    player = character_getActiveIndex();
    actor->unk58 += (time_getDelta() * (f32) actor->unk74_7) * 4.0f;
    state = func_8008FF94();
    if (!state)
        return;
    if (state == 2) {
        depth = func_800F5E7C(player) - character_getCoordVertical(player);
        if (depth >= 2000.0f)
            return;
        if (depth < 0.0f)
            depth = 0.0f;
        fade = 1.0f - depth * 0.0005f;
    } else
        fade = 1.0f;
    state = (func_800F5E50(player)->flags & 0x78000000) >> 27;
    if (state && actor->rotation[1] == (depth = state)) {
        func_80090794(pos);
        func_80800514_chbanjocurrent(pos, push, actor->unk58);
        pos[0] += (push[0] * 8.0f) * fade;
        pos[2] += (push[1] * 8.0f) * fade;
        func_800907C0(pos);
    }
}
