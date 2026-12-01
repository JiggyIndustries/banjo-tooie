#include "ch/warriorbaddy.h"
#include "core2/actorrespawn.h"

extern void _sucoaster_entrypoint_1(Actor *);
extern CallbackTable *_sucoasterhit_entrypoint_0(void);

void func_8080000C_chwarriorbaddy(Actor* arg0);

ActorAnimation D_80800090_chwarriorbaddy[19] = {
    {0.0f, 0, 0},
    {6.53f, ASSET_1A7_ANIM_WARRIOR_BADDY_IDLE, 1},
    {6.53f, ASSET_1A7_ANIM_WARRIOR_BADDY_IDLE, 1},
    {1.4f, ASSET_1A8_ANIM_WARRIOR_BADDY_WALK, 1},
    {1.0f, ASSET_1AA_ANIM_WARRIOR_BADDY_RUN, 1},
    {1.4f, ASSET_1A8_ANIM_WARRIOR_BADDY_WALK, 1},
    {1.4f, ASSET_1A8_ANIM_WARRIOR_BADDY_WALK, 1},
    {0.83f, ASSET_1AC_ANIM_WARRIOR_BADDY_ALERT, 2},
    {1.0f, ASSET_1AA_ANIM_WARRIOR_BADDY_RUN, 1},
    {1.0f, ASSET_3A3_ANIM_WARRIOR_BADDY_ATTACK, 2},
    {1.0f, ASSET_1AA_ANIM_WARRIOR_BADDY_RUN, 1},
    {0.8f, ASSET_4A4_ANIM_WARRIOR_BADDY_HIT, 2},
    {1.32f, ASSET_1A9_ANIM_WARRIOR_BADDY_DIE, 2},
    {1.32f, ASSET_1A9_ANIM_WARRIOR_BADDY_DIE, 132},
    {6.53f, ASSET_1A7_ANIM_WARRIOR_BADDY_IDLE, 1},
    {1.4f, ASSET_1A8_ANIM_WARRIOR_BADDY_WALK, 32},
    {0.0f, 0, 0},
    {6.53f, ASSET_1A7_ANIM_WARRIOR_BADDY_IDLE, 1},
    {1.0f, ASSET_1AA_ANIM_WARRIOR_BADDY_RUN, 1},
};
ActorData D_80800128_chwarriorbaddy = {MARKER_15A_WARRIOR_BADDY, PROP_112_WARRIOR_BADDY, ASSET_667_MODEL_MT_WARRIOR_BADDY, 1, D_80800090_chwarriorbaddy, _sucoaster_update, func_80105834,
    _sucoaster_entrypoint_20, 0xBB8, 0, 0.8f, 0, 0, {{17285, 801}}, _sucoaster_entrypoint_1,
    _sucoasterhit_entrypoint_0, 0, 0, func_8080000C_chwarriorbaddy, actor_new,
    {{-31694, 20509}}, _sucoaster_eventHandler, D_80124550};

ActorData* chwarriorbaddy_entrypoint_0(void)
{
    return &D_80800128_chwarriorbaddy;
}

void func_8080000C_chwarriorbaddy(Actor* arg0)
{
    if (_sucoaster_entrypoint_0(arg0, 0)) {
        func_80102FDC(arg0, arg0->scale * 1.5f);
        func_8010A3E8(arg0, 0.4f);
        if (!arg0->unk7A_5) {
            _sucoaster_entrypoint_10(arg0, 2);
        }
    }
}
