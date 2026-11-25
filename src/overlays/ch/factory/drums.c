#include "common.h"
#include "core1/1E29B60.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EA5180.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECD170.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDCA30.h"
#include "core2/1EE06E0.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4270.h"
#include "core2/1EE5DF0.h"
#include "core2/rand.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiefind.h"
#include "su/baddiejoy.h"
#include "su/baddierouteDll.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} FactoryDrumsData;

#define FACTORYDRUMS_DATA(a) ((FactoryDrumsData *) (a)->actorData)

typedef struct {
    /* 0x00 */ u8 pad0[6];
    /* 0x06 */ u16 unk6;
} FactoryDrumsMem;

typedef struct FactoryDrumFlags {
    u32 pad_0 : 2;
    u32 stick_driven : 1;
    u32 pad_1 : 29;
} FactoryDrumFlags;
typedef struct {
    u8 pad_0[0x64];
    u32 pad_1 : 2;
    u32 stick_driven : 1;
    u32 pad_2 : 29;
    u8 pad_3[0x10];
    u32 pad_4 : 29;
    u32 unk_78 : 1;
    u32 pad_5 : 2;
} FactoryDrumStateFlags;
void func_80800CD0_chfactorydrums();

void func_808003DC_chfactorydrums(Actor *drum);
int func_808003A8_chfactorydrums();
s32 func_80800D90_chfactorydrums();

u8 D_80800FE0_chfactorydrums[20] = {0x0, 0x1, 0x0, 0x0, 0x0, 0x8, 0x0, 0x0, 0x0, 0x8,
                                    0x0, 0x0, 0x0, 0x7, 0x0, 0x0, 0x0, 0x9, 0x0, 0x0};
ActorAnimation D_80800FF4_chfactorydrums[10] = {
    {0.0f, 0, 0},
    {0.467f, 684, 68},
    {0.467f, 684, 66},
    {0.287f, 679, 1},
    {0.467f, 684, 146},
    {0.66f, 683, 66},
    {0.66f, 683, 66},
    {0.66f, 683, 98},
    {0.467f, 684, 68},
    {0.467f, 684, 68},
};
u8 D_80801044_chfactorydrums[60] = {
    0x0, 0x0,  0x0,  0x3,  0x40, 0x19, 0x99, 0x9A, 0x1,  0x1,  0x0,  0x0,  0x0,  0x0,  0x0,
    0x1, 0x40, 0x19, 0x99, 0x9A, 0x1,  0x12, 0x0,  0x0,  0x0,  0x0,  0x0,  0xA,  0x3F, 0xC0,
    0x0, 0x0,  0x2,  0x3,  0x0,  0x0,  0x0,  0x0,  0x0,  0x18, 0x3F, 0xC0, 0x0,  0x0,  0x2,
    0x3, 0x0,  0x0,  0x0,  0x0,  0x0,  0x2A, 0x3F, 0x99, 0x99, 0x9A, 0x2,  0x6C, 0x0,  0x0};
s16 D_80801080_chfactorydrums[6] = {19, 1244, 22, 14000, 0, 0};
Vec3f D_8080108C_chfactorydrums = {0.0f, 0.5f, -1.0f};
s16 D_80801098_chfactorydrums[12] = {19, 1237, 22, 16000, 13, 204, 230, 1, 200, 6000, 0, 0};
f32 D_808010B0_chfactorydrums[12] = {0.0f, 0.2f, 0.15f, 1.0f, 0.35f, 0.8f,
                                     0.5f, 0.2f, 0.65f, 1.0f, 0.85f, 0.8f};
