#include "ch/bonfirecavern.h"

typedef struct {
    u8 pad0[0xC];
    f32 timer;  /* Actor 0x24: relight countdown */
} BonfireCavernData;

#define BONFIRE_DATA(a) ((BonfireCavernData*)(a)->actorData)

extern void _chfirefx_entrypoint_4(Actor *, GraphicsBuffers *);

void func_80800190_chbonfirecavern(Actor* arg0);
void func_8080000C_chbonfirecavern(Actor* arg0);
s32 func_80800080_chbonfirecavern(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800200_chbonfirecavern = {MARKER_311_BONFIRE_CAVERN, PROP_3A9_BONFIRE_CAVERN, ASSET_6FB_MODEL_UNKNOWN, 2, NULL, func_80800190_chbonfirecavern, func_80105834, _chfirefx_entrypoint_4,
    0, 0, 0.0f, 0, 0, {{0, 1024}}, NULL, func_80108ED0, 0, 0, func_8080000C_chbonfirecavern,
    actor_new, {{-32768, 17408}}, func_80800080_chbonfirecavern, NULL};
s16 D_80800248_chbonfirecavern[44] = {
    4112, 29, ASSET_9DD_SPRITE_SMOKE_1, 22, 512, 44, 0, 250, 0, 0, 350, 0, 27, 100, 150, 11, 0, 300, 50, -10, 32,
    -16192, -16192, 34, 512, 665, 307, 358, 21, 25, 153, 42, 12, 25, 204, 256, 39, -100, -100, 100,
    100, 40, 460, 0
};
s16 D_808002A0_chbonfirecavern[16] = {
    19, SFX_4DC_SIZZLING_NOISE, 13, 179, 204, 21, 0, 128, 102, 1, 800, 4000, 0, 0, 0, 0
};

ActorData* chbonfirecavern_entrypoint_0(void)
{
    return &D_80800200_chbonfirecavern;
}

void func_8080000C_chbonfirecavern(Actor* arg0)
{
    _chfirefx_entrypoint_2(arg0, arg0->scale, arg0->unk74_7, 0x1E, 5);
    _chfirefx_entrypoint_6(arg0, 500, 4000);
    func_80102FDC(arg0, 1.0f);
}

s32 func_80800080_chbonfirecavern(Actor* arg0, s32 msg, s32 arg2)
{
    Unk80132ED0* sender;
    s32 pad;

    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            sender = *(Unk80132ED0**)&arg2;
            if (sender->unk18_16) {
                event_sendToActorByMarker(sender, EVENT_92_EGG_LIT_FIRE, 0);
            }
            func_80101FDC(arg0, 2);
            break;

        case EVENT_3F_ACTOR_HIT:
            sender = *(Unk80132ED0**)&arg2;
            if (sender->unk18_16) {
                event_sendToActorByMarker(sender, EVENT_92_EGG_LIT_FIRE, 0);
            }
            if (arg0->unk70_10 == 2) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808002A0_chbonfirecavern);
                func_800BABB8(0, arg0->position, NULL, 1.0f, D_80800248_chbonfirecavern);
            }
            func_80101FDC(arg0, 1);
            actor_disableCollision(arg0);
            BONFIRE_DATA(arg0)->timer = 6.0f;
            break;

        default:
            return _chfirefx_entrypoint_5(arg0, msg, *&arg2);
    }
    return TRUE;
}

void func_80800190_chbonfirecavern(Actor* arg0)
{
    s32 relit = timer_reachedZero(&BONFIRE_DATA(arg0)->timer);

    _chfirefx_entrypoint_3(arg0);
    if (relit && arg0->unk70_10 == 1) {
        func_80101FDC(arg0, 2);
        actor_enableCollision(arg0);
    }
}
