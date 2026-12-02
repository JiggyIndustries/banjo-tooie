#include "ch/temple/brokendoorpiece.h"

void func_80800000_chtemplebrokendoorpiece(Actor *arg0);
s32 chtemplebrokendoorpiece_eventHandler(Actor* arg0, s32 msg, s32 arg2);

s16 D_80800100_chtemplebrokendoorpiece[10] = {19, SFX_413_EXPLOSION_1, 10, 230, 22, 28000, 1, 1250, 2500, 0};
s16 D_80800114_chtemplebrokendoorpiece[36] = {
    1296, 29, ASSET_9DD_SPRITE_SMOKE_1, 43, 768, 1024, 34, 512, 640, 1536, 2048, 21, 0, 153, 25, 0, 7, 44, -20, 20, -20,
    20, 40, 20, 32, -32076, -19296, 10, -200, 25, -200, 200, 75, 200, 1306, 0
};
ActorData D_8080015C_chtemplebrokendoorpiece = {MARKER_197_MT_TEMPLE_BROKEN_DOOR_PIECE, PROP_12A_MT_TEMPLE_BROKEN_DOOR_PIECE, ASSET_656_MODEL_MT_TEMPLE_BROKEN_DOOR_PIECE, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f,
    FLAG_0C9_MT_GATE_HOLE_KICKED, 0, {{0, 3072}}, NULL, func_80108ED0, 0, 0, func_80800000_chtemplebrokendoorpiece,
    actor_new, {{-32768, 11264}}, chtemplebrokendoorpiece_eventHandler, NULL};

void func_80800000_chtemplebrokendoorpiece(Actor *arg0) 
{
}

void func_80800008_chtemplebrokendoorpiece(Actor* arg0)
{
    func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800114_chtemplebrokendoorpiece);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800100_chtemplebrokendoorpiece);
    flag_setValueTrue(FLAG_0C9_MT_GATE_HOLE_KICKED);
}

// func_80800068_chtemplebrokendoorpiece
s32 chtemplebrokendoorpiece_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];

    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            ml_vec3f_copy(pos, arg0->position);
            ml_translateAngleDist(pos, arg0->rotation[1], 400.0f);
            pos[1] -= 100.0f;
            _chexploder_entrypoint_3(arg0, pos, 0xC);
            func_80800008_chtemplebrokendoorpiece(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chtemplebrokendoorpiece_entrypoint_0(void)
{
    return &D_8080015C_chtemplebrokendoorpiece;
}
