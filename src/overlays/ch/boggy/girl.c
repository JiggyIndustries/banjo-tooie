#include "ch/boggy/girl.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} BoggyGirlData;

typedef struct {
    /* 0x00 */ s16 unk0[3];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u8 unk8[6];
    /* 0x0E */ u16 unkE;
    /* 0x10 */ u8 pad10[4];
    /* 0x14 */ s16 unk14;
    /* 0x14 */ u32 pad14_15 : 1;
    /* 0x14 */ u32 unk14_14 : 1;
    /* 0x14 */ u32 pad14_0 : 14;
    /* 0x18 */ u8 unk18[0x14];
} BoggyGirlMem;

#define BOGGY_GIRL_DATA(a) ((BoggyGirlData*)((a)->actorData))

void func_80800708_chboggygirl(Actor* arg0, s32 arg1, s32 arg2);
void func_8080093C_chboggygirl(Actor* arg0);
void func_80800A4C_chboggygirl(Actor* arg0);
void func_80800ABC_chboggygirl(Actor* arg0);
s32 func_80800B5C_chboggygirl(s32 arg0);

typedef struct {
    u8 pad[0x74];
    u8 b7 : 1;
    u8 b6 : 1;
    u8 b5 : 1;
    u8 b4 : 1;
    u8 b3 : 1;
    u8 b2 : 1;
    u8 b1 : 1;
    u8 b0 : 1;
} BitS116;

void func_808000A8_chboggygirl(Actor *actor);
void func_8080097C_chboggygirl(Actor* arg0);
void func_8080091C_chboggygirl(Actor* arg0);
void func_8080000C_chboggygirl(Actor* arg0);
s32 func_80800508_chboggygirl(Actor* arg0, s32 msg, s32 arg2);
void _subaddierouteDll_entrypoint_7_raw(void *, void *, f32, f32, f32, s32);
void _sudeflect_entrypoint_0_raw();
s32 func_8010CE70_raw();

subaddiedialog_UnkStruct1 D_80800C50_chboggygirl[3] = {{0x601, -1, 1, 0}, {0x601, -2, 2, 0}, {0xFFFEDFFF, 4642, 3, 0}};
u8 D_80800C68_chboggygirl[136] = {
    0x0,  0x0,  0x0,  0x0,  0x0, 0x0,  0x0, 0x0, 0x40, 0x13, 0x33, 0x33, 0x2, 0x44, 0x0, 0x1,
    0x3F, 0x19, 0x99, 0x9A, 0x2, 0x45, 0x0, 0x1, 0x3F, 0x19, 0x99, 0x9A, 0x2, 0x45, 0x0, 0x1,
    0x40, 0x13, 0x33, 0x33, 0x2, 0x44, 0x0, 0x1, 0x3F, 0x19, 0x99, 0x9A, 0x2, 0x45, 0x0, 0x1,
    0x3F, 0x19, 0x99, 0x9A, 0x2, 0x45, 0x0, 0x1, 0x3F, 0x19, 0x99, 0x9A, 0x2, 0x45, 0x0, 0x1,
    0x40, 0x13, 0x33, 0x33, 0x2, 0x44, 0x0, 0x1, 0x40, 0x13, 0x33, 0x33, 0x2, 0x44, 0x0, 0x1,
    0x40, 0x13, 0x33, 0x33, 0x2, 0x44, 0x0, 0x1, 0x40, 0x13, 0x33, 0x33, 0x2, 0x44, 0x0, 0x1,
    0x40, 0x13, 0x33, 0x33, 0x2, 0x44, 0x0, 0x1, 0x40, 0x13, 0x33, 0x33, 0x2, 0x44, 0x0, 0x1,
    0x3F, 0x4C, 0xCC, 0xCD, 0x0, 0xB7, 0x0, 0x2, 0x40, 0x13, 0x33, 0x33, 0x2, 0x44, 0x0, 0x1,
    0x0,  0x0,  0x0,  0x0,  0x0, 0x0,  0x0, 0x0};
