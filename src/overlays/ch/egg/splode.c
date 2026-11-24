#include "ch/egg/splode.h"


typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    f32 unk8;
    f32 unkC;
    s32 unk10;
} EggSplodeData;

f32 func_80800548_cheggsplode(s32);
void func_808006F0_cheggsplode(Actor* arg0);
void func_80800778_cheggsplode(Actor* arg0, s32 arg1);

typedef struct {
    s32 owner;
    s16 kind;
    s16 unk_6;
    f32 time;
    f32 max_radius;
    s32 light;
} EggSplodeLocal;

void func_8080000C_cheggsplode();
s32 func_808007D4_cheggsplode(s32 arg0, s32 arg1);
void func_8080035C_cheggsplode(Actor* arg0);
void func_8080041C_cheggsplode(Actor* arg0);
s32 func_808002A8_cheggsplode(Actor* arg0, s32 arg1, s32 arg2);

u8 D_80800820_cheggsplode[72] = {0x7, 0x10, 0x0,  0x1D, 0x9, 0xD6, 0x0, 0x15, 0x0, 0x2,  0x0,  0x99,
                                 0x0, 0x16, 0x10, 0x0,  0x0, 0x1E, 0x0, 0x32, 0x0, 0x32, 0x0,  0xE,
                                 0x0, 0x6E, 0x0,  0x78, 0x0, 0x26, 0x0, 0x0,  0x0, 0x0,  0xFF, 0x9C,
                                 0x0, 0x0,  0x0,  0x0,  0x0, 0x64, 0x0, 0x19, 0x0, 0x1,  0x0,  0x1,
                                 0x0, 0x22, 0x0,  0x99, 0x0, 0xCC, 0x1, 0x99, 0x2, 0x0,  0x0,  0x2A,
                                 0x0, 0xA,  0x0,  0xA,  0x0, 0x80, 0x0, 0x8C, 0x0, 0xF,  0x0,  0x0};
u8 D_80800868_cheggsplode[72] = {0x5, 0x10, 0x0,  0x1D, 0x9, 0xD6, 0x0, 0x15, 0x0, 0x2,  0x0,  0x99,
                                 0x0, 0x16, 0x10, 0x0,  0x0, 0x1E, 0x0, 0x32, 0x0, 0x32, 0x0,  0xE,
                                 0x0, 0x1E, 0x0,  0x3C, 0x0, 0x26, 0x0, 0x0,  0x0, 0x0,  0xFF, 0x9C,
                                 0x0, 0x0,  0x0,  0x0,  0x0, 0x64, 0x0, 0x19, 0x0, 0x0,  0x0,  0x0,
                                 0x0, 0x22, 0x0,  0x99, 0x0, 0xCC, 0x2, 0x0,  0x2, 0xCC, 0x0,  0x2A,
                                 0x0, 0x8,  0x0,  0x8,  0x0, 0x66, 0x0, 0x66, 0x0, 0xF,  0x0,  0x0};
s32 D_808008B0_cheggsplode[12] = {0x110001D, 0x9D60015, 0x200CC, 0x161000, 0x1E0032, 0x320019, 0, 0x2200CC, 0xCC0380,
    0x380002B, 0x590059, 0x11A0000};
u8 D_808008E0_cheggsplode[160] = {
    0x4, 0x10, 0x0,  0x1D, 0x9, 0xDC, 0x0, 0x2C, 0xFF, 0xD8, 0x0, 0x32, 0xFF, 0xD8, 0x0,  0x28,
    0x0, 0x64, 0x0,  0x28, 0x0, 0x15, 0x0, 0x14, 0x0,  0x66, 0x0, 0x20, 0xDE, 0xA7, 0x71, 0x6E,
    0x0, 0x22, 0x1,  0x0,  0x1, 0x80, 0x2, 0x0,  0x3,  0x0,  0x0, 0x16, 0x10, 0x0,  0x0,  0x18,
    0x0, 0x0,  0x0,  0x3,  0x0, 0x0,  0x0, 0x0,  0x0,  0x2B, 0x2, 0xCC, 0x3,  0xCC, 0x0,  0x21,
    0x0, 0x0,  0x0,  0x0,  0x0, 0x0,  0x0, 0xA,  0xFF, 0x9C, 0x0, 0x28, 0x0,  0x0,  0xFF, 0x9C,
    0x0, 0x28, 0x0,  0x0,  0x1, 0x1A, 0x0, 0x21, 0x0,  0x0,  0x0, 0x0,  0x0,  0x5A, 0x0,  0xA,
    0x0, 0x64, 0x0,  0x28, 0x0, 0x0,  0x0, 0x64, 0x0,  0x28, 0x0, 0x0,  0x1,  0x1A, 0x0,  0x21,
    0x0, 0x0,  0x0,  0x0,  0x0, 0xB4, 0x0, 0xA,  0x0,  0x0,  0x0, 0x28, 0xFF, 0x9C, 0x0,  0x0,
    0x0, 0x28, 0xFF, 0x9C, 0x1, 0x1A, 0x0, 0x21, 0x0,  0x0,  0x0, 0x0,  0x1,  0xE,  0x0,  0xA,
    0x0, 0x0,  0x0,  0x28, 0x0, 0x64, 0x0, 0x0,  0x0,  0x28, 0x0, 0x64, 0x1,  0x1A, 0x0,  0x0};
