#include "ch/crusherboulder.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    union {
        /* 0x0C */ u8 sfx;
        /* 0x0C */ f32 unkC;
    };
    /* 0x10 */ u8 pad10[0xC];
    /* 0x1C */ f32 unk1C;
} CrusherBoulderData;

#define CRUSHERBOULDER_DATA(a) ((CrusherBoulderData*)(a)->actorData)

void func_80800100_chcrusherboulder(MumboFx *fx, f32* pos);
void func_808001CC_chcrusherboulder(Actor* arg0);
void func_80800210_chcrusherboulder(Actor* arg0);
void func_80800338_chcrusherboulder(Actor* arg0);
void func_8080087C_chcrusherboulder(Actor* arg0);
void func_80800A1C_chcrusherboulder(Actor* arg0, s32 state);
void func_80800F38_chcrusherboulder(Actor* arg0);
void func_80801064_chcrusherboulder(f32* pos, f32 arg1);
void func_808010EC_chcrusherboulder(void);
void func_80801128_chcrusherboulder(f32* pos, f32 arg1);

void func_808009C0_chcrusherboulder(Actor* arg0);
void func_80800000_chcrusherboulder(Actor* arg0, GraphicsBuffers* gfx);
void func_80800ED0_chcrusherboulder(Actor* arg0);
void func_80800D3C_chcrusherboulder(Actor* arg0);
s32 func_80801184_chcrusherboulder(Actor* arg0, s32 arg1, s32 arg2);

s16 D_80801360_chcrusherboulder[10] = {19, SFX_4CC_MOVE_STOP, 10, 256, 22, 32000, 1, 0, 5000, 0};
s16 D_80801374_chcrusherboulder[10] = {19, SFX_4D1_GGM_JIGGY_BOULDER_OUT_OF_CHUTE, 10, 230, 22, 32000, 1, 10000, 15000, 0};
extern s16 D_808013EC_chcrusherboulder[8];

void func_80800000_chcrusherboulder(Actor* arg0, GraphicsBuffers* gfx)
{
    f32 pos[3];
    f32 rot[3];
    MumboFx *fx;
    s32 value;

    fx = actor_getAdditionalMem(arg0, 1);
    rot[0] = -arg0->rotation[0];
    rot[1] = arg0->rotation[1];
    rot[2] = arg0->rotation[2];
    if (fx != NULL) {
        value = _sumumbofx_entrypoint_10(fx);
        modelRender_setEnvColor(value, 0xFF, value, 0xFF);
    }
    ml_vec3f_copy(pos, arg0->position);
    func_800EF5A0(arg0->position, rot, 0.0f, 150.0f, 0.0f);
    ml_vec3f_add(arg0->position, pos);
    arg0->position[1] -= 150.0f;
    if (fx != NULL) {
        _sumumbofx_entrypoint_9(fx, gfx);
    }
    actor_draw(arg0, gfx);
    ml_vec3f_copy(arg0->position, pos);
    if (fx != NULL) {
        _sumumbofx_entrypoint_8(fx, gfx);
    }
}

void func_80800100_chcrusherboulder(MumboFx *fx, f32* pos)
{
    f32 sp3C[3] = {0.0f, 0.0f, 0.0f};
    f32 sp30[3] = {0.0f, 1.5e+02f, 0.0f};

    _sumumbofx_entrypoint_7(fx, 225.0f, 0, 0x19, pos, sp30, sp3C);
    _sumumbofx_entrypoint_14(fx);
    pos[1] += 300.0f;
    _sumumbofx_entrypoint_11(fx, pos);
    pos[1] -= 300.0f;
}

s16 D_808013A0_chcrusherboulder[10] = {19, SFX_4AD_MOVE_LOOP, 10, 230, 22, 24000, 1, 500, 5000, 0};
s32 D_808013B4_chcrusherboulder[3] = {0, 0, 0};
f32 D_808013C0_chcrusherboulder[2] = {5e+02f, 1e+03f};
s32 D_808013C8_chcrusherboulder[3] = {0, 255, 0};
f32 D_808013D4_chcrusherboulder[3] = {-5e+03f, 9.5e+02f, -6e+03f};

void func_808001CC_chcrusherboulder(Actor* arg0)
{
    MumboFx *fx;

    fx = actor_getAdditionalMem(arg0, 1);
    _sumumbofx_entrypoint_5(fx, 3.0f);
    func_80800100_chcrusherboulder(fx, arg0->position);
}

