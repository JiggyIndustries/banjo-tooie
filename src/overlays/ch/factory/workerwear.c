#include "ch/factory/workerwear.h"

typedef struct {
    /* 0x00 */ f32 scale;
    /* 0x04 */ f32 startPos[3];
    /* 0x10 */ f32 endPos[3];
    /* 0x1C */ f32 progress;
    /* 0x20 */ f32 spinSpeed;
    /* 0x24 */ u8 state;
} WorkerWearMem;

void chfactoryworkerwear_update(Actor* arg0);
void func_80800124_chfactoryworkerwear(Actor *arg0);
void func_80800100_chfactoryworkerwear(Actor* arg0);
s32 chfactoryworkerwear_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_80800410_chfactoryworkerwear[5] = {{0.0f, 0, 0}, {0.4f, ASSET_35D_ANIM_SKIVVY_IDLE, 1}, {0.4f, ASSET_2A0_ANIM_SKIVVY_OUTFIT_MOVE, 1}, {0.6f, ASSET_2A1_ANIM_SKIVVY_OUTFIT_SPIN, 1}, {0.4f, ASSET_2A0_ANIM_SKIVVY_OUTFIT_MOVE, 1}};
ActorData D_80800438_chfactoryworkerwear = {MARKER_27E_SKIVVY, PROP_239_SKIVVY_WEAR, ASSET_83D_MODEL_SKIVVY_OUTFIT_DIRTY, 1, D_80800410_chfactoryworkerwear, chfactoryworkerwear_update,
    func_80105834, actor_draw, 0, 0, 1.0f, 0, 0, {{16384, 288}}, func_80800124_chfactoryworkerwear,
    NULL, 0x28, 0, func_80800100_chfactoryworkerwear, actor_new, {{-32768, 9234}},
    chfactoryworkerwear_eventHandler, NULL};
s16 D_80800480_chfactoryworkerwear[24] = {
    29, ASSET_9EA_SPRITE_DARK_ORANGE_SPARKLE, 21, 51, 128, 14, 50, 60, 39, 0, 200, 0, 250, 36, 35, 35, 37, 10, 10, 43, 76, 76, 0, 0
};

ActorData* chfactoryworkerwear_entrypoint_0(void)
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
            func_801032B0(arg0, ASSET_83C_MODEL_SKIVVY_OUTFIT_CLEAN, arg0->unk0->unk16);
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

void func_80800124_chfactoryworkerwear(Actor *arg0) 
{
}
// func_8080012C_chfactoryworkerwear
void chfactoryworkerwear_update(Actor* arg0)
{
    WorkerWearMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
        case 1:
            break;

        case 2:
            ml_vec3f_interpolate(arg0->position, mem->startPos, mem->endPos, mem->progress);
            arg0->scale = ml_mapNormal_f(mem->progress, mem->scale, 0.4f);
            break;

        case 3:
            arg0->rotation[2] += mem->spinSpeed * time_getDelta();
            break;

        case 4:
            func_800BBCB8(arg0->position, NULL, 1.0f, 5, D_80800480_chfactoryworkerwear);
            ml_vec3f_interpolate(arg0->position, mem->startPos, mem->endPos, mem->progress);
            arg0->position[1] += ml_sin_deg(mem->progress * 180.0f) * 30.0f;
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
    event_getVec3(mem->endPos);
    mem->progress = event_getFloat();
}

void func_80800320_chfactoryworkerwear(Actor* arg0)
{
    WorkerWearMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->spinSpeed = event_getFloat();
}

// func_80800350_chfactoryworkerwear
s32 chfactoryworkerwear_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_21_UNKNOWN:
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

        case EVENT_2C_REMOVE:
            actorMarker_mark_delete(arg0->unk0);
            break;
    }
    return FALSE;
}
