#include "ch/area51gate.h"

typedef struct {
    /* 0x18 */ f32 unk0[3];
    /* 0x24 */ f32 padC;
    /* 0x28 */ f32 unk10[3];
} Area51GateData;

#define GATE_DATA(a) ((Area51GateData*)((a)->actorData))

void func_80800228_charea51gate(Actor* arg0);

void func_80800054_charea51gate(Actor* arg0);
void func_8080000C_charea51gate(Actor* arg0);
s32 func_808000A0_charea51gate(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800290_charea51gate = {MARKER_2A7_AREA_51_GATE, PROP_342_AREA_51_GATE, ASSET_780_MODEL_WW_AREA_51_GATE, 1, NULL, func_80800054_charea51gate, func_80105834, actor_draw,
    0x1770, 0, 0.0f, FLAG_0A7_WW_AREA_51_GATE_BROKEN, 0, {{0, 3072}}, NULL, func_80108ED0, 0, 0, func_8080000C_charea51gate,
    actor_new, {{-32768, 9216}}, func_808000A0_charea51gate, NULL};
s16 D_808002D8_charea51gate[12] = {19, SFX_4C8_BREAK, 10, 230, 24, 0, 0, 0, 0, 0, 0, 0};

ActorData* charea51gate_entrypoint_0(void)
{
    return &D_80800290_charea51gate;
}
void func_8080000C_charea51gate(Actor* arg0)
{
    func_80104004(arg0, GATE_DATA(arg0)->unk0, GATE_DATA(arg0)->unk10);
    GATE_DATA(arg0)->unk10[2] = GATE_DATA(arg0)->unk0[2] + 40.0f;
    func_8010A800(arg0, 2);
}

void func_80800054_charea51gate(Actor* arg0)
{
    if (arg0->unk7C_12 && rand_percentChance(0.15f)) {
        _chelectricfence_entrypoint_2(arg0, GATE_DATA(arg0)->unk0, GATE_DATA(arg0)->unk10);
    }
}

s32 func_808000A0_charea51gate(Actor* arg0, s32 msg, s32 arg2)
{
    Unk80132ED0* other;
    f32 pos[3];
    s32 zap;
    s32 cond;

    switch (msg) {
        case EVENT_3E_ACTOR_TOUCHED:
            other = *(Unk80132ED0**)&arg2;
            zap = TRUE;
            func_800EC398(other, pos);
            if (other->unk24_22 == 0) {
                if (!character_includedInTransformMask(other->unk18_5, ALLOW_VAN)) {
                    func_800F79DC(other->unk18_5, 5, arg0->unk0);
                } else {
                    zap = !globalTimer_getTimeMasked(3);
                }
            }
            if (zap) {
                _chelectricfence_entrypoint_1(arg0, pos);
            }
            return TRUE;
        case EVENT_40_ACTOR_KILLED:
            _chexploder_entrypoint_4(arg0, &((Unk80132ED0*)arg2)->unk0->unk4, 2);
            break;
        case EVENT_90_EXPLODER_CREATED:
            func_80800228_charea51gate(arg0);
            break;
        case EVENT_95_ACTOR_SPAWNED:
            cond = func_800F6438(character_getActiveIndex()) && !character_includedInTransformMask(character_getActiveIndex(), ALLOW_VAN);
            if (cond) {
                func_80109EF4(arg0, 1);
            } else {
                func_80109F08(arg0, 1);
            }
            break;
        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800228_charea51gate(Actor* arg0)
{
    _chexploder_entrypoint_12(actorList_getFromMarker(event_getPointer()), 0x3C);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808002D8_charea51gate);
    actor_mark_delete(arg0);
    flag_setValueTrue(FLAG_0A7_WW_AREA_51_GATE_BROKEN);
}
