#include "ch/billdrillboulder.h"

s32 func_808004D4_chbilldrillboulder(Actor* arg0);

extern void _bsbtrot_entrypoint_10();

void func_8080026C_chbilldrillboulder(Actor* arg0);
void func_808002C4_chbilldrillboulder(Actor* arg0);
s32 func_808003F0_chbilldrillboulder(Actor *actor, s32 msg, s32 msg_data);

int D_80800540_chbilldrillboulder[18] = {0x157010F,
                                         0x6820001,
                                         0x0,
                                         (u32) func_8080026C_chbilldrillboulder,
                                         (u32) func_80105834,
                                         (u32) func_80101870,
                                         0x0,
                                         0x0,
                                         0x0,
                                         0x40000800,
                                         0x0,
                                         (u32) func_80108ED0,
                                         0x0,
                                         (u32) func_808002C4_chbilldrillboulder,
                                         (u32) func_80107C2C,
                                         (u32) _bsbtrot_entrypoint_10,
                                         (u32) func_808003F0_chbilldrillboulder,
                                         0x0};
void *D_80800588_chbilldrillboulder = (void *) 0x01570322;
static u32 D_80800588_chbilldrillboulder_rest[17] = {0x7930001,
                                                     0x0,
                                                     (u32) func_8080026C_chbilldrillboulder,
                                                     (u32) func_80105834,
                                                     (u32) func_80101870,
                                                     0x0,
                                                     0x0,
                                                     0x0,
                                                     0x40000800,
                                                     0x0,
                                                     (u32) func_80108ED0,
                                                     0x0,
                                                     (u32) func_808002C4_chbilldrillboulder,
                                                     (u32) func_80107C2C,
                                                     (u32) _bsbtrot_entrypoint_10,
                                                     (u32) func_808003F0_chbilldrillboulder,
                                                     0x0};
int D_808005D0_chbilldrillboulder[18] = {0x15703CF,
                                         0x6820001,
                                         0x0,
                                         (u32) func_8080026C_chbilldrillboulder,
                                         (u32) func_80105834,
                                         (u32) func_80101870,
                                         0x0,
                                         0x0,
                                         0x0,
                                         0x40000800,
                                         0x0,
                                         (u32) func_80108ED0,
                                         0x0,
                                         (u32) func_808002C4_chbilldrillboulder,
                                         (u32) func_80107C2C,
                                         (u32) _bsbtrot_entrypoint_10,
                                         (u32) func_808003F0_chbilldrillboulder,
                                         0x0};
s32 D_80800618_chbilldrillboulder[27] = {0x410001D, 0x9DD002B, 0x2CC0366, 0x150000, 0x990022, 0x1800200, 0x4800600, 0x190000,
    0x7002D, 0x320064, 0x20DEA7, 0x71C0000A, 0xFF9C0019, 0xFF9C0064, 0x4B0064, 0x41A0F10,
    0x1D06A0, 0x14002D, 0x1900258, 0x1BFCE0, 0xFDA80022, 0xB300CC, 0xB300B3, 0x1E0032,
    0x32000D, 0x4B0F1A, 0};
s32 D_80800684_chbilldrillboulder[27] = {0x410001D, 0x9DD002B, 0x2CC0366, 0x150000, 0x990022, 0x1800200, 0x4800600, 0x190000,
    0x7002D, 0x320064, 0x20C0C0, 0xC080000A, 0xFF9C0019, 0xFF9C0064, 0x4B0064, 0x41A0F10,
    0x1D0659, 0x14002D, 0x1900258, 0x1BFCE0, 0xFDA80022, 0xB300CC, 0xB300B3, 0x1E0032,
    0x32000D, 0x4B0F1A, 0};
s32 D_808006F0_chbilldrillboulder[8] = {0x130413, 0xA00E6, 0x166D60, 0x104E2, 0x9C40000, 0, 0, 0};

ActorData* chbilldrillboulder_entrypoint_0()
{
    return &D_80800540_chbilldrillboulder;
}
ActorData* chbilldrillboulder_entrypoint_1()
{
    return &D_80800588_chbilldrillboulder;
}
ActorData* chbilldrillboulder_entrypoint_2()
{
    return &D_808005D0_chbilldrillboulder;
}

