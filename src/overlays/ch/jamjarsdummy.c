#include "ch/jamjarsdummy.h"

typedef struct {
    /* 0x00 */ u16 model;
    /* 0x02 */ s16 state;
} JamJarsDummyType;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 timer;
} JamJarsDummyData;

#define JAMJARSDUMMY_DATA(a) ((JamJarsDummyData*)(a)->actorData)

void func_808000E0_chjamjarsdummy(Actor* arg0);
void func_808002AC_chjamjarsdummy(Actor* arg0, void* arg1);
void func_80800238_chjamjarsdummy(s32 arg0);
void func_80800240_chjamjarsdummy(Actor* arg0);

u32 D_80800300_chjamjarsdummy[3] = {0x40A00000, 0x40A00000, 0x40A00000};
u32 D_8080030C_chjamjarsdummy[8] = {0x0,        0x0,       0x0,        0x0,
                                    0x3FE66666, 0x2990001, 0x3F4CCCCD, 0x2140001};
JamJarsDummyType D_8080032C_chjamjarsdummy[3] = {{0x7AA, 2}, {0x832, 3}, {0x6FB, 1}};
ActorData D_80800338_chjamjarsdummy = {344, 183, 0x7D1, 1, D_8080030C_chjamjarsdummy, func_808000E0_chjamjarsdummy, func_80105834,
    func_808002AC_chjamjarsdummy, 0, 0, 0.0f, 0, 0, {{0, 4}}, func_80800238_chjamjarsdummy,
    NULL, 0, 0, func_80800240_chjamjarsdummy, func_80107C2C, {{-32768, 2}}, NULL,
    0, 0};

void func_80800000_chjamjarsdummy(Actor* arg0, s32 arg1)
{
    arg0->unk79_4 = arg1;
    switch (arg0->unk79_4) {
        case 0:
            arg0->unk58 = 2.0f;
            _subaddiefade_entrypoint_8(arg0, 0xFF);
            break;

        case 1:
            switch (arg0->unk6C_0) {
                case 0:
                    arg0->unk58 = 5.0f;
                    break;

                case 1:
                    arg0->unk58 = 5.0f;
                    break;

                case 2:
                    arg0->unk58 = 5.0f;
                    break;
            }
            break;

        case 2:
            arg0->unk58 = 2.0f;
            JAMJARSDUMMY_DATA(arg0)->timer = 0.0f;
            break;
    }
}

void func_808000E0_chjamjarsdummy(Actor* arg0)
{
    s32 alpha;
    s32 fade;

    JAMJARSDUMMY_DATA(arg0)->timer += time_getDelta();
    if (arg0->unk6C_0 == 2) {
        _chswappy_entrypoint_0(arg0, 0);
    }
    switch (arg0->unk79_4) {
        case 0:
            alpha = ml_map_f(JAMJARSDUMMY_DATA(arg0)->timer, 0.0f, arg0->unk58, 0.0f, 255.0f);
            _subaddiefade_entrypoint_8(arg0, alpha);
            if (alpha >= 0xFF) {
                func_80800000_chjamjarsdummy(arg0, 1);
            }
            break;

        case 1:
            if (func_800DA9E4(FLAG3_9F1_UNK, 0)) {
                actor_mark_delete(arg0);
            }
            if (arg0->unk58 < JAMJARSDUMMY_DATA(arg0)->timer) {
                func_80800000_chjamjarsdummy(arg0, 2);
            }
            break;

        case 2:
            fade = ml_map_f(JAMJARSDUMMY_DATA(arg0)->timer, 0.0f, arg0->unk58, 255.0f, 0.0f);
            _subaddiefade_entrypoint_8(arg0, fade);
            if (fade <= 0) {
                actor_mark_delete(arg0);
            }
            break;
    }
}

void func_80800238_chjamjarsdummy(s32 arg0) 
{
}

void func_80800240_chjamjarsdummy(Actor* arg0)
{
    func_80103140(arg0, D_8080032C_chjamjarsdummy[arg0->unk6C_0].model, arg0->unk0->unk16);
    func_80102424(arg0, D_8080032C_chjamjarsdummy[arg0->unk6C_0].state);
    func_80800000_chjamjarsdummy(arg0, 0);
}

void func_808002AC_chjamjarsdummy(Actor* arg0, void* arg1)
{
    if (arg0->unk6C_0 == 2) {
        arg0->unk7C_12 = TRUE;
    } else {
        func_80101870(arg0, arg1);
    }
}

ActorData* chjamjarsdummy_entrypoint_0()
{
    return &D_80800338_chjamjarsdummy;
}
