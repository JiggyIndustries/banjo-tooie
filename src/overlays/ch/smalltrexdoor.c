#include "ch/smalltrexdoor.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ f32 timer;
} SmallTRexDoorData;

#define SMALLTREXDOOR_DATA(a) ((SmallTRexDoorData*)(a)->actorData)

extern u8 boot_thread_stack[];

void func_80800150_chsmalltrexdoor(Actor* arg0);
void func_80800000_chsmalltrexdoor(Actor* arg0);
s32 func_80800244_chsmalltrexdoor(Actor* arg0, s32 msg, s32 arg2);

int D_808002E0_chsmalltrexdoor[20] = {0xAC028F,
                                      0x8880001,
                                      0x0,
                                      (u32) func_80800150_chsmalltrexdoor,
                                      (u32) func_80105834,
                                      (u32) func_80101870,
                                      0x13880000,
                                      0x0,
                                      0x0,
                                      0x800,
                                      0x0,
                                      0x0,
                                      0x0,
                                      (u32) func_80800000_chsmalltrexdoor,
                                      (u32) func_80107C2C,
                                      (u32) ((u8 *) boot_thread_stack + 0x1F22),
                                      (u32) func_80800244_chsmalltrexdoor,
                                      0x0,
                                      0x0,
                                      0x0};

void func_80800000_chsmalltrexdoor(Actor* arg0)
{
    f32 sp44[3];
    f32 sp38[3];

    if (character_getTransform(character_getActiveIndex()) == TRANSFORM_12_TREXSMALL) {
        character_getCoords(character_getActiveIndex(), sp44);
        if (ml_vec3f_distance(sp44, arg0->position) < 500.0f) {
            arg0->unk64_20 = TRUE;
            func_80101FDC(arg0, 4);
        }
    }
    ml_vec3f_copy(sp44, arg0->position);
    sp44[1] += 100.0f;
    arg0->position[1] -= 100.0f;
    func_800BEF00(sp44, arg0->position, sp38, 0);
    arg0->position[1] += func_80103EAC(arg0);
    _chdoormake_entrypoint_2(arg0, arg0->rotation[1] + 90.0f, 0.0f, arg0->scale * 200.0f, 10, -1);
    _chdoormake_entrypoint_5(arg0, 1.0f);
    _chdoormake_entrypoint_6(arg0, 0.5f);
    _chdoormake_entrypoint_8(arg0, 5);
}

void func_80800150_chsmalltrexdoor(Actor* arg0)
{
    f32 sp2C[3];
    f32 yaw;

    if (arg0->unk70_10 == 4 && timer_reachedZero_dupe(&SMALLTREXDOOR_DATA(arg0)->timer)) {
        character_getCoords(character_getActiveIndex(), sp2C);
        yaw = func_800F1DF4(arg0->position, sp2C);
        if (ml_vec3f_distance(sp2C, arg0->position) < 400.0f) {
            if (func_800F2094(arg0->rotation[1] - 90.0f, yaw) > 30.0f) {
                event_sendToActor(arg0, 8, 0);
            }
        } else {
            event_sendToActor(arg0, 8, 0);
        }
    }
    _chdoor_entrypoint_0(arg0);
}

s32 func_80800244_chsmalltrexdoor(Actor* arg0, s32 msg, s32 arg2)
{
    if (msg == 0x1D || msg == 0x1E) {
        if (func_800F52B8(character_getActiveIndex(), (s32)arg0->unk0) == 0x18) {
            SMALLTREXDOOR_DATA(arg0)->timer = 4.0f;
            return _chdoor_entrypoint_1(arg0, 7, 0);
        }
    }
    return _chdoor_entrypoint_1(arg0, msg, arg2);
}

ActorData* chsmalltrexdoor_entrypoint_0()
{
    return &D_808002E0_chsmalltrexdoor;
}
