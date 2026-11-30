#include "common.h"
#include "core1/trig.h"
#include "core2/time.h"
#include "core2/mlscalar.h"
#include "core2/float_asm.h"
#include "gc/statusDll.h"
#include "ba/deathmatch.h"
#include "core1/init.h"
#include "core2/gameloop.h"
#include "core2/1E82660.h"
#include "core2/fx/weather_snow.h"
#include "core2/character.h"
#include "fx/dialog.h"
#include "su/multiscore.h"

void sumultiscore_entrypoint_9(MultiScoreBoard *board, s32 player, s32 slot, u32 score);
void func_80801160_sumultiscore(MultiScorePosition *positions, MultiScoreCard *item, GraphicsBuffers *gfx);
void sumultiscore_entrypoint_4(MultiScoreBoard *board, u32 kind, s32 type, s32 value);
void func_80800BFC_sumultiscore(MultiScoreBoard *board, s32 player, MultiScoreCard *card);
void func_808011E0_sumultiscore(MultiScorePosition *positions, MultiScoreCard *card, s32 player, GraphicsBuffers *gfx);
void func_80801340_sumultiscore(MultiScoreCard *state, s32 player);
void func_80800DD0_sumultiscore(MultiScoreBoard *board, s32 player, MultiScoreCard *card);
void func_80800D64_sumultiscore(MultiScoreBoard *board, s32 player, MultiScoreCard *card);

void func_80800D54_sumultiscore(MultiScoreBoard *board, s32 player, MultiScoreCard *card);
void func_80800E84_sumultiscore(MultiScoreBoard *board, s32 player, MultiScoreCard *card);
void sumultiscore_entrypoint_0(s32 *keys, s32 *values, s32 count);
void sumultiscore_entrypoint_1(s32 *keys, s32 *values, s32 count);
void func_80800140_sumultiscore(s32 *scores, s32 *tied, s32 *ranks, s32 count);
s32 sumultiscore_entrypoint_2(s32 *scores, s32 *ranks, s32 *tied, s32 ascending, s32 count);
void sumultiscore_entrypoint_3(MultiScoreBoard *board);
void sumultiscore_entrypoint_5(MultiScoreBoard *board, s32 player, s32 kind, s32 selection);
void sumultiscore_entrypoint_6(MultiScoreBoard *board);
void func_80800D24_sumultiscore(MultiScoreBoard *board, s32 player, MultiScoreCard *card);
void sumultiscore_entrypoint_7(MultiScoreBoard *board, s32 player, s32 slot, s32 delta);
s16 sumultiscore_entrypoint_8(MultiScoreBoard *board, s32 player, s32 slot);
void sumultiscore_entrypoint_10(MultiScoreBoard *board, s32 player);
void sumultiscore_entrypoint_11(MultiScoreBoard *board, s32 player, s32 slot, f32 value);
void sumultiscore_entrypoint_12(MultiScoreBoard *board, GraphicsBuffers *gfx, s32 value);

s32 D_808014B0_sumultiscore[8] = {0x0, ASSET_B81_SPRITE_HUD_NORMAL_EGG, ASSET_B83_SPRITE_HUD_FIRE_EGG, ASSET_B82_SPRITE_HUD_ICE_EGG, ASSET_B84_SPRITE_HUD_GRENADE_EGG, ASSET_B85_SPRITE_HUD_CLOCKWORK_EGG, ASSET_9C5_SPRITE_PROXIMITY_EGG, ASSET_9C3_SPRITE_GOLDEN_EGG};

// Insertion sort of keys, descending; values move along.
void sumultiscore_entrypoint_0(s32 *keys, s32 *values, s32 count)
{
    s32 i;
    s32 j;
    s32 tmp;
    for (i = 1; i < count; i++) {
        for (j = i; j > 0 && keys[j - 1] < keys[j]; j--) {
            tmp = keys[j];
            keys[j] = keys[j - 1];
            keys[j - 1] = tmp;
            tmp = values[j];
            values[j] = values[j - 1];
            values[j - 1] = tmp;
        }
    }
}