Vec3f D_808010E0_chfactorydrums = {1.1f, -0.0014f, 0.35f};
s16 D_808010EC_chfactorydrums[36] = {
    29, 2505, 22, 4096, 43, 384, 768, 34, 128, 256, 1280, 2560, 21, 51, 76, 25, 0, 7, 44, -40, 50,
    -40, 40, 150, 40, 32, -1, -176, 10, -40, 0, -40, 40, 200, 40, 0
};
s16 D_80801134_chfactorydrums[36] = {
    29, 2512, 22, 4096, 43, 384, 768, 34, 128, 256, 1280, 2560, 21, 51, 76, 25, 0, 7, 44, -40, 50,
    -40, 40, 150, 40, 32, 240, 848, 10, -40, 0, -40, 40, 200, 40, 0
};
s16 D_8080117C_chfactorydrums[30] = {
    20, 22, 5126, 43, 512, 768, 45, 600, 800, 27, -3000, -2500, 35, 256, 49, -20, -5, 11, 25, 25,
    50, 0, 21, 0, 179, 4, 140, 7, 4, 0
};
s16 D_808011B8_chfactorydrums[10] = {19, 1224, 22, 24000, 1, 200, 6000, 10, 332, 0};
s16 D_808011CC_chfactorydrums[30] = {
    29, 2512, 22, 4096, 43, 384, 512, 34, 128, 256, 1280, 2560, 21, 0, 76, 25, 0, 7, 44, -40, 50,
    -40, 40, 150, 40, 32, 240, 848, 0, 0
};
s16 D_80801208_chfactorydrums[36] = {
    29, 2505, 22, 4096, 43, 384, 768, 34, 128, 256, 1280, 2560, 21, 51, 76, 25, 0, 7, 44, -40, 50,
    -40, 40, 150, 40, 32, -1, -176, 10, -40, 0, -40, 40, 200, 40, 0
};
f32 D_80801250_chfactorydrums[3] = {0.0f, 250.0f, 0.0f};
ActorData D_8080125C_chfactorydrums = {
    277, 1008, 0x7CF, 1, D_80800FF4_chfactorydrums, func_808003DC_chfactorydrums, func_80105834,
    func_80101870, 0xBB8, 0, 1.5f, 0, 0, {{17285, 545}}, NULL, func_80108ED0, 12, 0,
    func_808003A8_chfactorydrums, func_80107C2C, {{-32766, 21533}}, func_80800D90_chfactorydrums,
    D_80800FE0_chfactorydrums
};

// Returns nonzero while the zone has fewer active drums than the cap allows.
s32 func_80800000_chfactorydrums(Actor *drum)
{
    s32 count;
    Actor *actors[9];
    s32 found;
    s32 i;

    count = 0;
    found = _subaddiefind_entrypoint_4(0x3FF, actors, 10);
    for (i = 0; i < found; i++) {
        if (func_800CC338(actors[i]->position, drum->unk70_25 - 1,
                          drum->unk70_4 - 1)) {
            count++;
        }
    }
    found = _subaddiefind_entrypoint_4(0x3F0, actors, 10);
    for (i = 0; i < found; i++) {
        if (actors[i]->unk70_10 == 5 &&
            func_800CC338(actors[i]->position, drum->unk70_25 - 1,
                          drum->unk70_4 - 1)) {
            count++;
        }
    }
    return count < (s32) drum->unk74_7 - 0x32;
}

// Returns 1 if no other active drum is on the same side of the player (dot product test).
s32 func_80800130_chfactorydrums(Actor *drum)
{
    Actor *drums[10];
    s32 found;
    s32 i;
    s32 result;
    f32 player_pos[3];
    f32 drum_vec[3];
    f32 other_vec[3];
    result = 1;
    found = _subaddiefind_entrypoint_4(0x3F0, drums, 10);
    for (i = 0; i < found; i++) {
        if ((drums[i]->unk70_10 == 3 || drums[i]->unk70_10 == 5) &&
            drum != drums[i]) {
            character_getCoords(character_getActiveIndex(), player_pos);
            ml_vec3f_copy(other_vec, drums[i]->position);
            ml_vec3f_copy(drum_vec, drum->position);
            ml_vec3f_subtract(other_vec, player_pos);
            ml_vec3f_subtract(drum_vec, player_pos);
            ml_vec3f_normalizeMagnitude(other_vec);
            ml_vec3f_normalizeMagnitude(drum_vec);
            result &= ((other_vec[0] * drum_vec[0] + other_vec[1] * drum_vec[1]) +
                        other_vec[2] * drum_vec[2]) <= 0.0f;
            if (result == 0)
                return 0;
        }
    }
    return result;
}

