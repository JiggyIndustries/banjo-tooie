#include "core2/1EDDC40.h"

extern FreeList* D_80136E80;
extern Unk801043D8 D_80136E88;
extern u8 D_80136E8B;
extern s32 D_80136EAC;
extern u8 D_80136EB0;

f32 D_80124420[3] = {0.0f, 0.5f, -1.0f};
s16 D_8012442C[10] = {33, 29, 30, 1, 200, 1500, 0, 0, 0, 0};

void func_80104350(void) {
	D_80136E80 = freelist_new(0x2C, 8);
}

void func_80104378(void)
{
    freelist_free(D_80136E80);
    D_80136E80 = NULL;
}

void func_801043A0()
{
    if(D_80136E80)
    {
       D_80136E80 = freelist_defrag(D_80136E80);
    }
}

Unk801043D8* func_801043D8(Actor* actor)
{
    if (actor->unk8E == 0) {
        return NULL;
    }
    return freelist_at(D_80136E80, actor->unk8E);
}

Unk801043D8* func_80104410(Actor* actor)
{
    if (actor->unk8E == 0) {
        D_80136E8B = 0;
        D_80136EAC = 0;
        D_80136EB0 = 0;
        return &D_80136E88;
    }
    return freelist_at(D_80136E80, actor->unk8E);
}

void func_80104460(Actor* actor)
{
    s32 index;
    Unk801043D8* entry;
    s32 i;
    s32 j;

    index = 0;
    entry = freelist_next(&D_80136E80, &index);
    actor->unk8E = index;
    entry->unk3 = 0;
    entry->unk24 = 0;
    entry->unk28 = 0;
    for (i = 0; i < 3; i++) {
        ml_vec3s_clear(entry->unk4[i]);
        for (j = 0; j < 4; j++) {
            entry->unk18[i][j] = 0xFF;
        }
    }
}

void func_80104504(Actor* actor)
{
    if (actor->unk8E != 0) {
        freelist_erase(D_80136E80, actor->unk8E);
        actor->unk8E = 0;
    }
}

int func_80104544(Actor* actor)
{
    Unk801043D8* entry;

    entry = func_801043D8(actor);
    return entry != NULL && entry->unk3 != 0;
}

void func_80104580(Actor* actor)
{
    Unk801043D8* entry;

    entry = func_801043D8(actor);
    if (entry != NULL) {
        entry->unk3 = 0;
    }
}

void func_801045AC(Actor* actor, f32* normal, f32* pos, s32 flags)
{
    Unk801043D8* entry;
    s32 color[3];
    s32 clamped[3];

    entry = func_80104410(actor);
    func_80104958(entry);
    func_800AAAE0(entry->unk18);
    func_8010486C(entry, normal);
    entry->unk16 = pos[1];
    entry->unk3 = 1;
    entry->unk24 = flags;
    if (entry->unk28 == 0) {
        func_801049B4(entry, pos, color);
        func_80104D80(color, 0x28);
        func_80104E24(color, clamped);
        _subaddiefade_entrypoint_11(actor, clamped);
        entry->unk28 = 1;
    }
}

s32 func_80104668(Actor* actor, f32* pos, f32* dst, f32* rot, f32* dist)
{
    Unk801043D8* entry;
    f32 normal[3];

    if (!func_80104544(actor)) {
        return FALSE;
    }
    entry = func_801043D8(actor);
    if (entry->unk24 & 0x8000) {
        return FALSE;
    }
    ml_vec3f_copy(dst, pos);
    dst[1] = entry->unk16;
    *dist = ml_max_f(0.0f, pos[1] - dst[1]);
    func_801048E4(entry, normal);
    func_800F1988(normal, rot, rot + 1);
    rot[2] = 0.0f;
    return TRUE;
}

f32 func_8010473C(Actor* actor, f32* normal)
{
    Unk801043D8* entry;

    entry = func_801043D8(actor);
    if (normal != NULL) {
        func_801048E4(entry, normal);
    }
    return entry->unk16;
}

void func_80104780(Actor* actor)
{
    Unk801043D8* entry;
    s32 color[3];
    s32 clamped[3];
    s32 i;

    entry = func_801043D8(actor);
    if (actor->unk78_1 && !actor->unk74_5 && entry->unk3) {
        func_801049B4(entry, actor->position, color);
        func_80104D80(color, 0x28);
        func_80104E24(color, clamped);
        if (actor->unk70_2 && !(entry->unk24 & 0x4200000)) {
            func_80105390(clamped, clamped);
        }
        for (i = 0; i < 3; i++) {
            (&actor->unk98)[i] = ((&actor->unk98)[i] * 3 + clamped[i]) >> 2;
        }
    }
}

