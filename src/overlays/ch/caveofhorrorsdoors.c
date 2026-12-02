#include "ch/caveofhorrorsdoors.h"

void func_80800144_chcaveofhorrorsdoors(Actor* arg0);
s32 func_808001A4_chcaveofhorrorsdoors(Actor* arg0);

extern void _bsbtrot_entrypoint_10(PlayerState *);

void func_8080000C_chcaveofhorrorsdoors(Actor* arg0);
s32 func_8080006C_chcaveofhorrorsdoors(Actor* arg0, s32 msg, s32 arg2);

ActorData D_808001C0_chcaveofhorrorsdoors = {
    MARKER_19A_CAVE_OF_HORRORS_DOORS, PROP_14C_CAVE_OF_HORRORS_DOORS, ASSET_78B_MODEL_WW_CAVE_OF_HORRORS_DOOR, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f, 0, 0, {{2,
    0}}, NULL, func_80108ED0, 0, 0, func_8080000C_chcaveofhorrorsdoors, actor_new, {{-32760,
    11280}}, func_8080006C_chcaveofhorrorsdoors, NULL
};
s16 D_80800208_chcaveofhorrorsdoors[12] = {19, SFX_4C8_BREAK, 10, 230, 24, 1, 800, 5000, 0, 0, 0, 0};

ActorData* chcaveofhorrorsdoors_entrypoint_0(void)
{
    return &D_808001C0_chcaveofhorrorsdoors;
}

void func_8080000C_chcaveofhorrorsdoors(Actor* arg0)
{
    if (flag_getValue(func_808001A4_chcaveofhorrorsdoors(arg0))) {
        actor_mark_delete(arg0);
    } else {
        func_80109EEC(arg0, 0x40);
        _subaddiefade_entrypoint_14(arg0);
        func_8010A63C(arg0);
    }
}

s32 func_8080006C_chcaveofhorrorsdoors(Actor* arg0, s32 msg, s32 arg2)
{
    f32 pos[3];

    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            ml_vec3f_copy(pos, arg0->position);
            pos[1] += 150.0f;
            ml_translateAngleDist(pos, arg0->rotation[1], -80.0f);
            _chexploder_entrypoint_3(arg0, pos, 7);
            if ((s32)arg0->unk74_7 < 0x34) {
                func_800F8300(character_getActiveIndex(), 2, arg0->position);
            }
            break;

        case EVENT_90_EXPLODER_CREATED:
            func_80800144_chcaveofhorrorsdoors(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800144_chcaveofhorrorsdoors(Actor* arg0)
{
    _chexploder_entrypoint_12(actorList_getFromMarker(event_getPointer()), 0x3C);
    sfx_playCommandList(arg0->position, D_80800208_chcaveofhorrorsdoors);
    flag_setValueTrue(func_808001A4_chcaveofhorrorsdoors(arg0));
    actor_mark_delete(arg0);
}

s32 func_808001A4_chcaveofhorrorsdoors(Actor* arg0)
{
    return arg0->unk74_7 - 0x32 + FLAG_097_WW_GOBI_FREED;
}
