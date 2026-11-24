#include "ch/lagoon/billdrillcover.h"

void func_8080024C_chlagoonbilldrillcover(Actor* arg0);

void func_80800094_chlagoonbilldrillcover(Actor* arg0);
void func_8080000C_chlagoonbilldrillcover(Actor* arg0);
s32 func_808000DC_chlagoonbilldrillcover(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800330_chlagoonbilldrillcover = {773, 875, 0x764, 1, NULL, func_80800094_chlagoonbilldrillcover, func_80105834, func_80101870,
    0, 0, 0.0f, 0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_8080000C_chlagoonbilldrillcover,
    func_80107C2C, {{-32768, 11264}}, func_808000DC_chlagoonbilldrillcover, 0, 0};
s32 D_80800378_chlagoonbilldrillcover[14] = {0x1D09DD, 0x2B0200, 0x3000022, 0x1800200, 0x4800600, 0x150000, 0x990019, 7, 0x2D0032,
    0x4B0020, 0xFFE08078, 0xB0032, 0x50FFFB, 0x50000};
s32 D_808003B0_chlagoonbilldrillcover[8] = {0x1304F4, 0xD0099, 0xB30016, 0x6D600001, 0x4E209C4, 0, 0, 0};

ActorData* chlagoonbilldrillcover_entrypoint_0()
{
    return &D_80800330_chlagoonbilldrillcover;
}

void func_8080000C_chlagoonbilldrillcover(Actor* arg0)
{
    if (flag_getValue(arg0->unk74_7 + 0x3C2)) {
        if ((s32)arg0->unk74_7 >= 0x35) {
            actor_disableCollision(arg0);
            func_8010A624(arg0);
            arg0->unk64_16 = FALSE;
            func_80108B04(arg0, 0);
        } else {
            actor_mark_delete(arg0);
        }
    }
}

void func_80800094_chlagoonbilldrillcover(Actor* arg0)
{
    if (arg0->unk70_10 == 2) {
        if (_subaddieDll_entrypoint_6(arg0, 0xB)) {
            func_8080024C_chlagoonbilldrillcover(arg0);
        }
    }
}

s32 func_808000DC_chlagoonbilldrillcover(Actor* arg0, s32 msg, s32 arg2)
{
    s32 pad[2];
    f32 pos[3];
    s32 id;

    switch (msg) {
        case 0x40:
            if (_subaddieDll_entrypoint_5(arg0, *(s32*)&arg2)) {
                func_80103110(arg0, 1);
                func_80101FDC(arg0, 2);
            } else {
                func_8080024C_chlagoonbilldrillcover(arg0);
            }
            break;

        case 0x90:
            _chexploder_entrypoint_12(func_80106790(func_80101080()), 0x28);
            break;

        case 0x3D:
            id = arg0->unk74_7 - 0x32;
            ml_vec3f_copy(pos, arg0->position);
            pos[1] -= 100.0f;
            actor_mark_delete(arg0);
            switch (id) {
                case 0:
                case 1:
                case 2:
                    func_800D10D4(id + 0x13, TYPE_7_DOUBLOON, pos, 3, NULL);
                    break;

                case 3:
                    func_80108474(0x210, pos, 0x10E);
                    break;

                case 4:
                    func_80108474(0x210, pos, 0);
                    break;
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080024C_chlagoonbilldrillcover(Actor* arg0)
{
    f32 pos[3];

    ml_vec3f_copy(pos, arg0->position);
    pos[1] -= 200.0f;
    _chexploder_entrypoint_3(arg0, pos, 5);
    func_800BBCB8(arg0->position, pos, 1.0f, 3, D_80800378_chlagoonbilldrillcover);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808003B0_chlagoonbilldrillcover);
    func_8010A624(arg0);
    arg0->unk64_16 = FALSE;
    func_80108B04(arg0, 0);
    flag_setValueTrue(arg0->unk74_7 + 0x3C2);
}
