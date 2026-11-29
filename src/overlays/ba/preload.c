#include "ba/preload.h"

extern u8 D_8012762C;

typedef struct {
    s16 model_id;
    s16 unk_2;
} PreloadAnimation;

void func_80800000_bapreload(PlayerState* self, enum transform_e transform, s16* arg2, s16* arg3);
void bapreload_entrypoint_0(PlayerState *player, enum transform_e form, s16 *model_id, s16 *variant);

PreloadAnimation D_808002A0_bapreload[20] = {
    0x0,   -0x4D2, 0x0,   ASSET_853_MODEL_BANJO_KAZOOIE_SHADOW, ASSET_60B_MODEL_TRANSFORMATION_SNOWBALL, ASSET_858_MODEL_SNOWBALL_SHADOW, 0x0,   -0x4D2, ASSET_61F_MODEL_CS_BANJO_KAZOOIE_1, -0x4D2,
    0x0,   -0x4D2, ASSET_613_MODEL_TRANSFORMATION_BEE, ASSET_85E_MODEL_BEE_SHADOW, ASSET_60C_MODEL_TRANSFORMATION_WASHING_MACHINE, ASSET_800_MODEL_WASHING_MACHINE_SHADOW, ASSET_61D_MODEL_TRANSFORMATION_STONY, ASSET_6BF_MODEL_TRANSFORMATION_STONY_SHADOW,  0x0,   ASSET_853_MODEL_BANJO_KAZOOIE_SHADOW,
    0x0,   ASSET_853_MODEL_BANJO_KAZOOIE_SHADOW,  0x0,   ASSET_855_MODEL_KAZOOIE_SHADOW, ASSET_626_MODEL_TRANSFORMATION_SUBMARINE, ASSET_6C2_MODEL_TRANSFORMATION_SUBMARINE_SHADOW, ASSET_665_MODEL_MUMBO, ASSET_854_MODEL_MUMBO_SHADOW,  ASSET_673_MODEL_GOLDEN_GOLIATH, ASSET_856_MODEL_GOLDEN_GOLIATH_SHADOW,
    ASSET_623_MODEL_TRANSFORMATION_DETONATOR, ASSET_6C0_MODEL_TRANSFORMATION_DETONATOR_SHADOW,  ASSET_624_MODEL_TRANSFORMATION_VAN, ASSET_6C1_MODEL_TRANSFORMATION_VAN_SHADOW, ASSET_60E_MODEL_CLOCKWORK_KAZOOIE, ASSET_80A_MODEL_CLOCKWORK_KAZOOIE_SHADOW, ASSET_609_MODEL_TRANSFORMATION_LITTLE_T_REX, ASSET_7FA_MODEL_T_REX_SMALL_SHADOW,  ASSET_60D_MODEL_TRANSFORMATION_BIG_T_REX, ASSET_809_MODEL_T_REX_LARGE_SHADOW};
