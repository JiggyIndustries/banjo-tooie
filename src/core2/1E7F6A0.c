#include "core2/1E7F6A0.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 groundHeight;
} ShadowData;

typedef struct {
    /* 0x00 */ s32 unk0[4];
} Struct_1E7F6A0_0;

#define A6250_CMD(head, first, second)                                                             \
    {                                                                                              \
        A6250Command *local_command = (*(head))++;                                                 \
        local_command->word0 = (first);                                                            \
        local_command->word1 = (second);                                                           \
    }
typedef struct {
    u32 word0, word1;
} A6250Command;
extern s32 _bapreload_entrypoint_1(s32, s32 *);
extern void func_800F254C(f32[4][4], f32 *, f32);
extern void func_800F27D4(f32[4][4], f32[4][4], f32[4][4]);
extern void **func_800DF330(void);
extern void *func_80092E80(s32);
extern void func_800A06E8(s32);
extern void *func_8001575C(void);
extern s32 func_80092738(s32);
extern void func_800E4190(f32 *, f32 *, s32 *);
typedef struct {
    s32 pad_0;
    f32 pos[3];
    u8 pad_10[0x14];
    f32 floor_y;
    u8 pad_28[0x4E];
    u16 owner_bits;
} ActorA6B24;

void func_800A6FF0(Actor* actor);
void func_800A6DAC(Actor* actor, GraphicsBuffers* gfx);
void func_800A7088(Actor* actor);
void func_800A6EF4(Actor* actor);

s16 D_8011A2E0[12] = {222, 223, 224, 198, 200, 201, 302, 303, 304, -1, 0, 0};
Gfx D_8011A2F8[11] = {{{0xE7000000, 0}}, {{0xD9C0FFFA, 0}}, {{0xD7000002, 0xFFFFFFFF}}, {{0xE200001C,
    0x504240}}, {{0xE3000A01, 0}}, {{0xFCFFE7FF, 0xFFCF9FCF}}, {{0xE3001201, 0}},
    {{0xE3000C00, 0}}, {{0xE3001801, 0xC0}}, {{0xE2001E01, 1}}, {{0xDF000000, 0}}};
Gfx D_8011A350[6] = {{{0xE7000000, 0}}, {{0xE3001201, 0x2000}}, {{0xE3000C00, 0x80000}}, {{0xE3001801,
    0}}, {{0xE2001E01, 0}}, {{0xDF000000, 0}}};
Struct_1E7F6A0_0 D_8011A380 = {{0, 0, 0, 255}};
Struct_1E7F6A0_0 D_8011A390 = {{0, 0, 0, 0}};
ActorData D_8011A3A0 = {50, 533, 0xFFFF, 1, NULL, func_800A6FF0, func_80102EC0, func_800A6DAC, 0, 0, 0.0f,
    0, 0, {{2048, 4}}, func_800A7088, NULL, 0, 0, func_800A6EF4, func_80107C2C, {{-32768,
    2}}, NULL, 0, 0};

void func_800A5DB0(Actor* actor)
{
    s32 pad;
    f32 pos[3];
    f32 rot[3];
    f32 scale;
    f32 height;
    f32 normal[3];
    f32 sp34;

    ml_vec3f_copy(pos, actor->position);
    height = ((ShadowData*)actor->actorData)->groundHeight;
    sp34 = ml_map_f(pos[1] - height, 0.0f, 300.0f, 0.43f, 0.28f);
    scale = func_800F554C(actor->unk74_7) * (sp34 * actor->unk58);
    pos[1] = height;
    func_800F5680(actor->unk74_7, normal);
    func_800F1988(normal, &actor->rotation[0], &actor->rotation[1]);
    rot[0] = actor->rotation[0];
    rot[1] = actor->rotation[1];
    rot[2] = 0.0f;
    ml_vec3f_apply_scale(normal, 0);
    ml_vec3f_sum(actor->position, pos, normal);
    func_800DF830(3);
    func_800DE448(actor->position, rot, scale, NULL, (s32)asset_load(0x637));
}