void func_80800024_chbilldrillboulder(Actor* arg0)
{
    s32 flag;
    s32 isAlt;
    s32* data;
    f32 pos[3];
    s32 id;
    f32 spawnPos[3];

    flag = func_808004D4_chbilldrillboulder(arg0);
    isAlt = arg0->unk6C_9 == 0x322;
    data = isAlt ? D_80800684_chbilldrillboulder : D_80800618_chbilldrillboulder;
    func_800BABB8(0, arg0->position, arg0->position, arg0->scale, data);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808006F0_chbilldrillboulder);
    if (flag) {
        flag_setValueTrue(flag);
        if (flag == FLAG_514_UNK) {
            if (arg0->unk64_20) {
                ml_vec3f_copy(pos, arg0->position);
                ml_translateAngleDist(pos, arg0->rotation[1] - 70.0f, 450.0f);
                func_800F77E8(character_getActiveIndex(), pos);
            }
            func_800F7F98(character_getActiveIndex(), 1);
            _capod_entrypoint_21(_subaddiefind_entrypoint_2(0x117, 0)->unk0, 0, 0x1D, 0);
            flag_setValueTrue(FLAG_05B_FTT_MT_DilbertaIntro);
        }
    }
    if (arg0->unk6C_9 == 0x3CF) {
        id = -1;
        switch (arg0->unk74_7) {
            case 0x33:
                collectable_spawnItem(arg0->unk6C_0, TYPE_4_CHEATO, arg0->position, 0, NULL);
                break;
            case 0x34:
                id = 2;
                break;
            case 0x35:
                id = 0x15;
                break;
            case 0x36:
                id = 0x16;
                break;
            case 0x37:
                id = 0x17;
                break;
            case 0x38:
                collectable_spawnItem(arg0->unk6C_0, TYPE_2_EMPTY_HONEYCOMB, arg0->position, 0, NULL);
                break;
        }
        if (id != -1) {
            ml_vec3f_copy(spawnPos, arg0->position);
            spawnPos[1] += 0.5f * func_80103EF4(arg0);
            _chbaddiesetup_entrypoint_4(_chbaddiesetup_entrypoint_9, id, *(s32*)&spawnPos[0], *(s32*)&spawnPos[1], *(s32*)&spawnPos[2]);
        }
    }
}

void func_8080026C_chbilldrillboulder(Actor* arg0)
{
    if (arg0->unk70_10 == 2 && _subaddieDll_entrypoint_6(arg0, 0xB)) {
        actor_disableCollision(arg0);
        _chexploder_entrypoint_3(arg0, arg0->position, 2);
    }
}

void func_808002C4_chbilldrillboulder(Actor* arg0)
{
    s32 flag;

    flag = func_808004D4_chbilldrillboulder(arg0);
    if (flag && flag_getValue(flag)) {
        actor_mark_delete(arg0);
        return;
    }
    if (arg0->unk6C_9 == 0x3CF) {
        switch (arg0->unk74_7 - 0x32) {
            case 1:
                arg0->unk6C_0 = _gspropctrl_entrypoint_12(_gccubesearch_entrypoint_0(0x201, arg0));
                if (collectable_isSpawned(arg0->unk6C_0, TYPE_4_CHEATO)) {
                    actor_mark_delete(arg0);
                }
                break;
            case 6:
                arg0->unk6C_0 = _gspropctrl_entrypoint_12(_gccubesearch_entrypoint_0(0x1F7, arg0));
                if (collectable_isSpawned(arg0->unk6C_0, TYPE_2_EMPTY_HONEYCOMB)) {
                    actor_mark_delete(arg0);
                }
                break;
        }
    }
}

s32 func_808003F0_chbilldrillboulder(Actor *actor, s32 msg, s32 msg_data)
{
    s32 hit_data;

    switch (msg) {
        case 0x3F: // Bill Drill hit
            hit_data = *(s32 *) &msg_data;
            if (actor->unk70_10 != 2) {
                if (_subaddieDll_entrypoint_5(actor, hit_data)) {
                    actor->unk64_20 = 1;
                    func_80103110(actor, 1);
                    func_80101FDC(actor, 2);
                }
            }
            break;
        case 0x40:
            actor_disableCollision(actor);
            _chexploder_entrypoint_3(actor, actor->position, 2);
            break;
        case 0x90:
            func_80800024_chbilldrillboulder(actor);
            actor_mark_delete(actor);
            break;
        default:
            return 0;
    }
    return 1;
}

s32 func_808004D4_chbilldrillboulder(Actor* arg0)
{
    s32 id;

    if (arg0->unk6C_9 == 0x3CF) {
        return 0;
    }
    id = arg0->unk74_7 - 0x33;
    if (id < 0 || id >= 0x1E) {
        return 0;
    }
    return id + FLAG_514_UNK;
}
