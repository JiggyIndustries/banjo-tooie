#include "ch/doormake.h"

int func_808008C4_chdoormake(Actor* arg0);

s16 D_808009A0_chdoormake[18][3] = {
    {0, 0, 0},
    {0, 0, 0},
    {SFX_4C0_MECHANICAL_CLOSING, 18000, 256},
    {SFX_507_UNKNOWN, 22000, 256},
    {SFX_528_UNKNOWN, 22000, 192},
    {SFX_4AD_MOVE_LOOP, 22000, 256},
    {SFX_5B0_DOOR_MOVE_LOOP, 22000, 307},
    {SFX_4A9_UNKNOWN, 22000, 128},
    {SFX_5B9_MACHINE_MOVE_LOOP, 32000, 204},
    {SFX_638_HFP_ICE_TRAIN_STATION_DOOR_LOOP, 15000, 230},
    {SFX_4AD_MOVE_LOOP, 22000, 256},
    {0, 22000, 0},
    {SFX_672_UNKNOWN, 22000, 204},
    {SFX_4AD_MOVE_LOOP, 22000, 256},
    {SFX_695_DOOR_LOOP, 32000, 256},
    {SFX_695_DOOR_LOOP, 32000, 204},
    {SFX_5B9_MACHINE_MOVE_LOOP, 32000, 256},
    {SFX_5B9_MACHINE_MOVE_LOOP, 32000, 256},
};
s16 D_80800A0C_chdoormake[18][5] = {
    {0, 0, 0, 0, 0},
    {1, 1, SFX_4AB_DOOR_MOVE, 22000, 230},
    {1, 1, SFX_4C7_HEAVYDOOR_SLAM, 18000, 256},
    {0, 0, 0, 0, 0},
    {1, 1, SFX_4C7_HEAVYDOOR_SLAM, 18000, 256},
    {0, 0, 0, 0, 0},
    {1, 1, SFX_4C7_HEAVYDOOR_SLAM, 18000, 256},
    {0, 0, 0, 0, 0},
    {1, 0, 0, 0, 0},
    {1, 0, SFX_52B_FREEZE, 22000, 256},
    {0, 0, 0, 0, 0},
    {1, 1, SFX_4AF_UNKNOWN, 22000, 179},
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0},
    {1, 1, SFX_4C7_HEAVYDOOR_SLAM, 22000, 256},
    {1, 1, SFX_4C7_HEAVYDOOR_SLAM, 22000, 256},
};
s16 D_80800AC0_chdoormake[19][5] = {
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0},
    {1, 1, SFX_4C7_HEAVYDOOR_SLAM, 22000, 256},
    {0, 0, 0, 0, 0},
    {1, 1, SFX_4C7_HEAVYDOOR_SLAM, 22000, 256},
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0},
    {0, 1, SFX_4CC_MOVE_STOP, 18000, 204},
    {0, 1, SFX_4C7_HEAVYDOOR_SLAM, 22000, 204},
    {0, 0, 0, 0, 0},
    {1, 1, SFX_4C7_HEAVYDOOR_SLAM, 22000, 256},
    {0, 0, 0, 0, 0},
    {1, 1, SFX_4C7_HEAVYDOOR_SLAM, 22000, 256},
    {1, 1, SFX_4CC_MOVE_STOP, 18000, 204},
    {1, 1, SFX_696_DOOR_STOP, 32000, 256},
    {1, 1, SFX_4CC_MOVE_STOP, 32000, 204},
    {1, 1, SFX_4C7_HEAVYDOOR_SLAM, 22000, 256},
    {0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0},
};

DoorMakeData* func_80800000_chdoormake(Actor* arg0, s32 type, s32 flags, s32 flagId)
{
    DoorMakeData* d;
    s32 i;

    d = (DoorMakeData*)actor_reallocAdditionalMem(arg0, 0, sizeof(DoorMakeData));
    d->type = type;
    d->flags = flags;
    d->flagId = flagId;
    d->unkA = 0x200;
    d->unkC = 0;
    d->unkE = 0;
    for (i = 0; i < 2; i++) {
        d->unk1E[i].unk4_15 = 0;
        d->unk1E[i].unk2 = 0;
    }
    if (flags & 4) {
        func_80103110(arg0, 1);
    }
    return d;
}