void func_80800210_chcrusherboulder(Actor* arg0)
{
    f32 rot[3];
    s32 i;

    if (arg0->unk58 < 20.0f) {
        ml_vec3f_copy(rot, arg0->rotation);
        func_80105A9C(arg0, 80.0f);
        func_80105834(arg0);
        ml_vec3f_copy(arg0->rotation, rot);
    }
    for (i = 0; i < 3; i++) {
        arg0->rotation[i] += rand_fBounded(-0.25f, 0.25f);
        arg0->rotation[i] = (arg0->rotation[i] < -10.0f) ? -10.0f : (10.0f < arg0->rotation[i]) ? 10.0f : arg0->rotation[i];
    }
}

void func_80800338_chcrusherboulder(Actor* arg0)
{
    MumboFx *fx;
    u8 sfx;

    fx = actor_getAdditionalMem(arg0, 1);
    switch (arg0->unk70_10) {
        case 2:
            func_80800100_chcrusherboulder(fx, arg0->position);
            if (5.0f < arg0->position[1]) {
                arg0->position[1] -= 210.0f * time_getDelta();
                break;
            }
            arg0->unk64_20 = FALSE;
            arg0->unk58 = 0.0f;
            func_80800A1C_chcrusherboulder(arg0, 3);
            break;
        case 3:
            func_80800100_chcrusherboulder(fx, arg0->position);
            arg0->position[1] = 15.0f;
            CRUSHERBOULDER_DATA(arg0)->unk1C = 0.0f;
            if (flag_getValue(FLAG_4FB_GGM_CRUSHING_SHED_SWITCH_PRESSED)) {
                func_80800A1C_chcrusherboulder(arg0, 5);
            } else {
                func_80800A1C_chcrusherboulder(arg0, 4);
            }
            flag_setValueTrue(FLAG_4FD_GGM_JIGGY_BOULDER_IN_CRUSHING_SHED);
            flag_setValueTrue(FLAG3_9DF_MUMBO_SPELL_DONE);
            break;
        case 4:
            func_80800100_chcrusherboulder(fx, arg0->position);
            if (_sumumbofx_entrypoint_22(fx) <= 0.02f) {
                _sumumbofx_entrypoint_1(arg0, 1);
                func_8010A800(arg0, 0);
                func_80800A1C_chcrusherboulder(arg0, 6);
            }
            break;
        case 6:
            if (flag_getValue(FLAG_4FB_GGM_CRUSHING_SHED_SWITCH_PRESSED)) {
                _capod_entrypoint_13(arg0->unk0, NULL, 4, 0x4030);
                func_80800A1C_chcrusherboulder(arg0, 7);
            }
            break;
        case 5:
            func_80800100_chcrusherboulder(fx, arg0->position);
            if (_sumumbofx_entrypoint_22(fx) <= 0.02f) {
                _sumumbofx_entrypoint_1(arg0, 1);
                func_8010A800(arg0, 0);
                func_80800A1C_chcrusherboulder(arg0, 7);
            }
        case 7:
            if (arg0->position[0] < -2850.0f) {
                func_80800A1C_chcrusherboulder(arg0, 0xC);
            }
            if (arg0->position[0] < -1900.0f) {
                if (-2350.0f < arg0->position[0]) {
                    if (CRUSHERBOULDER_DATA(arg0)->unk1C < 500.0f) {
                        CRUSHERBOULDER_DATA(arg0)->unk1C += 2.0f;
                    }
                } else if (0.0f < CRUSHERBOULDER_DATA(arg0)->unk1C) {
                    CRUSHERBOULDER_DATA(arg0)->unk1C -= 2.0f;
                }
                if (-325.0f < arg0->position[2] && rand_f() < 0.4f) {
                    arg0->position[2] -= rand_fBounded(4.0f, 8.0f);
                    arg0->rotation[2] = -rand_fBounded(2.0f, 8.0f);
                }
                if (arg0->position[2] < -375.0f && rand_f() < 0.4f) {
                    arg0->position[2] += rand_fBounded(4.0f, 8.0f);
                    arg0->rotation[2] = rand_fBounded(2.0f, 8.0f);
                }
                if (arg0->unk74_30) {
                    arg0->position[0] -= 144.0f * time_getDelta() * rand_fBounded(0.2f, 0.3f);
                    sfx = _subaddieaudioloop_entrypoint_7(CRUSHERBOULDER_DATA(arg0)->sfx, arg0->position, 1, D_808013A0_chcrusherboulder, arg0->unk70_0);
                    CRUSHERBOULDER_DATA(arg0)->unkC = *(f32*)&sfx;
                    if (rand_f() < 0.2f) {
                        arg0->unk74_30 = FALSE;
                    }
                } else {
                    arg0->position[0] -= 144.0f * time_getDelta() * rand_fBounded(0.9f, 1.0f);
                    if (rand_f() < 0.2f) {
                        arg0->unk74_30 = TRUE;
                    }
                }
                func_80800F38_chcrusherboulder(arg0);
                if (!arg0->unk64_20) {
                    func_800187B4(0, 1.0f, 1.0f, 6.5f);
                    arg0->unk64_20 = TRUE;
                }
            } else {
                arg0->position[0] -= 144.0f * time_getDelta();
            }
            break;
        case 1:
        case 12:
            break;
    }
}

