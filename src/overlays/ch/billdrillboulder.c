#include "ch/billdrillboulder.h"

s32 func_808004D4_chbilldrillboulder(Actor* arg0);

extern void _bsbtrot_entrypoint_10(PlayerState *);

void func_8080026C_chbilldrillboulder(Actor* arg0);
void func_808002C4_chbilldrillboulder(Actor* arg0);
s32 func_808003F0_chbilldrillboulder(Actor *actor, s32 msg, s32 msg_data);

ActorData D_80800540_chbilldrillboulder = {
    MARKER_157_BILL_DRILL_BOULDER, PROP_10F_BILL_DRILL_BOULDER_1, ASSET_682_MODEL_BILL_DRILL_BOULDER_1, 1, NULL, func_8080026C_chbilldrillboulder, func_80105834, actor_draw, 0, 0,
    0.0f, 0, 0, {{16384, 2048}}, NULL, func_80108ED0, 0, 0, func_808002C4_chbilldrillboulder,
    actor_new, {{-32760, 11280}}, func_808003F0_chbilldrillboulder, NULL
};
ActorData D_80800588_chbilldrillboulder = {
    MARKER_157_BILL_DRILL_BOULDER, PROP_322_BILL_DRILL_BOULDER_2, ASSET_793_MODEL_BILL_DRILL_BOULDER_2, 1, NULL, func_8080026C_chbilldrillboulder, func_80105834, actor_draw, 0, 0,
    0.0f, 0, 0, {{16384, 2048}}, NULL, func_80108ED0, 0, 0, func_808002C4_chbilldrillboulder,
    actor_new, {{-32760, 11280}}, func_808003F0_chbilldrillboulder, NULL
};
ActorData D_808005D0_chbilldrillboulder = {
    MARKER_157_BILL_DRILL_BOULDER, PROP_3CF_BILL_DRILL_BOULDER_WITH_ITEM, ASSET_682_MODEL_BILL_DRILL_BOULDER_1, 1, NULL, func_8080026C_chbilldrillboulder, func_80105834, actor_draw, 0, 0,
    0.0f, 0, 0, {{16384, 2048}}, NULL, func_80108ED0, 0, 0, func_808002C4_chbilldrillboulder,
    actor_new, {{-32760, 11280}}, func_808003F0_chbilldrillboulder, NULL
};
s16 D_80800618_chbilldrillboulder[54] = {
    1040, 29, 2525, 43, 716, 870, 21, 0, 153, 34, 384, 512, 1152, 1536, 25, 0, 7, 45, 50, 100, 32,
    -8537, 29120, 10, -100, 25, -100, 100, 75, 100, 1050, 3856, 29, 1696, 20, 45, 400, 600, 27,
    -800, -600, 34, 179, 204, 179, 179, 30, 50, 50, 13, 75, 3866, 0, 0
};
s16 D_80800684_chbilldrillboulder[54] = {
    1040, 29, 2525, 43, 716, 870, 21, 0, 153, 34, 384, 512, 1152, 1536, 25, 0, 7, 45, 50, 100, 32,
    -16192, -16256, 10, -100, 25, -100, 100, 75, 100, 1050, 3856, 29, 1625, 20, 45, 400, 600, 27,
    -800, -600, 34, 179, 204, 179, 179, 30, 50, 50, 13, 75, 3866, 0, 0
};
s16 D_808006F0_chbilldrillboulder[16] = {19, SFX_413_EXPLOSION_1, 10, 230, 22, 28000, 1, 1250, 2500, 0, 0, 0, 0, 0, 0, 0};

ActorData* chbilldrillboulder_entrypoint_0(void)
{
    return &D_80800540_chbilldrillboulder;
}
ActorData* chbilldrillboulder_entrypoint_1(void)
{
    return &D_80800588_chbilldrillboulder;
}
ActorData* chbilldrillboulder_entrypoint_2(void)
{
    return &D_808005D0_chbilldrillboulder;
}

void func_80800024_chbilldrillboulder(Actor* arg0)
{
    s32 flag;
    s32 isAlt;
    s16 *data;
    f32 pos[3];
    s32 id;
    f32 spawnPos[3];

    flag = func_808004D4_chbilldrillboulder(arg0);
    isAlt = arg0->unk6C_9 == PROP_322_BILL_DRILL_BOULDER_2;
    data = isAlt ? D_80800684_chbilldrillboulder : D_80800618_chbilldrillboulder;
    func_800BABB8(0, arg0->position, arg0->position, arg0->scale, data);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808006F0_chbilldrillboulder);
    if (flag) {
        flag_setValueTrue(flag);
        if (flag == FLAG_514_MT_DILBERTA_BILL_DRILL_BOULDER_BROKEN) {
            if (arg0->unk64_20) {
                ml_vec3f_copy(pos, arg0->position);
                ml_translateAngleDist(pos, arg0->rotation[1] - 70.0f, 450.0f);
                func_800F77E8(character_getActiveIndex(), pos);
            }
            func_800F7F98(character_getActiveIndex(), 1);
            _capod_entrypoint_21(_subaddiefind_entrypoint_2(PROP_117_MT_DILBERTA, 0)->unk0, NULL, 0x1D, 0);
            flag_setValueTrue(FLAG_05B_DIALOG_MT_DILBERTA);
        }
    }
    if (arg0->unk6C_9 == PROP_3CF_BILL_DRILL_BOULDER_WITH_ITEM) {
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
    if (arg0->unk6C_9 == PROP_3CF_BILL_DRILL_BOULDER_WITH_ITEM) {
        switch (arg0->unk74_7 - 0x32) {
            case 1:
                arg0->unk6C_0 = _gspropctrl_entrypoint_12(_gccubesearch_entrypoint_0(PROP_201_CHEATO_PAGE_SPAWN, arg0));
                if (collectable_isSpawned(arg0->unk6C_0, TYPE_4_CHEATO)) {
                    actor_mark_delete(arg0);
                }
                break;
            case 6:
                arg0->unk6C_0 = _gspropctrl_entrypoint_12(_gccubesearch_entrypoint_0(PROP_1F7_EMPTY_HONEYCOMB_SPAWN, arg0));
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
        case EVENT_3F_ACTOR_HIT: // Bill Drill hit
            hit_data = *(s32 *) &msg_data;
            if (actor->unk70_10 != 2) {
                if (_subaddieDll_entrypoint_5(actor, (Unk80132ED0 *) hit_data)) {
                    actor->unk64_20 = 1;
                    func_80103110(actor, 1);
                    func_80101FDC(actor, 2);
                }
            }
            break;
        case EVENT_40_ACTOR_KILLED:
            actor_disableCollision(actor);
            _chexploder_entrypoint_3(actor, actor->position, 2);
            break;
        case EVENT_90_EXPLODER_CREATED:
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

    if (arg0->unk6C_9 == PROP_3CF_BILL_DRILL_BOULDER_WITH_ITEM) {
        return 0;
    }
    id = arg0->unk74_7 - 0x33;
    if (id < 0 || id >= 0x1E) {
        return 0;
    }
    return id + FLAG_514_MT_DILBERTA_BILL_DRILL_BOULDER_BROKEN;
}
