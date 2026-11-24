#include "ch/torpedo.h"

#define TORPEDO_DATA(a) ((TorpedoData*)(a)->actorData)

void func_808001E0_chtorpedo(Actor* this, s32 state);

void func_808003DC_chtorpedo(Actor* this);
void func_80800394_chtorpedo(Actor* this);
s32 func_80800720_chtorpedo(Actor* this, s32 msg, s32 arg2);

s32 D_80800840_chtorpedo[29] = {0xC0023, 0x2B0200, 0x280002D, 0x140028, 0x220014, 0x1E0023, 0x30041A, 0xC002D, 0x2B0180,
    0x200002D, 0x320046, 0x220021, 0x26002E, 0x3A061A, 0xC0037, 0x2B0100, 0x180002D,
    0x460050, 0x220028, 0x350040, 0x4C071A, 0xC003C, 0x2D0050, 0x5A002B, 0x800100,
    0x22003D, 0x40004A, 0x59081A, 0};
s32 D_808008B4_chtorpedo[16] = {0x610001D, 0x9D60015, 0x190099, 0x320002, 0x161000, 0x1E001E, 0x1E000E, 0x32003C,
    0x190000, 34, 0x9900CC, 0x1800200, 0x2A0008, 0x800B3, 0xB3000F, 0};
s32 D_808008F4_chtorpedo[9] = {0x2B0066, 0x8C0022, 0xC000C, 0x1C001C, 0x2CFFD8, 0xFFD8FFD8, 0x280028, 0x28011A, 0};
s32 D_80800918_chtorpedo[14] = {0x220033, 0x660100, 0x166002B, 0x730073, 0x180000, 0x132600, 0x26000022, 0x260033,
    0x9900B3, 0x2CFFD8, 0xFFD8FFD8, 0x280028, 0x28011A, 0};
u32 D_80800950_chtorpedo[3] = {0xFF, 0xC0, 0x40};
ActorData D_8080095C_chtorpedo = {634, 360, 0x627, 1, NULL, func_808003DC_chtorpedo, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 4}}, func_80800394_chtorpedo, func_80108ED0, 0x34, 0,
    NULL, func_80107C2C, {{0, 0}}, func_80800720_chtorpedo, 0, 0};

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
        func_800EFA98(pos, TORPEDO_DATA(this)->velocity, -70.0f);
        ml_vec3f_add(pos, this->position);
        func_800BABB8(0, pos, NULL, 1.0f, D_808008B4_chtorpedo);
        func_800EFA98(pos, TORPEDO_DATA(this)->velocity, -50.0f);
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
            light = func_800C8A98();
            func_800C8E84(light, D_80800950_chtorpedo);
            func_800C8CB8(light, this->position);
            func_800C8E54(light, 300.0f, 750.0f);
            func_800CB840(6, (s32)this);
            func_80109BEC(this->position, 150.0f, 2, 0, 0, this->unk0);
            if (func_8010CC10(this->position, 150.0f)) {
                func_800EFA98(pos, TORPEDO_DATA(this)->velocity, -200.0f);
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
            func_800CB840(6, (s32)this);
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
void *chtorpedo_entrypoint_0(f32 *spawn_pos, f32 *param_1, f32 *rotation, s32 callback, s32 argument,
                             f32 water_level)
{
    Actor *torpedo;
    f32 hit_pos[3];
    u8 *local;
    f32 dir[3];
    if (func_800C6A7C(param_1, spawn_pos, hit_pos, 0x20020)) {
        ml_getdiff_vec3f(dir, param_1, spawn_pos);
        ml_vec3f_set_length(dir, 1.0f);
        ml_vec3f_add(spawn_pos, dir);
    }
    torpedo = (Actor *) func_80108474(0x168, spawn_pos, 0);
    local = (u8 *) actor_getAdditionalMem(torpedo, 0);
    if (1) {
    }
    *(f32 *) ((u8 *) torpedo + 0x34) = 0.0f;
    ml_vec3f_copy((u8 *) torpedo + 0x28, rotation);
    func_80800350_chtorpedo(torpedo);
    ml_vec3f_copy(local + 0x14, spawn_pos);
    *(f32 *) (local + 0x20) = 0.0f;
    *(s32 *) (local + 0x2C) = callback;
    *(s32 *) (local + 0x30) = argument;
    *(f32 *) (local + 0x24) = water_level;
    *(s32 *) (local + 0x28) = 0;
    actor_disableCollision(torpedo);
    _sumissilehome_entrypoint_0(torpedo, local);
    _sumissilehome_entrypoint_3(torpedo, local, argument);
    if (map_getCurrent() == 0x181)
        _sumissilehome_entrypoint_1(torpedo, local, 0x1C7);
    else if (func_800EA068(0x20))
        _sumissilehome_entrypoint_4(torpedo, local, 1);
    _sumissilehome_entrypoint_2(torpedo, local, 4000.0f);
    _sumissilehome_entrypoint_5(torpedo, local, 4000.0f, 1200.0f);
    func_808001E0_chtorpedo(torpedo, 2);
    return torpedo->unk0;
}

s32 func_80800720_chtorpedo(Actor* this, s32 msg, s32 arg2)
{
    TorpedoMem* mem;

    mem = actor_getAdditionalMem(this, 0);
    switch (msg) {
        case 0x2C:
            mem->callback = NULL;
            actor_mark_delete(this);
            break;

        case 5:
            func_808001E0_chtorpedo(this, 3);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            func_80109EEC(this, 0x10);
            break;

        case 0x78:
            if (mem->callback != NULL) {
                mem->callback(this->unk0, 0x78, mem->callbackArg);
                mem->callback = NULL;
            }
            actor_mark_delete(this);
            break;

        case 0x98:
            mem->unk28 = TRUE;
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chtorpedo_entrypoint_1()
{
    return &D_8080095C_chtorpedo;
}
