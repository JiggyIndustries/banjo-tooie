#include "common.h"
#include "core1/trig.h"
#include "core2/time.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "core2/mlscalar.h"
#include "core2/mlangle.h"
#include "core2/mlmtxf.h"
#include "core2/rand.h"
#include "ch/light/fader.h"
#include "core1/init.h"
#include "core1/joy.h"
#include "ba/activeplayer.h"
#include "core2/gameloop.h"
#include "core2/particle/particleupdate.h"
#include "core2/screenfade.h"
#include "core2/particle/particle.h"
#include "core2/gccube.h"
#include "core2/gc/dialog.h"
#include "core2/sfx/source.h"
#include "core2/vtx/gclights.h"
#include "core2/gamestate.h"
#include "core2/asset.h"
#include "core2/timescore.h"
#include "core2/sprite/render.h"
#include "core2/cubeprop.h"
#include "core2/map/gsworld.h"
#include "ba/playerapi.h"
#include "core2/character.h"
#include "core2/actor_array.h"
#include "core2/actorevent.h"
#include "core2/actordraw.h"
#include "core2/actoranim.h"
#include "core2/actorrotation.h"
#include "core2/actormodel.h"
#include "core2/actorlist.h"
#include "core2/actorrespawn.h"
#include "core2/actorlayer.h"
#include "core2/actorplayer.h"
#include "core2/nc/camera_nodemanager.h"
#include "core2/nc/camaim.h"
#include "gc/dialogcamera.h"
#include "pl/camera.h"
#include "su/baddieDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefade.h"
#include "su/baddielink.h"
#include "su/baddiemarker.h"
#include "su/baddievolume.h"
#include "su/subgame.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ f32 unk1C;
} EvilspiritData;

#define EVILSPIRIT_DATA(a) ((EvilspiritData *) (a)->actorData)

#define TEXTURE_RECT48(pkt, xl, yl, xh, yh)                                                        \
    {                                                                                              \
        Gfx *_g = (Gfx *) (pkt);                                                                   \
        _g->words.w0 = _SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL(xh, 12, 12) | _SHIFTL(yh, 0, 12);       \
        _g->words.w1 = _SHIFTL(xl, 12, 12) | _SHIFTL(yl, 0, 12);                                   \
        gImmp1(pkt, 0xE1, 0);                                                                      \
        gImmp1(pkt, 0xF1, 0x01000100);                                                             \
    }
extern void event_setFloat(f32);
typedef struct {
    /* 0x00 */ BaddieLink unk0;
    /* 0x08 */ s16 count;
    /* 0x0A */ s16 cur;
    /* 0x0C */ ActorMarker *targets[12];
    /* 0x3C */ s16 unk3C;
    /* 0x3E */ u8 pad3E[2];
    /* 0x40 */ SubGame unk40;
} EvilspiritMem;
void func_808012CC_chevilspirit(Actor *actor);
int func_80801840_chevilspirit(Actor *actor);
int func_808018DC_chevilspirit(Actor *actor);
void func_80801534_chevilspirit(Actor *actor);
void func_808007B4_chevilspirit(Actor *actor, GraphicsBuffers *gfx);
void func_80800E20_chevilspirit(Actor *actor, GraphicsBuffers *gfx, s32 *pos);
s32 func_80800F8C_chevilspirit(Actor *actor);
void func_80801344_chevilspirit(Actor *actor);
void __chevilspirit_updateAttachPoint(Actor *actor);
s32 func_808015E0_chevilspirit(Actor *param_0, f32 param_1);
s32 func_80801988_chevilspirit(Actor *actor, ActorMarker *target_link, s32 skip_sound);
int func_80801A6C_chevilspirit(Actor *actor, s32 arg);
void func_80801B00_chevilspirit(Actor *actor, Actor *target, s32 arg);
void func_80801C04_chevilspirit(Actor *actor);
void func_80801E18_chevilspirit(Actor *actor);
s32 func_80801EC4_chevilspirit(Actor *actor);
void func_80802024_chevilspirit(Actor *actor, s32 dialog_id, s32 arg);
void func_80802090_chevilspirit(Actor *actor, s16 *script);
void func_80800A4C_chevilspirit(Actor *param_0, GraphicsBuffers *param_1, s32 *param_2, f32 *param_3,
                                Actor *param_4, f32 param_5, u8 *param_6);
void func_808013DC_chevilspirit(Actor *actor);
void func_80801F1C_chevilspirit(Actor *actor, s32 dialog_id, s32 arg);
void func_80802118_chevilspirit(Actor *actor);
s32 func_80801684_chevilspirit(Actor *actor);
void func_808015A4_chevilspirit(Actor *actor);
void func_80801398_chevilspirit(Actor *actor);
void func_80800BFC_chevilspirit(Actor *actor, GraphicsBuffers *gfx, s32 *center, s16 *offset, u8 *color);

void func_80800104_chevilspirit(Actor *actor);
void func_80800718_chevilspirit(Actor *actor, GraphicsBuffers *gfx);
void func_808005B4_chevilspirit(Actor *actor);
void func_8080000C_chevilspirit(Actor *actor);
s32 func_808005EC_chevilspirit(Actor *actor, s32 msg, s32 data);

