#include "ch/mumbo/skullfakearchpanellava.h"

extern void _bsbtrot_entrypoint_8(PlayerState *);

void func_80800054_chmumboskullfakearchpanellava(Actor* arg0);
s32 func_8080008C_chmumboskullfakearchpanellava(Actor* arg0, s32 msg, s32 arg2);
void func_8080012C_chmumboskullfakearchpanellava(Actor* arg0);

s16 D_80800160_chmumboskullfakearchpanellava[54] = {
    1552, 29, ASSET_9DD_SPRITE_SMOKE_1, 43, 512, 768, 34, 384, 512, 1152, 1536, 21, 0, 38, 25, 0, 7, 45, 50, 100, 32,
    -8537, 29120, 10, -100, 25, -100, 100, 75, 100, 1562, 6416, 29, ASSET_6A0_MODEL_BOULDER_PIECE, 20, 45, 400, 600, 27,
    -800, -600, 34, 179, 204, 179, 179, 30, 50, 50, 13, 75, 6426, 0, 0
};
s16 D_808001CC_chmumboskullfakearchpanellava[10] = {19, SFX_413_EXPLOSION_1, 10, 230, 22, 28000, 1, 6500, 6500, 0};
ActorData D_808001E0_chmumboskullfakearchpanellava = {
    MARKER_0AC_DOOR, PROP_280_MUMBOS_SKULL_FAKE_ARCH_PANEL, ASSET_8E2_MODEL_MUMBOS_SKULL_FAKE_ARCH_PANEL, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f, 0, 0, {{4096,
    2048}}, NULL, func_80108ED0, 0, 0, func_80800054_chmumboskullfakearchpanellava, actor_new,
    {{-32760, 11264}}, func_8080008C_chmumboskullfakearchpanellava, NULL
};
ActorData D_80800228_chmumboskullfakearchpanellava = {MARKER_0AC_DOOR, PROP_495_MUMBOS_SKULL_ARCH_PANEL, ASSET_8E3_MODEL_MUMBOS_SKULL_ARCH_PANEL, 1, NULL, NULL, func_80105834, actor_draw, 0, 0, 0.0f, 0, 0,
    {{4096, 3072}}, NULL, NULL, 0, 0, func_8080012C_chmumboskullfakearchpanellava,
    actor_new, {{-32760, 11266}}, NULL, NULL};

s32 func_80800000_chmumboskullfakearchpanellava(void)
{
    if (map_getCurrent() == MAP_134_HFP_MUMBO) {
        return FLAG_39C_HFP_MUMBOS_SKULL_WALL_SMASHED;
    }
    if (map_getCurrent() == MAP_EF_JRL_MUMBO) {
        return FLAG_39D_JRL_MUMBOS_SKULL_WALL_SMASHED;
    }
    return 0;
}

void func_80800054_chmumboskullfakearchpanellava(Actor* arg0)
{
    if (flag_getValue(func_80800000_chmumboskullfakearchpanellava())) {
        actor_mark_delete(arg0);
    }
}

s32 func_8080008C_chmumboskullfakearchpanellava(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            _chexploder_entrypoint_3(arg0, arg0->position, 0xC);
            func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800160_chmumboskullfakearchpanellava);
            sfx_playCommandList(arg0->position, D_808001CC_chmumboskullfakearchpanellava);
            flag_setValueTrue(func_80800000_chmumboskullfakearchpanellava());
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chmumboskullfakearchpanellava_entrypoint_0(void)
{
    return &D_808001E0_chmumboskullfakearchpanellava;
}

void func_8080012C_chmumboskullfakearchpanellava(Actor* arg0)
{
    ml_vec3f_clear(arg0->position);
}

ActorData* chmumboskullfakearchpanellava_entrypoint_1(void)
{
    return &D_80800228_chmumboskullfakearchpanellava;
}