void func_8080087C_chcrusherboulder(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 1:
            if (flag_getAndSetValue(FLAG3_9DE_MUMBO_SPELL_CAST, 0)) {
                func_80800A1C_chcrusherboulder(arg0, 8);
            }
            break;
        case 8:
            func_80800210_chcrusherboulder(arg0);
            func_808001CC_chcrusherboulder(arg0);
            if (0.0f < arg0->unk58) {
                arg0->unk58 -= time_getDelta();
            } else if (!arg0->unk64_19) {
                _chglowbo_entrypoint_6();
                arg0->unk64_19 = TRUE;
            }
            break;
        case 0xB:
            arg0->unk58 -= time_getDelta();
            if (0.0f < arg0->unk58 && !(globalTimer_getTime() & 2) && rand_f() < 0.3f) {
                func_808010EC_chcrusherboulder();
            }
            break;
    }
}

void func_808009C0_chcrusherboulder(Actor* arg0)
{
    _sudeflect_entrypoint_0(arg0->position, 150.0f, 240.0f, 0xA);
    if (arg0->unk74_29) {
        func_80800338_chcrusherboulder(arg0);
    } else {
        func_8080087C_chcrusherboulder(arg0);
    }
}

void func_80800A1C_chcrusherboulder(Actor* arg0, s32 state)
{
    MumboFx *fx;
    f32 pos[3];
    u8 sfx;
    MumboFx *fx2;
    f32 pos2[3];

    fx = actor_getAdditionalMem(arg0, 1);
    func_80101FDC(arg0, state);
    switch (state) {
        case 2:
            arg0->position[1] = 750.0f;
            _sumumbofx_entrypoint_0(arg0, 1, 0x19, _chmumbopad_entrypoint_0(1));
            fx = actor_getAdditionalMem(arg0, 1);
            _sumumbofx_entrypoint_2(fx);
            _sumumbofx_entrypoint_4(fx);
            _sumumbofx_entrypoint_15(fx, 0.1f);
            _sumumbofx_entrypoint_25(fx, 0x80, D_808013B4_chcrusherboulder);
            func_8010A800(arg0, 2);
            _sumumbofx_entrypoint_3(fx, 250.0f);
            pos[0] = arg0->position[0];
            pos[1] = arg0->position[1] + 300.0f;
            pos[2] = arg0->position[2];
            _sumumbofx_entrypoint_12(fx, pos, D_808013C0_chcrusherboulder, D_808013C8_chcrusherboulder);
            break;
        case 4:
        case 5:
            _sumumbofx_entrypoint_16(fx, 0.5f);
            break;
        case 3:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801360_chcrusherboulder);
            func_800E1610(0, 10.0f, 0.8f, arg0->position);
            break;
        case 6:
            arg0->position[1] = 15.0f;
            break;
        case 7:
            flag_setValueTrue(FLAG_4FF_GGM_JIGGY_BOULDER_CRUSHED);
            flag_setValueTrue(GGM_CRUSHING_SHED_SPECIFIC_FLAG_0_BELT_CARRYING_BOULDER);
            arg0->unk74_30 = FALSE;
            break;
        case 12:
            _subaddieaudioloop_entrypoint_2(arg0);
            sfx = _subaddieaudioloop_entrypoint_3(CRUSHERBOULDER_DATA(arg0)->sfx);
            CRUSHERBOULDER_DATA(arg0)->unkC = *(f32*)&sfx;
            break;
        case 8:
            _sumumbofx_entrypoint_0(arg0, 1, 0x2D, _chmumbopad_entrypoint_0(1));
            fx2 = actor_getAdditionalMem(arg0, 1);
            _sumumbofx_entrypoint_2(fx2);
            _sumumbofx_entrypoint_24(fx2, 0.65f);
            _sumumbofx_entrypoint_15(fx2, 3.0f);
            _sumumbofx_entrypoint_25(fx2, 0x80, D_808013B4_chcrusherboulder);
            func_8010A800(arg0, 2);
            pos2[0] = arg0->position[0];
            pos2[1] = arg0->position[1] + 300.0f;
            pos2[2] = arg0->position[2];
            _sumumbofx_entrypoint_12(fx2, pos2, D_808013C0_chcrusherboulder, D_808013C8_chcrusherboulder);
            func_80800210_chcrusherboulder(arg0);
            _capod_entrypoint_13(arg0->unk0, NULL, 6, 0x4810);
            arg0->unk58 = 22.5f;
            break;
        case 11:
            _capod_entrypoint_13(arg0->unk0, NULL, 8, 0x2830);
            arg0->unk64_16 = FALSE;
            arg0->unk58 = 3.0f;
            func_808010EC_chcrusherboulder();
            event_sendToActorsOfType(PROP_180_GGM_JIGGY_BOULDER_PIECE_CONTROLLER, EVENT_0A_TRIGGER, 0);
            _subaddieaudioquick_entrypoint_2(arg0, D_808013D4_chcrusherboulder, D_80801374_chcrusherboulder);
            break;
    }
}

