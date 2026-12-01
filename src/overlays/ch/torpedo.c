#include "ch/torpedo.h"

#define TORPEDO_DATA(a) ((TorpedoData*)(a)->actorData)

void func_808001E0_chtorpedo(Actor* this, s32 state);

void func_808003DC_chtorpedo(Actor* this);
void func_80800394_chtorpedo(Actor* this);
s32 func_80800720_chtorpedo(Actor* this, s32 msg, s32 arg2);

s16 D_80800840_chtorpedo[58] = {
    12, 35, 43, 512, 640, 45, 20, 40, 34, 20, 30, 35, 48, 1050, 12, 45, 43, 384, 512, 45, 50, 70,
    34, 33, 38, 46, 58, 1562, 12, 55, 43, 256, 384, 45, 70, 80, 34, 40, 53, 64, 76, 1818, 12, 60,
    45, 80, 90, 43, 128, 256, 34, 61, 64, 74, 89, 2074, 0, 0
};
s16 D_808008B4_chtorpedo[32] = {
    1552, 29, ASSET_9D6_SPRITE_EXPLOSION, 21, 25, 153, 50, 2, 22, 4096, 30, 30, 30, 14, 50, 60, 25, 0, 0, 34, 153, 204,
    384, 512, 42, 8, 8, 179, 179, 15, 0, 0
};
s16 D_808008F4_chtorpedo[18] = {43, 102, 140, 34, 12, 12, 28, 28, 44, -40, -40, -40, 40, 40, 40, 282, 0, 0};
s16 D_80800918_chtorpedo[28] = {
    34, 51, 102, 256, 358, 43, 115, 115, 24, 0, 19, 9728, 9728, 34, 38, 51, 153, 179, 44, -40, -40,
    -40, 40, 40, 40, 282, 0, 0
};
s32 D_80800950_chtorpedo[3] = {0xFF, 0xC0, 0x40};
ActorData D_8080095C_chtorpedo = {MARKER_27A_TORPEDO, PROP_168_TORPEDO, ASSET_627_MODEL_SUBMARINE_TORPEDO, 1, NULL, func_808003DC_chtorpedo, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 4}}, func_80800394_chtorpedo, func_80108ED0, 0x34, 0,
    NULL, actor_new, {{0, 0}}, func_80800720_chtorpedo, NULL};

void func_80800000_chtorpedo(Actor* this, TorpedoMem* mem)
{
    if (this->position[1] < mem->waterY) {
        func_800BABB8(_fxairbub_entrypoint_1(this->position, 5.0f, this->position[1] + 200.0f, 1.0f), this->position, NULL, 1.0f, D_808008F4_chtorpedo);
    } else {
        func_800BABB8(_fxdlsmoke_entrypoint_0(this->position), this->position, NULL, 1.0f, D_80800918_chtorpedo);
    }
}

void func_808000B8_chtorpedo(Actor* this)
{
    TorpedoMem* mem;
    f32 pos[3];

    mem = actor_getAdditionalMem(this, 0);
    if (!mem->unk28) {
        func_800E1610(0, 20.0f, 0.6f, this->position);
        ml_vec3f_getVectorOfMagnitude(pos, TORPEDO_DATA(this)->velocity, -70.0f);
        ml_vec3f_add(pos, this->position);
        func_800BABB8(0, pos, NULL, 1.0f, D_808008B4_chtorpedo);
        ml_vec3f_getVectorOfMagnitude(pos, TORPEDO_DATA(this)->velocity, -50.0f);
        ml_vec3f_add(pos, this->position);
        if (this->position[1] < mem->waterY) {
            func_800BABB8(_fxairbub_entrypoint_1(pos, 100.0f, pos[1] + 200.0f, 1.0f), pos, this->position, 1.0f, D_80800840_chtorpedo);
        }
    }
}

void func_808001E0_chtorpedo(Actor* this, s32 state)
{
    s32 light;
    s32 player;
    f32 pos[3];

    if (state != this->unk70_10) {
        func_80101FDC(this, state);
        if (this->unk70_10 == 3) {
            light = light_createNew();
            light_setColors(light, D_80800950_chtorpedo);
            light_setPosition(light, this->position);
            func_800C8E54(light, 300.0f, 750.0f);
            func_800CB840(6, (s32) this);
            func_80109BEC(this->position, 150.0f, 2, 0, 0, this->unk0);
            if (func_8010CC10(this->position, 150.0f)) {
                ml_vec3f_getVectorOfMagnitude(pos, TORPEDO_DATA(this)->velocity, -200.0f);
                ml_vec3f_add(pos, this->position);
                func_8010CCE0();
                while ((player = func_8010CCEC()) != -1) {
                    func_800F7A7C(player, ((TorpedoMem*)actor_getAdditionalMem(this, 0))->missile.unk0, 1, 7, pos);
                }
            }
            _chlightfader_entrypoint_1(light, 1.0f, 1);
            func_800CB870();
            func_808000B8_chtorpedo(this);
        }
    }
}