// Wake-up check: after a random 3-5 s timer, switch to state 5 if the zone cap allows it.
void func_808002B8_chfactorydrums(Actor *drum)
{
    if (((FactoryDrumFlags *) ((u8 *) drum + 0x64))->stick_driven) {
        if (func_8001210C(7) && drum->unk74_7 != 0x32) {
            if (func_80800000_chfactorydrums(drum) && _subaddiejoy_entrypoint_6(drum, 1)) {
                func_80102424(drum, 5);
            }
        }
    } else if (timer_reachedZero_dupe(&drum->unk58) && func_8001210C(7)) {
        if (drum->unk74_7 != 0x32 && func_80800000_chfactorydrums(drum)) {
            func_80102424(drum, 5);
        }
        drum->unk58 = rand_fBounded(3.0f, 5.0f);
    }
}

int func_808003A8_chfactorydrums(actor)
Actor *actor;
{
    s32 route;
    route = actor_getAdditionalMem(actor, 0);
    // Matching: `| 0` is needed for the match.
    _subaddierouteDll_entrypoint_3(actor, route | 0, (s32) actor + 4);
}

void func_808003DC_chfactorydrums(Actor *drum)
{
    extern Vec3f D_8080108C_chfactorydrums;
    extern s16 D_80801080_chfactorydrums[6];
    extern s16 D_80801098_chfactorydrums[12];
    extern f32 D_808010B0_chfactorydrums[];
    extern Vec3f D_808010E0_chfactorydrums;
    extern s16 D_808010EC_chfactorydrums[36];
    extern s16 D_80801134_chfactorydrums[36];
    extern s16 D_8080117C_chfactorydrums[30];
    extern s16 D_808011B8_chfactorydrums[10];
    extern void _chfactorydrums_entrypoint_0(void);
    extern void _chfactorydrums_entrypoint_1(void);

    Vec3f dir;
    f32 value;
    FactoryDrumsMem *ptr;
    Emitter *fx_0;
    Emitter *fx_1;
    Emitter *fx_2;
    f32 unk_0;
    s32 moving;

    if (drum->unk70_10 != 7) {
        func_8010C93C(drum, drum->position, 0.5f);
    }

    if (((FactoryDrumStateFlags *) drum)->unk_78) {
        return;
    }

    switch (drum->unk70_10) {
        case 1:
            if (((FactoryDrumStateFlags *) drum)->stick_driven) {
                value = _subaddiejoy_entrypoint_3(drum);

                if (value >= 0.1f) {
                    func_80800CD0_chfactorydrums(drum, 2);
                }

                func_808002B8_chfactorydrums(drum);
                return;
            }

            if (timer_reachedZero_dupe(&drum->unk58) && func_8010C500(drum) &&
                func_80800130_chfactorydrums(drum)) {
                func_80800CD0_chfactorydrums(drum, 2);
            }
            break;

        case 2:
            _subaddieaudioquick_entrypoint_3(drum, drum->position,
                                             D_80801098_chfactorydrums, 0.5f);

            if (func_80101DDC(drum)) {
                func_80800CD0_chfactorydrums(drum, 3);

                drum->unk58 = rand_fBounded(3.0f, 5.0f);
            }

            if (((FactoryDrumStateFlags *) drum)->stick_driven) {
                _subaddiejoy_entrypoint_3(drum);

                func_80102BAC(drum, 1.5f, 1.0f, 20.0f);
            }
            break;

        case 3:
            dir = D_8080108C_chfactorydrums;

            if (func_80101E4C(drum, &dir)) {
                func_800C4140(((u16) (u32) (rand_fBounded(1.0f, 1.1f) * 1023.0f) << 21) + 0xFA45A,
                              drum->position, 0x4B000FA);
            }

            if (((FactoryDrumStateFlags *) drum)->stick_driven) {
                value = _subaddiejoy_entrypoint_3(drum);

                func_80102BAC(drum, 1.5f, 1.0f, 20.0f);

                // Possessed: the stick drives the speed.
                FACTORYDRUMS_DATA(drum)->unkC = value * 600.0f;

                func_8010BA80(drum, 0x201015, 0x20);

                unk_0 = ml_mapRange_f(FACTORYDRUMS_DATA(drum)->unkC, 500.0f, 600.0f,
                                        0.467000008f, 0.350250006f);

                func_80101CDC(drum, unk_0);
                func_808002B8_chfactorydrums(drum);
                return;
            }

            ptr = actor_getAdditionalMem(drum, 0);

            if (_subaddierouteDll_entrypoint_4(drum)) {
                if (func_8010C500(drum) && func_80800130_chfactorydrums(drum)) {
                    drum->unk54 = func_8010CD50(drum, character_getActiveIndex());
                } else {
                    func_80800CD0_chfactorydrums(drum, 4);
                }

                _subaddierouteDll_entrypoint_7(drum, ptr, drum->rotation[1],
                                               drum->unk54, 200.0f, 0x4802);

                drum->unk6C_0 = ptr->unk6;
            }

            FACTORYDRUMS_DATA(drum)->unkC =
                func_800F15F8(FACTORYDRUMS_DATA(drum)->unkC,
                              drum->unk50, time_getDelta() * 500.0f);

            _subaddierouteDll_entrypoint_5(drum, ptr, drum->unk6C_0, 0.3f, 1.0f, 200.0f);

            unk_0 = func_800F3780(func_80101F24(drum), D_808010B0_chfactorydrums, 6);

            func_8010C3A8(drum, 0x305425, unk_0);

            func_801026CC(drum, D_808010E0_chfactorydrums, FACTORYDRUMS_DATA(drum)->unkC);

            func_808002B8_chfactorydrums(drum);
            break;

        case 4:
            _subaddieaudioquick_entrypoint_3(drum, drum->position,
                                             D_80801098_chfactorydrums, 0.5f);

            if (func_80101DDC(drum)) {
                if (((FactoryDrumStateFlags *) drum)->unk_78) {
                    return;
                }

                drum->unk58 = 1.5f;
                func_80800CD0_chfactorydrums(drum, 1);
            }
            break;

        case 5:
            moving = func_80101F24(drum) > 0.3f && func_80101F24(drum) < 1.0f;
            _subaddieaudioloop_entrypoint_4(drum, drum->position, moving,
                                            D_80801080_chfactorydrums);

            value = func_80101F24(drum);

            value = ml_map_f(value, 0.3f, 1.0f, 0.0f, 1.0f);

            value = ml_mapNormal_f(value, 1.2f, 0.9f);

            _subaddieaudioloop_entrypoint_0(drum, value);

            if (func_80101E14(drum, 0.5f)) {
                func_80108B04(drum, 0);
                return;
            }

            if (func_80101DDC(drum)) {
                _subaddieaudioloop_entrypoint_2(drum);

                if (((FactoryDrumStateFlags *) drum)->stick_driven) {
                    func_80800CD0_chfactorydrums(drum, 3);
                    return;
                }

                if (func_8010C500(drum)) {
                    func_80800CD0_chfactorydrums(drum, 3);
                } else {
                    func_80800CD0_chfactorydrums(drum, 4);
                }
            }
            break;

        case 6:
            ptr = (char *) drum + 4;

            fx_0 = func_800B53A4(2);
            fx_1 = func_800B53A4(2);
            fx_2 = func_800B53A4(6);

            func_800BABB8(fx_0, ptr, ptr, 1.0f, D_8080117C_chfactorydrums);

            func_800BA670(fx_0, 0x88C);
            func_800BA4D0(fx_0, (s16) (drum->position[1] + 35.0f));
            func_800BA22C(fx_0, 2);

            func_800BABB8(fx_1, ptr, ptr, 1.0f, D_8080117C_chfactorydrums);

            func_800BA670(fx_1, 0x88D);
            func_800BA4D0(fx_1, (s16) (drum->position[1] + 35.0f));
            func_800BA22C(fx_1, 2);

            func_800BABB8(fx_2, ptr, ptr, 1.0f, D_8080117C_chfactorydrums);

            func_800BA670(fx_2, 0x88B);

            func_800BA544(fx_2, drum->unk74_7 != 0x32 ? _chfactorydrums_entrypoint_0
                                                            : _chfactorydrums_entrypoint_1);

            func_800BA4D0(fx_2, (s16) (drum->position[1] + 35.0f));
            func_800BA22C(fx_2, 6);

            _subaddieaudioquick_entrypoint_2(drum, ptr, D_808011B8_chfactorydrums);

            if (drum->unk74_7 != 0x32) {
                if (func_80800000_chfactorydrums(drum)) {
                    func_80108B04(drum, 0);
                }

                func_800BBCB8(ptr, 0, drum->scale, 3, D_80801134_chfactorydrums);
            } else {
                func_800BBCB8(ptr, 0, drum->scale, 3, D_808010EC_chfactorydrums);
            }

            func_80800CD0_chfactorydrums(drum, 7);

        case 9:
            break;
    }
}