// Blits a rectangle of the offscreen shadow image to the screen with alpha, in texrect strips.
// Matching: the line breaks in this function are needed for the match.
void func_800A5EC4(Gfx **gfx, void *image, s32 x, s32 y, s32 width, s32 height, s32 alpha)
{
    Gfx *dl;
    s32 strip_h;
    s32 y_end;

    dl = *gfx;
    if (width) {
        width = (width + 15) & 0xFFF0;
        if (height) {
            strip_h = 4096 / width;
            do {
                { Gfx *_g = dl++; _g->words.w0 = 0xDE000000; _g->words.w1 = (u32)((u8 *)D_8011A2F8 - 0x80000000); } { Gfx *_g = dl++; _g->words.w0 = 0xF9000000; _g->words.w1 = 1; }
                { Gfx *_g = dl++; _g->words.w0 = 0xFA000000; _g->words.w1 = ((alpha << 7) / 255) & 0xFF; }
            } while (0);
            y_end = y + height;
            { Gfx *_g = dl++; _g->words.w0 = 0xFD48012F; _g->words.w1 = osVirtualToPhysical(image); }
            { Gfx *_g = dl++; _g->words.w0 = 0xF5480000 | ((((width + 7) >> 3) & 0x1FF) << 9); _g->words.w1 = 0x07080200; }
            { Gfx *_g = dl++; _g->words.w0 = 0xF5480000 | ((((width + 7) >> 3) & 0x1FF) << 9); _g->words.w1 = 0x00080200; }
            for (; y < y_end; y += strip_h) {
                if (y_end - y < strip_h) {
                    strip_h = y_end - y;
                }
                { Gfx *_g = dl++; _g->words.w0 = 0xE6000000; _g->words.w1 = 0; } { Gfx *_g = dl++; _g->words.w0 = 0xF4000000 | (((x << 2) & 0xFFF) << 12) | ((y << 2) & 0xFFF); _g->words.w1 = (7 << 24) | ((((x + width - 1) << 2) & 0xFFF) << 12) | (((y + strip_h - 1) << 2) & 0xFFF); } { Gfx *_g = dl++; _g->words.w0 = 0xF2000000 | (((x << 2) & 0xFFF) << 12) | ((y << 2) & 0xFFF); _g->words.w1 = (0 << 24) | ((((x + width - 1) << 2) & 0xFFF) << 12) | (((y + strip_h - 1) << 2) & 0xFFF); }
                { Gfx *_g = dl++; _g->words.w0 = 0xE4000000 | ((((x + width) * 4) & 0xFFF) << 12) | (((y + strip_h) * 4) & 0xFFF);
                    _g->words.w1 = (((x * 4) & 0xFFF) << 12) | ((y * 4) & 0xFFF); }
                { Gfx *_g = dl++; _g->words.w0 = 0xE1000000; _g->words.w1 = (((x << 5) & 0xFFFF) << 16) | ((y << 5) & 0xFFFF); }
                { Gfx *_g = dl++; _g->words.w0 = 0xF1000000; _g->words.w1 = 0x04000400; }
            }
            { Gfx *_g = dl++; _g->words.w0 = 0xDE000000; _g->words.w1 = (u32)((u8 *)D_8011A350 - 0x80000000); }
            *gfx = dl;
        }
    }
}

void func_800A61D4(void)
{
    Struct_1E7F6A0_0 sp28 = D_8011A380;
    Struct_1E7F6A0_0 sp18 = D_8011A390;

    func_800DF580(sp28.unk0, sp18.unk0);
    func_800DF830(3);
}