void func_8010486C(Unk801043D8* entry, f32* normal)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        entry->unk0[i] = normal[i] * 127.0f;
    }
}

void func_801048E4(Unk801043D8* entry, f32* normal)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        normal[i] = entry->unk0[i] * 0.007874015f;
    }
}

void func_80104958(Unk801043D8* entry)
{
    f32 mtx[3][3];
    s32 i;

    func_800AAD28(mtx);
    for (i = 0; i < 3; i++) {
        ml_vec3f_to_vec3s(entry->unk4[i], mtx[i]);
    }
}

void func_801049B4(Unk801043D8* entry, f32* pos, s32* color)
{
    f32 point[3];
    f32 diff[3];
    f32 spFC[3];
    f32 denom;
    f32 t;
    f32 ratio;
    s32 j;
    f32 spE0[3];
    f32 spD4[3];
    f32 spC8[3];
    s32 colors[3][3];
    s32 i;
    f32 verts[3][3];
    f32 n[3];
    f32 e1[3];
    f32 e2[3];
    f32 e3[3];

    if (entry->unk24 & 0x200000) {
        ml_vec3i_assign_value(color, 0xFF, 0xFF, 0xFF);
        return;
    }
    ml_vec3f_copy(point, pos);
    for (i = 0; i < 3; i++) {
        ml_vec3s_to_vec3f(verts[i], entry->unk4[i]);
        for (j = 0; j < 3; j++) {
            colors[i][j] = entry->unk18[i][j];
        }
    }
    if (func_800F36D4(colors[0], colors[1]) && func_800F36D4(colors[0], colors[2])) {
        ml_vec3i_copy(color, colors[0]);
        return;
    }
    ml_getdiff_vec3f(diff, point, verts[0]);
    ml_getdiff_vec3f(spD4, verts[0], verts[1]);
    ml_getdiff_vec3f(e1, verts[1], verts[0]);
    ml_getdiff_vec3f(e2, verts[2], verts[0]);
    ml_getdiff_vec3f(e3, verts[2], verts[1]);
    ml_vec3f_cross_product(n, e1, e2);
    ml_vec3f_cross_product(spE0, e3, n);
    denom = ml_vec3f_dot_product(diff, spE0);
    if (denom == 0.0f) {
        denom = 0.1f;
    }
    t = -ml_vec3f_dot_product(spD4, spE0) / denom;
    ml_vec3f_assign_value(spC8, verts[0][0] + diff[0] * t, 0, verts[0][2] + diff[2] * t);
    ml_getdiff_vec3f(spFC, spC8, verts[1]);
    ratio = ml_vec3f_magnitude(spFC) / (ml_vec3f_magnitude(spE0) + 0.01f);
    for (i = 0; i < 3; i++) {
        color[i] = colors[1][i] + (colors[2][i] - colors[1][i]) * ratio;
    }
    ml_getdiff_vec3f(spFC, spC8, verts[0]);
    ratio = 1.0f - ml_vec3f_magnitude(diff) / (ml_vec3f_magnitude(spFC) + 0.01f);
    for (i = 0; i < 3; i++) {
        color[i] = color[i] + (colors[0][i] - color[i]) * ratio;
    }
    if (entry->unk24 & 0x4000000) {
        func_80105390(color, color);
    }
}

void func_80104D80(s32* color, s32 amount)
{
    f32 scale;
    s32 i;

    scale = 1.0f - amount * 0.00390625f;
    for (i = 0; i < 3; i++) {
        color[i] = color[i] * scale + amount;
    }
}

void func_80104E24(s32* src, s32* dst)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        if (src[i] < 0) {
            dst[i] = 0;
        } else if (src[i] > 0xFF) {
            dst[i] = 0xFF;
        } else {
            dst[i] = src[i];
        }
    }
}

s32 func_80104E78(Actor* actor)
{
    f32 to[3];
    f32 from[3];
    f32 normal[3];
    s32* hit;

    ml_vec3f_copy(to, actor->position);
    ml_vec3f_copy(from, actor->position);
    to[1] -= 300.0f;
    from[1] += 100.0f;
    hit = (s32*)func_800BEF00(from, to, normal, actor->unk14);
    if (hit) {
        func_801045AC(actor, normal, to, hit[2]);
        return TRUE;
    }
    _subaddiefade_entrypoint_12(actor, 0xFF, 0xFF, 0xFF);
    return FALSE;
}

