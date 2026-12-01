#include "ch/camwaypoint.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
} CamwaypointData;

#define CAMWAYPOINT_DATA(a) ((CamwaypointData *) (a)->actorData)

void func_8080005C_chcamwaypoint(Actor* arg0);
void func_8080000C_chcamwaypoint(Actor* arg0);

ActorData D_80800130_chcamwaypoint = {MARKER_158_GENERIC, PROP_1DD_CAM_WAYPOINT, 0, 1, NULL, func_8080005C_chcamwaypoint, func_80102EC0, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0, 0, func_8080000C_chcamwaypoint, actor_new,
    {{-32768, 9730}}, NULL, NULL};

ActorData* chcamwaypoint_entrypoint_0(void)
{
    return &D_80800130_chcamwaypoint;
}

void func_8080000C_chcamwaypoint(Actor* arg0)
{
    func_800EEBF0(CAMWAYPOINT_DATA(arg0)->unk0, arg0->rotation, 1.0f);
    CAMWAYPOINT_DATA(arg0)->unkC = ml_vec3f_dot_product(arg0->position, CAMWAYPOINT_DATA(arg0)->unk0);
}

void func_8080005C_chcamwaypoint(Actor* arg0)
{
    DynCam *player;
    Unk8010FB34 *index;
    f32 range;
    f32 pos[3];

    index = func_8008FFE8();
    if (func_8010FAE4(index) == 2) {
        player = func_80110014(index);
        range = (s32)(arg0->unk74_7 * 10);
        activePlayer_getCoords(pos);
        if (!position_isWithinRangeOf(arg0->position, range, pos)) {
            func_801107F0(player, pos);
            if (!position_isWithinRangeOf(arg0->position, range, pos)) {
                return;
            }
        }
        _ncbawaypoint_entrypoint_2(player, arg0->position, CAMWAYPOINT_DATA(arg0)->unk0, CAMWAYPOINT_DATA(arg0)->unkC);
    }
}