// Insertion sort of keys, ascending; values move along.
void sumultiscore_entrypoint_1(s32 *keys, s32 *values, s32 count)
{
    s32 i;
    s32 j;
    s32 tmp;
    for (i = 1; i < count; i++) {
        for (j = i; j > 0 && keys[j] < keys[j - 1]; j--) {
            tmp = keys[j];
            keys[j] = keys[j - 1];
            keys[j - 1] = tmp;
            tmp = values[j];
            values[j] = values[j - 1];
            values[j - 1] = tmp;
        }
    }
}

// Assigns ranks over sorted scores; equal scores share a rank and are flagged in tied.
void func_80800140_sumultiscore(s32 *scores, s32 *tied, s32 *ranks, s32 count)
{
    s32 i;
    s32 rank;

    rank = 1;
    for (i = 0; i < count; i++) {
        if (rank >= 2 && scores[i] == scores[i - 1]) {
            ranks[i] = ranks[i - 1];
            tied[i] = 1;
            tied[i - 1] = 1;
        } else {
            ranks[i] = rank;
        }
        rank++;
    }
}

// Ranks the players by score. Returns the winning player number (1-based), or 0 on a tie for first.
s32 sumultiscore_entrypoint_2(s32 *scores, s32 *ranks, s32 *tied, s32 ascending, s32 count)
{
    s32 order[4];
    s32 sorted_ranks[4];
    s32 sorted_scores[4];
    s32 sorted_tied[4];
    s32 i;
    s32 num_players;

    for (i = 0; i < count; i++) {
        order[i] = i;
        sorted_scores[i] = scores[i];
        sorted_tied[i] = 0;
    }
    if (ascending == 0) {
        sumultiscore_entrypoint_0(sorted_scores, order, count);
        func_800AA200(0);
    } else {
        sumultiscore_entrypoint_1(sorted_scores, order, count);
        func_800AA200(1);
    }
    func_80800140_sumultiscore(sorted_scores, sorted_tied, sorted_ranks, count);
    for (i = 0; i < count; i++) {
        ranks[order[i]] = sorted_ranks[i];
        tied[order[i]] = sorted_tied[i];
    }
    if (game_isMultiplayer()) {
        num_players = _gcstatusDll_entrypoint_11();
        for (i = 0; i < num_players; i++) {
            func_800AA20C(i, scores[i]);
        }
    }
    if (sorted_ranks[0] == sorted_ranks[1]) {
        return 0;
    }
    return order[0] + 1;
}

// Sets up the board: per-player card positions from each viewport, then adds the first card.
void sumultiscore_entrypoint_3(MultiScoreBoard *board)
{
    s32 i;
    MultiScorePlayer *player_row;
    s32 x;
    s32 y;
    s32 width;
    s32 height;

    board->player_count = _gcstatusDll_entrypoint_11();
    for (i = 0; i < board->player_count; i++) {
        player_row = &board->players[i];
        func_800A8A04(func_800A940C(i), &x, &y, &width, &height);
        player_row->positions[0].x = x + 0x1C;
        player_row->positions[0].y = y + 0xE;
        player_row->positions[1].x = (width / 2) + x;
        player_row->positions[1].y = y + 0xE;
        player_row->positions[2].x = (width + x) - 0x1C;
        player_row->positions[2].y = y + 0xE;
        player_row->positions[3].x = x + 0x1C;
        player_row->positions[3].y = (height + y) - 0xE;
        player_row->positions[4].x = (width + x) - 0x1C;
        player_row->positions[4].y = (height + y) - 0xE;
        player_row->positions[5].x = (width / 2) + x;
        player_row->positions[5].y = (height / 2) + y;
    }
    board->card_count = 0;
    sumultiscore_entrypoint_4(board, 0, 5, 0);
}