ActorData D_80800CF0_chboggygirl = {403, 321, 0x75A, 2, D_80800C68_chboggygirl, func_808000A8_chboggygirl, func_8080097C_chboggygirl,
    func_80101870, 0x9C4, 0, 1.0f, 0x8D, 0, {{16388, 296}}, func_8080091C_chboggygirl,
    NULL, 0x30, 0, func_8080000C_chboggygirl, func_80107C2C, {{-32752, 20502}}, func_80800508_chboggygirl,
    0, 0};
subaddiedialog_UnkStruct2 D_80800D38_chboggygirl = {0, 0, 0x190, 60, 0, 0xE, 0x40, 0, 4};
f32 D_80800D48_chboggygirl[4] = {1.6e+02f, 1.4e+02f, 1.4e+02f, 7e+01f};
s32 D_80800D58_chboggygirl[6] = {0x1304A4, 0xA0140, 0, 0, 0, 0};

ActorData* chboggygirl_entrypoint_0()
{
    return &D_80800CF0_chboggygirl;
}
void func_8080000C_chboggygirl(Actor* arg0)
{
    BoggyGirlMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (!_chboggykids_entrypoint_0(arg0)) {
        actor_mark_delete(arg0);
        return;
    }
    BOGGY_GIRL_DATA(arg0)->unkC = 240.0f;
    _subaddieDll_entrypoint_1(arg0);
    _subaddierouteDll_entrypoint_3(arg0, mem->unk8, arg0->position);
    _subaddieitem_entrypoint_0(mem->unk18, 0x3CB, 400, 1);
    mem->unk14 = 0;
    func_8080093C_chboggygirl(arg0);
}