void func_80800D3C_chcrusherboulder(Actor* arg0)
{
    arg0->scale = 0.7f;
    if (map_getCurrent() == MAP_CB_GGM_CRUSHING_SHED) {
        arg0->unk74_29 = TRUE;
    } else {
        arg0->unk74_29 = FALSE;
    }
    if (arg0->unk74_29) {
        if (flag_getValue(FLAG_4FF_GGM_JIGGY_BOULDER_CRUSHED) || !flag_getValue(FLAG_4FC_MUMBO_MAGIC_LEVITATE_GGM_JIGGY_BOULDER)) {
            actor_mark_delete(arg0);
        } else if (flag_getValue(FLAG_4FC_MUMBO_MAGIC_LEVITATE_GGM_JIGGY_BOULDER)) {
            if (flag_getValue(FLAG_4FD_GGM_JIGGY_BOULDER_IN_CRUSHING_SHED)) {
                func_80800A1C_chcrusherboulder(arg0, 6);
            } else {
                if (flag_getValue(FLAG_4FB_GGM_CRUSHING_SHED_SWITCH_PRESSED)) {
                    _capod_entrypoint_13(arg0->unk0, NULL, 2, 0x2820);
                } else {
                    _capod_entrypoint_13(arg0->unk0, NULL, 0, 0x2820);
                }
                func_80800A1C_chcrusherboulder(arg0, 2);
            }
        }
    } else if (flag_getValue(FLAG_4FF_GGM_JIGGY_BOULDER_CRUSHED)) {
        if (!flag_getAndSetValue(FLAG_500_GGM_CRUSHED_BOULDER_OUT_OF_CHUTE_CUTSCENE, 1)) {
            func_80800A1C_chcrusherboulder(arg0, 0xB);
        } else {
            actor_mark_delete(arg0);
        }
    } else if (flag_getValue(FLAG_4FC_MUMBO_MAGIC_LEVITATE_GGM_JIGGY_BOULDER)) {
        actor_mark_delete(arg0);
    } else if (flag_getValue(FLAG_4FD_GGM_JIGGY_BOULDER_IN_CRUSHING_SHED)) {
        actor_mark_delete(arg0);
    }
}

void func_80800ED0_chcrusherboulder(Actor* arg0)
{
    u8 sfx;

    if (actor_getAdditionalMem(arg0, 1) != NULL) {
        _sumumbofx_entrypoint_1(arg0, 1);
    }
    _subaddieaudioloop_entrypoint_2(arg0);
    sfx = _subaddieaudioloop_entrypoint_3(CRUSHERBOULDER_DATA(arg0)->sfx);
    CRUSHERBOULDER_DATA(arg0)->unkC = *(f32*)&sfx;
    flag_setValueFalse(GGM_CRUSHING_SHED_SPECIFIC_FLAG_0_BELT_CARRYING_BOULDER);
}

void func_80800F38_chcrusherboulder(Actor* arg0)
{
    f32 pos[3] = {-2.35e+03f, 325.0f, -325.0f};

    if (!(globalTimer_getTime() & 3)) {
        pos[2] = CRUSHERBOULDER_DATA(arg0)->unk1C + -325.0f;
        if (rand_f() < 0.6f) {
            func_80801064_chcrusherboulder(pos, arg0->scale);
        }
        pos[2] += 25.0f;
        rand_f();
        func_80801128_chcrusherboulder(pos, arg0->scale);
        pos[2] = -325.0f - CRUSHERBOULDER_DATA(arg0)->unk1C;
        if (rand_f() < 0.6f) {
            func_80801064_chcrusherboulder(pos, arg0->scale);
        }
        pos[2] -= 25.0f;
        rand_f();
        func_80801128_chcrusherboulder(pos, arg0->scale);
    }
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808013EC_chcrusherboulder);
}