// Adds a card of the given kind for every player.
void sumultiscore_entrypoint_4(MultiScoreBoard *board, u32 kind, s32 type, s32 value)
{
    s32 i;
    MultiScoreCard *card;

    for (i = 0; i < board->player_count; i++) {
        card = &board->players[i].cards[board->card_count];
        card->kind = kind;
        card->pos_index = type;
        card->value = value;
        card->unk4 = 0;
        card->alpha = 255;
        card->score = 0;
        card->text_pos[0] = 5;
        card->text_pos[1] = 0;
        card->offset_x = -5;
        card->offset_y = 0;
        switch (kind) {
            case 0:
                card->alpha = 0;
                break;
            case 1:
                card->sprite = ASSET_B4D_SPRITE_HUD_HEALTH;
                card->scale = 0.4f;
                break;
            case 2:
            case 5:
                func_80801340_sumultiscore(card, i);
                break;
            case 3:
                card->sprite = ASSET_B81_SPRITE_HUD_NORMAL_EGG;
                card->scale = 0.5f;
                break;
            case 4:
                card->sprite = ASSET_C14_SPRITE_HUD_CLOCKWORK_KAZOOIE;
                card->scale = 0.5f;
                break;
            case 6:
                card->sprite = ASSET_B89_SPRITE_BANJO_TALK;
                card->scale = 0.75f;
                card->text_pos[0] = 10;
                card->offset_x -= 5;
                break;
            case 7:
                card->sprite = ASSET_B8B_SPRITE_KAZOOIE_TALK;
                card->scale = 0.75f;
                card->offset_x -= 5;
                break;
            case 8:
                func_80801340_sumultiscore(card, i);
                break;
        }
    }
    board->card_index[kind] = board->card_count;
    board->card_count++;
}

void sumultiscore_entrypoint_5(MultiScoreBoard *board, s32 player, s32 kind, s32 selection)
{
    MultiScorePlayer *row;
    MultiScoreCard *src;
    MultiScoreCard *dst;
    MultiScoreCard *prev;

    row = &board->players[player];
    src = board->card_index[kind] + row->cards;
    dst = board->card_index[0] + row->cards;
    if (row->owner) {
        prev = board->card_index[row->owner] + row->cards;
        prev->value = dst->value;
    }
    row->owner = kind;
    dst->pos_index = src->pos_index;
    dst->scale = src->scale;
    dst->selection = selection;
    dst->value = src->value;
    src->value = 0;
    if (kind == 3) {
        dst->sprite = D_808014B0_sumultiscore[selection];
        dst->unk4 = 0;
        dst->score = _badeathmatch_entrypoint_9(character_getPlayerState(player), selection);
        dst->alpha = 0;
        dst->timer = 1.0f;
    }
}

// Per-frame update: animates card blinking and runs each card's type handler.
void sumultiscore_entrypoint_6(MultiScoreBoard *board)
{
    s32 player;
    s32 slot;
    MultiScorePlayer *player_row;
    MultiScoreCard *card;
    f32 phase;

    for (player = 0; player < board->player_count; player++) {
        player_row = &board->players[player];
        for (slot = 0; slot < board->card_count; slot++) {
            card = player_row->cards + slot;
            if (card->blink_timer != 0.0f) {
                ml_timer_update(&card->blink_timer, time_getDelta());
                phase = card->blink_timer;
                phase = phase - (f32) (s32) phase;
                card->alpha =
                    (s32) (mlAbsF(ml_cos_deg(phase * 720.0f)) * 255.99f);
            }
            switch (card->kind) {
                case 0:
                    func_80800BFC_sumultiscore(board, player, card);
                    break;
                case 1:
                    func_80800D24_sumultiscore(board, player, card);
                    break;
                case 2:
                    func_80800D54_sumultiscore(board, player, card);
                    break;
                case 3:
                    func_80800D64_sumultiscore(board, player, card);
                    break;
                case 4:
                    func_80800DD0_sumultiscore(board, player, card);
                    break;
                case 5:
                    func_80800E84_sumultiscore(board, player, card);
            }
        }
    }
}

