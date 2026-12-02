#include "ch/jellycastle.h"

void func_80800000_chjellycastle(Actor* arg0);

ActorData D_808000A0_chjellycastle = {MARKER_158_GENERIC, PROP_50C_JELLY_CASTLE, ASSET_92D_MODEL_JELLY_CASTLE, 1, NULL, func_80800000_chjellycastle, func_80105834, actor_draw,
    0x7D0, 0, 0.0f, 0, 0, {{2, 7176}}, NULL, func_80108ED0, 0, 0, NULL, actor_new,
    {{-32768, 9218}}, NULL, NULL};

void func_80800000_chjellycastle(Actor* arg0)
{
    s32 inside;

    inside = _marker_getCharacterOnTop(arg0->unk0);
    if (!inside && timer_reachedZero_dupe(&arg0->unk58) && !arg0->unk64_20) {
        func_800C3F48(0x599C5000 + SFX_699_LAND);
        arg0->unk58 = 0.5f;
    }
    arg0->unk64_20 = !inside;
}

ActorData* chjellycastle_entrypoint_0(void)
{
    return &D_808000A0_chjellycastle;
}
