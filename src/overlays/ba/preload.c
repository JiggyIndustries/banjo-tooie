#include "ba/preload.h"

extern u8 D_8012762C;

typedef struct {
    s16 model_id;
    s16 unk_2;
} PreloadAnimation;

void func_80800000_bapreload(PlayerState* self, enum transform_e transform, s16* arg2, s16* arg3);
void bapreload_entrypoint_0(void *player, s32 form, s16 *model_id, s16 *variant);

// TU-NOTE: the overlay .data is defined here in C (values from the ROM). Labels inside
// D_808002A0_bapreload are linker symbols: D_808002A2_bapreload = D_808002A0_bapreload + 0x2.
PreloadAnimation D_808002A0_bapreload[20] = {
    0x0,   -0x4D2, 0x0,   0x853, 0x60B, 0x858, 0x0,   -0x4D2, 0x61F, -0x4D2,
    0x0,   -0x4D2, 0x613, 0x85E, 0x60C, 0x800, 0x61D, 0x6BF,  0x0,   0x853,
    0x0,   0x853,  0x0,   0x855, 0x626, 0x6C2, 0x665, 0x854,  0x673, 0x856,
    0x623, 0x6C0,  0x624, 0x6C1, 0x60E, 0x80A, 0x609, 0x7FA,  0x60D, 0x809};
BaPreloadPair D_808002F0_bapreload[4] = {{2450, 3166}, {2450, 3167}, {2450, 3168}, {2450, 3169}};
BaPreloadPair D_80800300_bapreload[4] = {{2451, 3162}, {2451, 3163}, {2451, 3164}, {2451, 3165}};
BaPreloadPair D_80800310_bapreload[4] = {{2452, 0}, {2453, 0}, {2454, 0}, {2455, 0}};
BaPreloadPair D_80800320_bapreload[4] = {{2456, 3170}, {2456, 3171}, {2456, 3172}, {2456, 3173}};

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
        *arg2 = 0x60E;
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

void bapreload_entrypoint_0(void *player, s32 form, s16 *model_id, s16 *variant)
{
    if (func_800D3948()) {
        func_80800000_bapreload(player, form, model_id, variant);
        return;
    }
    if (form == 11) {
        if (bs_getDragonKazooieState())
            *model_id = 0x83A;
        else
            *model_id = 0x61C;
        *variant = 0;
    } else {
        *model_id = D_808002A0_bapreload[form].model_id;
        *variant = 0;
        if (!*model_id) {
            if ((*(u8 *)&D_8012762C) == 13)
                *model_id = 0;
            else
                *model_id = 0x607;
        }
    }
}

s32 bapreload_entrypoint_1(enum transform_e transform, s32* arg1)
{
    s32 id;

    id = ((BaPreloadPair *)((u8 *)&D_808002A0_bapreload + 2))[transform].unk0;
    *arg1 = FALSE;
    switch (transform) {
    case TRANSFORM_B_KAZOOIE:
        if (bs_getDragonKazooieState()) {
            id = 0x62E;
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
