#include "ch/lilterry.h"
#include "core2/actorrespawn.h"

extern void _sucoasterfly_entrypoint_6(Actor *, GraphicsBuffers *);
extern void _sucoasterfly_entrypoint_2(Actor *);
extern CallbackTable *_sucoasterfly_entrypoint_0(void);
extern s32 _sucoasterfly_eventHandler(Actor *, s32, s32);

void func_8080000C_chlilterry(Actor* arg0);

ActorAnimation D_80800040_chlilterry[17] = {
    {0.0f, 0, 0},
    {0.58f, ASSET_168_ANIM_TERRY_BABY_FLY, 1},
    {0.58f, ASSET_168_ANIM_TERRY_BABY_FLY, 1},
    {0.58f, ASSET_168_ANIM_TERRY_BABY_FLY, 1},
    {0.58f, ASSET_168_ANIM_TERRY_BABY_FLY, 1},
    {0.6f, ASSET_167_ANIM_TERRY_BABY_ALERT, 2},
    {0.45f, ASSET_166_ANIM_TERRY_BABY_ATTACK, 1},
    {0.45f, ASSET_166_ANIM_TERRY_BABY_ATTACK, 1},
    {0.58f, ASSET_168_ANIM_TERRY_BABY_FLY, 1},
    {0.58f, ASSET_168_ANIM_TERRY_BABY_FLY, 1},
    {0.5f, ASSET_165_ANIM_TERRY_BABY_OW_SHARED, 2},
    {0.33f, ASSET_52B_ANIM_GRUNTYDACTYL_FALL_SHARED, 257},
    {1.1f, ASSET_164_ANIM_TERRY_BABY_DIE, 2},
    {0.84f, ASSET_164_ANIM_TERRY_BABY_DIE, 132},
    {0.58f, ASSET_168_ANIM_TERRY_BABY_FLY, 1},
    {0.58f, ASSET_168_ANIM_TERRY_BABY_FLY, 1},
    {0.58f, ASSET_168_ANIM_TERRY_BABY_FLY, 1},
};
ActorData D_808000C8_chlilterry = {MARKER_2FD_LIL_TERRY, PROP_39A_LIL_TERRY, ASSET_6D7_MODEL_TERRY_BABY_1, 1, D_80800040_chlilterry, _sucoasterfly_entrypoint_3, func_80105834,
    _sucoasterfly_entrypoint_6, 0x9C4, 0, 2.0f, 0, 0, {{805, 809}}, _sucoasterfly_entrypoint_2,
    _sucoasterfly_entrypoint_0, 0, 0, func_8080000C_chlilterry, actor_new, {{-32718,
    16413}}, _sucoasterfly_eventHandler, D_80124564};

ActorData* chlilterry_entrypoint_0(void)
{
    return &D_808000C8_chlilterry;
}

void func_8080000C_chlilterry(Actor* arg0)
{
    _sucoasterfly_entrypoint_1(arg0, 0);
    func_8010A3E8(arg0, 0.5f);
}
