#include "ch/explodingchainlinks.h"

void func_8080010C_chexplodingchainlinks(Actor* arg0, f32* arg1);

void func_80800014_chexplodingchainlinks(Actor* arg0);
void func_80800034_chexplodingchainlinks(Actor* arg0, GraphicsBuffers *arg1);
void func_8080000C_chexplodingchainlinks(Actor *arg0);
s32 func_80800070_chexplodingchainlinks(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800170_chexplodingchainlinks = {MARKER_158_GENERIC, PROP_473_EXPLODING_CHAIN_LINKS, ASSET_7BC_MODEL_GI_CHAIN_LINKS, 1, NULL, func_80800014_chexplodingchainlinks, func_80105834, func_80800034_chexplodingchainlinks,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_8080000C_chexplodingchainlinks,
    actor_new, {{-32768, 2}}, func_80800070_chexplodingchainlinks, NULL};
s16 D_808001B8_chexplodingchainlinks[28] = {
    29, ASSET_9E2_SPRITE_GOLD_SPARKLE, 34, 38, 38, 25, 25, 39, 0, 200, 0, 240, 21, 0, 204, 43, 332, 435, 45, 250, 400, 14,
    10, 20, 27, -1000, -800, 0
};

ActorData* chexplodingchainlinks_entrypoint_0(void)
{
    return &D_80800170_chexplodingchainlinks;
}

void func_8080000C_chexplodingchainlinks(Actor *arg0) 
{
}

void func_80800014_chexplodingchainlinks(Actor* arg0)
{
    _subaddieDll_entrypoint_7(arg0,0xB);
}

void func_80800034_chexplodingchainlinks(Actor* arg0, GraphicsBuffers *arg1)
{
    f32 rotation[3];

    viewport_getRotation_vec3f(rotation);
    arg0->rotation[1] = rotation[1];
    actor_draw(arg0, arg1);
}

s32 func_80800070_chexplodingchainlinks(Actor* arg0, s32 msg, s32 arg2)
{
    f32 position[3];

    switch (msg) {
        case EVENT_05_EXPLODE:
            event_getVec3(position);
            func_8080010C_chexplodingchainlinks(arg0, position);
            _chexploder_entrypoint_3(arg0, position, 8);
            break;

        case EVENT_90_EXPLODER_CREATED:
            _chexploder_entrypoint_6(actorList_getFromMarker(event_getPointer()), 300.0f, 400.0f);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080010C_chexplodingchainlinks(Actor* arg0, f32* arg1)
{
    f32 position[3];

    ml_vec3f_copy(position, arg0->position);
    position[1] = arg1[1];
    func_800BBCB8(position, position, 0.8f, 4, D_808001B8_chexplodingchainlinks);
}