// Renders the projected shadow of the player (and backpack) into the offscreen image, then blits its screen bounds.
void func_800A6250(Actor* shadow, f32* pos, f32* normal, f32* light_dir, s32 alpha)
{
    f32 proj[4][4];
    f32 rot_mtx[4][4];
    s32 owner;
    void *model;
    void *base_model;
    f32 dot;
    s32 unk_0;
    f32 angle;
    f32 axis[3];
    union {
        f32 matrix[4][4];
        u64 alignment;
    } tilt;
    void **unk_1;
    void *base_data;
    void *model_data;
    s32 i, j, k;

    owner = character_getPlayerState((u32) *(u16 *) (((u8 *)shadow) + 0x76) >> 7);
    // Matching: kept as a separate call; nesting it creates a hidden stack temp.
    i = character_getTransform((u32) *(u16 *) (((u8 *)shadow) + 0x76) >> 7);
    model = asset_load(_bapreload_entrypoint_1(i, &unk_0));
    base_model = func_80092B04(owner, 0);
    func_800F274C(proj);
    dot = ml_vec3f_dot_product(light_dir, normal);
    // Reject a degenerate direction; limit shallow angles.
    if (dot < 0.01f)
        return;
    if (dot < 0.4f) {
        angle = func_80013A7C(0.4f);
        ml_vec3f_cross_product(axis, normal, light_dir);
        func_800F254C(tilt.matrix, axis, angle);
        func_800F23D0(tilt.matrix, light_dir, normal);
        dot = ml_vec3f_dot_product(light_dir, normal);
    }
    // Oblique projection onto the floor: I - normal * light_dir^T / dot.
    dot = 1.0f / dot;
    proj[0][0] = 1.0f - normal[0] * light_dir[0] * dot;
    proj[0][1] = -normal[0] * light_dir[1] * dot;
    proj[0][2] = -normal[0] * light_dir[2] * dot;
    proj[1][0] = -normal[1] * light_dir[0] * dot;
    proj[1][1] = 1.0f - normal[1] * light_dir[1] * dot;
    proj[1][2] = -normal[1] * light_dir[2] * dot;
    proj[2][0] = -normal[2] * light_dir[0] * dot;
    proj[2][1] = -normal[2] * light_dir[1] * dot;
    proj[2][2] = 1.0f - normal[2] * light_dir[2] * dot;
    func_80019CD4();
    mlMtxRotYaw(func_80092BE8(owner));
    mlMtxRotPitch(func_8009BFCC(owner));
    mlMtxRotRoll(baroll_get(owner));
    mlMtxGet(rot_mtx);
    func_800F27D4(rot_mtx, proj, proj);
    // Select or transfer render data when the model differs from the base model.
    if (model != base_model) {
        if (unk_0)
            func_800DF41C(func_8008CA74(owner));
        else {
            unk_1 = func_800DF330();
            base_data = func_800B27E0(base_model);
            model_data = func_800B27E0(model);
            if (*unk_1) {
                func_800AE708(func_80092E80(owner), base_data, unk_1, model_data);
                func_800DF72C(*unk_1);
            }
        }
    } else
        func_800DF72C(func_80092E80(owner));
    func_800A06E8(owner);
    func_800DF540(proj);
    func_800A61D4();
    {
        A6250Command **dl;
        dl = graphics_getGraphicsBuffer();
        // Pipe sync, select the offscreen image as color image, set up the fill pass.
        A6250_CMD(dl, 0xE7000000, 0);
        A6250_CMD(dl, 0xFF48012F, (u32) func_8001575C() + 0x80000000);
        A6250_CMD(dl, 0xE3000800, 0);
        A6250_CMD(dl, 0xE3000A01, 0x00300000);
        A6250_CMD(dl, 0xF7000000, 0xFFFEFFFE);
        A6250_CMD(dl, 0xE200001C, 0);
        A6250_CMD(dl, 0xF64BC38C, 0);
        func_800DE448(pos, 0, func_80092BDC(owner), 0, model);
        // Render the optional backpack through the same projection.
        if (func_80092738(owner)) {
            _babackpack_entrypoint_2(owner);
            func_800DF540(proj);
            func_800A61D4();
            func_800DE448(pos, 0, _babackpack_get_scale(owner), 0,
                          _babackpack_entrypoint_1(owner));
        }
    }
    {
        A6250Command **dl;
        dl = graphics_getGraphicsBuffer();
        A6250_CMD(dl, 0xE7000000, 0);
        func_800E7CF4(dl);
        {
            f32 corners[8][3];
            f32 screen[8][2];
            s32 idx;
            f32 screen_min[2];
            f32 screen_max[2];
            f32 val;
            f32(*unk_2)[2]; // Matching: unused local keeps the stack layout.
            f32 radius;
            s32 min_px[2];
            s32 max_px[2];
            s32 unk_3; // Matching: unused local keeps the visibility output at sp+0x50.
            s32 valid;
            // Eight corners of the model bounds: x/z span +/-radius, y spans 0..radius.
            radius = func_800B2354(func_800B2840(model)) * func_80092BDC(owner);
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 2; j++) {
                    for (k = 0; k < 2; k++) {
                        idx = i * 4 + j * 2 + k;
                        corners[idx][0] = (i ? -1.0f : 1.0f) * radius;
                        corners[idx][1] = (j ? 0 : 1.0f) * radius;
                        corners[idx][2] = (k ? -1.0f : 1.0f) * radius;
                    }
                }
            }
            for (i = 0; i < 8; i++) {
                func_800F23D0(proj, corners[i], corners[i]);
                ml_vec3f_add(corners[i], pos);
            }
            for (i = 0; i < 8; i++) {
                // Abort if a corner has no valid screen point.
                func_800E4190(corners[i], screen[i], &valid);
                if (!valid)
                    return;
            }
            // Bound the projected corners, clamp to 304x228, truncate to pixels.
            screen_min[0] = screen_max[0] = screen[0][0];
            screen_min[1] = screen_max[1] = screen[0][1];
            for (i = 1; i < 8; i++) {
                val = screen[i][0];
                if (val < screen_min[0])
                    screen_min[0] = val;
                else if (screen_max[0] < val)
                    screen_max[0] = val;
                val = screen[i][1];
                if (val < screen_min[1])
                    screen_min[1] = val;
                else if (screen_max[1] < val)
                    screen_max[1] = val;
            }
            if (screen_min[0] < 0.0f)
                screen_min[0] = 0.0f;
            if (screen_min[0] > 304.0f)
                screen_min[0] = 304.0f;
            if (screen_max[0] < 0.0f)
                screen_max[0] = 0.0f;
            if (screen_max[0] > 304.0f)
                screen_max[0] = 304.0f;
            if (screen_min[1] < 0.0f)
                screen_min[1] = 0.0f;
            if (screen_min[1] > 228.0f)
                screen_min[1] = 228.0f;
            if (screen_max[1] < 0.0f)
                screen_max[1] = 0.0f;
            if (screen_max[1] > 228.0f)
                screen_max[1] = 228.0f;
            min_px[0] = screen_min[0];
            min_px[1] = screen_min[1];
            max_px[0] = screen_max[0];
            max_px[1] = screen_max[1];
            // The last two arguments are extents, not corners.
            func_800A5EC4(dl, func_8001575C(), min_px[0], min_px[1],
                          max_px[0] - min_px[0], max_px[1] - min_px[1], alpha);
        }
    }
}

