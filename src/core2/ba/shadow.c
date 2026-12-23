#include "ba/shadow.h"
#include "core1/vimgr.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 groundHeight;
} ShadowData;


extern s32 _bapreload_entrypoint_1(enum transform_e, s32 *);
extern void func_800F254C(MtxF *, f32 *, f32);
extern void func_800F27D4(f32[4][4], f32[4][4], f32[4][4]);
extern AnimMtxList **func_800DF330(void);
extern AnimMtxList *func_80092E80(PlayerState *);
extern void func_800A06E8(PlayerState *);
extern s32 func_80092738(PlayerState *);
extern void func_800E4190(f32 *, f32 *, s32 *);

void func_800A6FF0(Actor* actor);
void playerShadow_draw(Actor* actor, GraphicsBuffers* gfx);
void func_800A7088(Actor* actor);
void playerShadow_setup(Actor* actor);

s16 D_8011A2E0[12] = {222, 223, 224, 198, 200, 201, 302, 303, 304, -1, 0, 0};
Gfx D_8011A2F8[11] = {{{0xE7000000, 0}}, {{0xD9C0FFFA, 0}}, {{0xD7000002, 0xFFFFFFFF}}, {{0xE200001C,
    0x504240}}, {{0xE3000A01, 0}}, {{0xFCFFE7FF, 0xFFCF9FCF}}, {{0xE3001201, 0}},
    {{0xE3000C00, 0}}, {{0xE3001801, 0xC0}}, {{0xE2001E01, 1}}, {{0xDF000000, 0}}};
Gfx D_8011A350[6] = {{{0xE7000000, 0}}, {{0xE3001201, 0x2000}}, {{0xE3000C00, 0x80000}}, {{0xE3001801,
    0}}, {{0xE2001E01, 0}}, {{0xDF000000, 0}}};

// func_800A5DB0
void __playerShadow_drawBlob(Actor* actor)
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
    scale = character_getModelScale(actor->unk74_7) * (sp34 * actor->unk58);
    pos[1] = height;
    func_800F5680(actor->unk74_7, normal);
    func_800F1988(normal, &actor->rotation[0], &actor->rotation[1]);
    rot[0] = actor->rotation[0];
    rot[1] = actor->rotation[1];
    rot[2] = 0.0f;
    ml_vec3f_apply_scale(normal, 0);
    ml_vec3f_sum(actor->position, pos, normal);
    modelRender_setDepthMode(3);
    func_800DE448(actor->position, rot, scale, NULL, asset_load(ASSET_637_MODEL_SHADOW_1));
}

