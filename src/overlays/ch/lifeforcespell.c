#include "ch/lifeforcespell.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
} LifeForceSpellData;

typedef struct {
    s32 rgb[3];
} LifeForceSpellColor;

#define SPELL_DATA(a) ((LifeForceSpellData*)((a)->actorData))

void func_808000C8_chlifeforcespell(Actor* arg0);
void func_8080028C_chlifeforcespell(Actor* arg0, GraphicsBuffers* arg1);
void func_8080000C_chlifeforcespell(Actor* arg0);

ActorData D_80800460_chlifeforcespell = {344, 1116, 0xFFFF, 1, NULL, func_808000C8_chlifeforcespell, func_80105834, func_8080028C_chlifeforcespell,
    0, 0, 0.0f, 0, 0, {{0, 1024}}, NULL, NULL, 0, 0, func_8080000C_chlifeforcespell,
    func_80107C2C, {{-32768, 1026}}, NULL, NULL};
LifeForceSpellColor D_808004A8_chlifeforcespell = {{0, 0, 0}};
f32 D_808004B4_chlifeforcespell[3] = {0.0f, 9e+01f, 0.0f};
s32 D_808004C0_chlifeforcespell[4] = {255, 96, 255, 0};

ActorData* chlifeforcespell_entrypoint_0()
{
    return &D_80800460_chlifeforcespell;
}

void func_8080000C_chlifeforcespell(Actor* arg0)
{
    LifeForceSpellColor color = D_808004A8_chlifeforcespell;
    void* fx;

    _sumumbofx_entrypoint_0(arg0, 1, 0x14, _chmumbopad_entrypoint_0(0xD));
    fx = actor_getAdditionalMem(arg0, 1);
    _sumumbofx_entrypoint_2(fx);
    _sumumbofx_entrypoint_25(fx, 0x96, color.rgb);
    _sumumbofx_entrypoint_24(fx, 0.7f);
    _sumumbofx_entrypoint_15(fx, 2.0f);
    _sumumbofx_entrypoint_20(fx, 3.0f);
}

void func_808000C8_chlifeforcespell(Actor* arg0)
{
    f32 vec[3];
    void* fx;
    Actor* owner;

    fx = actor_getAdditionalMem(arg0, 1);
    owner = func_80106790(arg0->unk3C);
    ml_vec3f_clear(vec);
    if (!flag_getValue(FLAG3_9DE_UNK)) {
        return;
    }
    _subaddieskeleton_entrypoint_0(owner, arg0->unk6C_0, arg0->position);
    _sumumbofx_entrypoint_7(fx, SPELL_DATA(arg0)->unkC, 0, 0x14, vec, arg0->position, D_808004B4_chlifeforcespell);
    switch (arg0->unk70_10) {
        case 1:
            if (_sumumbofx_entrypoint_21(fx) == 0.0f) {
                timer_reachedZero(&arg0->unk58);
                if (_sumumbofx_entrypoint_5(fx, 1.85f)) {
                    _sumumbofx_entrypoint_17(fx, SPELL_DATA(arg0)->unk10);
                    func_80101FDC(arg0, 2);
                    arg0->unk58 = SPELL_DATA(arg0)->unk10;
                }
            }
            break;

        case 2:
            if (timer_reachedZero(&arg0->unk58)) {
                _chglowbo_entrypoint_6();
                _sumumbofx_entrypoint_16(fx, 1.5f);
                func_80101FDC(arg0, 3);
            }
            break;

        case 3:
            if (_sumumbofx_entrypoint_22(fx) < 0.05f) {
                _sumumbofx_entrypoint_1(arg0, 1);
                func_8010114C(arg0->unk3C, 0x4C, 0);
                func_800FFA88(arg0->unk0);
                flag_setValueTrue(FLAG3_9DF_UNK);
                flag_setValueFalse(FLAG3_9DE_UNK);
                return;
            }
            break;
    }
    _sumumbofx_entrypoint_14(fx);
}

void func_8080028C_chlifeforcespell(Actor* arg0, GraphicsBuffers* arg1)
{
    _sumumbofx_entrypoint_9(actor_getAdditionalMem(arg0, 1), arg1);
    _sumumbofx_entrypoint_8(actor_getAdditionalMem(arg0, 1), arg1);
}

Unk80132ED0* chlifeforcespell_entrypoint_1(Actor** arg0, f32* position, s32 arg2, f32 arg3, s32 arg4)
{
    Actor* spell;

    spell = func_80108528(0x45C, position, 0, arg0);
    SPELL_DATA(spell)->unkC = arg2;
    spell->unk6C_0 = arg4;
    SPELL_DATA(spell)->unk10 = arg3;
    spell->unk58 = 1.85f;
    spell->unk3C = (*arg0)->unk0;
    return spell->unk0;
}

s32 chlifeforcespell_entrypoint_2(Actor* arg0, Unk80132ED0* arg1, s32* arg2)
{
    Actor* spell;
    void* fx;
    s32 color[3];
    s32 pad;

    spell = func_80106790(arg1);
    fx = actor_getAdditionalMem(spell, 1);
    if (flag_getValue(FLAG3_9DE_UNK) && fx != NULL) {
        _subaddiefade_entrypoint_9(arg0, color);
        if (spell->unk70_10 == 1) {
            func_800F3214(arg2, color, D_808004C0_chlifeforcespell, ml_map_f(spell->unk58, 0.0f, 1.85f, 1.0f, 0.0f));
        } else {
            func_800F3214(arg2, color, D_808004C0_chlifeforcespell, _sumumbofx_entrypoint_22(fx));
        }
        return TRUE;
    }
    _subaddiefade_entrypoint_9(arg0, arg2);
    return FALSE;
}