s32 func_800A69F0(Actor* actor, f32* arg1, f32* arg2, s32 arg3)
{
    f32 normal[3];
    f32 height;
    f32 start[3];

    ml_vec3f_copy(arg1, actor->position);
    height = ((ShadowData*)actor->actorData)->groundHeight;
    if (mlAbsF(arg1[1] - height) < 0.1f || 0.99f < arg2[1]) {
        func_800F5680(actor->unk74_7, normal);
        arg1[1] = height;
        func_800A6250(actor, arg1, normal, arg2, arg3);
    } else {
        ml_vec3f_copy(start, arg1);
        ml_vec3f_translate_scale(arg1, arg2, -2000.0f);
        if (!func_800C6A7C(start, arg1, normal, 0x20020)) {
            return TRUE;
        }
        func_800A6250(actor, arg1, normal, arg2, arg3);
    }
    actor->unk7C_12 = TRUE;
    return TRUE;
}

// Draws up to two shadows from nearby point lights (distance fade), else one from the default light.
void func_800A6B24(Actor* shadow)
{
    void *light;
    s32 count;
    f32 center[3];
    f32 radius, dist, factor;
    f32 dir[3], light_pos[3], light_range[3];
    s32 unk_0;
    s32 alpha;
    f32 default_pos[3], default_dir[3];
    if (((ActorA6B24 *)shadow)->pos[1] - ((ActorA6B24 *)shadow)->floor_y > 2000.0f)
        return;
    radius = func_800F5BC4((u32) ((ActorA6B24 *)shadow)->owner_bits >> 7, center);
    ml_vec3f_add(center, ((ActorA6B24 *)shadow)->pos);
    count = 0;
    for (light = func_800C8760(0, 1); light && count < 2;
         light = func_800C878C(light, 0, 1)) {
        alpha = 255;
        if (func_800C89A8(light) & 8)
            continue;
        func_800C8800(light, light_pos);
        func_800C8898(light, light_range);
        ml_getdiff_vec3f(dir, light_pos, center);
        dist =
            sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
        if (dist == 0.0f || dist >= light_range[1] + radius)
            continue;
        factor = -1.0f / dist;
        dir[0] *= factor;
        dir[2] *= factor;
        dir[1] *= -factor;
        dir[0] = -dir[0];
        dir[2] = -dir[2];
        dist -= radius;
        if (dist > light_range[0]) {
            factor = 1.0f - (dist - light_range[0]) * light_range[2];
            alpha = 255.0f * factor;
        }
        func_800A69F0(((ActorA6B24 *)shadow), light_pos, dir, alpha);
        count++;
    }
    if (!count) {
        ml_vec3f_clear(default_pos);
        ml_vec3f_assign_value(default_dir, 0, 1.0f, 0);
        func_800A69F0(((ActorA6B24 *)shadow), default_pos, default_dir, 255);
    }
}