void func_80104F2C(Actor* actor, s32 color, s32 snap)
{
    f32 to[3];
    f32 from[3];
    f32 normal[3];
    s32* hit;
    f32 rot[3];

    if (color || snap) {
        ml_vec3f_copy(to, actor->position);
        ml_vec3f_copy(from, actor->position);
        to[1] -= 300.0f;
        from[1] += 100.0f;
        hit = (s32*)func_800BEF00(from, to, normal, actor->unk14);
        if (hit) {
            if (color) {
                func_801045AC(actor, normal, to, hit[2]);
            }
            if (snap) {
                actor->position[1] = to[1];
                if (func_800F1B78(rot, normal, actor->rotation[1], 1.0f)) {
                    actor->rotation[0] = rot[0];
                    actor->rotation[2] = rot[2];
                }
            }
        }
    }
}

s32 func_80105010(Actor* actor)
{
    Unk801043D8* entry;
    f32 front[3];
    f32 back[3];
    f32 normal[3];
    s32* hit;
    s32 color[3];
    s32 clamped[3];

    entry = func_80104410(actor);
    ml_vec3f_copy(front, actor->position);
    ml_vec3f_copy(back, actor->position);
    ml_translateAngleDist(front, actor->rotation[1], 80.0f);
    ml_translateAngleDist(back, actor->rotation[1], -80.0f);
    hit = (s32*)func_800BEF00(front, back, normal, actor->unk14);
    if (hit) {
        func_80104958(entry);
        func_800AAAE0(entry->unk18);
        func_8010486C(entry, normal);
        entry->unk16 = back[1];
        entry->unk3 = 1;
        entry->unk24 = hit[2];
        func_801049B4(entry, back, color);
        func_80104D80(color, 0x28);
        func_80104E24(color, clamped);
        _subaddiefade_entrypoint_11(actor, clamped);
        entry->unk28 = 1;
        return TRUE;
    }
    _subaddiefade_entrypoint_12(actor, 0xFF, 0xFF, 0xFF);
    return FALSE;
}

s32 func_80105138(Actor* actor, f32* pos, f32 arg2, f32 arg3, f32* arg4)
{
    return func_800C696C((pos != NULL) ? pos : actor->position, arg2, arg3, actor->unk14, arg4);
}

s32 func_8010518C(Actor* actor)
{
    if (!func_80104544(actor)) {
        return 0;
    }
    return func_801043D8(actor)->unk24;
}

s32 func_801051C8(Actor* actor, f32* normal)
{
    if (!func_80104544(actor)) {
        ml_vec3f_assign_value(normal, 0.0f, 1.0f, 0.0f);
        return FALSE;
    }
    func_801048E4(func_801043D8(actor), normal);
    return TRUE;
}

s32 func_80105230(Actor* actor, f32* heights)
{
    s32 i;
    f32 playerPos[3];
    f32* height;
    s32 sp50;
    s32 sp4C;
    f32 sp48;

    i = 0;
    if (func_800D3948()) {
        return FALSE;
    }
    func_8010D640(playerPos);
    if (ml_vec3f_distance_sq(playerPos, actor->position) >= 2250000.0f) {
        return FALSE;
    }
    height = (heights != NULL) ? heights : D_80124420;
    while (*height != -1.0f) {
        if (func_80101E14(actor, *height)) {
            if (_fxstep_entrypoint_15(func_801053D4(actor), i & 1, &sp50, &sp4C, &sp48)) {
                func_800C4B64(sp48);
                func_800C4B70(sp4C);
                func_800C4B7C(sp50);
                func_8010D930(2, actor->unk70_0, actor->position, D_8012442C);
            }
            return TRUE;
        }
        height++;
        i++;
    }
    return FALSE;
}

void func_80105390(s32* dst, s32* src)
{
    s32 gray;

    gray = (src[0] + src[1] + src[2]) / 3.0f;
    dst[0] = gray;
    dst[1] = gray;
    dst[2] = gray;
}

s32 func_801053D4(Actor* actor)
{
    s32 id;

    id = func_800C84B0(func_8010518C(actor));
    if (id == 0) {
        id = 1;
    }
    return id;
}
