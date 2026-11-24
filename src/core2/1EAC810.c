#include "core2/1EAC810.h"

typedef struct {
    /* 0x0 */ s16 assetId;
    /* 0x2 */ u32 unk2 : 8;
    /* 0x4 */ unkStruct800B0D58* asset;
} FontEntry;

extern s8 D_8012B370[];

typedef struct {
    s16 pad_0[4];
} CellD31;
typedef struct {
    CellD31 *cells;
    s32 origin[3]; // cube coordinates of the first cell
    s32 pad_10[3];
    s32 stride[2]; // cell index step for y and z
    s32 pad_24;
    s32 size[3]; // cell count per axis
    CellD31 unk_34;
} GridD31;
typedef struct {
    s16 asset_id;
    u8 width; // default glyph width
    u8 unk_3;
    s32 texture; // loaded on first use
} Entry_8011B560;

FontEntry D_8011B560[4] = {{3105, 8, NULL}, {3106, 0x10, NULL}, {3104, 0x10, NULL}, {3107, 6, NULL}};
// Charset of the custom encoding; the index is the glyph number.
u8 D_8011B580[] = "0123456789:ABCDEFGHIJKLMNOPQRSTUVWXYZ@%?()<>\".;-!/'";
// TU-NOTE: the .rodata of this file starts with these constants (formerly
// asm/data/core2/1EAC810.rodata.s); each is a 16-byte object whose zero words belong to it, as
// the alignment in the ROM shows.
const struct {
    f32 sqrt2;
    f32 pad_4[3];
} D_80125B00 = {1.4142135f};

s32 func_800D2F20(void)
{
    return func_800BDC5C() * 4;
}

// Visibility of one cube: sphere test around the camera, then the frustum box test.
s32 func_800D2F44(s32 cell, s32 *coord, s32 size, f32 *cam_pos)
{
    f32 box_min[3];
    f32 box_max[3];
    f32 offset[3];
    f32 radius;
    s32 i;
    radius = func_800E42C0();
    offset[0] = coord[0] * size + size / 2 - cam_pos[0];
    offset[1] = coord[1] * size + size / 2 - cam_pos[1];
    offset[2] = coord[2] * size + size / 2 - cam_pos[2];
    radius = radius * 4.0f * (D_80125B00.sqrt2 * size);
    if (radius * radius <
        offset[0] * offset[0] + offset[1] * offset[1] + offset[2] * offset[2])
        return 0;
    for (i = 0; i < 3; i++) {
        box_min[i] = coord[i] * size - 150;
        box_max[i] = box_min[i] + (size + 300);
    }
    return func_800E3D0C(box_min, box_max);
}