void func_800A6DAC(Actor* actor, GraphicsBuffers* gfx)
{
    if (func_800F6438(actor->unk74_7) && func_800F6640(actor->unk74_7) && func_800F6E80(actor->unk74_7)
        && !(func_800F55FC(actor->unk74_7) & 0x80000000)
        && (func_800F65D0(actor->unk74_7) || (actor->unk74_30 && (bs_getSplitStatus() < SPLIT_STATE_SPLIT
            || (character_getTransform(actor->unk74_7) == TRANSFORM_B_KAZOOIE && _character_findCharOfTransform(TRANSFORM_11_CLOCKWORK) != -1))))) {
        character_getCoords(actor->unk74_7, actor->position);
        ((ShadowData*)actor->actorData)->groundHeight = character_getGroundHeight(actor->unk74_7);
        if (actor->unk64_20) {
            func_800A5DB0(actor);
        } else {
            func_800A6B24(actor);
        }
    }
}

void func_800A6EF4(Actor* actor)
{
    s32 i;
    MapId map;

    map = map_getCurrent();
    func_8010A800(actor, 5);
    actor->unk74_29 = FALSE;
    actor->unk58 = 1.0f;
    for (i = 0; D_8011A2E0[i] != -1; i++) {
        if (map == D_8011A2E0[i]) {
            actor->unk74_29 = TRUE;
            break;
        }
    }
    if ((func_800A9C98() && func_800A9CD0() != 2) || func_800BCC84() || func_800D3948() || func_800A946C() >= 2) {
        actor->unk74_29 = TRUE;
    }
}

void func_800A6FF0(Actor* actor)
{
    character_getCoords(actor->unk74_7, actor->position);
    ((ShadowData*)actor->actorData)->groundHeight = character_getGroundHeight(actor->unk74_7);
    actor->unk64_20 = actor->unk74_29;
    actor->unk74_30 = func_800F8874(actor->unk74_7);
}

void func_800A7088(Actor* actor)
{
    func_800F7364(actor->unk74_7);
}

void func_800A70B0(s32 arg0)
{
    func_800FFA88((Unk80132ED0*)arg0);
}

void func_800A70D0(s32 arg0, s32 arg1)
{
    func_80106790((Unk80132ED0*)arg0)->unk74_7 = arg1;
}

void func_800A7108(s32 arg0, f32 arg1)
{
    func_80106790((Unk80132ED0*)arg0)->unk58 = arg1;
}

void func_800A7130(s32 arg0, s32 arg1)
{
    func_80106790((Unk80132ED0*)arg0)->unk64_16 = arg1;
}

ActorData* func_800A7168(void)
{
    return &D_8011A3A0;
}
