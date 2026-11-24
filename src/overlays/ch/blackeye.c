#include "ch/blackeye.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C;
} BlackeyeData;

#define BLACKEYE_DATA(a) ((BlackeyeData*)(a)->actorData)

void func_80800838_chblackeye(Actor* arg0);
void func_80800444_chblackeye(Actor* arg0);
void func_808003C0_chblackeye(Actor* arg0);
s32 func_80800BC4_chblackeye(Actor* arg0, s32 msg, s32 arg2);

u32 D_80800DE0_chblackeye[8] = {0x0,        0x0,       0x418C0000, 0x1510041,
                                0x41100000, 0x1520042, 0x40B9999A, 0x1530041};
s32 D_80800E00_chblackeye[4] = {0x130541, 0xD00F3, 0x10C0018, 0};
s32 D_80800E10_chblackeye[4] = {0x13053D, 0xD00F3, 0x10C0018, 0};
s32 D_80800E20_chblackeye[12] = {0x130545, 0xD00F3, 0x10C0018, 0, 0x130543, 0xD00A6, 0xC00018, 0, 0x130540, 0x180000,
    0x13053E, 0x180000};
s32 D_80800E50_chblackeye[4] = {0x130542, 0xD00F3, 0x10C0016, 0x55F00000};
s32 D_80800E60_chblackeye[2] = {0x13053F, 0x180000};
s32 D_80800E68_chblackeye[6] = {0x21000D, 0xD900F3, 0x191770, 0x1B580001, 0x6400FA, 0};
s32 D_80800E80_chblackeye[8] = {0x130486, 0xD00C0, 0xD90015, 0xC00CC, 0x330019, 0x17701B58, 0x10064, 0xFA0000};
s16 D_80800EA0_chblackeye[6] = {1344, 1067, 1368, 1369, 1367, 0};
f32 D_80800EAC_chblackeye[3] = {-728.0f, 0.0f, -2621.0f};
s32 D_80800EB8_chblackeye[10] = {0x1D09DA, 0x20FFFF, 0xFEB4001B, 0xFE0CFE0C, 0x70001, 0x150000, 0xCC002B, 0x2000200,
    0x161000, 0x41A0000};
s32 D_80800EE0_chblackeye[14] = {0x1D09DA, 0x20FFFF, 0xFEB4002C, 0xFFA60096, 0xFFA6005A, 0x190005A, 0x1BFAEC, 0xFAEC0007,
    0x10015, 204, 0x2B0200, 0x2000016, 0x10000A1A, 0};
s32 D_80800F18_chblackeye[21] = {0x1D06F4, 0xB0032, 0x320000, 46, 210, 0x28A0000, 0x1180320, 0x260000, 65406, 0,
    0x820021, 0x5A0000, 34, 0x730099, 0x730099, 0x150000, 0xCC002B, 0x2000200, 0x3000CC,
    0x167000, 0};
s32 D_80800F6C_chblackeye[19] = {0x1D06F5, 0xB0032, 0x320000, 46, 60, 0x28A0000, 0x960320, 0x260000, 0xFF7E0000,
    130, 34, 0x730099, 0x730099, 0x150000, 0xCC002B, 0x2000200, 0x3000CC, 0x167000,
    0};
f32 D_80800FB8_chblackeye[16] = {0.59f, 0.76f, 0.83f, 0.9f, -1.0f, 0.274f, 0.304f, 0.338f, 0.377f, 0.397f, 0.42f,
    0.465f, 0.504f, 0.65f, 0.67f, -1.0f};
f32 D_80800FF8_chblackeye[3] = {0.43f, 0.53f, -1.0f};
f32 D_80801004_chblackeye[6] = {0.46f, 0.56f, -1.0f, 0.4444f, 0.4905f, -1.0f};
f32 D_8080101C_chblackeye[2] = {0.64f, -1.0f};
f32 D_80801024_chblackeye[2] = {0.73f, -1.0f};
f32 D_8080102C_chblackeye[4] = {825.0f, 3e+01f, 2e+02f, 5e+02f};
f32 D_8080103C_chblackeye[4] = {695.0f, 5e+02f, 3e+02f, 347.5f};
ActorData D_8080104C_chblackeye = {738, 797, 0x6D4, 1, D_80800DE0_chblackeye, func_80800838_chblackeye, func_80105834,
    func_801018A4, 0x9C4, 0, 0.0f, 0, 0, {{0, 7528}}, func_80800444_chblackeye, NULL,
    0, 0, func_808003C0_chblackeye, func_80107C2C, {{-32768, 1026}}, func_80800BC4_chblackeye,
    0, 0};