BaPreloadPair D_808002F0_bapreload[4] = {{ASSET_992_MODEL_MULTIPLAYER_BANJO_KAZOOIE, ASSET_C5E_PALETTE_MULTIPLAYER_BANJO_KAZOOIE_PLAYER_1}, {ASSET_992_MODEL_MULTIPLAYER_BANJO_KAZOOIE, ASSET_C5F_PALETTE_MULTIPLAYER_BANJO_KAZOOIE_PLAYER_2}, {ASSET_992_MODEL_MULTIPLAYER_BANJO_KAZOOIE, ASSET_C60_PALETTE_MULTIPLAYER_BANJO_KAZOOIE_PLAYER_3}, {ASSET_992_MODEL_MULTIPLAYER_BANJO_KAZOOIE, ASSET_C61_PALETTE_MULTIPLAYER_BANJO_KAZOOIE_PLAYER_4}};
BaPreloadPair D_80800300_bapreload[4] = {{ASSET_993_MODEL_MULTIPLAYER_KAZOOIE, ASSET_C5A_PALETTE_MULTIPLAYER_KAZOOIE_PLAYER_1}, {ASSET_993_MODEL_MULTIPLAYER_KAZOOIE, ASSET_C5B_PALETTE_MULTIPLAYER_KAZOOIE_PLAYER_2}, {ASSET_993_MODEL_MULTIPLAYER_KAZOOIE, ASSET_C5C_PALETTE_MULTIPLAYER_KAZOOIE_PLAYER_3}, {ASSET_993_MODEL_MULTIPLAYER_KAZOOIE, ASSET_C5D_PALETTE_MULTIPLAYER_KAZOOIE_PLAYER_4}};
BaPreloadPair D_80800310_bapreload[4] = {{ASSET_994_MODEL_MULTIPLAYER_BEE_RED, 0}, {ASSET_995_MODEL_MULTIPLAYER_BEE_GREEN, 0}, {ASSET_996_MODEL_MULTIPLAYER_BEE_BLUE, 0}, {ASSET_997_MODEL_MULTIPLAYER_BEE_YELLOW, 0}};
BaPreloadPair D_80800320_bapreload[4] = {{ASSET_998_MODEL_MULTIPLAYER_SUBMARINE, ASSET_C62_PALETTE_MULTIPLAYER_SUBMARINE_PLAYER_1}, {ASSET_998_MODEL_MULTIPLAYER_SUBMARINE, ASSET_C63_PALETTE_MULTIPLAYER_SUBMARINE_PLAYER_2}, {ASSET_998_MODEL_MULTIPLAYER_SUBMARINE, ASSET_C64_PALETTE_MULTIPLAYER_SUBMARINE_PLAYER_3}, {ASSET_998_MODEL_MULTIPLAYER_SUBMARINE, ASSET_C65_PALETTE_MULTIPLAYER_SUBMARINE_PLAYER_4}};

void func_80800000_bapreload(PlayerState* self, enum transform_e transform, s16* arg2, s16* arg3)
{
    BaPreloadPair* table;
    s32 i;

    switch (transform) {
    case TRANSFORM_6_BEE:
        table = D_80800310_bapreload;
        break;
    case TRANSFORM_C_SUB:
        table = D_80800320_bapreload;
        break;
    case TRANSFORM_B_KAZOOIE:
        table = D_80800300_bapreload;
        break;
    case TRANSFORM_1_BK:
        table = D_808002F0_bapreload;
        break;
    case TRANSFORM_11_CLOCKWORK:
        *arg2 = ASSET_60E_MODEL_CLOCKWORK_KAZOOIE;
        *arg3 = 0;
        return;
    default:
        *arg2 = 0x607;
        *arg3 = 0;
        return;
    }
    if (func_800EA068(0x20)) {
        i = func_800A940C(self->unk184);
    } else {
        i = self->unk184;
    }
    table += i;
    *arg2 = table->unk0;
    *arg3 = table->unk2;
}

void bapreload_entrypoint_0(PlayerState *player, enum transform_e form, s16 *model_id, s16 *variant)
{
    if (game_isMultiplayer()) {
        func_80800000_bapreload(player, form, model_id, variant);
        return;
    }
    if (form == 11) {
        if (bs_getDragonKazooieState())
            *model_id = ASSET_83A_MODEL_DRAGON_KAZOOIE;
        else
            *model_id = ASSET_61C_MODEL_KAZOOIE;
        *variant = 0;
    } else {
        *model_id = D_808002A0_bapreload[form].model_id;
        *variant = 0;
        if (!*model_id) {
            if ((*&D_8012762C) == LEVEL_D_CUTSCENE)
                *model_id = 0;
            else
                *model_id = 0x607;
        }
    }
}

s32 bapreload_entrypoint_1(enum transform_e transform, s32* arg1)
{
    s32 id;

    id = D_808002A0_bapreload[transform].unk_2;
    *arg1 = FALSE;
    switch (transform) {
    case TRANSFORM_B_KAZOOIE:
        if (bs_getDragonKazooieState()) {
            id = ASSET_62E_MODEL_DRAGON_KAZOOIE_SHADOW;
        }
        break;
    case TRANSFORM_1_BK:
    case TRANSFORM_A_BANJO:
        if (bs_getDragonKazooieState()) {
            *arg1 = TRUE;
        }
        break;
    }
    return id;
}
