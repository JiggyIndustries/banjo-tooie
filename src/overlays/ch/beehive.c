#include "ch/beehive.h"

#define BEEHIVE_DATA(arg0) ((BeehiveActorData*)(arg0->actorData))

void func_80800180_chbeehive(Actor* arg0);

void func_80800078_chbeehive(Actor* arg0);
void func_80800000_chbeehive(Actor* arg0);
s32 func_80800268_chbeehive(Actor* arg0, s32 msg, s32 arg2);

s16 D_808002F0_chbeehive[8] = {19, SFX_40B_WOOD_BREAKING_1, 10, 256, 22, 28000, 0, 0};
s16 D_80800300_chbeehive[8] = {19, SFX_407_EGGSHELL_BREAKING, 10, 256, 22, 28000, 0, 0};
ActorAnimation D_80800310_chbeehive[2] = {{0.0f, 0, 0}, {0.65f, ASSET_54_ANIM_BEEHIVE_IDLE, 1}};
s16 D_80800320_chbeehive[34] = {
    29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 22, 568, 21, 19, 102, 32, -1286, -1416, 30, 10, 20, 44, 0, 20, 0, 0, 50, 0, 43, 307,
    358, 34, 512, 640, 1024, 1152, 24, 0, 0, 128, 128, 0
};
f32 D_80800364_chbeehive[4] = {0.45f, 0.55f, 0.6f, -1.0f};
ActorData D_80800374_chbeehive = {MARKER_050_BEEHIVE, PROP_211_BEEHIVE, ASSET_615_MODEL_BEEHIVE, 1, D_80800310_chbeehive, func_80800078_chbeehive, func_80105834,
    actor_drawWithPreDrawEvent, 0x7D0, 0, 0.0f, 0, 0, {{16896, -30456}}, NULL, func_80108ED0,
    0, 0, func_80800000_chbeehive, actor_new, {{-32728, 12308}}, func_80800268_chbeehive,
    NULL};

void func_80800000_chbeehive(Actor* arg0)
{
    s32 sect;

    ml_vec3f_copy(BEEHIVE_DATA(arg0)->home, arg0->position);
    arg0->unk50 = arg0->rotation[1];
    sect = _subaddiesect_entrypoint_1(arg0);
    BEEHIVE_DATA(arg0)->sect = sect;
    arg0->unk74_7 = arg0->unk74_7 - 0x32;
    if (sect != -1) {
        _subaddiesect_entrypoint_2(arg0, sect, 0);
    }
}

void func_80800078_chbeehive(Actor* arg0)
{
    if (!arg0->unk7A_2) {
        if (BEEHIVE_DATA(arg0)->sect == -1 || _subaddiesect_entrypoint_0(arg0, BEEHIVE_DATA(arg0)->sect, 0xB)) {
            func_80800180_chbeehive(arg0);
        }
    }
}

void func_808000CC_chbeehive(Actor* arg0, Unk80132ED0* arg1)
{
    f32 pos[3];

    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808002F0_chbeehive);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800300_chbeehive);
    func_800BBCB8(arg0->position, NULL, arg0->scale, 1, D_80800320_chbeehive);
    if (arg0->unk3C != NULL) {
        event_sendToActorByMarker(arg0->unk3C, EVENT_53_BEEHIVE_DESTROYED, 0);
    }
    ml_vec3s_to_vec3f(pos, &arg1->unk0->unk4);
    pos[1] = arg0->position[1];
    _chexploder_entrypoint_3(arg0, pos, 0x2C);
}

void func_80800180_chbeehive(Actor* arg0)
{
    if (func_80101E4C(arg0, D_80800364_chbeehive)) {
        if (!arg0->unk5F) {
            arg0->unk5F = sfxsource_createSfxsourceAndReturnIndex();
            sfxsource_setSfxId(arg0->unk5F, SFX_447_BEEHIVE_CLONK);
            sfxsource_setVolume(arg0->unk5F, 12000);
            sfxsource_set_position(arg0->unk5F, arg0->position);
            sfxsource_set_fade_distances(arg0->unk5F, 300.0f, 1500.0f);
        }
        if (arg0->unk5F) {
            sfxSource_triggerCallbackByIndex(arg0->unk5F);
            sfxsource_setPitch(arg0->unk5F, func_80101F24(arg0) + 0.5f);
            sfxSource_setunk43_7ByIndex(arg0->unk5F, 3);
            _subaddieaudioquick_entrypoint_0(arg0->unk5F, arg0->unk70_0);
            func_800C3BDC(arg0->unk5F);
        }
    }
}

s32 func_80800268_chbeehive(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            func_808000CC_chbeehive(arg0, (Unk80132ED0 *) arg2);
            break;

        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(arg0);
            modelRender_setAppendageVisibility(3, 1);
            break;

        case EVENT_90_EXPLODER_CREATED:
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chbeehive_entrypoint_0(void)
{
    return &D_80800374_chbeehive;
}