void func_80800BFC_sumultiscore(MultiScoreBoard *board, s32 player, MultiScoreCard *card)
{
    f32 phase;
    s32 selection;
    // Matching: player_row is the board offset by the player's rows, so players[0] is the player.
    MultiScoreBoard *player_row;
    u8 *unk_0;

    if (card->value) {
        player_row = (MultiScoreBoard *) &((MultiScorePlayer *) board)[player];
        if (player_row->players[0].owner == 3) {
            selection = card->selection;
            card->score = _badeathmatch_entrypoint_9(character_getPlayerState(player), selection);
        }
        if (ml_timer_update(&card->timer, time_getDelta())) {
            MultiScoreCard *dst = player_row->players[0].cards + board->card_index[player_row->players[0].owner];
            dst->value = card->value;
            player_row->players[0].owner = 0;
            card->value = 0;
        } else {
            phase = card->timer;
            phase -= (s32) phase;
            card->alpha = (s32) (mlAbsF(ml_sin_deg(phase * 720.0f)) * 255.99f);
        }
    }
}

void func_80800D24_sumultiscore(MultiScoreBoard *board, s32 player, MultiScoreCard *card)
{
    s32 score;
    score = character_getCurrentHealth(player);
    card->score = score;
}

void func_80800D54_sumultiscore(MultiScoreBoard *board, s32 player, MultiScoreCard *card) {
}
void func_80800D64_sumultiscore(MultiScoreBoard *board, s32 player, MultiScoreCard *card)
{
    s32 selection;

    selection = _badeathmatch_entrypoint_6(character_getPlayerState(player));
    card->sprite = D_808014B0_sumultiscore[selection];
    card->score = _badeathmatch_entrypoint_9(character_getPlayerState(player), selection);
}

void func_80800DD0_sumultiscore(MultiScoreBoard *board, s32 player, MultiScoreCard *card)
{
    u8 alpha;

    if (card->timer != 0.0f) {
        ml_timer_update(&card->timer, time_getDelta());
        if (card->value == 0) {
            card->value = 1U;
            card->alpha = 0U;
            return;
        }
        card->alpha = ml_min_i(card->alpha + 0x20, 0xFF);
        return;
    }
    if (card->value != 0) {
        alpha = card->alpha;
        if ((s32) alpha >= 0x21) {
            card->alpha = (u8) (alpha - 0x20);
            return;
        }
        card->value = 0U;
    }
}

void func_80800E84_sumultiscore(MultiScoreBoard *board, s32 player, MultiScoreCard *card) {
}
void sumultiscore_entrypoint_7(MultiScoreBoard *board, s32 player, s32 slot, s32 delta)
{
    s32 card = board->card_index[slot];
    delta += board->players[player].cards[card].score;
    sumultiscore_entrypoint_9(board, player, slot, delta);
}

s16 sumultiscore_entrypoint_8(MultiScoreBoard *board, s32 player, s32 slot)
{
    s32 card;

    card = board->card_index[slot];
    return board->players[player].cards[card].score;
}

void sumultiscore_entrypoint_9(MultiScoreBoard *board, s32 player, s32 slot, u32 score)
{
    s32 card;
    MultiScorePlayer *player_row;
    player_row = &board->players[player];
    card = board->card_index[slot];
    player_row->cards[card].score = score;
    if (slot == 4) {
        player_row->cards[card].timer = 1.0f;
    }
}

// Matching: the assignment inside the expression is needed for the match.
void sumultiscore_entrypoint_10(MultiScoreBoard *board, s32 player)
{
    s32 card_index;
    board->players[player].cards[(card_index = board->card_index[5])].winner = 1;
}