f32 D_808021D0_chevilspirit[4] = {135.0f, 120.0f, 135.0f, 40.0f};
s16 D_808021E0_chevilspirit[6] = {0x13, SFX_4EA_EVIL_SPIRIT_POSSESS, 0xD, 0xF3, 0x10C, 0x0};
s16 D_808021EC_chevilspirit[6] = {0x13, SFX_4EB_EVIL_SPIRIT_LEAVE, 0xD, 0xF3, 0x10C, 0x0};
ActorAnimation D_808021F8_chevilspirit[15] = {
    {0.0f, 0, 0},
    {5.0f, ASSET_49B_ANIM_EVIL_SPIRIT_IDLE, 1},
    {5.0f, ASSET_49B_ANIM_EVIL_SPIRIT_IDLE, 1},
    {5.0f, ASSET_49B_ANIM_EVIL_SPIRIT_IDLE, 1},
    {5.0f, ASSET_49B_ANIM_EVIL_SPIRIT_IDLE, 1},
    {5.0f, ASSET_49B_ANIM_EVIL_SPIRIT_IDLE, 1},
    {5.0f, ASSET_49B_ANIM_EVIL_SPIRIT_IDLE, 1},
    {5.0f, ASSET_49B_ANIM_EVIL_SPIRIT_IDLE, 1},
    {5.0f, ASSET_49B_ANIM_EVIL_SPIRIT_IDLE, 1},
    {5.0f, ASSET_3EF_ANIM_EVIL_SPIRIT_IDLE_2, 1},
    {5.0f, ASSET_3EF_ANIM_EVIL_SPIRIT_IDLE_2, 1},
    {5.0f, ASSET_49B_ANIM_EVIL_SPIRIT_IDLE, 1},
    {5.0f, ASSET_49B_ANIM_EVIL_SPIRIT_IDLE, 1},
    {5.0f, ASSET_3EF_ANIM_EVIL_SPIRIT_IDLE_2, 1},
    {5.0f, ASSET_3EF_ANIM_EVIL_SPIRIT_IDLE_2, 1},
};
ActorData D_80802270_chevilspirit = {MARKER_18A_EVIL_SPIRIT, PROP_153_EVIL_SPIRIT, ASSET_90F_MODEL_EVIL_SPIRIT, 1, D_808021F8_chevilspirit, func_80800104_chevilspirit, func_80105834,
    func_80800718_chevilspirit, 0, 0, 0.0f, 0, 0, {{2048, 4352}}, func_808005B4_chevilspirit,
    NULL, 0x58, 0, func_8080000C_chevilspirit, actor_new, {{-32768, 1026}}, func_808005EC_chevilspirit,
    NULL};
s16 D_808022B8_chevilspirit[8] = {0x13, SFX_4EE_DISAPPEAR, 0x1B, 0xD, 0xF3, 0x10C, 0x0, 0x0};
s16 D_808022C8_chevilspirit[6] = {0x13, SFX_4ED_APPEAR, 0xD, 0xF3, 0x10C, 0x0};
u8 D_808022D4_chevilspirit[4] = {0xFF, 0x0, 0x0, 0xFF};
u8 D_808022D8_chevilspirit[4] = {0xFF, 0xFF, 0x0, 0xFF};
u8 D_808022DC_chevilspirit[4] = {0xFF, 0xFF, 0xFF, 0xFF};
u16 D_808022E0_chevilspirit[2] = {MAP_15F_CK_QUIZ, 0x0};
u16 D_808022E4_chevilspirit[2] = {MAP_15F_CK_QUIZ, MAP_AF_SM_SPIRAL_MOUNTAIN};
s16 D_808022E8_chevilspirit[6] = {19, SFX_4EC_EVIL_SPIRIT_RETURN, 13, 294, 320, 0};
s16 D_808022F4_chevilspirit[22] = {21, 25, 153, 34, 40, 51, 15, 20, 22, 4096, 43, 51, 102, 44, 0, 70, 0, 0, 90, 0, 0, 0};
s32 D_80802320_chevilspirit[3] = {0xFF, 0x60, 0x20};
s32 D_8080232C_chevilspirit[3] = {0xFF, 0x80, 0x20};
Vec2f D_80802338_chevilspirit[3] = {{0.0f, 0.0f}, {0.5f, 1.0f}, {1.0f, 0.0f}};
s16 D_80802350_chevilspirit[8] = {19, SFX_4EE_DISAPPEAR, 13, 243, 268, 0, 0, 0};

ActorData* chevilspirit_entrypoint_0(void)
{
    return &D_80802270_chevilspirit;
}
void func_8080000C_chevilspirit(Actor *actor)
{
    EvilspiritMem *state;

    state = actor_getAdditionalMem(actor, 0);
    if (func_80800F8C_chevilspirit(actor)) {
        _subaddieDll_entrypoint_0(actor);
        func_8010A828(actor, 9);
    }
    func_80801344_chevilspirit(actor);
    ml_vec3f_copy(actor->position, EVILSPIRIT_DATA(actor)->unk0);
    actor->unk58 = rand_fBounded(5.0f, 8.0f);
    _subaddielink_entrypoint_0(&state->unk0);
    EVILSPIRIT_DATA(actor)->unkC = 0;
    if (func_800EA068(16)) {
        // Digger Tunnel, flag 0x38 not set yet (first sight).
        if (map_getCurrent() == MAP_141_SM_DIGGER_TUNNEL && !flag_getValue(FLAG_038_DIALOG_SM_BOTTLES_REVENGE_DIGGER_TUNNEL)) {
            func_80102424(actor, 2);
            actor->unk58 = 3.0f;
        } else {
            func_80102424(actor, 3);
            actor->unk58 = 2.0f;
        }
    }
}

