#include "ch/zubba.h"
#include "core2/actorspline.h"
#include "core2/actorrespawn.h"

extern CallbackTable *_sucoasterfly_entrypoint_0(void);
extern s32 _sucoasterfly_eventHandler(Actor *, s32, s32);
extern void _sucoasterfly_entrypoint_2(Actor *), _sucoasterfly_entrypoint_6(Actor *, GraphicsBuffers *),
    func_8080000C_chzubba(Actor *arg0);

void func_80800040_chzubba(Actor *param_0);
void func_8080000C_chzubba(Actor* arg0);

ActorAnimation D_808000F0_chzubba[17] = {
    {0.0f, 0, 0},
    {0.65f, ASSET_3CB_ANIM_ZUBBA_FLY, 1},
    {0.65f, ASSET_3CB_ANIM_ZUBBA_FLY, 1},
    {0.65f, ASSET_3CB_ANIM_ZUBBA_FLY, 1},
    {0.65f, ASSET_3CB_ANIM_ZUBBA_FLY, 1},
    {0.0f, 0, 0},
    {0.65f, ASSET_3CC_ANIM_ZUBBA_ATTACK, 1},
    {0.65f, ASSET_3CC_ANIM_ZUBBA_ATTACK, 1},
    {0.65f, ASSET_3CB_ANIM_ZUBBA_FLY, 1},
    {0.65f, ASSET_3CB_ANIM_ZUBBA_FLY, 1},
    {0.5f, ASSET_165_ANIM_TERRY_BABY_OW_SHARED, 2},
    {0.2f, ASSET_3CD_ANIM_ZUBBA_FALL_SHARED, 1},
    {1.0f, ASSET_3CE_ANIM_ZUBBA_DIE, 2},
    {1.0f, ASSET_3CE_ANIM_ZUBBA_DIE, 132},
    {0.65f, ASSET_3CB_ANIM_ZUBBA_FLY, 1},
    {0.65f, ASSET_3CB_ANIM_ZUBBA_FLY, 1},
    {0.65f, ASSET_3CB_ANIM_ZUBBA_FLY, 1},
};
ActorData D_80800178_chzubba = {MARKER_2AA_ZUBBA, PROP_213_ZUBBA, ASSET_85F_MODEL_ZUBBA, 1, D_808000F0_chzubba, func_80800040_chzubba, func_80105834, _sucoasterfly_entrypoint_6,
    0x9C4, 0, 1.0f, 0, 0, {{807, 809}}, _sucoasterfly_entrypoint_2, _sucoasterfly_entrypoint_0,
    0, 0, func_8080000C_chzubba, actor_new, {{-32718, 16413}}, _sucoasterfly_eventHandler,
    D_80124564};
s16 D_808001C0_chzubba[16] = {19, SFX_49B_HONEYCOMB_TALKING, 22, 6000, 14, 230, 281, 384, 0, 0, 0, 0, 0, 0, 0, 0};

ActorData* chzubba_entrypoint_0(void)
{
    return &D_80800178_chzubba;
}

void func_8080000C_chzubba(Actor* arg0) {
    _sucoasterfly_entrypoint_1(arg0, 0);
    func_8010A3E8(arg0, 0.65f);
}

void func_80800040_chzubba(Actor *param_0)
{
    u32 unk_0;

    _sucoasterfly_entrypoint_3(param_0);

    switch (param_0->unk70_10) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            unk_0 = 1;
            break;
        default:
            unk_0 = 0;
    }

    _subaddieaudioloop_entrypoint_5(param_0, param_0->position, unk_0, -1, (D_808001C0_chzubba));
}
