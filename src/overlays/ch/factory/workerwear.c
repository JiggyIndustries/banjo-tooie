#include "ch/factory/workerwear.h"

typedef struct {
    /* 0x00 */ f32 scale;
    /* 0x04 */ f32 startPos[3];
    /* 0x10 */ f32 endPos[3];
    /* 0x1C */ f32 progress;
    /* 0x20 */ f32 spinSpeed;
    /* 0x24 */ u8 state;
} WorkerWearMem;

void func_8080012C_chfactoryworkerwear(Actor* arg0);
void func_80800124_chfactoryworkerwear(s32 arg0);
void func_80800100_chfactoryworkerwear(Actor* arg0);
s32 func_80800350_chfactoryworkerwear(Actor* arg0, s32 msg, s32 arg2);

u32 D_80800410_chfactoryworkerwear[10] = {0x0,       0x0,        0x3ECCCCCD, 0x35D0001,  0x3ECCCCCD,
                                          0x2A00001, 0x3F19999A, 0x2A10001,  0x3ECCCCCD, 0x2A00001};
ActorData D_80800438_chfactoryworkerwear = {638, 569, 0x83D, 1, D_80800410_chfactoryworkerwear, func_8080012C_chfactoryworkerwear,
    func_80105834, func_80101870, 0, 0, 1.0f, 0, 0, {{16384, 288}}, func_80800124_chfactoryworkerwear,
    NULL, 0x28, 0, func_80800100_chfactoryworkerwear, func_80107C2C, {{-32768, 9234}},
    func_80800350_chfactoryworkerwear, 0, 0};
s32 D_80800480_chfactoryworkerwear[12] = {0x1D09EA, 0x150033, 0x80000E, 0x32003C, 0x270000, 0xC80000, 0xFA0024, 0x230023,
    0x25000A, 0xA002B, 0x4C004C, 0};

ActorData* chfactoryworkerwear_entrypoint_0()
{
    return &D_80800438_chfactoryworkerwear;
}
void func_8080000C_chfactoryworkerwear(Actor* arg0, s32 state)
{
    WorkerWearMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (state) {
        case 2:
            mem->scale = arg0->scale;
            ml_vec3f_copy(mem->startPos, arg0->position);
            func_8010A800(arg0, 1);
            break;

        case 3:
            ml_vec3f_copy(arg0->position, mem->endPos);
            arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1] + 180.0f);
            arg0->scale = 1.0f;
            break;

        case 4:
            arg0->rotation[2] = 0.0f;
            arg0->scale = 0.4f;
            func_801032B0(arg0, 0x83C, arg0->unk0->unk16);
            break;
    }
    func_80102424(arg0, state);
}

void func_80800100_chfactoryworkerwear(Actor* arg0)
{
    WorkerWearMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->state = 0;
}

void func_80800124_chfactoryworkerwear(s32 arg0) 
{
}
void func_8080012C_chfactoryworkerwear(Actor* arg0)
{
    WorkerWearMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
        case 1:
            break;

        case 2:
            func_800EFE50(arg0->position, mem->startPos, mem->endPos, mem->progress);
            arg0->scale = ml_mapNormal_f(mem->progress, mem->scale, 0.4f);
            break;

        case 3:
            arg0->rotation[2] += mem->spinSpeed * time_getDelta();
            break;

        case 4:
            func_800BBCB8(arg0->position, NULL, 1.0f, 5, D_80800480_chfactoryworkerwear);
            func_800EFE50(arg0->position, mem->startPos, mem->endPos, mem->progress);
            arg0->position[1] += func_80013970(mem->progress * 180.0f) * 30.0f;
            arg0->scale = ml_mapNormal_f(mem->progress, mem->scale, 0.4f);
            break;
    }
}

void func_80800260_chfactoryworkerwear(Actor* arg0, s32 state)
{
    WorkerWearMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->state = state;
    switch (state) {
        case 1:
            func_8080000C_chfactoryworkerwear(arg0, 2);
            break;

        case 2:
            func_8080000C_chfactoryworkerwear(arg0, 3);
            break;

        case 3:
            func_8080000C_chfactoryworkerwear(arg0, 4);
            break;
    }
}

void func_808002E4_chfactoryworkerwear(Actor* arg0)
{
    WorkerWearMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80101038(mem->endPos);
    mem->progress = func_80101068();
}

void func_80800320_chfactoryworkerwear(Actor* arg0)
{
    WorkerWearMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->spinSpeed = func_80101068();
}

s32 func_80800350_chfactoryworkerwear(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x21:
            switch (((s16*)&arg2)[0]) {
                case 1:
                    func_80800260_chfactoryworkerwear(arg0, ((s16*)&arg2)[1]);
                    break;

                case 2:
                    func_80800320_chfactoryworkerwear(arg0);
                    break;

                case 3:
                    func_808002E4_chfactoryworkerwear(arg0);
                    break;
            }
            break;

        case 0x2C:
            func_800FFA88(arg0->unk0);
            break;
    }
    return FALSE;
}