void func_808000B8_chdoormake(Actor* arg0)
{
    DoorMakeData* d;

    d = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
        case 4:
            if (d->flags & 0x800) {
                func_8010A624(arg0);
            }
            if (d->flags & 0x2000) {
                arg0->unk64_16 = 0;
            }
            break;
        case 1:
            if (d->flags & 0x800) {
                func_8010A63C(arg0);
            }
            if (d->flags & 0x2000) {
                arg0->unk64_16 = 1;
            }
            break;
    }
}

s32 chdoormake_entrypoint_0(Actor* arg0, f32 angle, s32 flags, s32 flagId)
{
    DoorMakeData* d;

    d = func_80800000_chdoormake(arg0, 1, flags, flagId);
    d->unk10[0] = ml_normalizeAngle_f(arg0->rotation[1] + angle);
    d->unk10[1] = arg0->rotation[1];
    if (func_808008C4_chdoormake(arg0) || (arg0->unk70_10 == 4)) {
        if (flags & 1) {
            actor_mark_delete(arg0);
            return 0;
        }
        arg0->rotation[1] = d->unk10[0];
        func_80101FDC(arg0, 4);
        func_808000B8_chdoormake(arg0);
        return 2;
    }
    func_808000B8_chdoormake(arg0);
    return 1;
}

s32 chdoormake_entrypoint_1(Actor* arg0, f32 angle, s32 flags, s32 flagId)
{
    DoorMakeData* d;

    d = func_80800000_chdoormake(arg0, 3, flags, flagId);
    d->unk10[0] = ml_normalizeAngle_f(arg0->rotation[0] + angle);
    d->unk10[1] = arg0->rotation[0];
    if (func_808008C4_chdoormake(arg0) || (arg0->unk70_10 == 4)) {
        if (flags & 1) {
            actor_mark_delete(arg0);
            return 0;
        }
        arg0->rotation[0] = d->unk10[0];
        func_80101FDC(arg0, 4);
        func_808000B8_chdoormake(arg0);
        return 2;
    }
    func_808000B8_chdoormake(arg0);
    return 1;
}

s32 chdoormake_entrypoint_2(Actor* arg0, f32 yaw, f32 pitch, f32 dist, s32 flags, s32 flagId)
{
    DoorMakeData* d;
    f32 target[3];
    f32 distance;

    d = func_80800000_chdoormake(arg0, 4, flags, flagId);
    ml_vec3f_to_vec3s(d->unk10, arg0->position);
    ml_vec3f_copy(target, arg0->position);
    ml_translateAngleDist_3D(target, pitch, yaw, dist);
    ml_vec3f_to_vec3s(d->unk16, target);
    distance = ml_vec3f_distance(arg0->position, target);
    d->unk1C = (distance / (func_80103EAC(arg0) * 6.2831855f)) * -360.0f * 256.0f;
    if (func_808008C4_chdoormake(arg0) || (arg0->unk70_10 == 4)) {
        if (flags & 1) {
            actor_mark_delete(arg0);
            return 0;
        }
        ml_vec3f_copy(arg0->position, target);
        arg0->rotation[2] = d->unk1C * 0.00390625f;
        func_80101FDC(arg0, 4);
        func_80103014(arg0);
        func_808000B8_chdoormake(arg0);
        return 2;
    }
    func_808000B8_chdoormake(arg0);
    return 1;
}

