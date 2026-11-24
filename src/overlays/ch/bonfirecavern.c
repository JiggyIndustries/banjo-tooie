#include "ch/bonfirecavern.h"

typedef struct {
    u8 pad0[0xC];
    f32 timer;  /* Actor 0x24: relight countdown */
} BonfireCavernData;

#define BONFIRE_DATA(a) ((BonfireCavernData*)(a)->actorData)

extern void _chfirefx_entrypoint_4();

void func_80800190_chbonfirecavern(Actor* arg0);
void func_8080000C_chbonfirecavern(Actor* arg0);
s32 func_80800080_chbonfirecavern(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800200_chbonfirecavern = {785, 937, 0x6FB, 2, NULL, func_80800190_chbonfirecavern, func_80105834, _chfirefx_entrypoint_4,
    0, 0, 0.0f, 0, 0, {{0, 1024}}, NULL, func_80108ED0, 0, 0, func_8080000C_chbonfirecavern,
    func_80107C2C, {{-32768, 17408}}, func_80800080_chbonfirecavern, 0, 0};
s32 D_80800248_chbonfirecavern[22] = {0x1010001D, 0x9DD0016, 0x200002C, 250, 0, 0x15E0000, 0x1B0064, 0x96000B, 300, 0x32FFF6,
    0x20C0C0, 0xC0C00022, 0x2000299, 0x1330166, 0x150019, 0x99002A, 0xC0019, 0xCC0100,
    0x27FF9C, 0xFF9C0064, 0x640028, 0x1CC0000};
s32 D_808002A0_chbonfirecavern = 0x1304DC;
s32 D_808002A4_chbonfirecavern[7] = {0xD00B3, 0xCC0015, 0x80, 0x660001, 0x3200FA0, 0, 0};

ActorData* chbonfirecavern_entrypoint_0()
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
        case 0x40:
            sender = *(Unk80132ED0**)&arg2;
            if (sender->unk18_16) {
                func_8010114C(sender, 0x92, 0);
            }
            func_80101FDC(arg0, 2);
            break;

        case 0x3F:
            sender = *(Unk80132ED0**)&arg2;
            if (sender->unk18_16) {
                func_8010114C(sender, 0x92, 0);
            }
            if (arg0->unk70_10 == 2) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808002A0_chbonfirecavern);
                func_800BABB8(0, arg0->position, NULL, 1.0f, D_80800248_chbonfirecavern);
            }
            func_80101FDC(arg0, 1);
            actor_disableCollision(arg0);
            BONFIRE_DATA(arg0)->timer = 6.0f;
            break;

        default:
            return _chfirefx_entrypoint_5(arg0, msg, *(Unk80132ED0**)&arg2);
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
