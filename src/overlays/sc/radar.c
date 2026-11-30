#include "common.h"

#include "ba/playerstate.h"
#include "core1/trig.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core1/init.h"
#include "ba/model.h"
#include "core2/bs/statemachine.h"
#include "core2/gameloop.h"
#include "core2/1E82660.h"
#include "core2/screenfade.h"
#include "core2/asset.h"
#include "core2/sprite/render.h"
#include "core2/character.h"


#define SCRADAR_SET_CYCLE_TYPE(pkt, type)                                                          \
    {                                                                                              \
        Gfx *_g = (Gfx *) pkt;                                                                     \
        _g->words.w0 = _SHIFTL(0xE3, 24, 8) | _SHIFTL(32 - G_MDSFT_CYCLETYPE - 2, 8, 8) |          \
                       _SHIFTL(2 - 1, 0, 8);                                                       \
        _g->words.w1 = (unsigned int) type;                                                        \
    }
#define SCRADAR_FOG_COLOR(pkt, r, g, b, a) \
gDPSetColor(pkt, G_SETFOGCOLOR, _SHIFTL(r, 24, 8) | _SHIFTL(g, 16, 8) | _SHIFTL(a, 0, 8) | _SHIFTL(b, 8, 8))
#define SCRADAR_TEXTURE_RECT(pkt, xl, yl, xh, yh, tile, s, t, dsdx, dtdy) \
{ \
        Gfx *_g = (Gfx *)pkt; \
        _g->words.w0 = _SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12); \
        _g->words.w1 = _SHIFTL(tile, 24, 3) | _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12); \
        gImmp1(pkt, 0xE1, _SHIFTL(s, 16, 16) | _SHIFTL(t, 0, 16)); \
        gImmp1(pkt, 0xF1, _SHIFTL(dsdx, 16, 16) | _SHIFTL(dtdy, 0, 16)); \
}
typedef struct {
    /* 0x0 */ f32 height;
    /* 0x4 */ s16 x;
    /* 0x6 */ s16 y;
    /* 0x8 */ u8 color[4];
    /* 0xC */ u8 kind;
    /* 0xD */ u8 player;
    /* 0xE */ u8 padE[0x2];
} RadarBlip;
typedef struct {
    /* 0x00 */ s32 origin[2];
    /* 0x08 */ u8 unk8;
    /* 0x0A */ s16 sprite_id;
    /* 0x0C */ s16 friend_count;
    /* 0x0E */ s16 enemy_count;
    /* 0x10 */ RadarBlip friends[6];
    /* 0x70 */ RadarBlip enemies[8];
} RadarView211;

void func_80800000_scradar(Gfx **gfx, s32 *origin, RadarBlip *blip);
void func_8080074C_scradar(u8 *output, u8 r, u8 g, u8 b);
s32 func_80800768_scradar(u32 player);
void func_808007D4_scradar(RadarBlip *blip, f32 *viewer_pos, f32 viewer_angle);
void scradar_entrypoint_0(void);
void scradar_entrypoint_1(Gfx **gfx);

RadarView211 B_80800E50_scradar[4];
s16 D_80800E30_scradar[6] = {ASSET_B81_SPRITE_HUD_NORMAL_EGG, ASSET_B81_SPRITE_HUD_NORMAL_EGG, ASSET_B81_SPRITE_HUD_NORMAL_EGG, ASSET_B81_SPRITE_HUD_NORMAL_EGG, ASSET_B84_SPRITE_HUD_GRENADE_EGG, ASSET_B83_SPRITE_HUD_FIRE_EGG};
u8 D_80800E3C_scradar[10][2] = {0x40, 0x60, 0x40, 0x60, 0x40, 0x60, 0x40, 0x60, 0x60, 0x80,
                                0x70, 0x90, 0x0,  0x0,  0x0,  0x0,  0x0,  0x0,  0x0,  0x0};