s16 D_80800980_cheggsplode[10] = {19, 1043, 24, 13, 243, 268, 1, 1000, 5000, 0};
ActorData D_80800994_cheggsplode = {362, 690, 0, 1, NULL, func_8080035C_cheggsplode, func_80105834, func_8010A730, 0,
    0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0x14, 0, func_8080041C_cheggsplode, func_80107C2C,
    {{-32768, 1538}}, func_808002A8_cheggsplode, 0, 0};
u32 D_808009DC_cheggsplode[3] = {0xFF, 0xC0, 0x40};
s32 D_808009E8_cheggsplode[18] = {0x1130016, 0x14000015, 204, 0x400CC, 0x70001, 0x2B0099, 0xCC0022, 0x1000100, 0x660099,
    0xE000A, 0x14002D, 0x4B00578, 0x1BFC18, 0xFB500027, 0xC800C8, 0x1900190, 0, 0};

ActorData* cheggsplode_entrypoint_0()
{
    return &D_80800994_cheggsplode;
}

// Grows the blast over ~0.45 s and damages actors and players in range.
void func_8080000C_cheggsplode(actor, unk_0) Actor *actor;
s32 unk_0;
{
    f32 radius;
    f32 prev_time;
    f32 progress;
    EggSplodeLocal *data;
    s32 owner;
    s32 unk_1;
    s32 player;

    // Matching: needed for the match.
    data = actor_getAdditionalMem(*(Actor **) &actor, 0);
    prev_time = data->time;
    data->time += time_getDelta();
    progress = data->time * 2.2222223f;
    // Smoke and fire particles, once at 0.12 s.
    if (0.12f < data->time && prev_time < 0.12f) {
        func_800BABB8(0, actor->position, 0, 1.0f, D_80800820_cheggsplode);
        func_800BABB8(0, actor->position, 0, 1.0f, D_80800868_cheggsplode);
        if (!func_800D3948()) {
            func_800BABB8(0, actor->position, 0, 1.0f, D_808008E0_cheggsplode);
        }
    }
    if (1.0f < progress) {
        progress = 1.0f;
        actor->unk70_10 = 5;
    }
    radius = (data->max_radius - 50.0f) * progress + 50.0f;
    if (data->unk_6 == 0 && character_existsAtIndex(data->owner) && func_8010CC10(actor->position, radius)) {
        owner = data->owner;
        unk_1 = _gcegg_entrypoint_7(data->kind);
        func_8010CCE0();
        for (player = func_8010CCEC(); player != -1; player = func_8010CCEC()) {
            if (func_808007D4_cheggsplode(actor, player)) {
                func_800F7A7C(player, owner, unk_1, 5, actor->position);
                func_80800778_cheggsplode(actor, player);
            }
        }
    }
    if (data->unk_6 == 0) {
        func_800CB840(7, actor);
        func_80109C4C(actor->position, radius, 2, 0, 0, *(s32 *) actor, unk_0);
        func_800CB870();
    }
    if (data->light != 0) {
        func_800C8E54(data->light, 1.5f * radius, 3.5f * radius);
    }
}

s32 func_808002A8_cheggsplode(Actor* arg0, s32 arg1, s32 arg2)
{
    EggSplodeData* sp1C;
    s32 temp_v0;

    sp1C = (EggSplodeData*)actor_getAdditionalMem(arg0, 0);
    switch (arg1)
    {
    case 0x9F:
    {
        if (func_800D3948() == 0)
        {
            sp1C->unk6 = 1;
        }
        return 1;
    }
    case EVENT_95_ACTOR_SPAWNED:
    {
        if (func_800BF8E4() > 0)
        {
            temp_v0 = func_800C8A98();
            sp1C->unk10 = temp_v0;
            func_800C8E84(temp_v0, &D_808009DC_cheggsplode);
            func_800C8CB8(sp1C->unk10, arg0->position);
        }
        return 1;
    }
    }
    return 0;

}