void func_80800104_chevilspirit(Actor *actor)
{
    EvilspiritMem *state;
    s32 timer_done;

    state = actor_getAdditionalMem(actor, 0);
    switch (actor->unk70_10) {
        case 1:
            func_80801344_chevilspirit(actor);
            func_808012CC_chevilspirit(actor);
            break;
        case 2:
            func_80801344_chevilspirit(actor);
            if (func_800DB9B0()) {
                flag_setValueTrue(FLAG_038_DIALOG_SM_BOTTLES_REVENGE_DIGGER_TUNNEL);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_15CA_DIALOG_EVIL_SPIRIT_BOTTLES_REVENGE_DIGGER_TUNNEL, 0x44, 0, ZOOMBOX_SPRITE_BB_EVIL_SPIRIT);
                func_80102424(actor, 3);
            }
            break;
        case 3:
            func_80801344_chevilspirit(actor);
            if (timer_reachedZero(&actor->unk58)) {
                s32 light = EVILSPIRIT_DATA(actor)->unkC;

                if (light) {
                    EVILSPIRIT_DATA(actor)->unkC = _chlightfader_entrypoint_1(light, 1.0f, 2);
                }
                func_80802090_chevilspirit(actor, D_808022B8_chevilspirit);
                _subaddiefade_entrypoint_3(actor);
                func_8010A828(actor, 0xC);
                func_80102424(actor, 4);
                flag_setValueFalse(FLAG2_6A7_EVIL_SPIRIT_ACTIVE);
            }
            break;
        case 4:
            func_801078DC(actor, &state->unk3C);
            break;
        case 5:
            if (func_800C9510()) {
                func_80801A6C_chevilspirit(actor, 0);
            } else if (!func_80801840_chevilspirit(actor) ||
                       !func_80801EC4_chevilspirit(actor)) {
                func_80102424(actor, 8);
            } else {
                func_808015A4_chevilspirit(actor);
            }
            break;
        case 6:
            func_80116088(func_80110014(func_8008FFE8()), actor->position);
            if (func_800C9510()) {
                func_80801A6C_chevilspirit(actor, 0);
            } else if (!func_80801840_chevilspirit(actor)) {
                func_80102424(actor, 7);
                EVILSPIRIT_DATA(actor)->unk10 = 1.5f;
            } else if (!func_80801EC4_chevilspirit(actor) &&
                       func_80801A6C_chevilspirit(actor, 3)) {
                func_80802090_chevilspirit(actor, D_808021EC_chevilspirit);
                func_80102424(actor, 8);
                EVILSPIRIT_DATA(actor)->unk10 = 1.5f;
            } else if (!func_808018DC_chevilspirit(actor)) {
                func_80802090_chevilspirit(actor, D_808021EC_chevilspirit);
                func_80102424(actor, 8);
                EVILSPIRIT_DATA(actor)->unk10 = 1.5f;
            } else {
                func_80801684_chevilspirit(actor);
                func_80801398_chevilspirit(actor);
            }
            break;
        case 7:
            if (!globalTimer_getTimeMasked(7)) {
                func_8010297C(actor, actor->unk54, 40.0f, 60.0f);
            }
            func_80102BF8(actor, 0.2f, 15.0f, 1200.0f);
            if (timer_reachedZero(&EVILSPIRIT_DATA(actor)->unk10)) {
                func_80802090_chevilspirit(actor, D_808021EC_chevilspirit);
                func_80102424(actor, 8);
            }
            func_808012CC_chevilspirit(actor);
            break;
        case 8:
            func_80801534_chevilspirit(actor);
            func_808012CC_chevilspirit(actor);
            break;
        case 10:
            func_801078DC(actor, &state->unk3C);
            if (_subaddiefade_entrypoint_0(actor) == 0) {
                func_80802090_chevilspirit(actor, D_808022C8_chevilspirit);
                func_80103140(actor, ASSET_90F_MODEL_EVIL_SPIRIT, actor->unk0->unk16);
                func_80102424(actor, 0xB);
                _subaddiefade_entrypoint_2(actor);
            }
            break;
        case 11:
            func_801078DC(actor, &state->unk3C);
            if (_subaddiefade_entrypoint_0(actor) == 0xFF) {
                func_80102424(actor, 0xC);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_15CB_DIALOG_EVIL_SPIRIT_BOTTLES_REVENGE_INSTRUCTIONS, 6, actor->position, ZOOMBOX_SPRITE_BB_EVIL_SPIRIT);
            }
            break;
        case 13:
            timer_done = timer_reachedZero_dupe(&actor->unk58);
            if (func_8010D23C()) {
                actor->unk54 = func_8010CD28(actor);
                func_80102BF8(actor, 0.2f, 15.0f, 1200.0f);
            }
            if (timer_done && func_8010CAC0(actor->position, 500)) {
                _subaddiedialog_entrypoint_11(actor->unk0, rand_iBounded(0, 4) + 0x15C6, 0x44,
                                              actor->position, ZOOMBOX_SPRITE_BB_EVIL_SPIRIT);
                func_80102424(actor, 0xE);
            }
            break;
        case 14:
            if (func_8010D23C()) {
                actor->unk54 = func_8010CD28(actor);
                func_80102BF8(actor, 0.2f, 15.0f, 1200.0f);
            }
    }
    func_80801E18_chevilspirit(actor);
    func_80802118_chevilspirit(actor);
}

