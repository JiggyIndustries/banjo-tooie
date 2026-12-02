#include "ch/powerhut.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[0x4];
    /* 0x10 */ u32 unk10;
} PowerhutData;

#define POWERHUT_DATA(a) ((PowerhutData *) (a)->actorData)

void func_80800400_chpowerhut(Actor* arg0);
void func_8080047C_chpowerhut(Actor* arg0, PowerHutConfig* config);
s32 func_808005F4_chpowerhut(Actor* arg0);
void func_80800698_chpowerhut(Actor* arg0, PowerHutConfig* config);
void func_80800870_chpowerhut(Actor* arg0);

f32 D_80800950_chpowerhut[2] = {6e+02f, 1.2e+03f};
s32 D_80800958_chpowerhut[3] = {0xFF, 0x20, 0x20};
s32 D_80800964_chpowerhut[3] = {0x20, 0xFF, 0x20};
s16 D_80800970_chpowerhut[12] = {19, SFX_527_UNKNOWN, 14, 217, 243, 25, 22, 20000, 1, 600, 2500, 0};
f32 D_80800988_chpowerhut[3] = {0.0f, 0.0f, 0.0f};
f32 D_80800994_chpowerhut[3] = {0.0f, 9e+01f, 0.0f};
s16 D_808009A0_chpowerhut[10] = {19, SFX_52E_SPARK_LOOP, 13, 294, 320, 24, 1, 1500, 8000, 0};
s16 D_808009B4_chpowerhut[6] = {19, SFX_611_POWER_HUT_ON, 24, 2, 0, 0};
s16 D_808009C0_chpowerhut[32] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 14, 30, 40, 45, 150, 250, 32, -16129, -16192, 49, -40, -40, 22, 4616, 34, 204, 256,
    409, 460, 21, 25, 153, 43, 307, 409, 0, 0, 0, 0, 0
};

s32 chpowerhut_entrypoint_0(Actor* arg0, PowerHutConfig* config)
{
    PowerHutMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    ml_vec3s_to_vec3f(POWERHUT_DATA(arg0)->unk0, _gccubesearch_entrypoint_0(PROP_154_POINT_A_UNKNOWN, arg0)->position);
    mem->unk4 = config->unk8;
    mem->unk0 = time_secondsToFrames(1.5f);
    mem->state = 1;
    mem->unkE = 0;
    mem->unk14 = 0.0f;
    if (flag_getValue(config->flag) || _glcutDll_entrypoint_20()) {
        func_80101FDC(arg0, 5);
        mem->state = 4;
        mem->unk14 = 1.0f;
        return TRUE;
    }
    return FALSE;
}

s32 chpowerhut_entrypoint_1(Actor* arg0, PowerHutConfig* config)
{
    _subaddieaudioloop_entrypoint_5(arg0, arg0->position, flag_getValue(config->flag) || _glcutDll_entrypoint_20(), 0x708, D_80800970_chpowerhut);
    switch (arg0->unk70_10) {
        case 2:
            func_8080047C_chpowerhut(arg0, config);
            break;

        case 3:
            func_8080047C_chpowerhut(arg0, config);
            func_80800698_chpowerhut(arg0, config);
            break;

        case 4:
            func_8080047C_chpowerhut(arg0, config);
            if (func_808005F4_chpowerhut(arg0)) {
                _subaddieDll_entrypoint_4(arg0, 0);
                return TRUE;
            }
            break;
    }
    return FALSE;
}

void chpowerhut_entrypoint_2(Actor* arg0, GraphicsBuffers* gfx)
{
    PowerHutMem* mem;
    s32 i;
    s32 sel;

    mem = actor_getAdditionalMem(arg0, 0);
    if (actor_getAdditionalMem(arg0, 1)) {
        _sumumbofx_entrypoint_8(actor_getAdditionalMem(arg0, 1), gfx);
    }
    if (mem->state == 3) {
        sel = rand_iBounded(0, 4);
        for (i = 0; i < 4; i++) {
            modelRender_setAppendageVisibility(i + 1, (sel == i) ? TRUE : FALSE);
        }
        modelRender_setDepthMode(2);
        func_800DE448(POWERHUT_DATA(arg0)->unk0, D_80800988_chpowerhut, 2.5f, NULL, asset_load(ASSET_742_MODEL_WW_POWER_HUT_UNKNOWN));
    }
}

