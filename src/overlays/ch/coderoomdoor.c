#include "ch/coderoomdoor.h"

s32 func_8080000C_chcoderoomdoor(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808000E0_chcoderoomdoor = {MARKER_199_CODE_ROOM_DOOR, PROP_110_CODE_ROOM_DOOR, ASSET_651_MODEL_MT_CODE_CHAMBER_DOOR, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f,
    FLAG_366_MT_CODE_CHAMBER_DOOR_BROKEN, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, NULL, actor_new, {{-32768,
    10240}}, func_8080000C_chcoderoomdoor, NULL};
s16 D_80800128_chcoderoomdoor[36] = {
    1296, 29, ASSET_9DD_SPRITE_SMOKE_1, 43, 768, 1024, 34, 512, 640, 1536, 2048, 21, 0, 153, 25, 0, 7, 44, -20, 20, -20,
    20, 40, 20, 32, -19276, -19296, 10, -200, 25, -200, 200, 75, 200, 1306, 0
};
s16 D_80800170_chcoderoomdoor[8] = {19, SFX_4F4_SMASH, 24, 0, 0, 0, 0, 0};

ActorData* chcoderoomdoor_entrypoint_0(void)
{
    return &D_808000E0_chcoderoomdoor;
}

s32 func_8080000C_chcoderoomdoor(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];

    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            ml_vec3f_copy(pos, arg0->position);
            ml_translateAngleDist(pos, arg0->rotation[1], -100.0f);
            _chexploder_entrypoint_3(arg0, pos, 0xF);
            break;

        case EVENT_90_EXPLODER_CREATED:
            func_800BABB8(0, arg0->position, arg0->position, 1.0f, D_80800128_chcoderoomdoor);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800170_chcoderoomdoor);
            flag_setValueTrue(FLAG_366_MT_CODE_CHAMBER_DOOR_BROKEN);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}
