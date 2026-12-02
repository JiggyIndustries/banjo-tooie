#include "ch/pumproomgrill.h"

void func_808000AC_chpumproomgrill(Actor* arg0);

extern void _bsbtrot_entrypoint_10(PlayerState *);

void func_8080000C_chpumproomgrill(Actor *arg0);
s32 func_80800014_chpumproomgrill(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808000E0_chpumproomgrill = {
    MARKER_19B_PUMP_ROOM_GRILL, PROP_34A_PUMP_ROOM_GRILL, ASSET_881_MODEL_GRILL_2, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f, FLAG_162_WW_PUMP_ROOM_GRILL_BLOWN_UP, 0,
    {{16386, 3072}}, NULL, func_80108ED0, 0, 0, func_8080000C_chpumproomgrill, actor_new,
    {{-32760, 11280}}, func_80800014_chpumproomgrill, NULL
};
s16 D_80800128_chpumproomgrill[12] = {19, SFX_4A0_METAL_BREAK, 10, 230, 24, 0, 0, 0, 0, 0, 0, 0};

ActorData* chpumproomgrill_entrypoint_0(void)
{
    return &D_808000E0_chpumproomgrill;
}
void func_8080000C_chpumproomgrill(Actor *arg0) 
{
}

s32 func_80800014_chpumproomgrill(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];

    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            ml_vec3f_copy(pos, arg0->position);
            ml_translateAngleDist(pos, arg0->rotation[1], -400.0f);
            _chexploder_entrypoint_3(arg0, pos, 0xF);
            break;

        case EVENT_90_EXPLODER_CREATED:
            func_808000AC_chpumproomgrill(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808000AC_chpumproomgrill(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800128_chpumproomgrill);
    flag_setValueTrue(FLAG_162_WW_PUMP_ROOM_GRILL_BLOWN_UP);
}