// Blits a rectangle of the offscreen shadow image to the screen with alpha, in texrect strips.
// func_800A5EC4
void __playerShadow_blit(Gfx **gfx, void *image, s32 x, s32 y, s32 width, s32 height, s32 alpha)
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
                gSPDisplayList(dl++, OS_K0_TO_PHYSICAL(D_8011A2F8));
                gDPSetBlendColor(dl++, 0, 0, 0, 1);
                gDPSetPrimColor(dl++, 0, 0, 0, 0, 0, (alpha << 7) / 255);
            } while (0);
            y_end = y + height;
            gDPSetTextureImage(dl++, G_IM_FMT_CI, G_IM_SIZ_8b, 304, osVirtualToPhysical(image));
            gDPSetTile(dl++, G_IM_FMT_CI, G_IM_SIZ_8b, (width + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            gDPSetTile(dl++, G_IM_FMT_CI, G_IM_SIZ_8b, (width + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            for (; y < y_end; y += strip_h) {
                if (y_end - y < strip_h) {
                    strip_h = y_end - y;
                }
                // Matching: these three have to share a line, and the rectangle has to be several.
                gDPLoadSync(dl++); gDPLoadTile(dl++, G_TX_LOADTILE, x << 2, y << 2, (x + width - 1) << 2, (y + strip_h - 1) << 2); gDPSetTileSize(dl++, G_TX_RENDERTILE, x << 2, y << 2, (x + width - 1) << 2, (y + strip_h - 1) << 2);
                {
                    Gfx *_g = dl++; _g->words.w0 = _SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL((x + width) * 4, 12, 12) | _SHIFTL((y + strip_h) * 4, 0, 12);
                    _g->words.w1 = _SHIFTL(0, 24, 3) | _SHIFTL(x * 4, 12, 12) | _SHIFTL(y * 4, 0, 12);
                }
                gImmp1(dl++, G_RDPHALF_1, _SHIFTL(x << 5, 16, 16) | _SHIFTL(y << 5, 0, 16));
                gImmp1(dl++, G_RDPHALF_2, _SHIFTL(0x400, 16, 16) | _SHIFTL(0x400, 0, 16));
            }
            gSPDisplayList(dl++, OS_K0_TO_PHYSICAL(D_8011A350));
            *gfx = dl;
        }
    }
}

void func_800A61D4(void)
{
    s32 sp28[4] = {0, 0, 0, 255};
    s32 sp18[4] = {0, 0, 0, 0};

    modelRender_setPrimAndEnvColors(sp28, sp18);
    modelRender_setDepthMode(3);
}

ActorData D_8011A3A0 = {MARKER_032_PLAYER_SHADOW, PROP_215_PLAYER_SHADOW, 0xFFFF, 1, NULL, func_800A6FF0, func_80102EC0, playerShadow_draw, 0, 0, 0.0f,
    0, 0, {{2048, 4}}, func_800A7088, NULL, 0, 0, playerShadow_setup, actor_new, {{-32768,
    2}}, NULL, NULL};

// Renders the projected shadow of the player (and backpack) into the offscreen image, then blits its screen bounds.
// func_800A6250
void playerShadow_drawProjected(Actor* shadow, f32* pos, f32* normal, f32* light_dir, s32 alpha)
{
    MtxF proj;
    MtxF rot_mtx;
    PlayerState *owner;
    ModelBin *model;
    ModelBin *base_model;
    f32 dot;
    s32 unk_0;
    f32 angle;
    f32 axis[3];
    union {
        MtxF matrix;
        u64 alignment;
    } tilt;
    AnimMtxList **unk_1;
    DbSkeleton *base_data;
    DbSkeleton *model_data;
    s32 i, j, k;

    owner = character_getPlayerState(shadow->unk74_7);
    // Matching: kept as a separate call; nesting it creates a hidden stack temp.
    i = character_getTransform(shadow->unk74_7);
    model = asset_load(_bapreload_entrypoint_1(i, &unk_0));
    base_model = func_80092B04(owner, 0);
    func_800F274C(&proj);
    dot = ml_vec3f_dot_product(light_dir, normal);
    // Reject a degenerate direction; limit shallow angles.
    if (dot < 0.01f)
        return;
    if (dot < 0.4f) {
        angle = ml_acosf_deg(0.4f);
        ml_vec3f_cross_product(axis, normal, light_dir);
        func_800F254C(&tilt.matrix, axis, angle);
        func_800F23D0(&tilt.matrix, light_dir, normal);
        dot = ml_vec3f_dot_product(light_dir, normal);
    }
    // Oblique projection onto the floor: I - normal * light_dir^T / dot.
    dot = 1.0f / dot;
    proj.m[0][0] = 1.0f - normal[0] * light_dir[0] * dot;
    proj.m[0][1] = -normal[0] * light_dir[1] * dot;
    proj.m[0][2] = -normal[0] * light_dir[2] * dot;
    proj.m[1][0] = -normal[1] * light_dir[0] * dot;
    proj.m[1][1] = 1.0f - normal[1] * light_dir[1] * dot;
    proj.m[1][2] = -normal[1] * light_dir[2] * dot;
    proj.m[2][0] = -normal[2] * light_dir[0] * dot;
    proj.m[2][1] = -normal[2] * light_dir[1] * dot;
    proj.m[2][2] = 1.0f - normal[2] * light_dir[2] * dot;
    mlMtxIdent();
    mlMtxRotYaw(player_getModelYaw(owner));
    mlMtxRotPitch(bapitch_get(owner));
    mlMtxRotRoll(baroll_get(owner));
    mlMtxGet(&rot_mtx);
    func_800F27D4(rot_mtx.m, proj.m, proj.m);
    // Select or transfer render data when the model differs from the base model.
    if (model != base_model) {
        if (unk_0)
            modelRender_setBoneTransformList(func_8008CA74(owner));
        else {
            unk_1 = func_800DF330();
            base_data = modelbin_getSkeleton(base_model);
            model_data = modelbin_getSkeleton(model);
            if (*unk_1) {
                func_800AE708(func_80092E80(owner), base_data, unk_1, model_data);
                func_800DF72C(*unk_1);
            }
        }
    } else
        func_800DF72C(func_80092E80(owner));
    func_800A06E8(owner);
    func_800DF540(&proj);
    func_800A61D4();
    {
        GraphicsBuffers *dl;
        dl = graphics_getGraphicsBuffer();
        // Pipe sync, select the offscreen image as color image, set up the fill pass.
        gDPPipeSync(dl->gfx++);
        gDPSetColorImage(dl->gfx++, G_IM_FMT_CI, G_IM_SIZ_8b, 304, OS_K0_TO_PHYSICAL(func_8001575C()));
        gDPPipelineMode(dl->gfx++, G_PM_NPRIMITIVE);
        gDPSetCycleType(dl->gfx++, G_CYC_FILL);
        gDPSetFillColor(dl->gfx++, 0xFFFEFFFE);
        gDPSetRenderMode(dl->gfx++, G_RM_NOOP, G_RM_NOOP2);
        gDPFillRectangle(dl->gfx++, 0, 0, 303, 227);
        func_800DE448(pos, 0, player_getModelScale(owner), 0, model);
        // Render the optional backpack through the same projection.
        if (func_80092738(owner)) {
            _babackpack_entrypoint_2(owner);
            func_800DF540(&proj);
            func_800A61D4();
            func_800DE448(pos, 0, _babackpack_get_scale(owner), 0,
                          _babackpack_entrypoint_1(owner));
        }
    }
    {
        GraphicsBuffers *dl;
        dl = graphics_getGraphicsBuffer();
        gDPPipeSync(dl->gfx++);
        gfx_setColorImageToTarget(&dl->gfx);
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
            radius = func_800B2354(modelbin_getVtxList(model)) * player_getModelScale(owner);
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
                func_800F23D0(&proj, corners[i], corners[i]);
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
            __playerShadow_blit(&dl->gfx, func_8001575C(), min_px[0], min_px[1],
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
        playerShadow_drawProjected(actor, arg1, normal, arg2, arg3);
    } else {
        ml_vec3f_copy(start, arg1);
        ml_vec3f_translate_scale(arg1, arg2, -2000.0f);
        if (!func_800C6A7C(start, arg1, normal, 0x20020)) {
            return TRUE;
        }
        playerShadow_drawProjected(actor, arg1, normal, arg2, arg3);
    }
    actor->unk7C_12 = TRUE;
    return TRUE;
}

// Draws up to two shadows from nearby point lights (distance fade), else one from the default light.
// func_800A6B24
void playerShadow_drawFromLights(Actor* shadow)
{
    s32 light;
    s32 count;
    f32 center[3];
    f32 radius, dist, factor;
    f32 dir[3], light_pos[3], light_range[3];
    s32 unk_0;
    s32 alpha;
    f32 default_pos[3], default_dir[3];
    if (shadow->position[1] - ((ShadowData*)shadow->actorData)->groundHeight > 2000.0f)
        return;
    radius = func_800F5BC4(shadow->unk74_7, center);
    ml_vec3f_add(center, shadow->position);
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
        func_800A69F0(shadow, light_pos, dir, alpha);
        count++;
    }
    if (!count) {
        ml_vec3f_clear(default_pos);
        ml_vec3f_assign_value(default_dir, 0, 1.0f, 0);
        func_800A69F0(shadow, default_pos, default_dir, 255);
    }
}

// func_800A6DAC
void playerShadow_draw(Actor* actor, GraphicsBuffers* gfx)
{
    if (func_800F6438(actor->unk74_7) && func_800F6640(actor->unk74_7) && func_800F6E80(actor->unk74_7)
        && !(character_getFloorProperties(actor->unk74_7) & 0x80000000)
        && (func_800F65D0(actor->unk74_7) || (actor->unk74_30 && (bs_getSplitStatus() < SPLIT_STATE_SPLIT
            || (character_getTransform(actor->unk74_7) == TRANSFORM_B_KAZOOIE && _character_findCharOfTransform(TRANSFORM_11_CLOCKWORK) != -1))))) {
        character_getCoords(actor->unk74_7, actor->position);
        ((ShadowData*)actor->actorData)->groundHeight = character_getGroundHeight(actor->unk74_7);
        if (actor->unk64_20) {
            __playerShadow_drawBlob(actor);
        } else {
            playerShadow_drawFromLights(actor);
        }
    }
}

// func_800A6EF4
void playerShadow_setup(Actor* actor)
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
    if ((demo_isActive() && demo_getState() != DEMO_2_ATTRACT) || func_800BCC84() || game_isMultiplayer() || func_800A946C() >= 2) {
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

void func_800A70B0(ActorMarker *arg0)
{
    actorMarker_mark_delete(arg0);
}

void func_800A70D0(ActorMarker *arg0, s32 arg1)
{
    actorList_getFromMarker(arg0)->unk74_7 = arg1;
}

void func_800A7108(ActorMarker *arg0, f32 arg1)
{
    actorList_getFromMarker(arg0)->unk58 = arg1;
}

void func_800A7130(ActorMarker *arg0, s32 arg1)
{
    actorList_getFromMarker(arg0)->unk64_16 = arg1;
}

ActorData* func_800A7168(void)
{
    return &D_8011A3A0;
}
