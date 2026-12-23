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
void func_808002AC_chjamjarsdummy(Actor* arg0, GraphicsBuffers *arg1);
void func_80800238_chjamjarsdummy(Actor *arg0);
void func_80800240_chjamjarsdummy(Actor* arg0);

f32 D_80800300_chjamjarsdummy[3] = {5.0f, 5.0f, 5.0f};
ActorAnimation D_8080030C_chjamjarsdummy[4] = {{0.0f, 0, 0}, {0.0f, 0, 0}, {1.8f, ASSET_299_ANIM_CLAW_CLAMBER_BOOTS_IDLE, 1}, {0.8f, ASSET_214_ANIM_SPRINGY_STEP_SHOES_IDLE, 1}};
JamJarsDummyType D_8080032C_chjamjarsdummy[3] = {{ASSET_7AA_MODEL_SPRINGY_STEP_SHOES, 2}, {ASSET_832_MODEL_CLAW_CLAMBER_BOOTS, 3}, {ASSET_6FB_MODEL_UNKNOWN, 1}};
ActorData D_80800338_chjamjarsdummy = {MARKER_158_GENERIC, PROP_0B7_JAMJARS_DUMMY, ASSET_7D1_MODEL_TINTOP, 1, D_8080030C_chjamjarsdummy, func_808000E0_chjamjarsdummy, func_80105834,
    func_808002AC_chjamjarsdummy, 0, 0, 0.0f, 0, 0, {{0, 4}}, func_80800238_chjamjarsdummy,
    NULL, 0, 0, func_80800240_chjamjarsdummy, actor_new, {{-32768, 2}}, NULL,
    NULL};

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
            if (flag_getAndSetValue(FLAG3_9F1_JAMJARS_LESSON_ENDED, 0)) {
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

void func_80800238_chjamjarsdummy(Actor *arg0) 
{
}

void func_80800240_chjamjarsdummy(Actor* arg0)
{
    func_80103140(arg0, D_8080032C_chjamjarsdummy[arg0->unk6C_0].model, arg0->unk0->unk16);
    func_80102424(arg0, D_8080032C_chjamjarsdummy[arg0->unk6C_0].state);
    func_80800000_chjamjarsdummy(arg0, 0);
}

void func_808002AC_chjamjarsdummy(Actor* arg0, GraphicsBuffers *arg1)
{
    if (arg0->unk6C_0 == 2) {
        arg0->unk7C_12 = TRUE;
    } else {
        actor_draw(arg0, arg1);
    }
}

ActorData* chjamjarsdummy_entrypoint_0(void)
{
    return &D_80800338_chjamjarsdummy;
}
