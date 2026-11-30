#include "core2/depthprobe.h"



typedef struct {
    /* 0x00 */ f32 screen[2];
    /* 0x08 */ f32 depth;
    /* 0x0C */ f32 zbuffer;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C[3];
    /* 0x28 */ f32 unk28[3];
    /* 0x34 */ s16 visible;
    /* 0x36 */ s16 updated;
} DepthProbe;

typedef struct {
    /* 0x000 */ f32 position[3];
    /* 0x00C */ f32 tolerance;
    /* 0x010 */ DepthProbe probe[2][5];
    /* 0x240 */ s16 mode;
} DepthProbeSet;

typedef struct {
    f32 a;
    f32 b;
    s32 valid;
} DepthCoeffs;

typedef struct {
    /* 0x00 */ FreeList* list;
    /* 0x04 */ DepthCoeffs cam[2][5];
    /* 0x7C */ s32 frame;
} DepthProbeState;

typedef struct {
    s32 shift;
    s32 add;
} ZDecode;

DepthProbeState D_8012D600;


ZDecode D_801234C0[8] = {{6, 0}, {5, 0x20000}, {4, 0x30000}, {3, 0x38000}, {2, 0x3C000}, {1, 0x3E000}, {0,
    0x3F000}, {0, 0x3F800}};

// Decodes the N64 compressed z-buffer value into linear depth.
// Decode the N64 compressed 16-bit z-buffer sample at (x, y) to a linear depth.
f32 func_800E81E0(s32 x, s32 y, f32 a, f32 b)
{
    s32 z;
    s32 decoded;
    ZDecode* d;
    s32 mant;
    f32 depth;

    z = depthbuffer_getValue(x, y);
    d = &D_801234C0[(z >> 13) & 7];
    mant = (z >> 2) & 0x7FF;
    decoded = d->add + (mant << d->shift);
    depth = (decoded / 256 - 511) / 511.0f - a;
    return mlAbsF(depth) < 1e-06f ? 0.0f : b / depth;
}

void func_800E829C(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 5; j++)
        {
            D_8012D600.cam[i][j].valid = 0;
        }
    }
}

// Per-frame update: refresh each viewport's depth constants, flip the frame index,
// then resolve last frame's probe samples against the z-buffer.
void func_800E82EC(void)
{
    s32 unk_0;
    s32 idx;
    s32 capacity;
    f32 diff;
    f32 near_z;
    f32 far_z;
    f32 scratch;
    s32 vp;
    DepthProbeSet *probe;
    DepthProbe *sample;
    diff = 2.0f;
    for (vp = 0; vp < 5; vp++) {
        probe = (DepthProbeSet *) func_800A8984(vp);
        if (probe) {
            view_getNearAndFar((View *) probe, &near_z, &far_z);
            scratch = 1.0f / (near_z - far_z);
            D_8012D600.cam[D_8012D600.frame][vp].a = -((near_z + far_z) * scratch);
            D_8012D600.cam[D_8012D600.frame][vp].b = -(diff * near_z * far_z * scratch);
            D_8012D600.cam[D_8012D600.frame][vp].valid = 1;
        } else {
            D_8012D600.cam[D_8012D600.frame][vp].valid = 0;
        }
    }
    if (++D_8012D600.frame >= 2)
        D_8012D600.frame = 0;
    if (flag_getValue(FLAG5_D4E_JIGGYWIGGY_CHALLENGE_ON) || flag_getValue(FLAG5_D4F_JIGGYWIGGY_RETURNING))
        _chjiggygamenew_entrypoint_2();
    if (D_8012D600.list) {
        capacity = freelist_capacity(D_8012D600.list);
        for (idx = 1; idx < capacity; idx++) {
            if (freelist_is_element_alive(D_8012D600.list, idx)) {
                probe = freelist_at(D_8012D600.list, idx);
                for (vp = 0; vp < 5; vp++) {
                    sample = &probe->probe[D_8012D600.frame][vp];
                    if (sample->updated &&
                        D_8012D600.cam[D_8012D600.frame][vp].valid) {
                        if (!(sample->screen[0] < 0.0f) && !(sample->screen[0] >= 304.0f) &&
                            !(sample->screen[1] < 0.0f) && !(sample->screen[1] >= 228.0f)) {
                            switch (probe->mode) {
                                case 1:
                                    scratch = -func_800E81E0(
                                        sample->screen[0], sample->screen[1],
                                        D_8012D600.cam[D_8012D600.frame][vp].a,
                                        D_8012D600.cam[D_8012D600.frame][vp].b);
                                    diff = sample->depth - scratch;
                                    sample->zbuffer = scratch;
                                    if (mlAbsF(diff) < probe->tolerance)
                                        sample->visible = 1;
                                    else if (diff > 0.0f)
                                        sample->visible = 0;
                                    else
                                        sample->visible = 1;
                                    ml_getdiff_vec3f(sample->unk28, sample->unk1C,
                                                  sample->unk10);
                                    ml_vec3f_apply_scale(sample->unk28,
                                                  sample->zbuffer / sample->depth);
                                    ml_vec3f_add(sample->unk28, sample->unk10);
                                    break;
                                case 0:
                                    if (depthbuffer_getValue(sample->screen[0], sample->screen[1]) ==
                                        0xFFFC)
                                        sample->visible = 1;
                                    else
                                        sample->visible = 0;
                            }
                        } else {
                            sample->visible = -1;
                        }
                    } else {
                        sample->visible = -1;
                    }
                    sample->updated = 0;
                }
            }
        }
    }
}