void func_80800350_chtorpedo(Actor* this)
{
    f32 angles[2];

    func_800F1A88(TORPEDO_DATA(this)->velocity, angles);
    this->rotation[0] = -angles[0];
    this->rotation[1] = angles[1];
}

void func_80800394_chtorpedo(Actor* this)
{
    TorpedoMem* mem;

    mem = actor_getAdditionalMem(this, 0);
    if (mem->callback != NULL) {
        mem->callback(this->unk0, 5, mem->callbackArg);
    }
}

void func_808003DC_chtorpedo(Actor* this)
{
    f32 timer;
    f32 dt;
    Unk80132ED0* other;
    s32 hits;
    s32 hit;
    TorpedoMem* mem;
    s32 pad;

    mem = actor_getAdditionalMem(this, 0);
    timer = mem->timer;
    dt = time_getDelta();
    switch (this->unk70_10) {
        case 2:
            _sumissilehome_entrypoint_6(this, &mem->missile);
            hits = func_8010B990(this, 0x100004);
            if (hits == 0x20) {
                func_8010AA78(this->position);
            }
            func_80800350_chtorpedo(this);
            this->rotation[2] += dt * 1200.0f;
            func_80800000_chtorpedo(this, mem);
            actor_enableCollision(this);
            func_800CB840(6, (s32) this);
            other = func_800CD820(this->unk0, mem->prevPos, this->position, 40.0f);
            func_800CB870();
            actor_disableCollision(this);
            hit = other != NULL;
            if (func_8010D350(mem->prevPos, this->position, 40.0f, mem->missile.unk0) != -1) {
                hit = TRUE;
            }
            if (hits == 0x20 || hit || 3.0f < timer) {
                func_808001E0_chtorpedo(this, 3);
            }
            break;

        case 3:
            actor_mark_delete(this);
            break;
    }
    mem->timer = timer + dt;
    ml_vec3f_copy(mem->prevPos, this->position);
}

// Spawns the torpedo (actor 0x168); callback is invoked with argument on message 0x78.
Unk80132ED0 *chtorpedo_entrypoint_0(f32 *spawn_pos, f32 *param_1, f32 *rotation, TorpedoCallback callback,
                                    s32 argument, f32 water_level)
{
    Actor *torpedo;
    f32 hit_pos[3];
    TorpedoMem *local;
    f32 dir[3];
    if (func_800C6A7C(param_1, spawn_pos, hit_pos, 0x20020)) {
        ml_getdiff_vec3f(dir, param_1, spawn_pos);
        ml_vec3f_set_length(dir, 1.0f);
        ml_vec3f_add(spawn_pos, dir);
    }
    torpedo = actor_spawnWithYaw_f32(PROP_168_TORPEDO, spawn_pos, 0);
    local = actor_getAdditionalMem(torpedo, 0);
    if (1) {
    }
    TORPEDO_DATA(torpedo)->unk1C = 0.0f;
    ml_vec3f_copy(TORPEDO_DATA(torpedo)->velocity, rotation);
    func_80800350_chtorpedo(torpedo);
    ml_vec3f_copy(local->prevPos, spawn_pos);
    local->timer = 0.0f;
    local->callback = callback;
    local->callbackArg = argument;
    local->waterY = water_level;
    local->unk28 = 0;
    actor_disableCollision(torpedo);
    _sumissilehome_entrypoint_0(torpedo, &local->missile);
    _sumissilehome_entrypoint_3(torpedo, &local->missile, argument);
    if (map_getCurrent() == MAP_181_JRL_SEA_BOTTOM_CAVERN)
        _sumissilehome_entrypoint_1(torpedo, &local->missile, MARKER_1C7_MINI_SUB_CHALLENGE_SHRAPNEL);
    else if (func_800EA068(0x20))
        _sumissilehome_entrypoint_4(torpedo, &local->missile, 1);
    _sumissilehome_entrypoint_2(torpedo, &local->missile, 4000.0f);
    _sumissilehome_entrypoint_5(torpedo, &local->missile, 4000.0f, 1200.0f);
    func_808001E0_chtorpedo(torpedo, 2);
    return torpedo->unk0;
}

s32 func_80800720_chtorpedo(Actor* this, s32 msg, s32 arg2)
{
    TorpedoMem* mem;

    mem = actor_getAdditionalMem(this, 0);
    switch (msg) {
        case EVENT_2C_REMOVE:
            mem->callback = NULL;
            actor_mark_delete(this);
            break;

        case EVENT_05_EXPLODE:
            func_808001E0_chtorpedo(this, 3);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            func_80109EEC(this, 0x10);
            break;

        case EVENT_78_MULTIPLAYER_GAME_OVER:
            if (mem->callback != NULL) {
                mem->callback(this->unk0, 0x78, mem->callbackArg);
                mem->callback = NULL;
            }
            actor_mark_delete(this);
            break;

        case EVENT_98_SHOT_SCORED:
            mem->unk28 = TRUE;
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chtorpedo_entrypoint_1(void)
{
    return &D_8080095C_chtorpedo;
}
