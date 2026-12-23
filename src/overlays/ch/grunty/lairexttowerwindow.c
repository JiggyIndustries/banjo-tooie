#include "ch/grunty/lairexttowerwindow.h"

void func_80800070_chgruntylairexttowerwindow(Actor* arg0);

void func_80800000_chgruntylairexttowerwindow(Actor *arg0);
s32 func_80800008_chgruntylairexttowerwindow(Actor* arg0, s32 arg1, s32 arg2);

s16 D_808000D0_chgruntylairexttowerwindow[54] = {
    1552, 29, ASSET_9DD_SPRITE_SMOKE_1, 43, 512, 768, 34, 384, 512, 1152, 1536, 21, 0, 38, 25, 0, 7, 45, 50, 100, 32,
    -8537, 29120, 10, -100, 25, -100, 100, 75, 100, 1562, 6416, 29, ASSET_6A0_MODEL_BOULDER_PIECE, 20, 45, 400, 600, 27,
    -800, -600, 34, 179, 204, 179, 179, 30, 50, 50, 13, 75, 6426, 0, 0
};
s16 D_8080013C_chgruntylairexttowerwindow[10] = {19, SFX_413_EXPLOSION_1, 10, 230, 22, 28000, 1, 1250, 2500, 0};
ActorData D_80800150_chgruntylairexttowerwindow = {MARKER_0AC_DOOR, PROP_38B_GRUNTY_LAIR_EXT_TOWER_WINDOW, ASSET_682_MODEL_BILL_DRILL_BOULDER_1, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f,
    0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_80800000_chgruntylairexttowerwindow,
    actor_new, {{-32768, 10240}}, func_80800008_chgruntylairexttowerwindow, NULL};

void func_80800000_chgruntylairexttowerwindow(Actor *arg0) 
{
}

s32 func_80800008_chgruntylairexttowerwindow(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case EVENT_40_ACTOR_KILLED:
        _chexploder_entrypoint_3(arg0, arg0->position, 0xCU);
        break;
    case EVENT_90_EXPLODER_CREATED:
        func_80800070_chgruntylairexttowerwindow(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800070_chgruntylairexttowerwindow(Actor* arg0)
{
    func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_808000D0_chgruntylairexttowerwindow);
    sfx_playCommandList(arg0->position, D_8080013C_chgruntylairexttowerwindow);
}


ActorData* chgruntylairexttowerwindow_entrypoint_0(void)
{
    return &D_80800150_chgruntylairexttowerwindow;
}