void func_808000A8_chboggygirl(Actor *actor)
{

    char *girl_data;
    s32 unk_0;
    f32 target_pos[3];
    f32 home_pos[3];
    char *expr_check;
    char *expression;

    girl_data = (char *) actor_getAdditionalMem(actor, 0);

    if (flag_getValue(0xB9)) {
        if (func_80800B5C_chboggygirl(0x3CB)) {
            if (!func_8010CAC0((char *) actor + 4, 0x320)) {
                ((BitS116 *) actor)->b6 = 0;
            }
        }
    }

    unk_0 = timer_reachedZero_dupe((char *) actor + 0x58);

    expr_check = (char *) actor_getAdditionalMem(actor, 1);
    if (expr_check != 0) {
        expression = (char *) actor_getAdditionalMem(actor, 1);
        _suexpression_entrypoint_10(expression, *(s32 *) ((char *) actor + 0), 0);
    }

    switch (((u32) *(u16 *) ((char *) actor + 0x72) >> 10)) {
        case 1:
            if (!_subaddiedialog_entrypoint_8(actor, (char *) actor + 4, ((u16 *)&D_80800D38_chboggygirl),
                                              ((u8 *)&D_80800C50_chboggygirl), 3) &&
                unk_0) {
                func_80102924(actor,
                              *(f32 *) ((char *) actor + 0x48) + rand_fBounded(90.0f, 270.0f));

                func_80102424(actor, 3);
                *(s16 *) (girl_data + 0x14) = 0;
            }
            break;

        case 4:
            func_8010CE70_raw(actor, 10, -1);
            break;

        case 3:
            func_80102BF8(actor, 0.2f, 60.0f, 180.0f);

            if (func_80102CF4(actor, 15.0f)) {
                *(f32 *) ((char *) actor + 0x58) = rand_fBounded(8.0f, 12.0f);

                func_80102424(actor, 2);
            }

            _subaddiedialog_entrypoint_8(actor, (char *) actor + 4, ((u16 *)&D_80800D38_chboggygirl),
                                         ((u8 *)&D_80800C50_chboggygirl), 3);
            break;

        case 2:
            func_80105230(actor, 0);

            if (!_subaddiedialog_entrypoint_8(actor, (char *) actor + 4, ((u16 *)&D_80800D38_chboggygirl),
                                              ((u8 *)&D_80800C50_chboggygirl), 3)) {
                _subaddierouteDll_entrypoint_6(actor, girl_data + 8, *(s16 *) (girl_data + 0x14), 7,
                                               0.7f, 8, 12);

                if (_subaddierouteDll_entrypoint_4(actor)) {
                    _subaddierouteDll_entrypoint_7_raw(
                        actor, girl_data + 8, *(f32 *) ((char *) actor + 0x48),
                        *(f32 *) ((char *) actor + 0x54), 200.0f, 0x4000);

                    *(u16 *) (girl_data + 0x14) = *(u16 *) (girl_data + 0x0E);
                }

                func_80102BF8(actor, 0.2f, 30.0f, 180.0f);

                if (func_8010B990(actor, 0x1305) & 4) {
                    func_80102924(actor, *(f32 *) ((char *) actor + 0x48) + 180.0f);

                    func_80102424(actor, 3);
                    *(s16 *) (girl_data + 0x14) = 0;
                } else if (unk_0) {
                    func_80102424(actor, 1);
                    *(f32 *) ((char *) actor + 0x58) = rand_fBounded(4.0f, 6.0f);
                }
            }
            break;

        case 5: {
            ml_vec3s_to_vec3f(target_pos, girl_data);

            if (func_801028C4(actor, target_pos, 0.2f, 30.0f, 180.0f) < 40.0f) {
                func_80102424(actor, 6);
            }
        } break;

        case 6: {
            ml_vec3s_to_vec3f(home_pos, girl_data);

            *(f32 *) ((char *) actor + 0x54) = func_80102D78(actor, home_pos);

            func_80102BF8(actor, 0.2f, 30.0f, 180.0f);

            func_8010B990(actor, 0x1005);

            if (func_800F0064((char *) actor + 4, 100.0f, home_pos)) {
                func_801058C4(actor, *(s16 *) (girl_data + 6), *(f32 *) ((char *) actor + 0x24),
                              1);

                func_80105BAC(actor);
                func_80102424(actor, 7);
            }
        } break;

        case 15:
            if (_subaddieitem_entrypoint_3(actor, 0, girl_data + 0x18)) {
                _subaddiedialog_entrypoint_11(*(s32 *) ((char *) actor + 0), 0x1090, 0xE,
                                              (char *) actor + 4, 0x3B);

                func_80102424(actor, 4);
            }
    }

    _sudeflect_entrypoint_0_raw((char *) actor + 4, 0x42C80000, 0x42480000, 10);
}

