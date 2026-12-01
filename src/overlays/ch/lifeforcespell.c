#include "ch/lifeforcespell.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
} LifeForceSpellData;


#define SPELL_DATA(a) ((LifeForceSpellData*)((a)->actorData))

void func_808000C8_chlifeforcespell(Actor* arg0);
void func_8080028C_chlifeforcespell(Actor* arg0, GraphicsBuffers* arg1);
void func_8080000C_chlifeforcespell(Actor* arg0);

ActorData D_80800460_chlifeforcespell = {MARKER_158_GENERIC, PROP_45C_LIFE_FORCE_SPELL, 0xFFFF, 1, NULL, func_808000C8_chlifeforcespell, func_80105834, func_8080028C_chlifeforcespell,
    0, 0, 0.0f, 0, 0, {{0, 1024}}, NULL, NULL, 0, 0, func_8080000C_chlifeforcespell,
    actor_new, {{-32768, 1026}}, NULL, NULL};

ActorData* chlifeforcespell_entrypoint_0(void)
{
    return &D_80800460_chlifeforcespell;
}

void func_8080000C_chlifeforcespell(Actor* arg0)
{
    s32 color[3] = {0, 0, 0};
    MumboFx *fx;

    _sumumbofx_entrypoint_0(arg0, 1, 0x14, _chmumbopad_entrypoint_0(0xD));
    fx = actor_getAdditionalMem(arg0, 1);
    _sumumbofx_entrypoint_2(fx);
    _sumumbofx_entrypoint_25(fx, 0x96, color);
    _sumumbofx_entrypoint_24(fx, 0.7f);
    _sumumbofx_entrypoint_15(fx, 2.0f);
    _sumumbofx_entrypoint_20(fx, 3.0f);
}

f32 D_808004B4_chlifeforcespell[3] = {0.0f, 9e+01f, 0.0f};
s32 D_808004C0_chlifeforcespell[4] = {255, 96, 255, 0};

void func_808000C8_chlifeforcespell(Actor* arg0)
{
    f32 vec[3];
    MumboFx *fx;
    Actor* owner;

    fx = actor_getAdditionalMem(arg0, 1);
    owner = actorList_getFromMarker(arg0->unk3C);
    ml_vec3f_clear(vec);
    if (!flag_getValue(FLAG3_9DE_MUMBO_SPELL_CAST)) {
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
                event_sendToActorByMarker(arg0->unk3C, EVENT_4C_SPELL_EFFECT_ENDED, 0);
                actorMarker_mark_delete(arg0->unk0);
                flag_setValueTrue(FLAG3_9DF_MUMBO_SPELL_DONE);
                flag_setValueFalse(FLAG3_9DE_MUMBO_SPELL_CAST);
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

Unk80132ED0 *chlifeforcespell_entrypoint_1(Actor** arg0, f32* position, s32 arg2, f32 arg3, s32 arg4)
{
    Actor* spell;

    spell = func_80108528(PROP_45C_LIFE_FORCE_SPELL, position, 0, arg0);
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
    MumboFx *fx;
    s32 color[3];
    s32 pad;

    spell = actorList_getFromMarker(arg1);
    fx = actor_getAdditionalMem(spell, 1);
    if (flag_getValue(FLAG3_9DE_MUMBO_SPELL_CAST) && fx != NULL) {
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