void func_8080035C_cheggsplode(Actor* arg0)
{
    EggSplodeData* data;

    data = (EggSplodeData*)actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10)
    {
    case 2:
    case 3:
        func_8080000C_cheggsplode(arg0, 0x26F);
        break;
    case 4:
        func_8080000C_cheggsplode(arg0, 0x270);
        break;
    case 5:
        if (data->unk10 != 0)
        {
            data->unk10 = _chlightfader_entrypoint_1(data->unk10, 1.0f, 2);
        }
        actor_mark_delete(arg0);
        break;
    }
}

void func_8080041C_cheggsplode(Actor* arg0)
{
    EggSplodeData* data;
    s32 player;

    data = (EggSplodeData*)actor_getAdditionalMem(arg0, 0);
    player = data->unk0;
    if (!character_existsAtIndex(player))
    {
        player = character_getActiveIndex();
    }
    data->unk8 = 0.0f;
    func_800E1610(0, 20.0f, 0.6f, arg0->position);
    func_800187B4(character_getControllerIndex(player), 0.85f, 0.45f, 0.6f);
    arg0->position[1] += 60.0f;
    func_800BABB8(0, arg0->position, NULL, 1.0f, D_808008B0_cheggsplode);
    if (data->unk4 != 5)
    {
        func_808006F0_cheggsplode(arg0);
    }
    func_8010D930(6, -1, arg0->position, D_80800980_cheggsplode);
    data->unk10 = 0;
    if (character_existsAtIndex(player))
    {
        func_80800778_cheggsplode(arg0, player);
    }
}

f32 func_80800548_cheggsplode(s32 arg0)
{
    if (character_existsAtIndex(arg0))
    {
        return func_800F693C(arg0) ? 250.0f : 190.0f;
    }
    return 190.0f;
}

void cheggsplode_entrypoint_1(s32 arg0, s32 arg1, s32 arg2)
{
    Actor* temp_v0;
    EggSplodeData* temp_v0_2;

    temp_v0 = func_801084B0(0x2B2, arg0);
    temp_v0_2 = (EggSplodeData*)actor_getAdditionalMem(temp_v0, 0);
    temp_v0_2->unk6 = 0;
    temp_v0_2->unk4 = arg2;
    temp_v0_2->unk0 = arg1;
    if (arg2 != 4)
    {
        if (arg2 == 6)
        {
            temp_v0->unk70_10 = 3;
            temp_v0_2->unkC = 350.0f;
        }
    }
    else
    {
        temp_v0->unk70_10 = 2;
        temp_v0_2->unkC = func_80800548_cheggsplode(arg1);
    }
}

void cheggsplode_entrypoint_2(f32 arg0[3], f32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    Actor* sp1C;
    EggSplodeData* temp_v0_2;

    sp1C = func_80108474(0x2B2, arg0, arg1);
    temp_v0_2 = (EggSplodeData*)actor_getAdditionalMem(sp1C, 0);
    temp_v0_2->unk0 = arg2;
    temp_v0_2->unk4 = arg3;
    temp_v0_2->unk6 = (arg4 == 0);
    if (arg3 == 5)
    {
        sp1C->unk70_10 = 4;
        temp_v0_2->unkC = func_80800548_cheggsplode(arg2);
    }
}

void func_808006F0_cheggsplode(Actor* arg0)
{
    u16 id;
    s32 particle;

    particle = func_800B53A4(6);
    id = (arg0->unk70_10 == 3) ? 0x875 : 0x9B1;
    func_800BA670(particle, id);
    func_800BABB8(particle, arg0->position, arg0->position, 0.25f, D_808009E8_cheggsplode);
    func_800BA22C(particle, 6);
}

void func_80800778_cheggsplode(Actor* arg0, s32 arg1)
{
    if (func_800D3948() == 0 && character_existsAtIndex(arg1) && func_800F6CC8(arg1))
    {
        ((EggSplodeData*)actor_getAdditionalMem(arg0, 0))->unk6 = 1;
    }
}

s32 func_808007D4_cheggsplode(s32 arg0, s32 arg1)
{
    if (func_800F6478(arg1) == 0)
    {
        return 0;
    }
    return 1;
}