void func_800E86DC(void)
{
    if (D_8012D600.list != NULL)
    {
        freelist_free(D_8012D600.list);
        D_8012D600.list = NULL;
    }
}

u8 func_800E8714(s32 arg0)
{
    s32 index;
    DepthProbeSet* set;
    s32 i;
    s32 j;

    if (D_8012D600.list == NULL)
    {
        D_8012D600.list = freelist_new(sizeof(DepthProbeSet), 4);
    }
    set = freelist_next(&D_8012D600.list, &index);
    bzero(set, sizeof(DepthProbeSet));
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 5; j++)
        {
            set->probe[i][j].visible = -1;
        }
    }
    set->tolerance = 20.0f;
    set->mode = arg0;
    return index;
}

void func_800E87E0(u8 arg0)
{
    freelist_erase(D_8012D600.list, arg0);
    if (freelist_used_count(D_8012D600.list) == 0)
    {
        freelist_free(D_8012D600.list);
        D_8012D600.list = NULL;
    }
}

void func_800E8830(u8 arg0, f32* arg1)
{
    ml_vec3f_copy(((DepthProbeSet*)freelist_at(D_8012D600.list, arg0))->position, arg1);
}

void func_800E8870(u8 arg0, f32 arg1)
{
    ((DepthProbeSet*)freelist_at(D_8012D600.list, arg0))->tolerance = arg1;
}

s16 func_800E88AC(u8 arg0, f32* arg1)
{
    return func_800E8918(arg0, func_800A89F8(), NULL, arg1);
}

s16 func_800E88E4(u8 arg0)
{
    return func_800E8918(arg0, func_800A89F8(), NULL, NULL);
}

s16 func_800E8918(u8 arg0, s32 cam, f32* arg2, f32* arg3)
{
    f32 sp34[3];
    DepthProbe* p;
    DepthProbeSet* set;
    s32 temp;
    s32 sp24;

    set = freelist_at(D_8012D600.list, arg0);
    p = &set->probe[D_8012D600.frame][cam];
    if (p->updated != 0)
    {
        p->updated = 0;
    }
    temp = func_800C4C34(cam, set->position, p->screen, &sp24);
    if ((sp24 != 0) && (temp != 0))
    {
        p->depth = func_800E3928(set, sp34);
        viewport_getPosition_vec3f(p->unk10);
        ml_vec3f_copy(p->unk1C, set->position);
        p->updated = 1;
    }
    if (arg3 != NULL)
    {
        arg3[0] = p->screen[0];
        arg3[1] = p->screen[1];
    }
    if (arg2 != NULL)
    {
        ml_vec3f_copy(arg2, p->unk28);
    }
    return p->visible;
}

void func_800E8A20(void)
{
    if (D_8012D600.list != NULL)
    {
        D_8012D600.list = freelist_defrag(D_8012D600.list);
    }
}