void func_80800000_chblackeye(Actor* arg0, s32* arg1)
{
    if (!flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG)) {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, arg1);
    }
}

void func_8080003C_chblackeye(Actor* arg0)
{
    f32 dt;

    dt = time_getDelta();
    if (BLACKEYE_DATA(arg0)->unkC > 0.0f) {
        BLACKEYE_DATA(arg0)->unkC -= dt;
    } else {
        func_800C4B7C(D_80800EA0_chblackeye[rand_iBounded(0, 5)]);
        func_80800000_chblackeye(arg0, D_80800E68_chblackeye);
        BLACKEYE_DATA(arg0)->unkC = rand_fBounded(2.5f, 5.0f);
    }
    if (BLACKEYE_DATA(arg0)->unk1C > 0.0f) {
        BLACKEYE_DATA(arg0)->unk1C -= dt;
    } else {
        func_80800000_chblackeye(arg0, D_80800E80_chblackeye);
        BLACKEYE_DATA(arg0)->unk1C = rand_fBounded(2.5f, 5.0f);
    }
}

void func_80800128_chblackeye(Actor* arg0, s32 arg1)
{
    s32 textId;
    s32 sp28;

    sp28 = 4;
    if (!func_800DA9E4(FLAG_0E4_UNK, 1)) {
        textId = 0x100C;
        sp28 = 0xC;
    } else if (arg1 && !collectable_isCollected(0x19, TYPE_7_DOUBLOON)) {
        textId = (s16)(arg0->unk6C_0 + 0x1010);
        sp28 = 0xC;
        if (arg0->unk6C_0 < 2) {
            arg0->unk6C_0++;
        } else {
            arg0->unk6C_0 = 0;
        }
    } else {
        textId = (s16)rand_iBounded(0x100D, 0x1010);
    }
    _subaddiedialog_entrypoint_11(arg0->unk0, textId, sp28, D_80800EAC_chblackeye, 0x6E);
    arg0->unk74_30 = TRUE;
}

void func_80800224_chblackeye(Actor* arg0)
{
    s32 i;
    f32 tmp;

    ml_vec3f_assign_value(BLACKEYE_DATA(arg0)->unk0, -250.0f, 0.0f, -200.0f);
    ml_vec3f_assign_value(BLACKEYE_DATA(arg0)->unk10, 250.0f, 450.0f, -950.0f);
    ml_vec3f_apply_scale(BLACKEYE_DATA(arg0)->unk0, arg0->scale);
    ml_vec3f_apply_scale(BLACKEYE_DATA(arg0)->unk10, arg0->scale);
    func_800EF934(BLACKEYE_DATA(arg0)->unk0, BLACKEYE_DATA(arg0)->unk0, arg0->rotation[1]);
    func_800EF934(BLACKEYE_DATA(arg0)->unk10, BLACKEYE_DATA(arg0)->unk10, arg0->rotation[1]);
    ml_vec3f_add(BLACKEYE_DATA(arg0)->unk10, arg0->position);
    ml_vec3f_add(BLACKEYE_DATA(arg0)->unk0, arg0->position);
    for (i = 0; i < 3; i++) {
        if (BLACKEYE_DATA(arg0)->unk0[i] < BLACKEYE_DATA(arg0)->unk10[i]) {
            tmp = BLACKEYE_DATA(arg0)->unk10[i];
            BLACKEYE_DATA(arg0)->unk10[i] = BLACKEYE_DATA(arg0)->unk0[i];
            BLACKEYE_DATA(arg0)->unk0[i] = tmp;
        }
    }
}