s16 D_808013EC_chcrusherboulder[8] = {19, SFX_4D2_UNKNOWN, 22, 32000, 1, 500, 5000, 0};
s16 D_808013FC_chcrusherboulder[32] = {
    784, 29, ASSET_688_MODEL_GGM_ROCK_PIECE, 10, 0, -100, -50, 0, 100, 50, 27, -1000, -2000, 39, -360, -360, 360, 360, 34,
    640, 1536, 1280, 896, 21, 0, 384, 22, 4, 7, 1, 0, 0
};
s16 D_8080143C_chcrusherboulder[10] = {46, -25, 90, 400, 25, 120, 800, 794, 0, 0};
s16 D_80801450_chcrusherboulder[10] = {46, -25, 60, 400, 25, 90, 800, 794, 0, 0};
f32 D_80801464_chcrusherboulder[3] = {-5000.0f, 950.0f, -6000.0f};
s16 D_80801470_chcrusherboulder[38] = {
    29, ASSET_688_MODEL_GGM_ROCK_PIECE, 10, -50, -50, -50, 50, 50, 50, 46, -25, -35, 1500, 25, 35, 2000, 27, -2000, -4000, 39,
    -360, -360, 360, 360, 34, 640, 1536, 1280, 896, 21, 0, 384, 22, 4, 7, 1, 0, 0
};
s16 D_808014BC_chcrusherboulder[24] = {
    272, 25, 1, 6, 10, 150, -300, -100, 250, 100, 100, 27, 50, 100, 34, 384, 640, 128, 384, 21, 0,
    384, -9214, 0
};
ActorData D_808014EC_chcrusherboulder = {MARKER_262_CRUSHER_BOULDER, PROP_17E_CRUSHER_BOULDER, ASSET_687_MODEL_GGM_JIGGY_BOULDER, 1, NULL, func_808009C0_chcrusherboulder, func_808009C0_chcrusherboulder,
    func_80800000_chcrusherboulder, 0xFA0, 0, 0.0f, 0, 0, {{8200, 4}}, func_80800ED0_chcrusherboulder,
    NULL, 0, 0, func_80800D3C_chcrusherboulder, actor_new, {{-32760, 2}}, func_80801184_chcrusherboulder,
    NULL};

void func_80801064_chcrusherboulder(f32* pos, f32 arg1)
{
    Emitter *id;

    id = func_800BABB8(0, pos, NULL, 1.0f, D_808013FC_chcrusherboulder);
    func_800BABB8(id, pos, NULL, 1.0f, (pos[2] < -325.0f) ? D_8080143C_chcrusherboulder : D_80801450_chcrusherboulder);
}

void func_808010EC_chcrusherboulder(void)
{
    func_800BBCB8(D_80801464_chcrusherboulder, NULL, 1.0f, 3, D_80801470_chcrusherboulder);
}

void func_80801128_chcrusherboulder(f32* pos, f32 arg1)
{
    Emitter *id;

    id = func_800BABB8(0, pos, NULL, 1.0f, D_808014BC_chcrusherboulder);
    func_800BA3FC(id, ASSET_9DD_SPRITE_SMOKE_1);
    func_800BA22C(id, 1);
}

s32 func_80801184_chcrusherboulder(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == EVENT_0B_CAMERA_PATH_ENDED) {
        switch (arg2) {
            case 6:
                flag_setValueTrue(FLAG_4FC_MUMBO_MAGIC_LEVITATE_GGM_JIGGY_BOULDER);
                _glcutDll_entrypoint_6(MAP_CB_GGM_CRUSHING_SHED, 0x19);
            default:
                return 3;
            case 0:
                _glcutDll_entrypoint_17();
                return 3;
            case 4:
                _capod_entrypoint_15();
                _glcutDll_entrypoint_6(MAP_C7_GGM_GLITTER_GULCH_MINE, 0x19);
                return 4;
            case 2:
                _glcutDll_entrypoint_17();
                return 3;
            case 8:
                if (_glcutDll_entrypoint_23()) {
                    _glcutDll_entrypoint_17();
                    return 3;
                }
                if (func_800DB9B0()) {
                    _glcutDll_entrypoint_17();
                }
                _capod_entrypoint_14();
                actor_mark_delete(arg0);
                return 4;
        }
    }
    return 0;
}

ActorData* chcrusherboulder_entrypoint_0(void)
{
    return &D_808014EC_chcrusherboulder;
}