s32 func_80800508_chboggygirl(Actor* arg0, s32 msg, s32 arg2)
{
    s16* temp;
    s32 id;

    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            temp = (s16*)&arg2;
            func_80800708_chboggygirl(arg0, temp[0], temp[1]);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            _subaddierouteDll_entrypoint_1(arg0);
            arg0->unk74_30 = flag_getValue(FLAG_0B9_FTT_WW_SOGGY);
            break;

        case 0x29:
            func_80800ABC_chboggygirl(arg0);
            break;

        case 0x52:
            _gcdialogcamera_entrypoint_3(D_80800D48_chboggygirl, arg0->scale);
            break;

        case 0xB8:
            id = arg2 & 0xFFFF;
            switch (id) {
                case 1:
                    if (flag_getValue(FLAG_0B9_FTT_WW_SOGGY)) {
                        return func_80800B5C_chboggygirl(0x3CB) ? 0x108E : 0x108C;
                    }
                    return 0x108C;

                case 2:
                    return func_80800B5C_chboggygirl(0x3CB) ? 0x108E : 0x108C;
            }
            break;

        case 0x2D:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800D58_chboggygirl);
            func_800C9C70(1.0f, 0x525, 1.05f, 0x55F0, arg0->position, 200.0f, 3000.0f);
            break;

        case 0x30:
            return 3 - func_800DA980(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED, 3);

        case 0x2A:
            func_80800B28_chboggygirl(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800708_chboggygirl(Actor* arg0, s32 arg1, s32 arg2)
{
    BoggyGirlMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0x1090:
            func_80102424(arg0, 5);
            _subaddieDll_entrypoint_4(arg0, 1);
            flag_setValueTrue(FLAG_08D_PROGRESS_WW_SOGGY_RETURNED);
            func_80800A4C_chboggygirl(arg0);
            event_sendToActorsOfType(0x13F, 0x23, 0);
            break;

        case 0x108F:
            func_80102924(arg0, arg0->rotation[1] + 180.0f);
            func_80102424(arg0, 3);
            mem->unk14 = 0;
            break;

        case 0x108E:
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x108B, 0x4E, arg0->position, 0x3C);
            break;

        case 0x108B:
            if (arg2 > 0) {
                func_80102424(arg0, 0xF);
                _subaddieitem_entrypoint_2(mem->unk18);
            } else {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x108F, 0xE, arg0->position, 0x3C);
            }
            break;

        case 0x1098:
        case 0x1099:
            mem->unk14_14 = FALSE;
            break;

        default:
            switch (_subaddiedialog_entrypoint_9(arg0, arg1, D_80800C50_chboggygirl, 3)) {
                case 1:
                    flag_setValueTrue(FLAG_0B9_FTT_WW_SOGGY);
                    if (func_80800B5C_chboggygirl(0x3CB)) {
                        _subaddiedialog_entrypoint_11(arg0->unk0, 0x108E, 0xE, arg0->position, 0x3C);
                        break;
                    }
                    func_800C01A8(0x64, 0);
                    func_800C0850();
                case 2:
                    func_80102924(arg0, arg0->rotation[1] + 180.0f);
                    func_80102424(arg0, 3);
                    mem->unk14 = 0;
                    break;

                default:
                    func_80102424(arg0, 1);
                    break;
            }
            break;
    }
}

void func_8080091C_chboggygirl(Actor* arg0)
{
    func_80800B28_chboggygirl(arg0);
}

void func_8080093C_chboggygirl(Actor* arg0)
{
    BoggyGirlMem* mem;
    f32 pos[3];

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk6 = _glsplinefind_entrypoint_0(0x3A1, pos);
    ml_vec3f_to_vec3s(mem->unk0, pos);
}

void func_8080097C_chboggygirl(Actor* arg0)
{
    BoggyGirlMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk70_10 == 0x10) {
        if (!mem->unk14_14) {
            actor_mark_delete(arg0);
        }
    } else {
        func_80105834(arg0);
        _sudeflect_entrypoint_0(arg0->position, 100.0f, 50.0f, 0xA);
        func_80105230(arg0, NULL);
        if (func_80105A5C(arg0)) {
            if (mem->unk14_14) {
                func_80102424(arg0, 0x10);
                arg0->unk64_16 = FALSE;
            } else {
                actor_mark_delete(arg0);
            }
        }
    }
}

void func_80800A4C_chboggygirl(Actor* arg0)
{
    _subaddiedialog_entrypoint_11(arg0->unk0, (func_800DA980(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED, 3) == 3) ? 0x1099 : 0x1098, 0xF, arg0->position, 0x3C);
    ((BoggyGirlMem*)actor_getAdditionalMem(arg0, 0))->unk14_14 = TRUE;
}

void func_80800ABC_chboggygirl(Actor* arg0)
{
    if (!actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_7(arg0, 1, 0x3C);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 20.0f);
        _suexpression_entrypoint_17((s32)actor_getAdditionalMem(arg0, 1), 1000);
    }
}

void func_80800B28_chboggygirl(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
s32 func_80800B5C_chboggygirl(s32 arg0)
{
    s32 character;

    character = character_getActiveIndex();
    if (!character_includedInTransformMask(character, 0x201)) {
        return FALSE;
    }
    return func_800F640C(character, arg0) > 0;
}