// Draws the props of every visible cube of the grid around the camera.
void func_800D3104(s32 unk_0, void* grid)
{
    f32 cam_pos[3];
    f32 cam_dir[3];
    s32 cube_size;
    s32 cam_cube[3];
    s32 min_cube[3];
    s32 max_cube[3];
    s32 axis;
    f32 max_abs;
    f32 abs_val;
    s32 x;
    s32 y;
    s32 z;
    CellD31 *cell;
    s32 cube_coord[3];
    func_800EB800();
    func_800E3980(cam_pos);
    func_800E3958(cam_dir);
    func_800BD64C(cam_cube, cam_pos);
    ml_getdiff_vec3i(cam_cube, cam_cube, ((GridD31 *)grid)->origin);
    ml_vec3i_clear(min_cube);
    ml_vec3i_assign_value(max_cube, ((GridD31 *)grid)->size[0] - 1, ((GridD31 *)grid)->size[1] - 1,
                  ((GridD31 *)grid)->size[2] - 1);
    if (!func_800BCC58()) {
        // Along the dominant view axis, trim the range on the side behind the camera.
        axis = 0;
        max_abs = mlAbsF(cam_dir[0]);
        abs_val = mlAbsF(cam_dir[1]);
        if (max_abs < abs_val) {
            max_abs = abs_val;
            axis = 1;
        }
        abs_val = mlAbsF(cam_dir[2]);
        if (max_abs < abs_val)
            axis = 2;
        if (cam_dir[axis] < 0.0f)
            max_cube[axis] = cam_cube[axis];
        else if (axis == 1)
            min_cube[axis] = ml_max_i(0, cam_cube[axis] - 1);
        else
            min_cube[axis] = cam_cube[axis];
    }
    // Clamp the range to the draw distance.
    for (axis = 0; axis < 3; axis++) {
        if (func_800E42C0() * 4.0f < cam_cube[axis] - min_cube[axis])
            min_cube[axis] = cam_cube[axis] - func_800E42C0() * 4.0f;
        if (func_800E42C0() * 4.0f < max_cube[axis] - cam_cube[axis])
            max_cube[axis] = cam_cube[axis] + func_800E42C0() * 4.0f;
    }
    func_800EB5E0(&((GridD31 *)grid)->unk_34, ((void *)unk_0));
    cube_size = func_800BDC5C();
    for (x = min_cube[0]; x <= max_cube[0]; x++) {
        for (y = min_cube[1]; y <= max_cube[1]; y++) {
            for (z = min_cube[2]; z <= max_cube[2]; z++) {
                cell = ((GridD31 *)grid)->cells + x + y * ((GridD31 *)grid)->stride[0] +
                       ((GridD31 *)grid)->stride[1] * z;
                cube_coord[0] = ((GridD31 *)grid)->origin[0] + x;
                cube_coord[1] = ((GridD31 *)grid)->origin[1] + y;
                cube_coord[2] = ((GridD31 *)grid)->origin[2] + z;
                if (func_800E9DCC((s16 *) cell) &&
                    func_800D2F44(cell, cube_coord, cube_size, cam_pos))
                    func_800EB5E0(cell, ((void *)unk_0));
            }
        }
    }
}

void func_800D34A0(void)
{
    s32 len;
    s32 i;
    s32 j;

    len = string_length(D_8011B580);
    for (i = 0; i < 0x80; i++) {
        for (j = 0; j < len; j++) {
            if (i == D_8011B580[j]) {
                D_8012B370[i] = j;
                break;
            }
        }
        if (j == len) {
            D_8012B370[i] = -1;
        }
    }
}

unkStruct800B0D58* func_800D3524(s32 arg0)
{
    if (D_8011B560[arg0].asset == NULL) {
        D_8011B560[arg0].asset = asset_load(D_8011B560[arg0].assetId);
    }
    return D_8011B560[arg0].asset;
}

s32 func_800D3574(s32 arg0)
{
    return D_8011B560[arg0].unk2 * 0.8f;
}

s32 func_800D35BC(s32 arg0)
{
    return D_8011B560[arg0].unk2;
}

s32 func_800D35D0(s32 arg0, s32 arg1)
{
    if (arg0 != 2 && arg0 != 0 && arg1 >= 'a' && arg1 <= 'z') {
        arg1 -= 0x20;
    }
    switch (arg0) {
        case 0:
            if (arg1 > 0x20 && arg1 < 0x7B) {
                return arg1 - 0x21;
            }
            break;
        case 1:
            if (arg1 < 0x80 && D_8012B370[arg1] >= 0) {
                return D_8012B370[arg1];
            }
            break;
        case 2:
            if (arg1 > 0 && arg1 < 0xFD) {
                return arg1;
            }
            break;
        case 3:
            if (arg1 >= '0' && arg1 <= ':') {
                return arg1 - '0';
            }
            return 0xB;
    }
    return -1;
}

// Drops the cached font textures.
void func_800D36A8(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        ((Entry_8011B560 *)&D_8011B560)[i].texture = 0;
    }
}

s32 func_800D36C4(s32 arg0, s32 arg1)
{
    unkStruct800B0D58* font;
    s32 glyph;

    glyph = func_800D35D0(arg0, arg1);
    font = func_800D3524(arg0);
    if (glyph < 0 || font == NULL) {
        return func_800D3574(arg0);
    }
    return ((u8*)func_800B0D6C(font, glyph))[2];
}

s32 func_800D3724(s32 arg0)
{
    FontEntry* entry = &D_8011B560[arg0];
    s32 ret;

    if (entry->asset != NULL) {
        ret = func_800D6C34(entry->assetId);
    } else {
        ret = TRUE;
    }
    return ret;
}
