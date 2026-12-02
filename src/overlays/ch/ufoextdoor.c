#include "ch/ufoextdoor.h"

s32 func_80800000_chufoextdoor(Actor* arg0, s32 msg, s32 arg2);

s16 D_80800100_chufoextdoor[10] = {19, SFX_4A0_METAL_BREAK, 10, 230, 22, 28000, 2, 27, 0, 0};
s16 D_80800114_chufoextdoor[26] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 768, 1024, 34, 384, 512, 1152, 1536, 21, 0, 153, 25, 0, 7, 45, 50, 75, 32, -32568,
    -16192, 14, 80, 100, 0
};
ActorData D_80800148_chufoextdoor = {MARKER_37C_UFO_EXT_DOOR, PROP_49A_UFO_EXT_DOOR, ASSET_93C_MODEL_JRL_UFO_DOOR, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f,
    FLAG_3AB_JRL_UFO_DOOR_SMASHED, 0, {{0, 2052}}, NULL, func_80108ED0, 0, 0, NULL, actor_new, {{-32768,
    11264}}, func_80800000_chufoextdoor, NULL};

s32 func_80800000_chufoextdoor(Actor* arg0, s32 msg, s32 arg2)
{
    Unk80132ED0* other;
    f32 sp30[3];

    if (msg == EVENT_3E_ACTOR_TOUCHED)
    {
        other = *(Unk80132ED0**)&arg2;
        if (other->unk24_22 != 0)
        {
            return FALSE;
        }
        if (func_800F52B8(other->unk18_5, arg0->unk0) != 0x14)
        {
            return FALSE;
        }
        ml_vec3f_copy(sp30, arg0->position);
        ml_translateAngleDist(sp30, arg0->rotation[1], -100.0f);
        _chexploder_entrypoint_3(arg0, sp30, 0xE);
        func_800BBCB8(arg0->position, sp30, 0.8f, 5, D_80800114_chufoextdoor);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800100_chufoextdoor);
        flag_setValueTrue(FLAG_3AB_JRL_UFO_DOOR_SMASHED);
        return TRUE;
    }
    return FALSE;
}

ActorData* chufoextdoor_entrypoint_0(void)
{
    return &D_80800148_chufoextdoor;
}