void func_808005B4_chevilspirit(Actor *actor)
{
    s32 *slot = &EVILSPIRIT_DATA(actor)->unkC;
    if (*slot != 0) {
        func_800C8B84(EVILSPIRIT_DATA(actor)->unkC);
        EVILSPIRIT_DATA(actor)->unkC = 0;
    }
}

s32 func_808005EC_chevilspirit(Actor *actor, s32 msg, s32 data)
{
    EvilspiritMem *state;

    state = actor_getAdditionalMem(actor, 0);
    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80801F1C_chevilspirit(actor, ((s16 *) &data)[0], ((s16 *) &data)[1]);
            break;
        case EVENT_2F_ACTOR_DIALOG_EVENT:
            func_80802024_chevilspirit(actor, ((s16 *) &data)[0], ((s16 *) &data)[1]);
            break;
        case EVENT_95_ACTOR_SPAWNED:
            func_80801C04_chevilspirit(actor);
            break;
        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(actor);
            break;
        case EVENT_57_DIALOG_CAMERA_REQUEST:
            return _susubgame_entrypoint_3(actor, &state->unk40, data & 0xFFFF,
                                           (data & 0xFFFF0000) >> 16);
        case EVENT_52_DIALOG_CAMERA_FRAMING:
            _gcdialogcamera_entrypoint_3(D_808021D0_chevilspirit, actor->scale);
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80800718_chevilspirit(Actor *actor, GraphicsBuffers *gfx)
{
    s32 saved_flag;

    switch (func_800EB854()) {
        case 0:
        case 2:
            saved_flag = actor->unk0->unk12_0;
            actor->unk0->unk12_0 = 0;
            actor_drawWithPreDraw(actor, actor_sendPreDrawEvent);
            actor->unk0->unk12_0 = saved_flag;
            break;
        case 3:
            func_808007B4_chevilspirit(actor, gfx);
    }
}

// Draws the radar of nearby enemies.
void func_808007B4_chevilspirit(Actor *actor, GraphicsBuffers *gfx)
{
    s32 unk_0;
    s32 unk_1;
    s32 unk_2;
    s32 unk_3;
    s32 iter;
    s32 radar_pos[3];
    f32 player_pos[3];
    f32 unk_4[3];
    f32 rotation[3];
    s32 player;
    EvilspiritMem *state;
    Actor *selected;
    ActorMarker *selected_link;
    Actor *target;
    state = actor_getAdditionalMem(actor, 0);
    if (!func_800DB9B0()) {
        player = character_getActiveIndex();
        character_getCoords(player, player_pos);
        func_8010FFB0(character_getCamera(player), unk_4, rotation);
        func_800A8A04(func_800A89F8(), &unk_0, &unk_1, &unk_2, &unk_3);
        radar_pos[0] = (unk_2 + unk_0 - 25) << 2;
        radar_pos[1] = (unk_3 + unk_1 - 21) << 2;
        func_800E253C(1.5f);
        func_800E257C((actor->alpha * 96) >> 8);
        func_800E2434(1);
        draw_2D_Image(gfx, asset_load(ASSET_B81_SPRITE_HUD_NORMAL_EGG), 0, radar_pos);
        func_800B9990(&gfx->gfx);
        func_80800E20_chevilspirit(actor, gfx, radar_pos);
        selected = 0;
        if (state->count >= 2) {
            selected_link = state->targets[state->cur];
            if (selected_link && func_801069A4(selected_link)) {
                selected = actorList_getFromMarker(selected_link);
            }
        }
        for (target = actorList_getLast(&iter); target;
             target = actorList_getNext(&iter)) {
            if (target->unk64_24) {
                func_80800A4C_chevilspirit(actor, gfx, radar_pos, player_pos, target, rotation[1],
                                           selected == target ? D_808022D8_chevilspirit
                                                                : D_808022DC_chevilspirit);
            }
        }
        target = _subaddielink_entrypoint_4(&state->unk0);
        if (target) {
            func_80800A4C_chevilspirit(actor, gfx, radar_pos, player_pos, target, rotation[1],
                                       D_808022DC_chevilspirit);
        }
        func_80800A4C_chevilspirit(actor, gfx, radar_pos, player_pos, actor, rotation[1],
                                   D_808022D4_chevilspirit);
        gDPPipeSync(gfx->gfx++);
        gDPSetCycleType(gfx->gfx++, G_CYC_2CYCLE);
    }
}

// Draws one radar blip if the actor is in range.
void func_80800A4C_chevilspirit(Actor *actor, GraphicsBuffers *gfx, s32 *center, f32 *player_pos,
                                Actor *target, f32 yaw, u8 *color)
{
    f32 delta[3];
    f32 dist;
    f32 angle;
    s16 offset[2];
    ml_getdiff_vec3f(delta, player_pos, target->position);
    delta[1] = 0.0f;
    dist = delta[0] * delta[0] + delta[2] * delta[2];
    if (dist >= 4000000.0f) {
        return;
    }
    dist = sqrtf(dist);
    angle = func_80013B70(delta[0], delta[2], dist) - yaw;
    angle = ml_normalizeAngle_f(angle);
    color[3] = (u8) ml_map_f(dist, 1600.0f, 2000.0f, 255.0f, 0.0f);
    if (color[3]) {
        dist *= 0.025f;
        offset[0] = (s16) (s32) (-ml_sin2f_deg(angle) * dist);
        offset[1] = (s16) (s32) (-ml_cachedCos2f() * dist);
        func_80800BFC_chevilspirit(actor, gfx, center, offset, color);
    }
}

void func_80800BFC_chevilspirit(Actor *actor, GraphicsBuffers *gfx, s32 *center, s16 *offset,
                                u8 *color)
{
    s32 x;
    s32 y;
    s32 alpha;

    x = (center[0] + offset[0]) & 0xFFFC;
    y = (center[1] + offset[1]) & 0xFFFC;
    gDPPipeSync(gfx->gfx++);
    alpha = (actor->alpha * color[3]) >> 8;
    gDPSetFogColor(gfx->gfx++, color[0] >> 2, color[1] >> 2, color[2] >> 2,
                   (alpha >> 1) + (alpha >> 2));
    TEXTURE_RECT48(gfx->gfx++, x - 8, y - 8, x + 8, y + 8);
    gDPPipeSync(gfx->gfx++);
    gDPSetFogColor(gfx->gfx++, color[0], color[1], color[2], alpha);
    TEXTURE_RECT48(gfx->gfx++, x - 4, y - 4, x + 4, y + 4);
}

void func_80800E20_chevilspirit(Actor *actor, GraphicsBuffers *gfx, s32 *pos)
{
    s32 x;
    s32 y;
    u32 state;

    state = actor->unk70_10;
    if (state != 1 && state != 2 && state != 3) {
        x = pos[0] & ~3;
        y = pos[1] & ~3;
        gDPPipeSync(gfx->gfx++);
        gDPSetFogColor(gfx->gfx++, 255, 255, 255, (actor->alpha << 7) >> 8);
        gSPTextureRectangle(gfx->gfx++, x - 4, y, x + 8, y + 4, 0, 0, 0, 0x100, 0x100);
        gSPTextureRectangle(gfx->gfx++, x, y - 4, x + 4, y + 8, 0, 0, 0, 0x100, 0x100);
    }
}

// Bottles' Revenge only, and never in the Tower of Tragedy quiz.
s32 func_80800F8C_chevilspirit(Actor *actor)
{
    s32 i;
    s32 map = map_getCurrent();

    if (game_isBottlesRevenge() == 0) {
        return 0;
    }

    for (i = 0; i < 1; i++) {
        if (map == D_808022E0_chevilspirit[i]) {
            return 0;
        }
    }
    return 1;
}

s32 func_80800FF8_chevilspirit(Actor *actor)
{
    s32 map = map_getCurrent();
    s32 i;
    for (i = 0; i < 2; i++) {
        if (map == D_808022E4_chevilspirit[i]) {
            return 1;
        }
    }
    return 0;
}

// Returns the link of the nearest enemy; if fill_list is set, also builds the sorted target list.
ActorMarker *func_8080104C_chevilspirit(Actor *actor, s32 fill_list)
{
    Cube **cube_ids;
    EvilspiritMem *list;
    ActorMarker_2 *cube_entry;
    ActorMarker_2 *cube_end;
    ActorMarker *link;
    Actor *enemy;
    f32 player_pos[3];
    Actor *nearest;
    f32 dist_sq;
    f32 nearest_dist_sq;
    s32 i;
    s32 j;
    ActorMarker *swap;
    list = actor_getAdditionalMem(actor, 0);
    func_8010D254(player_pos);
    nearest = NULL;
    nearest_dist_sq = 3.4028235e38f;
    cube_ids = func_800BE444(player_pos);
    list->count = 0;
    for (; *cube_ids; cube_ids++) {
        cube_entry = func_800E9E88(*cube_ids);
        cube_end = func_800E9EB4(*cube_ids);
        for (; cube_entry < cube_end; cube_entry++) {
            if (cube_entry->unkA_0) {
                link = cube_entry->unk0;
                if (link->unk18_16) {
                    enemy = actorList_getFromMarker(link);
                    if (enemy->unk64_24 && !func_801072A8(enemy)) {
                        dist_sq = ml_vec3f_distance_sq(player_pos, enemy->position);

                        if (dist_sq < func_800BDC5C() * func_800BDC5C()) {
                            if (dist_sq < nearest_dist_sq) {
                                nearest = enemy;
                                nearest_dist_sq = dist_sq;
                            }
                            if (fill_list) {
                                list->targets[list->count] = link;
                                list->count++;
                            }
                        }
                    }
                }
            }
        }
    }
    if (fill_list) {
        // Insertion sort of the collected links.
        for (i = 1; i < list->count; i++) {
            j = i;

            while (j > 0 &&
                   (s32) list->targets[j]->unk18_5 <
                       (s32) list->targets[j - 1]->unk18_5) {
                swap = list->targets[j];
                list->targets[j] = list->targets[j - 1];
                list->targets[j - 1] = swap;
                j--;
            }
        }
    }
    return nearest ? nearest->unk0 : NULL;
}

void func_808012CC_chevilspirit(Actor *actor)
{
    if (!globalTimer_getTimeMasked(3) && !func_800C954C() && func_80801EC4_chevilspirit(actor)) {
        ActorMarker *target = func_8080104C_chevilspirit(actor, 0);
        if (target != NULL && func_80801988_chevilspirit(actor, target, 0) != 0) {
            func_80102424(actor, 5);
        }
    }
}

void func_80801344_chevilspirit(Actor *actor)
{
    func_8008FE94(5, EVILSPIRIT_DATA(actor)->unk0);
    EVILSPIRIT_DATA(actor)->unk0[1] += 100.0f;
    actor->unk54 = activePlayer_getYaw();
    func_808013DC_chevilspirit(actor);
}

void func_80801398_chevilspirit(Actor *actor)
{
    if (_subaddielink_entrypoint_4(actor_getAdditionalMem(actor, 0)) != 0) {
        __chevilspirit_updateAttachPoint(actor);
        func_808013DC_chevilspirit(actor);
    }
}

void func_808013DC_chevilspirit(Actor *actor)
{
    actor->position[0] += 0.3f * (EVILSPIRIT_DATA(actor)->unk0[0] - actor->position[0]);
    actor->position[1] += 0.3f * (EVILSPIRIT_DATA(actor)->unk0[1] - actor->position[1]);
    actor->position[2] += 0.3f * (EVILSPIRIT_DATA(actor)->unk0[2] - actor->position[2]);
    func_80102BF8(actor, 0.2f, 15.0f, 1200.0f);
}

// func_80801458_chevilspirit
void __chevilspirit_updateAttachPoint(Actor *actor)
{
    Actor *linked;
    linked = _subaddielink_entrypoint_4(actor_getAdditionalMem(actor, 0));
    event_setFloat(func_8010CD28(actor));
    if (event_sendToActor(linked, EVENT_97_EVIL_SPIRIT_ATTACH_POINT, 0) <= 0) {
        ml_vec3f_copy(EVILSPIRIT_DATA(actor)->unk0, linked->position);
        EVILSPIRIT_DATA(actor)->unk0[1] +=
            linked->scale * linked->unk68_0 +
            EVILSPIRIT_DATA(actor)->unk14;
    } else {
        event_getVec3(EVILSPIRIT_DATA(actor)->unk0);
        ml_vec3f_apply_scale(EVILSPIRIT_DATA(actor)->unk0, linked->scale);
        ml_vec3f_add(EVILSPIRIT_DATA(actor)->unk0, linked->position);
    }
    actor->unk54 = event_getFloat();
}

void func_80801534_chevilspirit(Actor *actor)
{
    func_8008FE94(5, EVILSPIRIT_DATA(actor)->unk0);
    EVILSPIRIT_DATA(actor)->unk0[1] += 100.0f;
    if (func_808015E0_chevilspirit(actor, 25.0f)) {
        func_80802090_chevilspirit(actor, D_808022E8_chevilspirit);
        func_80102424(actor, 1);
    }
}

void func_808015A4_chevilspirit(Actor *actor)
{
    __chevilspirit_updateAttachPoint(actor);
    if (func_808015E0_chevilspirit(actor, 1e+02f) != 0) {
        func_80102424(actor, 6);
    }
}

s32 func_808015E0_chevilspirit(Actor *actor, f32 step)
{
    f32 unk_0[2];

    if (ml_vec3f_distance_sq(actor->position, EVILSPIRIT_DATA(actor)->unk0) < step * step)
        return 1;
    func_800F18FC(actor->position, EVILSPIRIT_DATA(actor)->unk0, unk_0);
    ml_translateAngleDist_3D(actor->position, unk_0[0], unk_0[1], step);
    actor->unk54 = unk_0[1];
    func_80102BF8(actor, 0.2f, 15.0f, 1200.0f);
    return 0;
}

s32 func_80801684_chevilspirit(Actor *actor)
{
    EvilspiritMem *list;
    Actor *link;
    ActorMarker *link_id;
    s32 idx;
    s32 i;

    list = actor_getAdditionalMem(actor, 0);
    func_8080104C_chevilspirit(actor, 1);
    link = _subaddielink_entrypoint_4(actor_getAdditionalMem(actor, 0));
    if (link) {
        link_id = link->unk0;
    } else {
        link_id = NULL;
    }
    if (!link) {
        _subaddielink_entrypoint_0(actor_getAdditionalMem(actor, 0));
    }
    if (list->count >= 2) {
        idx = list->cur;
        while (idx >= list->count || list->targets[idx] == link_id) {
            if (idx >= list->count) {
                idx = 0;
            }

            if (list->targets[idx] == link_id) {
                idx++;
            }
        }
        list->cur = idx;
    }
    if (func_80016B54(1, 2) == 1 && list->count >= 2) {
        func_80801988_chevilspirit(actor, list->targets[list->cur], 0);
        list->cur = list->cur + 1;
        return 1;
    }
    for (i = 0; i < list->count; i++) {
        if (link_id != list->targets[i] && i == list->cur) {
            func_80801B00_chevilspirit(actor, actorList_getFromMarker(list->targets[i]), ASSET_9DE_SPRITE_WHITE_SPARKLE);

            // Matching: empty loop in an if (1) block, probably a stripped debug macro; 9 words differ without it.
            if (1) {
                do {
                } while (0);
            }
        }
    }
    return 0;
}

int func_80801840_chevilspirit(Actor *actor)
{
    Actor *linked;
    if (!_subaddielink_entrypoint_2(actor_getAdditionalMem(actor, 0))) {
        return 0;
    }
    linked = _subaddielink_entrypoint_4(actor_getAdditionalMem(actor, 0));
    if (!linked->unk64_24) {
        linked->unk64_29 = 0;
        _subaddielink_entrypoint_0(actor_getAdditionalMem(actor, 0));
        event_sendToActor(linked, EVENT_02_EVIL_SPIRIT_RELEASE, 0);
        return 0;
    }
    return 1;
}

int func_808018DC_chevilspirit(Actor *actor)
{
    Actor *linked;
    f32 player_pos[3];

    linked = _subaddielink_entrypoint_4(actor_getAdditionalMem(actor, 0));
    func_8010D254(player_pos);
    if (ml_vec3f_distance_sq(player_pos, linked->position) >
        (func_800BDC5C() + 300.0f) * (func_800BDC5C() + 300.0f)) {
        return func_80801A6C_chevilspirit(actor, 1);
    }
    return 1;
}

// Takes over the enemy behind target_link: stores the link and sets its joystick bit.
s32 func_80801988_chevilspirit(Actor *actor, ActorMarker *target_link, s32 skip_sound)
{
    Actor *target;

    target = actorList_getFromMarker(target_link);
    if (target_link == ((EvilspiritMem *) actor_getAdditionalMem(actor, 0))->unk0.marker) {
        return 1;
    }
    if (!func_80801A6C_chevilspirit(actor, 2)) {
        return 0;
    }
    _subaddielink_entrypoint_1(actor_getAdditionalMem(actor, 0), target_link);
    EVILSPIRIT_DATA(actor)->unk18 = 0;
    EVILSPIRIT_DATA(actor)->unk14 = 0.0f;
    target->unk64_29 = 1;
    target->unk64_27 = 1;
    if (skip_sound == 0) {
        func_80802090_chevilspirit(actor, D_808021E0_chevilspirit);
    }
    event_sendToActor(target, EVENT_01_EVIL_SPIRIT_POSSESS, 0);
    return 1;
}

// Releases the linked enemy (message 2) unless message 0x46 returns > 0.
int func_80801A6C_chevilspirit(Actor *actor, s32 arg)
{
    Actor *linked;

    if (func_80801840_chevilspirit(actor) != 0) {
        linked = _subaddielink_entrypoint_4(actor_getAdditionalMem(actor, 0));
        if (event_sendToActor(linked, EVENT_46_EVIL_SPIRIT_RELEASE_QUERY, arg) > 0) {
            return 0;
        }
        linked->unk64_29 = 0;
        event_sendToActor(linked, EVENT_02_EVIL_SPIRIT_RELEASE, 0);
        _subaddielink_entrypoint_0(actor_getAdditionalMem(actor, 0));
    }
    return 1;
}

void func_80801B00_chevilspirit(Actor *actor, Actor *target, s32 arg)
{
    f32 points[15][3];
    s32 i;
    s32 count;
    Emitter *unk_0;

    s32 unk_1 = target->unk0->unk12_1 & 3;
    if (globalTimer_getTimeMasked(3) == unk_1) {
        count = _subaddievolume_entrypoint_0(target, points, 1, 15, &EVILSPIRIT_DATA(actor)->unk18);
        if (count > 0) {
            unk_0 = func_800B53A4(count);
            func_800BA3FC(unk_0, arg);
            func_800BABB8(unk_0, NULL, NULL, 1.0f, D_808022F4_chevilspirit);
            for (i = 0; i < count; i++) {
                func_800BABB8(unk_0, points[i], NULL, 1.0f, NULL);
                func_800BA22C(unk_0, 1);
            }
        }
    }
}

void func_80801C04_chevilspirit(Actor *actor)
{
    EvilspiritMem *state;
    MarkerRecord marker;

    f32 *pos;

    state = actor_getAdditionalMem(actor, 0);
    _susubgame_entrypoint_0(actor, &state->unk40, 0);
    _susubgame_entrypoint_12((&state->unk40), D_808021D0_chevilspirit);
    if (!_subaddielink_entrypoint_3(actor_getAdditionalMem(actor, 0)) && actor->unk70_10 != 1 &&
        actor->unk70_10 != 2 && actor->unk70_10 != 3) {
        func_80102424(actor, 8);
    }
    // Spiral Mountain.
    if (map_getCurrent() == MAP_AF_SM_SPIRAL_MOUNTAIN) {
        _subaddiemarker_entrypoint_1(actor, PROP_154_POINT_A_UNKNOWN, 0x32, &marker, 1);
        if (!game_isBottlesRevenge()) {
            // Tower of Tragedy finished: the actor is deleted.
            if (flag_getValue(FLAG_03B_KING_JINGALING_REVIVED)) {
                actor_mark_delete(actor);
                return;
            }
            ml_vec3f_copy(actor->position, marker.position);
            actor->rotation[1] = marker.rotation;
            func_80103140(actor, ASSET_90E_MODEL_ANGEL_BOTTLES, actor->unk0->unk16);
            func_80102424(actor, 0xD);
        } else if (!flag_getValue(FLAG_0CA_DIALOG_BOTTLES_REVENGE_INTRO)) { // talk not done yet
            pos = actor->position;
            ml_vec3f_copy(pos, marker.position);
            actor->rotation[1] = marker.rotation;
            func_80103140(actor, ASSET_90E_MODEL_ANGEL_BOTTLES, actor->unk0->unk16);
            func_80102424(actor, 9);
            func_800F82D4(character_getActiveIndex(), 1);
            _susubgame_entrypoint_6(actor, (&state->unk40), 8, 0x20, 0);
            _subaddiedialog_entrypoint_11(actor->unk0, ASSET_15C5_DIALOG_EVIL_SPIRIT_BOTTLES_REVENGE_INTRO, 6, pos, ZOOMBOX_SPRITE_BB_EVIL_SPIRIT);
        }
    }
    if (func_800BF8E4() && !func_80800FF8_chevilspirit(actor)) {
        EVILSPIRIT_DATA(actor)->unk1C = 0.0f;
        EVILSPIRIT_DATA(actor)->unkC = light_createNew();
        func_800C8E54(EVILSPIRIT_DATA(actor)->unkC, 150.0f, 450.0f);
        func_80801E18_chevilspirit(actor);
    } else
        EVILSPIRIT_DATA(actor)->unkC = 0;
}

void func_80801E18_chevilspirit(Actor *actor)
{
    s32 color[3];
    f32 pos[3];
    f32 phase;
    f32 blend;

    if (EVILSPIRIT_DATA(actor)->unkC) {
        phase = ml_quotient_fractional_f(EVILSPIRIT_DATA(actor)->unk1C, 0.5f);
        blend = func_800F3780(phase, D_80802338_chevilspirit, 3);
        func_80103DFC(actor, pos);
        func_800F3214(color, D_80802320_chevilspirit, D_8080232C_chevilspirit, blend);
        light_setPosition(EVILSPIRIT_DATA(actor)->unkC, pos);
        light_setColors(EVILSPIRIT_DATA(actor)->unkC, color);
        EVILSPIRIT_DATA(actor)->unk1C += time_getDelta();
    }
}

s32 func_80801EC4_chevilspirit(Actor *actor)
{
    s32 player;
    player = character_getActiveIndex();
    if (func_800F6D24(player) != 0) {
        return 0;
    }
    if (func_800F8004(player) != 0) {
        return 0;
    }
    return 1;
}

void func_80801F1C_chevilspirit(Actor *actor, s32 dialog_id, s32 arg)
{
    EvilspiritMem *state;

    state = actor_getAdditionalMem(actor, 0);
    switch (dialog_id) {
        case ASSET_15C5_DIALOG_EVIL_SPIRIT_BOTTLES_REVENGE_INTRO:
            func_80802090_chevilspirit(actor, D_80802350_chevilspirit);
            func_80102424(actor, 0xA);
            _subaddiefade_entrypoint_5(actor);
            break;
        case ASSET_15CB_DIALOG_EVIL_SPIRIT_BOTTLES_REVENGE_INSTRUCTIONS:
            func_80102424(actor, 8);
            _susubgame_entrypoint_4(actor, &state->unk40);
            func_800F82D4(character_getActiveIndex(), 0);
            _plcamera_entrypoint_8(character_getActiveIndex());
            flag_setValueTrue(FLAG_0CA_DIALOG_BOTTLES_REVENGE_INTRO);
            break;
        case ASSET_15C6_DIALOG_EVIL_SPIRIT_IDLE_1:
        case ASSET_15C7_DIALOG_EVIL_SPIRIT_IDLE_2:
        case ASSET_15C8_DIALOG_EVIL_SPIRIT_IDLE_3:
        case ASSET_15C9_DIALOG_EVIL_SPIRIT_IDLE_4:
            func_80102424(actor, 0xD);
            actor->unk58 = rand_fBounded(5.0f, 8.0f);
    }
}

void func_80802024_chevilspirit(Actor *actor, s32 dialog_id, s32 arg)
{
    EvilspiritMem *state;

    state = actor_getAdditionalMem(actor, 0);
    if ((func_800C07F4() == 0) && (dialog_id == ASSET_15C5_DIALOG_EVIL_SPIRIT_BOTTLES_REVENGE_INTRO) && (arg == 1)) {
        _susubgame_entrypoint_6(actor, &state->unk40, 5, 0x20, NULL);
    }
}

// Plays the sound script on the actor, creating its audio handle first if needed.
void func_80802090_chevilspirit(Actor *actor, s16 *script)
{
    u8 sound;

    sound = actor->unk5F;
    if (sound == 0) {
        actor->unk5F = _subaddieaudioquick_entrypoint_1(actor, actor->position);
        sfxSource_setunk43_7ByIndex(actor->unk5F, 3);
        sound = actor->unk5F;
    }
    sfxsource_setVolume(sound, 0x55F0);
    sfxsource_setPitch(actor->unk5F, 1.0f);
    sfxsource_runCommandList(actor->unk5F, actor->position, script);
    func_800C3BDC(actor->unk5F);
}

void func_80802118_chevilspirit(Actor *actor)
{
    if ((actor->unk5F != 0) &&
        (func_800C3D78(actor->unk5F) == 0)) {
        sfxsource_freeSfxsourceByIndex(actor->unk5F);
        actor->unk5F = 0U;
    }
}