void sumultiscore_entrypoint_11(MultiScoreBoard *board, s32 player, s32 slot, f32 value)
{
    s32 card;

    card = board->card_index[slot];
    board->players[player].cards[card].blink_timer = value;
}

void sumultiscore_entrypoint_12(MultiScoreBoard *board, GraphicsBuffers *gfx, s32 value)
{
    s32 i;
    s32 j;
    MultiScorePlayer *player_row;

    for (i = 0; i < board->player_count; i++) {
        player_row = &board->players[i];
        for (j = 0; j < board->card_count; j++) {
            if (value == player_row->cards[j].value) {
                func_80801160_sumultiscore(player_row->positions, player_row->cards + j, gfx);
            }
        }
    }
    graphics_resetTextParams();
    graphics_setTextFont(3);
    graphics_setTextColors(0xFF, 0xFF, 0xFF);
    func_800B7F14(gfx);
    for (i = 0; i < board->player_count; i++) {
        player_row = &board->players[i];
        for (j = 0; j < board->card_count; j++) {
            if (value == player_row->cards[j].value) {
                func_808011E0_sumultiscore(player_row->positions, player_row->cards + j, i, gfx);
            }
        }
    }
    func_800B811C(gfx);
}

void func_80801160_sumultiscore(MultiScorePosition *positions, MultiScoreCard *item, GraphicsBuffers *gfx)
{
    MultiScorePosition *pos;
    s32 draw_x;
    s32 draw_y;
    pos = positions;
    pos += item->pos_index;
    draw_x = item->offset_x + pos->x;
    draw_y = item->offset_y + pos->y;
    _fxdialog_entrypoint_1(draw_x, draw_y);
    _fxdialog_entrypoint_2(item->scale);
    _fxdialog_entrypoint_4(gfx, item->sprite, item->unk4, 0.0f, 0.0f,
                           item->alpha, 0);
}

void func_808011E0_sumultiscore(MultiScorePosition *positions, MultiScoreCard *card, s32 player, GraphicsBuffers *gfx)
{
    char text[16];
    s32 x = positions[card->pos_index].x + card->text_pos[0];
    s32 y = positions[card->pos_index].y + card->text_pos[1];
    s32 alpha;

    if (card->kind == 5) {
        alpha = card->winner && globalTimer_getTimeMasked(8) ? card->alpha : card->alpha >> 1;
        graphics_setTextFont(0);
        graphics_setTextAlpha(alpha);
        func_800B80D0(gfx);
        sprintf(text, "PLAYER %d", player + 1);
        graphics_drawString(gfx, x - 32, y - 12, text);
    }
    alpha = (s32) ((f32) (u32) card->alpha * 0.667f);
    graphics_setTextFont(3);
    graphics_setTextAlpha(alpha);
    func_800B80D0(gfx);
    sprintf(text, "%d", card->score);
    graphics_drawString(gfx, x, y, text);
}

// Matching: the line breaks in this function are needed for the match.
void func_80801340_sumultiscore(MultiScoreCard *state, s32 player)
{
    switch (_gcstatusDll_entrypoint_13(player)) {
        default:
            state->sprite = ASSET_B50_SPRITE_HUD_MULTIPLAYER_PLAYER_1; state->text_pos[0] += 10;
            state->scale = 0.5f;
            break;
        case 2:
            state->sprite = ASSET_BD9_SPRITE_MUMBO_TALK;
            state->scale = 0.6f;
            state->offset_x -= 5;
            break;
        case 3:
            state->sprite = ASSET_BD0_SPRITE_YELLOW_JINJO_TALK;
            state->scale = 0.6f;
            state->offset_x -= 5;
            break;
        case 4:
            state->sprite = ASSET_BAB_SPRITE_JAMJARS_TALK;
            state->scale = 0.7f;
            state->offset_x -= 7;
            break;
        case 5:
            state->sprite = ASSET_BA2_SPRITE_GRUNTY_TALK;
            state->scale = 0.6f;
            state->offset_x -= 6;
    }
}