void chfactorydrums_entrypoint_0(s32 param_0, s32 param_1)
{
    func_800BBCB8(param_1, 0, 1.0f, 1, D_808011CC_chfactorydrums);
}

void chfactorydrums_entrypoint_1(s32 param_0, s32 param_1)
{
    func_800BBCB8(param_1, 0, 1.0f, 1, &D_80801208_chfactorydrums);
}

// Per-state setup, then switches the actor to the new state.
void func_80800CD0_chfactorydrums(Actor *drum, s32 state)
{
    switch (state) {
        case 1:
            actor_enableCollision(drum);
            drum->unk64_16 = 1;
            drum->unk58 = rand_fBounded(0.5f, 2.0f);
            FACTORYDRUMS_DATA(drum)->unkC = 0.0f;
            break;
        case 3:
            func_80101CDC(drum, 0.467f);
            FACTORYDRUMS_DATA(drum)->unkC = 0.0f;
            drum->unk50 = 500.0f;
            break;
        case 7:
            func_80107070(drum, 3);
    }
    func_80102424(drum, state);
}

s32 func_80800D90_chfactorydrums(drum, msg, msg_arg)
Actor *drum;
s32 msg;
s32 msg_arg;
{
    Actor *spawned;

    switch (msg) {
        case 0x3E:
        case 0x3F:
            // Hit.
            if (!((FactoryDrumStateFlags *) drum)->stick_driven &&
                !((FactoryDrumStateFlags *) drum)->unk_78) {
                func_80800CD0_chfactorydrums(drum, 4);
            }
            if (drum->unk70_10 != 4) {
                func_800C4140(0x7FEFA417, drum->position, 0x04B000FA);
            }
            return 1;
        case 0x40:
            // Break apart.
            func_80800CD0_chfactorydrums(drum, 6);
            return 1;
        case 1:
            // Possess.
            func_80800CD0_chfactorydrums(drum, 2);
            return 1;
        case 2:
            // Release.
            func_80800CD0_chfactorydrums(drum, 8);
            return 1;
        case 0x3D:
            // Deferred message from the attack animation: spawn actor 0x3FF.
            spawned = func_80108528(0x3FF, drum->position, 0, &drum);
            spawned->position[1] += func_80103EF4(drum);
            return 1;
        case 0x38:
            func_80101074(D_80801044_chfactorydrums);
            return 5;
        case 0x95:
            _subaddierouteDll_entrypoint_1(drum);
            if (drum->unk74_7 == 0x32) {
                func_80103140(drum, 0x7D0, drum->unk0->unk16);
            }
            func_80800CD0_chfactorydrums(drum, 1);
            return 1;
        case 0x97:
            // Attach point.
            func_80101010(D_80801250_chfactorydrums);
            return 1;
        default:
            return 0;
    }
}

ActorData* chfactorydrums_entrypoint_2()
{
    return &D_8080125C_chfactorydrums;
}