// Draws one blip (cross, dot, blinking cross, arrow with height marker) by kind.
void func_80800000_scradar(Gfx **gfx, s32 *origin, RadarBlip *blip)
{
    s32 screen_x;
    s32 screen_y;
    RadarBlip *data;

    data = blip;
    // Matching: `(*data).` is needed for the match, not `data->`.
    screen_x = (origin[0] + (*data).x) & ~3;
    screen_y = (origin[1] + (*data).y) & ~3;

    gDPPipeSync((*gfx)++);

    switch (data->kind) {
        case 0:
            SCRADAR_FOG_COLOR((*gfx)++, 0xFF, 0xFF, 0xFF, 0x80);

            SCRADAR_TEXTURE_RECT((*gfx)++, screen_x - 4, screen_y, screen_x + 8, screen_y + 4,
                                 G_TX_RENDERTILE, 0, 0, 0x100, 0x100);

            SCRADAR_TEXTURE_RECT((*gfx)++, screen_x, screen_y - 4, screen_x + 4, screen_y + 8,
                                 G_TX_RENDERTILE, 0, 0, 0x100, 0x100);
            break;

        case 1: {
            s32 alpha;
            alpha = data->color[3];

            SCRADAR_FOG_COLOR((*gfx)++, data->color[0] >> 2, data->color[1] >> 2,
                              data->color[2] >> 2, (alpha >> 1) + (alpha >> 2));

            SCRADAR_TEXTURE_RECT((*gfx)++, screen_x - 8, screen_y - 8, screen_x + 8, screen_y + 8,
                                 G_TX_RENDERTILE, 0, 0, 0x100, 0x100);

            gDPPipeSync((*gfx)++);

            SCRADAR_FOG_COLOR((*gfx)++, data->color[0], data->color[1],
                              data->color[2], alpha);

            SCRADAR_TEXTURE_RECT((*gfx)++, screen_x - 4, screen_y - 4, screen_x + 4, screen_y + 4,
                                 G_TX_RENDERTILE, 0, 0, 0x100, 0x100);
            break;
        }
        case 2:
            if (globalTimer_getTimeMasked(4) == 0) {
                break;
            }

            SCRADAR_FOG_COLOR((*gfx)++, data->color[0], data->color[1],
                              data->color[2], data->color[3]);

            SCRADAR_TEXTURE_RECT((*gfx)++, screen_x - 4, screen_y, screen_x + 8, screen_y + 4,
                                 G_TX_RENDERTILE, 0, 0, 0x100, 0x100);

            SCRADAR_TEXTURE_RECT((*gfx)++, screen_x, screen_y - 4, screen_x + 4, screen_y + 8,
                                 G_TX_RENDERTILE, 0, 0, 0x100, 0x100);
            break;

        case 4: {
            s32 offset;
            offset = (s32) (data->height * 8.0f);

            SCRADAR_FOG_COLOR((*gfx)++, 0, 0, 0, data->color[3] >> 1);

            SCRADAR_TEXTURE_RECT((*gfx)++, screen_x - 6, screen_y - 14, screen_x + 6, screen_y + 14,
                                 G_TX_RENDERTILE, 0, 0, 0x100, 0x100);

            SCRADAR_TEXTURE_RECT((*gfx)++, screen_x - 10, screen_y + offset - 6, screen_x + 10,
                                 screen_y + offset + 6, G_TX_RENDERTILE, 0, 0, 0x100, 0x100);

            gDPPipeSync((*gfx)++);
        }
        case 3: {
            s32 offset;
            offset = (s32) (data->height * 8.0f);

            SCRADAR_FOG_COLOR((*gfx)++, data->color[0], data->color[1],
                              data->color[2], data->color[3]);

            SCRADAR_TEXTURE_RECT((*gfx)++, screen_x - 2, screen_y - 10, screen_x + 2, screen_y + 10,
                                 G_TX_RENDERTILE, 0, 0, 0x100, 0x100);

            SCRADAR_TEXTURE_RECT((*gfx)++, screen_x - 6, screen_y + offset - 2, screen_x + 6,
                                 screen_y + offset + 2, G_TX_RENDERTILE, 0, 0, 0x100, 0x100);
        }
    }
}

void func_8080074C_scradar(u8 *output, u8 r, u8 g, u8 b)
{
    output[0] = r;
    output[1] = g;
    output[2] = b;
}

// Blip kind: 3/4 for special forms (character 0xC/6), 2 for state 0x20, else 1.
s32 func_80800768_scradar(u32 player)
{
    switch (character_getTransform(player)) {
        case 0xC:
            return 3;
        case 6:
            return 4;
    }
    if (bs_currentStateHasFlag(character_getPlayerState(player), 0x20)) {
        return 2;
    }
    return 1;
}

// Computes blip position relative to the viewer, distance capped at 5000 and scaled by 0.01.
void func_808007D4_scradar(RadarBlip *blip, f32 *viewer_pos, f32 viewer_angle)
{
    s32 player;
    f32 rel_pos[3];
    f32 dist;
    f32 value;

    player = blip->player;
    character_getCoords(player, rel_pos);
    ml_getdiff_vec3f(rel_pos, viewer_pos, rel_pos);
    dist = sqrtf(rel_pos[0] * rel_pos[0] + rel_pos[2] * rel_pos[2]);
    value = ml_normalizeAngle_f(func_80013B70(rel_pos[0], rel_pos[2], dist) - viewer_angle);
    if (dist > 5000.0f) {
        dist = 5000.0f;
    }
    dist *= 0.01f;
    blip->x = -ml_sin2f_deg(value) * dist;
    blip->y = -ml_cachedCos2f() * dist;
    blip->kind = func_80800768_scradar(player);
    switch (blip->kind) {
        case 1:
        case 2:
            value = 0.0f;
            break;
        case 3:
        case 4:
            value = ml_clamp_abs_f(rel_pos[1] * 0.001f, 1.0f);
            break;
        default:
            value = 0.0f;
            break;
    }
    blip->height = value;
}

