#include "ch/1pfreeze.h"

typedef struct {
    /* 0x00 */ s32 playerId;
    /* 0x04 */ s32 color[3];
    /* 0x10 */ s32 alpha;
    /* 0x14 */ f32 timer;
    /* 0x18 */ f32 duration;
    /* 0x1C */ f32 progress;
} FreezeMem;

void func_808002D0_ch1pfreeze(Actor* arg0, s32 state);

void func_80800054_ch1pfreeze(Actor* arg0);
void func_8080014C_ch1pfreeze(Actor* arg0, GraphicsBuffers *arg1);
void func_80800014_ch1pfreeze(Actor* arg0);
void func_8080000C_ch1pfreeze(Actor *arg0);
s32 func_80800294_ch1pfreeze(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800420_ch1pfreeze = {MARKER_158_GENERIC, PROP_2C5_1P_FREEZE, ASSET_75D_MODEL_FREEZY_ICE, 1, NULL, func_80800054_ch1pfreeze, func_80105834, func_8080014C_ch1pfreeze,
    0, 0, 0.0f, 0, 0, {{2, 0}}, func_80800014_ch1pfreeze, func_80108ED0, 0x24, 0,
    func_8080000C_ch1pfreeze, actor_new, {{-32768, 9234}}, func_80800294_ch1pfreeze,
    NULL};

ActorData* ch1pfreeze_entrypoint_0(void)
{
    return &D_80800420_ch1pfreeze;
}
void func_8080000C_ch1pfreeze(Actor *arg0) 
{
}
void func_80800014_ch1pfreeze(Actor* arg0)
{
    if ((s32)arg0->unk70_10 < 4) {
        func_800F7B9C(((FreezeMem*)actor_getAdditionalMem(arg0, 0))->playerId, 0xF);
    }
}

void func_80800054_ch1pfreeze(Actor* arg0)
{
    FreezeMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
        case 2:
            if (ml_timer_update(&mem->timer, time_getDelta())) {
                func_808002D0_ch1pfreeze(arg0, 3);
            }
            mem->progress = 1.0f - mem->timer / mem->duration;
            break;
        case 4:
            if (ml_timer_update(&mem->timer, time_getDelta())) {
                actor_mark_delete(arg0);
                return;
            }
            mem->progress = mem->timer / mem->duration;
            break;
    }
    mem->alpha = ml_mapNormal_f(mem->progress, 0.0f, 128.0f);
}

void func_8080014C_ch1pfreeze(Actor* arg0, GraphicsBuffers *arg1)
{
    FreezeMem* mem;
    s32 i;
    f32 sum;
    f32 dist;

    mem = actor_getAdditionalMem(arg0, 0);
    if (func_800A89F8() != func_800F5ECC(mem->playerId)) {
        sum = 0.0f;
        if (arg0->unk70_10 != 4) {
            for (i = 0; i < 3; i++) {
                dist = func_800F5794(mem->playerId, arg0->position, i);
                if (i != 2) {
                    arg0->rotation[0] = 0;
                    sum += dist;
                } else {
                    dist = sum * 0.25f;
                    arg0->rotation[0] = 90.0f;
                }
                arg0->scale = mem->progress * (dist / 75.0f);
                actor_draw(arg0, arg1);
            }
        }
    } else {
        func_800B99CC(arg1, mem->alpha, mem->color);
    }
}

s32 func_80800294_ch1pfreeze(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_04_UNFROZEN:
            func_808002D0_ch1pfreeze(arg0, 4);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808002D0_ch1pfreeze(Actor* arg0, s32 state)
{
    FreezeMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (state) {
        case 2:
            ml_vec3i_assign_value(mem->color, 0x80, 0xC0, 0xFF);
            mem->alpha = 0;
            mem->timer = 0.25f;
            mem->duration = 0.25f;
            mem->progress = 0.0f;
            break;
        case 3:
            func_80103110(arg0, 0);
            break;
        case 4:
            _sufreezy_entrypoint_4(arg0->unk0, 8);
            mem->timer = 0.25f;
            mem->duration = 0.25f;
            func_80103110(arg0, 1);
            break;
    }
    func_80101FDC(arg0, state);
}

Unk80132ED0* ch1pfreeze_entrypoint_1(s32 playerId)
{
    Actor* actor;
    f32 pos[3];

    character_getCoords(playerId, pos);
    actor = actor_spawnWithYaw_f32(PROP_2C5_1P_FREEZE, pos, 0);
    ((FreezeMem*)actor_getAdditionalMem(actor, 0))->playerId = playerId;
    actor->rotation[1] = character_getYaw(playerId);
    func_808002D0_ch1pfreeze(actor, 2);
    return actor->unk0;
}
