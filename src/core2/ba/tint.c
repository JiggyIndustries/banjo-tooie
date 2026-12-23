#include "ba/tint.h"

s16 D_80119260[8] = {8, 9, 23, 311, 389, 0, 0, 0};

s32 func_800A1960(void) 
{
    return 0x10;
}

void func_800A1968(PlayerState* self, f32 color[3])
{
    f32 pos[3];
    f32 diff[3];
    f32 delta[3];
    f32 denom;
    s32 i;
    s32 j;
    s32 flags;
    f32 tmp;
    f32 edge2[3];
    f32 edge1[3];
    f32 proj[3];
    u8 vtxColor[3][4];
    s32 icolor[3][3];
    f32 t;
    s32 min;
    ActorMarker* marker;
    f32 verts[3][3];
    f32 scale;
    s32 fade[3];

    color[0] = 255.0f;
    color[1] = 255.0f;
    color[2] = 255.0f;
    if (!baenablemask_isEnabled(self, 4)) {
        return;
    }
    player_getCoords(self, pos);
    if (pos[1] - player_getGroundHeight(self) > 1000.0f) {
        return;
    }
    flags = player_getFloorProperties(self);
    if (flags & 0x200000) {
        return;
    }
    player_getFloorVertices(self, verts);
    func_800965E0(self, vtxColor);
    for (i = 0; i < 3; i++) {
        verts[i][1] = 0.0f;
        for (j = 0; j < 3; j++) {
            icolor[i][j] = vtxColor[i][j];
        }
    }
    if (func_800F36D4(icolor[0], icolor[1]) && func_800F36D4(icolor[0], icolor[2])) {
        ml_vec3i_to_vec3f(color, icolor[0]);
    } else {
        pos[1] = 0.0f;
        ml_getdiff_vec3f(diff, pos, verts[0]);
        diff[1] = 0.0f;
        ml_getdiff_vec3f(edge1, verts[0], verts[1]);
        edge1[1] = 0.0f;
        ml_getdiff_vec3f(edge2, verts[2], verts[1]);
        edge2[1] = 0.0f;
        tmp = edge2[0];
        edge2[0] = -edge2[2];
        edge2[2] = tmp;
        denom = ml_vec3f_dot_product(diff, edge2);
        if (denom == 0.0f) {
            denom = 0.1f;
        }
        t = -ml_vec3f_dot_product(edge1, edge2) / denom;
        ml_vec3f_assign_value(proj, verts[0][0] + diff[0] * t, 0, verts[0][2] + diff[2] * t);
        ml_getdiff_vec3f(delta, proj, verts[1]);
        t = ml_vec3f_magnitude(delta) / (ml_vec3f_magnitude(edge2) + 0.01f);
        for (i = 0; i < 3; i++) {
            color[i] = icolor[1][i] + (icolor[2][i] - icolor[1][i]) * t;
        }
        ml_getdiff_vec3f(delta, proj, verts[0]);
        t = 1.0f - ml_vec3f_magnitude(diff) / (ml_vec3f_magnitude(delta) + 0.01f);
        for (i = 0; i < 3; i++) {
            color[i] = color[i] + (icolor[0][i] - color[i]) * t;
        }
    }
    t = func_800962D4(self) / 1000.0f;
    for (i = 0; i < 3; i++) {
        color[i] = color[i] + (255.0f - color[i]) * t;
    }
    for (i = 0; i < 3; i++) {
        if (color[i] > 255.0f) {
            color[i] = 255.0f;
        }
        if (color[i] < 0.0f) {
            color[i] = 0.0f;
        }
    }
    if (baenablemask_isEnabled(self, 4)) {
        marker = player_getFloorMarker(self);
        if (marker != NULL) {
            _subaddiefade_entrypoint_9(actorList_getFromMarker(marker), fade);
            for (i = 0; i < 3; i++) {
                color[i] = ((s32)color[i] * fade[i]) >> 8;
            }
        }
    }
    if (self->unk108->unk0 == 1) {
        min = 50;
    } else if (func_800F40EC(self) == 0) {
        min = 200;
    } else {
        min = 250;
    }
    if (flags & 0x4000000) {
        color[0] = (color[0] + color[1] + color[2]) * (255.0f - min) * 0.0013071895f + min;
        color[1] = color[0];
        color[2] = color[0];
    } else {
        scale = 0.0039215684f;
        color[0] = color[0] * (255.0f - min) * scale + min;
        color[1] = color[1] * (255.0f - min) * scale + min;
        color[2] = color[2] * (255.0f - min) * scale + min;
    }
}

void func_800A1F0C(PlayerState* self, s32 dst[3])
{
    ml_vec3i_assign_value(dst, self->unk108->unk4[0] + 0.5f, self->unk108->unk4[1] + 0.5f, self->unk108->unk4[2] + 0.5f);
}

void func_800A1F78(PlayerState* self)
{
    s32 map;
    s32 i;

    map = map_getCurrent();
    self->unk108->unk4[0] = 255.0f;
    self->unk108->unk4[1] = 255.0f;
    self->unk108->unk4[2] = 255.0f;
    self->unk108->unk0 = 1;
    for (i = 0; D_80119260[i] != 0; i++) {
        if (map == D_80119260[i]) {
            self->unk108->unk0 = 2;
            break;
        }
    }
    self->unk108->unk1 = self->unk108->unk0;
}

void func_800A2018(PlayerState* self, s32 arg1)
{
    if (arg1 == -1) {
        self->unk108->unk0 = self->unk108->unk1;
        return;
    }
    if (arg1 != self->unk108->unk0) {
        self->unk108->unk1 = self->unk108->unk0;
        self->unk108->unk0 = arg1;
    }
}

void func_800A2058(PlayerState* self)
{
}

void func_800A2060(PlayerState* self)
{
    s32 i;
    f32 target[3];

    switch (self->unk108->unk0) {
        case 0:
            ml_vec3f_assign_value(target, 255.0f, 255.0f, 255.0f);
            break;
        case 3:
            ml_vec3f_copy(target, self->unk108->unk4);
            break;
        default:
            if (func_800965C8(self)) {
                func_800A1968(self, target);
            } else {
                ml_vec3f_copy(target, self->unk108->unk4);
            }
            break;
    }
    for (i = 0; i < 3; i++) {
        if (self->unk108->unk4[i] < target[i]) {
            self->unk108->unk4[i] += 40.0f;
            if (target[i] < self->unk108->unk4[i]) {
                self->unk108->unk4[i] = target[i];
            }
        } else if (target[i] < self->unk108->unk4[i]) {
            self->unk108->unk4[i] -= 40.0f;
            if (self->unk108->unk4[i] < target[i]) {
                self->unk108->unk4[i] = target[i];
            }
        }
    }
}