s32 chdoormake_entrypoint_3(Actor* arg0, f32 yaw, f32 pitch, f32 dist, s32 flags, s32 flagId)
{
    DoorMakeData* d;
    f32 target[3];

    d = func_80800000_chdoormake(arg0, 2, flags, flagId);
    ml_vec3f_to_vec3s(d->unk10, arg0->position);
    ml_vec3f_copy(target, arg0->position);
    ml_translateAngleDist_3D(target, pitch, yaw, dist);
    ml_vec3f_to_vec3s(d->unk16, target);
    if (func_808008C4_chdoormake(arg0) || (arg0->unk70_10 == 4)) {
        if (flags & 1) {
            actor_mark_delete(arg0);
            return 0;
        }
        ml_vec3f_copy(arg0->position, target);
        func_80101FDC(arg0, 4);
        func_80103014(arg0);
        func_808000B8_chdoormake(arg0);
        return 2;
    }
    func_808000B8_chdoormake(arg0);
    return 1;
}

s32 chdoormake_entrypoint_4(Actor* arg0, s32 flags, s32 flagId)
{
    func_80800000_chdoormake(arg0, 5, flags, flagId);
    if (func_808008C4_chdoormake(arg0) || (arg0->unk70_10 == 4)) {
        if (flags & 1) {
            actor_mark_delete(arg0);
            return 0;
        }
        _subaddiefade_entrypoint_1(arg0, 0);
        func_80101FDC(arg0, 4);
        func_808000B8_chdoormake(arg0);
        return 2;
    }
    func_808000B8_chdoormake(arg0);
    return 1;
}

void chdoormake_entrypoint_5(Actor* arg0, f32 arg1)
{
    DoorMakeData* d;

    d = actor_getAdditionalMem(arg0, 0);
    d->unkA = 256.0f * arg1;
}

void chdoormake_entrypoint_6(Actor* arg0, f32 arg1)
{
    DoorMakeData* d;

    d = actor_getAdditionalMem(arg0, 0);
    d->unkC = 256.0f * arg1;
}

void chdoormake_entrypoint_7(Actor* arg0, f32 arg1)
{
    DoorMakeData* d;

    d = actor_getAdditionalMem(arg0, 0);
    d->unkE = 256.0f * arg1;
}

void chdoormake_entrypoint_8(Actor* arg0, u32 arg1)
{
    DoorMakeData* d;

    d = actor_getAdditionalMem(arg0, 0);
    rare_memcpy(d->unk2E, D_808009A0_chdoormake[arg1], 6);
    rare_memcpy(d->unk34, D_80800A0C_chdoormake[arg1], 10);
    rare_memcpy(d->unk3E, D_80800AC0_chdoormake[arg1], 10);
}

void chdoormake_entrypoint_9(Actor* arg0, s32 index, u16 arg2, s32 arg3)
{
    DoorMakeUnk1E* e;

    e = &((DoorMakeData*)actor_getAdditionalMem(arg0, 0))->unk1E[index];
    e->unk3 = arg2;
    e->unk0 = arg3;
    e->unk4_15 = 1;
    e->unk4_0 = 0;
}

void chdoormake_entrypoint_10(Actor* arg0, s32 index, s32 arg2)
{
    DoorMakeData* d;

    d = actor_getAdditionalMem(arg0, 0);
    d->unk1E[index].unk4_0 = arg2;
}

void chdoormake_entrypoint_11(Actor* arg0, s32 index, f32 arg2)
{
    DoorMakeData* d;

    d = actor_getAdditionalMem(arg0, 0);
    d->unk1E[index].unk6 = 256.0f * arg2;
}

int func_808008C4_chdoormake(Actor* arg0)
{
    DoorMakeData* d;

    d = actor_getAdditionalMem(arg0, 0);
    if (d->flagId == -1) {
        return FALSE;
    }
    if (d->flags & 0x10) {
        return flag_getValue(d->flagId) == 0;
    }
    return flag_getValue(d->flagId) && flag_getValue(FLAG3_9CC_ANTI_TAMPER_DOORS);
}

void chdoormake_entrypoint_12(Actor* arg0, s32 index, u16 arg2)
{
    DoorMakeData* d;

    d = actor_getAdditionalMem(arg0, 0);
    d->unk1E[index].unk2 = arg2;
}