// Builds per-viewport blip lists (friendly up to 6, others up to 8).
void scradar_entrypoint_0(void)
{
    s32 view_count;
    s32 special_form = 0;
    s32 team;
    s32 view_idx;
    RadarView211 *view;
    s32 player;
    s32 viewer;
    u8 shade;
    RadarBlip *icon;
    f32 viewer_angle;
    s32 vp_x;
    s32 vp_y;
    s32 vp_w;
    s32 vp_h;
    f32 viewer_pos[3];
    RadarView211 *cur_view;
    s32 k;
    s32 unk_0;

    view_count = func_800A946C();
    if (func_80800768_scradar(0) == 4) {
        special_form = 1;
    }
    for (viewer = 0; viewer < view_count; viewer++) {
        team = _gcstatusDll_entrypoint_16(viewer);
        B_80800E50_scradar[viewer].friend_count = 1;
        B_80800E50_scradar[viewer].sprite_id = D_80800E30_scradar[team];
        B_80800E50_scradar[viewer].enemy_count = 0;
        B_80800E50_scradar[viewer].unk8 = D_80800E3C_scradar[team][special_form];
    }
    for (player = 0; player < 8; player++) {
        if (func_800F6438(player)) {
            viewer = func_800A940C(player);
            team = _gcstatusDll_entrypoint_16(viewer);
            shade = func_80092258(character_getPlayerState(player));
            for (view_idx = 0; view_idx < view_count; view_idx++) {
                view = &B_80800E50_scradar[view_idx];
                if (_gcstatusDll_entrypoint_16(view_idx) == team) {
                    if (view_idx == viewer && func_800A9420(player)) {
                        icon = &view->friends[0];
                        icon->color[3] = 0xC0;
                    } else {
                        icon = view->friends + view->friend_count++;
                        icon->color[3] = 0x60;
                    }
                } else {
                    icon = view->enemies + view->enemy_count++;
                    icon->color[3] = shade;
                }
                icon->player = player;
            }
        }
    }
    for (viewer = 0; viewer < view_count; viewer++) {
        cur_view = B_80800E50_scradar + viewer;
        func_800A8A04(viewer, &vp_x, &vp_y, &vp_w, &vp_h);
        cur_view->origin[0] = (vp_w + vp_x - 25) << 2;
        cur_view->origin[1] = (vp_h + vp_y - 19) << 2;
        if (cur_view->friend_count) {
            cur_view->friends[0].x = 0;
            cur_view->friends[0].y = 0;
            cur_view->friends[0].kind = 0;
            icon = &cur_view->friends[0];
            character_getCoords(cur_view->friends[0].player, viewer_pos);
            viewer_angle = character_getYaw(icon->player) + 180.0f;
            for (k = 1; k < cur_view->friend_count; k++) {
                icon = cur_view->friends + k;
                func_808007D4_scradar(icon, viewer_pos, viewer_angle);
                func_8080074C_scradar(icon->color, 255, 255, 255);
            }
            for (k = 0; k < cur_view->enemy_count; k++) {
                func_8080074C_scradar((cur_view->enemies + k)->color, 255, 32, 32);
                func_808007D4_scradar(cur_view->enemies + k,
                                      viewer_pos, viewer_angle);
            }
        }
    }
}

// Draws the radar background and blips for every viewport.
void scradar_entrypoint_1(Gfx **gfx)
{
    RadarView211 *view;
    s32 view_count;
    s32 i;
    s32 j;
    GraphicsBuffers *fb;
    view_count = func_800A946C();
    for (i = 0; i < view_count; i++) {
        view = &B_80800E50_scradar[i];
        if (view->friend_count) {
            func_800E253C(1.25f);
            func_800E257C(view->unk8);
            func_800E2434(1);
            fb = graphics_getGraphicsBuffer();
            draw_2D_Image(fb, asset_load(view->sprite_id), 0, view->origin);
        }
    }
    func_800B9990(gfx);
    for (i = 0; i < view_count; i++) {
        if (B_80800E50_scradar[i].friend_count) {
            view = &B_80800E50_scradar[i];
            for (j = 0; j < view->friend_count; j++) {
                func_80800000_scradar(gfx, view->origin,
                                      view->friends + j);
            }
            for (j = 0; j < view->enemy_count; j++) {
                func_80800000_scradar(gfx, view->origin,
                                      view->enemies + j);
            }
        }
    }
    gDPPipeSync((*gfx)++);
    SCRADAR_SET_CYCLE_TYPE((*gfx)++, G_CYC_2CYCLE);
}
