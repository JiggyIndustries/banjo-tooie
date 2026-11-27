#include "core2/1EAC200.h"
#include "gc/cubeDll.h"

typedef struct {
    /* 0x00 */ s16 map;
    /* 0x02 */ u8 flags;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ u8 color[4];
} FogConfig;

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x02 */ s16 color[4];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
} FogEntry;

typedef struct {
    /* 0x00 */ u8 count;
    /* 0x01 */ u8 unk1;
    /* 0x04 */ FogEntry entries[2];
    /* 0x2C */ s16 color[4];
} FogState;

typedef struct {
    /* 0x00 */ s16* data;
    /* 0x04 */ s32 count;
} Struct_8012B360;

FogState D_8012B320;
u8 D_8012B358[0x8];
Struct_8012B360 D_8012B360;


FogConfig D_8011B530[3] = {{385, 3, 6.5e+03f, 1.7e+04f, {0x40, 0x40, 0x80, 0xC0}}, {252, 3, 4e+03f, 1.8e+04f,
    {0xF, 0x3F, 0x53, 0x7F}}, {-1, 0, 0.0f, 0.0f, {0, 0, 0, 0}}};

void func_800D2910(s32 index, FogConfig* config)
{
    FogEntry* entry = &D_8012B320.entries[index];

    entry->unk0 = TRUE;
    entry->color[0] = config->color[0];
    entry->color[1] = config->color[1];
    entry->color[2] = config->color[2];
    entry->color[3] = config->color[3];
    entry->unkC = config->unk4;
    entry->unk10 = config->unk8;
    D_8012B320.count++;
}

void func_800D2970(void)
{
    D_8012B320.entries[1].unk0 = FALSE;
    D_8012B320.entries[0].unk0 = FALSE;
    D_8012B320.unk1 = FALSE;
    D_8012B320.count = 0;
}

void func_800D298C(void)
{
    FogConfig* config = D_8011B530;
    s32 map = map_getCurrent();

    D_8012B320.unk1 = D_8012B320.count = 0;
    D_8012B320.entries[0].unk0 = D_8012B320.entries[1].unk0 = FALSE;
    for (; config->map != -1; config++)
    {
        if (config->map == map)
        {
            if (config->flags & 1)
            {
                func_800D2910(0, config);
            }
            if (config->flags & 2)
            {
                func_800D2910(1, config);
            }
        }
    }
}

// Emit the RSP fog factor (multiplier/offset) for the active fog range.
void func_800D2A44(Gfx** gfx)
{
    f32 cam_near;
    f32 cam_far;
    f32 near_z;
    f32 far_z;
    s32 range_idx;
    s32 env;
    s32 fog_mul;
    f32 fog_at_near;
    f32 fog_at_far;
    s32 fog_offset;
    f32 fog_near;
    f32 fog_far;
    Gfx *cmd;
    s32 fog_mul_clamped;
    f32 depth_range[1];
    if (D_8012B320.count) {
        env = func_800A9478(func_800A89F8());
        if (character_existsAtIndex(env)) {
            range_idx = func_8010FFD8(func_800A93E4(env));
        } else {
            range_idx = 1;
        }
        if (D_8012B320.entries[1].unk0 && range_idx) {
            range_idx = 1;
        } else if (D_8012B320.entries[0].unk0 && !range_idx) {
            range_idx = 0;
        } else {
            return;
        }
        viewport_getNearAndFar(&cam_near, &cam_far);
        near_z = cam_near;
        far_z = cam_far;
        depth_range[0] = far_z - near_z;
        if (far_z != near_z) {
            D_8012B320.color[0] = D_8012B320.entries[range_idx].color[0];
            D_8012B320.color[1] = D_8012B320.entries[range_idx].color[1];
            D_8012B320.color[2] = D_8012B320.entries[range_idx].color[2];
            D_8012B320.color[3] = D_8012B320.entries[range_idx].color[3];
            fog_near = D_8012B320.entries[range_idx].unkC;
            fog_far = D_8012B320.entries[range_idx].unk10;
            fog_offset = 0;
            if (far_z < fog_near) {
                fog_mul = 0;
            } else {
                far_z = (2.0f * far_z) / depth_range[0];
                fog_at_near = (1.0f - near_z / fog_near) * far_z - 1.0f;
                fog_at_far = (1.0f - near_z / fog_far) * far_z - 1.0f;
                far_z = 1.0f / (fog_at_far - fog_at_near);
                fog_mul = (s32) (256.0f * far_z);
                fog_offset = (s32) (-256.0f * fog_at_near * far_z);
            }
            cmd = (*gfx)++;
            cmd->words.w0 = 0xDB080000;
            fog_mul_clamped = ml_clamp_i(fog_mul, -0x7FFF, 0x7FFF);
            cmd->words.w1 =
                (ml_clamp_i(fog_offset, -0x7FFF, 0x7FFF) & 0xFFFF) | ((fog_mul_clamped & 0xFFFF) << 16);
            func_800D2CC4();
        }
    }
}

void func_800D2C54(Gfx** gfx)
{
    if (!D_8012B320.unk1)
    {
        gDPSetFogColor((*gfx)++, D_8012B320.color[0], D_8012B320.color[1], D_8012B320.color[2], D_8012B320.color[3]);
        D_8012B320.unk1 = TRUE;
    }
}

void func_800D2CC4(void)
{
    D_8012B320.unk1 = FALSE;
}

// Cube-grid per-layer prop occupancy counts.
// Count the props in each Y layer of the cube grid.
void func_800D2CD0(void)
{
    s32 cell[3];
    s32 dims[3];
    s32 strides[3];
    Cube* base;
    Cube* end;
    Cube* cube;
    s32 count;

    func_800BE58C(dims, strides);
    D_8012B360.count = dims[1];
    D_8012B360.data = heap_alloc(D_8012B360.count * sizeof(s16));
    // Matching: the shifted offsets into data are needed for the match.
    for (count = 0; count < D_8012B360.count; count++)
    {
        *(s16*)((u8*)D_8012B360.data + (count << 1)) = 0;
    }
    func_800BE52C(&base, &end);
    for (cell[1] = 0; cell[1] < dims[1]; cell[1]++)
    {
        for (cell[0] = 0; cell[0] < dims[0]; cell[0]++)
        {
            for (cell[2] = 0; cell[2] < dims[2]; cell[2]++)
            {
                cube = (cell[1] * strides[0]) + (cell[0] + (base + cell[2] * strides[1]));
                if (func_800E9D68(cube))
                {
                    count = func_800E9DC4(cube);
                    *(s16*)((cell[1] << 1) + (u8*)D_8012B360.data) += count;
                }
            }
        }
    }
}

void func_800D2E4C(void)
{
    if (D_8012B360.data != NULL)
    {
        heap_free(D_8012B360.data);
        D_8012B360.data = NULL;
    }
    D_8012B360.count = 0;
}

s32 func_800D2E90(s32 index)
{
    if (index < 0 || index >= D_8012B360.count)
    {
        return FALSE;
    }
    return (D_8012B360.data[index] != 0) ? TRUE : FALSE;
}

void func_800D2EE4(void)
{
    if (D_8012B360.data != NULL)
    {
        D_8012B360.data = defrag(D_8012B360.data);
    }
}
