#include "ch/mumbo/skullfakearchpanellava.h"

extern void _bsbtrot_entrypoint_8();

void func_80800054_chmumboskullfakearchpanellava(Actor* arg0);
s32 func_8080008C_chmumboskullfakearchpanellava(Actor* arg0, s32 msg, s32 arg2);
void func_8080012C_chmumboskullfakearchpanellava(Actor* arg0);

s32 D_80800160_chmumboskullfakearchpanellava[27] = {0x610001D, 0x9DD002B, 0x2000300, 0x220180, 0x2000480, 0x6000015, 38, 0x190000, 0x7002D,
    0x320064, 0x20DEA7, 0x71C0000A, 0xFF9C0019, 0xFF9C0064, 0x4B0064, 0x61A1910,
    0x1D06A0, 0x14002D, 0x1900258, 0x1BFCE0, 0xFDA80022, 0xB300CC, 0xB300B3, 0x1E0032,
    0x32000D, 0x4B191A, 0};
s32 D_808001CC_chmumboskullfakearchpanellava[5] = {0x130413, 0xA00E6, 0x166D60, 0x11964, 0x19640000};
void *D_808001E0_chmumboskullfakearchpanellava = (void *) 0x00AC0280;
static u32 D_808001E0_chmumboskullfakearchpanellava_rest[17] = {
    0x8E20001,
    0x0,
    (u32) func_80102EC0,
    (u32) func_80105834,
    (u32) func_80101870,
    0x0,
    0x0,
    0x0,
    0x10000800,
    0x0,
    (u32) func_80108ED0,
    0x0,
    (u32) func_80800054_chmumboskullfakearchpanellava,
    (u32) func_80107C2C,
    (u32) _bsbtrot_entrypoint_8,
    (u32) func_8080008C_chmumboskullfakearchpanellava,
    0x0};
ActorData D_80800228_chmumboskullfakearchpanellava = {172, 1173, 0x8E3, 1, NULL, NULL, func_80105834, func_80101870, 0, 0, 0.0f, 0, 0,
    {{4096, 3072}}, NULL, NULL, 0, 0, func_8080012C_chmumboskullfakearchpanellava,
    func_80107C2C, {{-32760, 11266}}, NULL, 0, 0};

s32 func_80800000_chmumboskullfakearchpanellava(void)
{
    if (map_getCurrent() == MAP_134_HP_MUMBO) {
        return FLAG_39C_PHYSICAL_HFP_MumbosSkullWallSmashed;
    }
    if (map_getCurrent() == MAP_EF_JRL_MUMBO) {
        return FLAG_39D_PHYSICAL_JRL_MumbosSkullWallSmashed;
    }
    return 0;
}

void func_80800054_chmumboskullfakearchpanellava(Actor* arg0)
{
    if (flag_getValue(func_80800000_chmumboskullfakearchpanellava())) {
        actor_mark_delete(arg0);
    }
}

s32 func_8080008C_chmumboskullfakearchpanellava(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case 0x40:
            _chexploder_entrypoint_3(arg0, arg0->position, 0xC);
            func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800160_chmumboskullfakearchpanellava);
            func_800C4AF0(arg0->position, D_808001CC_chmumboskullfakearchpanellava);
            flag_setValueTrue(func_80800000_chmumboskullfakearchpanellava());
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chmumboskullfakearchpanellava_entrypoint_0()
{
    return &D_808001E0_chmumboskullfakearchpanellava;
}

void func_8080012C_chmumboskullfakearchpanellava(Actor* arg0)
{
    ml_vec3f_clear(arg0->position);
}

ActorData* chmumboskullfakearchpanellava_entrypoint_1()
{
    return &D_80800228_chmumboskullfakearchpanellava;
}
