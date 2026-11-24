#include "ch/crate.h"

typedef struct {
    /* 0x00 */ f32 pos[3];
} CrateData;

#define CRATE_DATA(a) ((CrateData*)(a)->actorData)

void func_80800104_chcrate(Actor* arg0);
s32 func_808003AC_chcrate(s32 variant);

extern void _bsbtrot_entrypoint_10();

s32 func_80800380_chcrate();
void func_80800024_chcrate(Actor* arg0);
s32 func_80800064_chcrate(Actor* arg0, s32 msg, s32 arg2);

int D_80800410_chcrate[18] = {0x2A01F0,
                              0x6A20001,
                              0x0,
                              (u32) func_80102EC0,
                              (u32) func_80105834,
                              (u32) func_80101870,
                              0x0,
                              0x0,
                              0x0,
                              0x40000810,
                              0x0,
                              (u32) func_80108ED0,
                              0x0,
                              (u32) func_80800024_chcrate,
                              (u32) func_80107C2C,
                              (u32) _bsbtrot_entrypoint_10,
                              (u32) func_80800064_chcrate,
                              0x0};
int D_80800458_chcrate[18] = {0x33F03BC,
                              0x6FE0001,
                              0x0,
                              (u32) func_80102EC0,
                              (u32) func_80105834,
                              (u32) func_80101870,
                              0x0,
                              0x0,
                              0x0,
                              0x40000810,
                              0x0,
                              (u32) func_80108ED0,
                              0x0,
                              (u32) func_80800024_chcrate,
                              (u32) func_80107C2C,
                              (u32) _bsbtrot_entrypoint_10,
                              (u32) func_80800064_chcrate,
                              0x0};
int D_808004A0_chcrate[18] = {0x2A03C2,
                              0x7000001,
                              0x0,
                              (u32) func_80102EC0,
                              (u32) func_80105834,
                              (u32) func_80101870,
                              0x0,
                              0x0,
                              0x0,
                              0x40000810,
                              0x0,
                              (u32) func_80108ED0,
                              0x0,
                              (u32) func_80800024_chcrate,
                              (u32) func_80107C2C,
                              (u32) _bsbtrot_entrypoint_10,
                              (u32) func_80800064_chcrate,
                              0x0};
u32 D_808004E8_chcrate = 0x130407;
s32 D_808004EC_chcrate[3] = {0x167D00, 0xD00C0, 0xD90000};
u32 D_808004F8_chcrate = 0x13040B;
s32 D_808004FC_chcrate[3] = {0x166D60, 0xD00D9, 0xF30000};
s32 D_80800508_chcrate = 0x1D06A3;
s32 D_8080050C_chcrate[12] = {0x140006, 0x2D, 0x1C20226, 0x1BFDA8, 0xFE700022, 0x800099,
    0x4C0066, 0x1E0014, 0x14001F, 0x80808000, 0xD0064, 0};
s16 D_8080053C_chcrate[10] = {0, 538, 558, 987, 362, 528, 529, 0, 1190, 489};

ActorData* chcrate_entrypoint_0()
{
    return &D_80800410_chcrate;
}
ActorData* chcrate_entrypoint_1()
{
    return &D_80800458_chcrate;
}
ActorData* chcrate_entrypoint_2()
{
    return &D_808004A0_chcrate;
}

void func_80800024_chcrate(Actor* arg0)
{
    s32 flag;

    flag = func_80800380_chcrate(arg0);
    if (flag && flag_getValue(flag)) {
        actor_mark_delete(arg0);
    }
}

s32 func_80800064_chcrate(Actor* arg0, s32 msg, s32 arg2)
{
    Unk80132ED0* model;

    switch (msg) {
        case 0x40:
            model = *(Unk80132ED0**)&arg2;
            func_800EC398(model, CRATE_DATA(arg0)->pos);
            CRATE_DATA(arg0)->pos[1] += func_800EC708(model);
            _chexploder_entrypoint_4(arg0, &model->unk0->unk4, 4);
            break;

        case 0x90:
            func_80800104_chcrate(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800104_chcrate(Actor* arg0)
{
    Actor* exploder;
    s32 flag;

    exploder = func_80106790(func_80101080());
    flag = func_80800380_chcrate(arg0);
    _chexploder_entrypoint_12(exploder, 0x32);
    func_800BBCB8(arg0->position, CRATE_DATA(arg0)->pos, arg0->scale, 10, &D_80800508_chcrate);
    func_801096C8(arg0, 0);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808004E8_chcrate);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808004F8_chcrate);
    if ((s32)arg0->unk74_7 >= 0x33) {
        s32 x[1];
        s32 y[1];
        s32 z[1];
        s32 rotation[1];
        s32 variant[1];

        x[0] = arg0->position[0];
        y[0] = arg0->position[1];
        z[0] = arg0->position[2];
        rotation[0] = arg0->rotation[1];
        variant[0] = arg0->unk74_7;
        _chbaddiesetup_entrypoint_5((s32)_chcrate_entrypoint_3, x[0], y[0], z[0], rotation[0], variant[0]);
    } else if (flag) {
        flag_setValueTrue(flag);
    }
    if (flag) {
        actor_mark_delete(arg0);
    } else {
        func_80101FDC(arg0, 2);
        func_80103110(arg0, 0);
        actor_disableCollision(arg0);
        func_8010A624(arg0);
        arg0->unk64_16 = 0;
    }
}

void chcrate_entrypoint_3(s32 x, s32 y, s32 z, s32 rotation, s32 variant)
{
    f32 pos[3];
    Actor* spawned;

    spawned = NULL;
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    switch (variant) {
        case 0x33:
        case 0x34:
        case 0x35:
        case 0x36:
        case 0x37:
        case 0x38:
        case 0x3A:
        case 0x3B:
            spawned = func_80108474(func_808003AC_chcrate(variant), pos, rotation);
            spawned->unk74_7 = 0x32;
            break;

        case 0x39:
            if (!collectable_isCollected(6, TYPE_2_EMPTY_HONEYCOMB)) {
                collectable_spawnItem(6, TYPE_2_EMPTY_HONEYCOMB, pos, 3, NULL);
            }
            break;
    }
    if (spawned != NULL) {
        spawned->unk70_17 = 1;
    }
}

// 'Crate opened' flag: 0xA40 + 0x31 - placement parameter; 0 if parameter >= 0x32
s32 func_80800380_chcrate(actor)
u16 *actor;
{
    u32 placement_param;
    int flag_offset;
    placement_param = (u32) (u16) actor[0x3B] >> 7;
    if ((s32) placement_param < 0x32) {
        return (flag_offset = 0x31 - ((u32) (u16) actor[0x3B] >> 7)) + 0xA40;
    }
    return 0;
}

s32 func_808003AC_chcrate(s32 variant)
{
    s32 i;

    i = variant - 0x32;
    if (i > 0) {
        return D_8080053C_chcrate[i];
    }
    return 0;
}