void func_80800314_chblackeye(Actor* arg0, s32 arg1)
{
    func_80102424(arg0, arg1);
    switch (arg1) {
        case 1:
            ml_vec3f_copy(BLACKEYE_DATA(arg0)->unk0, arg0->position);
            ml_translateAngleDist(BLACKEYE_DATA(arg0)->unk0, arg0->rotation[1] + 180.0f, arg0->scale * 350.0f);
            break;

        case 2:
        case 3:
            func_80800224_chblackeye(arg0);
            break;
    }
}

void func_808003C0_chblackeye(Actor* arg0)
{
    arg0->unk64_20 = TRUE;
    arg0->unk64_19 = collectable_isCollected(0x19, TYPE_7_DOUBLOON);
    if (!arg0->unk64_19) {
        func_80800314_chblackeye(arg0, 1);
    } else {
        func_80800314_chblackeye(arg0, 3);
    }
}

void func_80800444_chblackeye(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
void func_80800478_chblackeye(Actor* arg0)
{
    f32 pos[3];
    unkStruct800BA198* particle;

    particle = (unkStruct800BA198*)func_800B53A4(4);
    func_800BA6B0((s32)particle, arg0->scale * -5.0f, -10, arg0->scale * -5.0f, arg0->scale * 5.0f, -15, arg0->scale * 5.0f);
    func_800BA4D0(particle, (s16)(arg0->scale * 350.0f));
    func_800BA7C4(particle, arg0->scale * 0.06f, arg0->scale * 0.1f);
    func_800BA7FC(particle, arg0->scale * 0.03f, arg0->scale * 0.03f);
    func_800BA994(particle, 0x19, arg0->rotation[1] + 155.0f, 0x19, 0x2D, arg0->rotation[1] + 205.0f, 0x4B);
    func_800DBEFC((void*)arg0->unk0->unk4, 4, pos);
    func_800BABB8((s32)particle, pos, NULL, 1.0f, D_80800EB8_chblackeye);
}

void func_8080061C_chblackeye(Actor* arg0)
{
    f32 pos[3];
    unkStruct800BA198* particle;

    particle = (unkStruct800BA198*)func_800B53A4(0xA);
    func_800BA6B0((s32)particle, arg0->scale * -30.0f, 0, arg0->scale * -30.0f, arg0->scale * 30.0f, 0, arg0->scale * 30.0f);
    func_800BA4D0(particle, (s16)(arg0->scale * 350.0f));
    func_800BA7C4(particle, arg0->scale * 0.06f, arg0->scale * 0.1f);
    func_800BA7FC(particle, arg0->scale * 0.03f, arg0->scale * 0.03f);
    func_800DBEFC((void*)arg0->unk0->unk4, 4, pos);
    func_800BABB8((s32)particle, pos, NULL, 1.0f, D_80800EE0_chblackeye);
    func_80800000_chblackeye(arg0, D_80800E10_chblackeye);
}

void func_80800774_chblackeye(Actor* arg0)
{
    f32 pos[3];

    ml_vec3f_assign_value(pos, 0.0f, 40.0f, -800.0f);
    ml_vec3f_apply_scale(pos, arg0->scale);
    func_800EF934(pos, pos, arg0->rotation[1]);
    ml_vec3f_add(pos, arg0->position);
    func_800BBCB8(pos, pos, 1.0f, 3, D_80800F18_chblackeye);
    func_800BBCB8(pos, pos, 1.0f, 1, D_80800F6C_chblackeye);
    func_80800000_chblackeye(arg0, D_80800E20_chblackeye);
    arg0->unk64_20 = FALSE;
}

void func_80800838_chblackeye(Actor* arg0)
{
    f32 sp44;
    f32 sp38[3];
    f32 sp2C[3];

    if (!arg0->unk70_3) {
        return;
    }
    _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    func_8080003C_chblackeye(arg0);
    switch (arg0->unk70_10) {
        case 1:
            if (arg0->unk7C_12 && func_80101E4C(arg0, D_80800FB8_chblackeye)) {
                func_8080061C_chblackeye(arg0);
            }
            if (func_80101E4C(arg0, D_80800FF8_chblackeye)) {
                func_80800000_chblackeye(arg0, D_80800E00_chblackeye);
            } else if (func_80101E4C(arg0, D_80801004_chblackeye)) {
                func_80800000_chblackeye(arg0, D_80800E50_chblackeye);
            }
            func_8008FB10(BLACKEYE_DATA(arg0)->unk0, arg0->scale * 600.0f, 0.0f, arg0->scale * 250.0f);
            break;

        case 2:
            sp44 = func_80101F24(arg0);
            if (func_80101E4C(arg0, D_8080101C_chblackeye)) {
                func_80800000_chblackeye(arg0, D_80800E00_chblackeye);
            } else if (func_80101E4C(arg0, D_80801024_chblackeye)) {
                func_80800000_chblackeye(arg0, D_80800E50_chblackeye);
            } else if (func_80101E14(arg0, 0.04f)) {
                func_80800000_chblackeye(arg0, D_80800E60_chblackeye);
            } else if (func_80101DDC(arg0)) {
                func_80800314_chblackeye(arg0, 3);
            } else if (func_80101E14(arg0, 0.815f)) {
                func_80800774_chblackeye(arg0);
            }
            if (arg0->unk7C_12 && sp44 > 0.73f && sp44 < 0.83f) {
                func_80800478_chblackeye(arg0);
            }
            func_8008FA94(BLACKEYE_DATA(arg0)->unk10, BLACKEYE_DATA(arg0)->unk0);
            break;

        case 3:
            func_8008FA94(BLACKEYE_DATA(arg0)->unk10, BLACKEYE_DATA(arg0)->unk0);
            break;
    }
    if (arg0->unk7C_12) {
        func_800DBEFC((void*)arg0->unk0->unk4, 4, sp38);
        func_8008FB10(sp38, 10.0f, -50.0f, 50.0f);
    }
    if (!arg0->unk74_30 && func_8010CAC0(arg0->position, 500) && func_8008FA60(1, 0)) {
        sp2C[0] = arg0->position[0];
        sp2C[1] = arg0->position[1] + 100.0f;
        sp2C[2] = arg0->position[2];
        if (_subaddiedialog_entrypoint_4(sp2C, 500, 0)) {
            func_80800128_chblackeye(arg0, 1);
        } else if (arg0->unk58 <= 0.0f) {
            func_80800128_chblackeye(arg0, 0);
        }
    }
    if (arg0->unk58 > 0.0f && !arg0->unk74_30) {
        arg0->unk58 -= time_getDelta();
    }
}

s32 func_80800BC4_chblackeye(Actor* arg0, s32 msg, s32 arg2)
{
    f32 sp34[3];
    f32 sp28[3];

    switch (msg) {
        case 0x29:
            _suexpression_entrypoint_7(arg0, 1, 0x6E);
            _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 15.0f);
            break;

        case 0x2A:
            _suexpression_entrypoint_8(arg0, 1);
            break;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            arg0->unk74_30 = FALSE;
            if (((s16*)&arg2)[0] == 0x1012) {
                inventory_addValue(0x4E, 2);
                collectable_collectItem(0x19, TYPE_7_DOUBLOON);
                collectable_collectItem(0x1A, TYPE_7_DOUBLOON);
                func_800FC660(0xE);
                arg0->unk64_19 = TRUE;
                func_80800314_chblackeye(arg0, 2);
            }
            arg0->unk58 = 25.0f;
            break;

        case 0x52:
            switch (arg0->unk70_10) {
                case 1:
                case 2:
                    ml_vec3f_copy(sp34, arg0->position);
                    ml_translateAngleDist(sp34, arg0->rotation[1], -150.0f);
                    _gcdialogcamera_entrypoint_3(D_8080102C_chblackeye, arg0->scale);
                    _gcdialogcamera_entrypoint_4(sp34);
                    break;

                case 3:
                    ml_vec3f_copy(sp28, arg0->position);
                    ml_translateAngleDist(sp28, arg0->rotation[1], -450.0f);
                    _gcdialogcamera_entrypoint_3(D_8080103C_chblackeye, arg0->scale);
                    _gcdialogcamera_entrypoint_4(sp28);
                    break;
            }
            break;

        case EVENT_1F_ACTOR_ONSCREEN:
            func_801015D0(arg0);
            func_800DF744(3, arg0->unk64_20);
            func_800DF744(4, 1);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

ActorData* chblackeye_entrypoint_0()
{
    return &D_8080104C_chblackeye;
}