s32 chpowerhut_entrypoint_3(Actor* arg0, s32 msg, s32 arg2, PowerHutConfig* config)
{
    switch (msg) {
        case EVENT_0A_TRIGGER:
            if (flag_getValue(config->flag) || _glcutDll_entrypoint_20()) {
                return FALSE;
            }
            func_80101FDC(arg0, 2);
            _subaddieDll_entrypoint_4(arg0, 1);
            func_80103110(arg0, 1);
            func_80800400_chpowerhut(arg0);
            _capod_entrypoint_13(arg0->unk0, NULL, config->unk2, config->unk4);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            ((PowerHutMem*)actor_getAdditionalMem(arg0, 0))->unkE = 0;
            POWERHUT_DATA(arg0)->unk10 = light_createNew();
            func_800C8D4C(POWERHUT_DATA(arg0)->unk10, D_80800950_chpowerhut);
            light_setPosition(POWERHUT_DATA(arg0)->unk10, POWERHUT_DATA(arg0)->unk0);
            light_setColors(POWERHUT_DATA(arg0)->unk10, (flag_getValue(config->flag) || _glcutDll_entrypoint_20()) ? D_80800964_chpowerhut : D_80800958_chpowerhut);
            func_80103110(arg0, flag_getValue(config->flag));
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800400_chpowerhut(Actor* arg0)
{
    MumboFx *fx;

    _sumumbofx_entrypoint_0(arg0, 1, 0x14, _chmumbopad_entrypoint_0(3));
    fx = actor_getAdditionalMem(arg0, 1);
    _sumumbofx_entrypoint_2(fx);
    _sumumbofx_entrypoint_24(fx, 2.25f);
    _sumumbofx_entrypoint_15(fx, 3.0f);
    _sumumbofx_entrypoint_20(fx, 3.0f);
}

void func_8080047C_chpowerhut(Actor* arg0, PowerHutConfig* config)
{
    f32 vec[3];
    MumboFx *fx;
    PowerHutMem* mem;

    fx = actor_getAdditionalMem(arg0, 1);
    mem = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_clear(vec);
    if (!flag_getValue(FLAG3_9DE_MUMBO_SPELL_CAST)) {
        return;
    }
    _sumumbofx_entrypoint_6(fx, 500.0f, config->unk6, 0, 0x14, vec, arg0->position, D_80800994_chpowerhut);
    switch (arg0->unk70_10) {
        case 2:
            if (_sumumbofx_entrypoint_21(fx) == 0.0f && _sumumbofx_entrypoint_5(fx, 1.85f)) {
                _sumumbofx_entrypoint_17(fx, config->unk8);
                func_80101FDC(arg0, 3);
            }
            break;

        case 3:
            mem->unk8 = config->unk8 - mem->unk4;
            if (timer_reachedZero(&mem->unk4)) {
                _chglowbo_entrypoint_6();
                _sumumbofx_entrypoint_16(fx, 1.5f);
                func_80101FDC(arg0, 4);
            }
            break;
    }
    _sumumbofx_entrypoint_14(fx);
}

s32 func_808005F4_chpowerhut(Actor* arg0)
{
    PowerHutMem* mem;

    if (_sumumbofx_entrypoint_22(actor_getAdditionalMem(arg0, 1)) < 0.05f) {
        mem = actor_getAdditionalMem(arg0, 0);
        if (mem->unk0) {
            mem->unk0--;
            return FALSE;
        }
        _sumumbofx_entrypoint_1(arg0, 1);
        func_80101FDC(arg0, 5);
        flag_setValueFalse(FLAG3_9DE_MUMBO_SPELL_CAST);
        flag_setValueTrue(FLAG3_9DF_MUMBO_SPELL_DONE);
        return TRUE;
    }
    return FALSE;
}

void func_80800698_chpowerhut(Actor* arg0, PowerHutConfig* config)
{
    PowerHutMem* mem;
    s32 done;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unkE = _subaddieaudioloop_entrypoint_7(mem->unkE, POWERHUT_DATA(arg0)->unk0, mem->state == 3, D_808009A0_chpowerhut, arg0->unk70_0);
    switch (mem->state) {
        case 1:
            if (config->unkC < config->unk8 - mem->unk4) {
                mem->state = 2;
            }
            break;

        case 2:
            _subaddieaudioquick_entrypoint_2(arg0, POWERHUT_DATA(arg0)->unk0, D_808009B4_chpowerhut);
            mem->state = 3;
            mem->unk10 = config->unk10;
            light_setColors(POWERHUT_DATA(arg0)->unk10, D_80800964_chpowerhut);
            func_80018820(0, 2.0f, 1.0f);
            func_800E15CC(0, 20.0f, 0.9f);
            flag_setValueTrue(config->flag);
            event_sendToActorsOfType(PROP_33D_CABLE_SPARK, EVENT_0A_TRIGGER, 0);
            break;

        case 3:
            done = timer_reachedZero(&mem->unk10);
            mem->unk14 = 1.0f;
            if (rand_percentChance(0.8f) && 0.15f < mem->unk10) {
                mem->unk14 *= rand_fBounded(0.25f, 0.5f);
            }
            if (done) {
                mem->state = 4;
                mem->unk14 = 1.0f;
            }
            func_80800870_chpowerhut(arg0);
            break;
    }
}

void func_80800870_chpowerhut(Actor* arg0)
{
    if (!globalTimer_getTimeMasked(3)) {
        func_800BBCB8(POWERHUT_DATA(arg0)->unk0, POWERHUT_DATA(arg0)->unk0, 1.0f, 2, D_808009C0_chpowerhut);
    }
}

int chpowerhut_entrypoint_4(Actor* arg0, f32 arg1, PowerHutConfig* config)
{
    PowerHutMem* mem;
    f32 elapsed;

    mem = actor_getAdditionalMem(arg0, 0);
    elapsed = config->unk8 - mem->unk4;
    return arg1 < elapsed && mem->unk8 <= arg1;
}
