#include "ch/boggy/boy.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} BoggyBoyData;

typedef struct {
    /* 0x00 */ s16 unk0[3];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u8 unk8[6];
    /* 0x0E */ u16 unkE;
    /* 0x10 */ u8 pad10[4];
    /* 0x14 */ s16 unk14;
    /* 0x14 */ u32 unk14_15 : 1;
    /* 0x14 */ u32 unk14_14 : 1;
    /* 0x14 */ u32 unk14_13 : 1;
    /* 0x14 */ u32 pad14_0 : 13;
    /* 0x18 */ SuBaddieFx unk18;
    /* 0x20 */ f32 unk20;
} BoggyBoyMem;

#define BOGGY_BOY_DATA(a) ((BoggyBoyData*)((a)->actorData))

void func_808006C4_chboggyboy(Actor* arg0, s32 arg1, s32 arg2);
void func_8080082C_chboggyboy(Actor* arg0);
void func_80800978_chboggyboy(Actor* arg0, s32 arg1);
void func_808009F4_chboggyboy(Actor* arg0);
void func_80800A64_chboggyboy(Actor* arg0);
void func_80800AD0_chboggyboy(Actor* arg0);

typedef struct {
    u8 pad[0x14];
    u32 hi : 17;
    u32 b14 : 1;
    u32 lo : 14;
} BoyBits14;

int func_808000B8_chboggyboy(Actor *actor);
void func_8080086C_chboggyboy(Actor* arg0);
void func_808007F4_chboggyboy(Actor* arg0);
void func_8080000C_chboggyboy(Actor* arg0);
s32 func_80800570_chboggyboy(Actor* arg0, s32 msg, s32 arg2);
s32 _subaddiefx_entrypoint_0_raw();
void _subaddierouteDll_entrypoint_7_raw(void *, void *, f32, f32, f32, s32);
void _sudeflect_entrypoint_0_raw(f32 *, f32, f32, s32);
s32 func_8010CE70_raw();

void typedef struct {
    u8 pad[0x16];
    s16 b15 : 1;
    s16 r : 15;
} BoyBits16;
subaddiedialog_UnkStruct1 D_80800C00_chboggyboy[3] = {{0x601, 4232, 1, 0}, {0x601, 4233, 2, 0}, {0xFFFEDFFF, 4642, 3, 0}};
s32 D_80800C18_chboggyboy[3] = {0x130524, 0xA00CC, 0};
s32 D_80800C24_chboggyboy[3] = {0x130525, 0xD00F3, 0x10C0000};
u8 D_80800C30_chboggyboy[136] = {
    0x0,  0x0,  0x0,  0x0,  0x0, 0x0,  0x0, 0x0, 0x40, 0x89, 0x99, 0x9A, 0x2, 0x42, 0x0, 0x1,
    0x3F, 0x26, 0x66, 0x66, 0x2, 0x43, 0x0, 0x1, 0x3F, 0x26, 0x66, 0x66, 0x2, 0x43, 0x0, 0x1,
    0x40, 0x89, 0x99, 0x9A, 0x2, 0x42, 0x0, 0x1, 0x3F, 0x26, 0x66, 0x66, 0x2, 0x43, 0x0, 0x1,
    0x3F, 0x26, 0x66, 0x66, 0x2, 0x43, 0x0, 0x1, 0x3F, 0x26, 0x66, 0x66, 0x2, 0x43, 0x0, 0x1,
    0x40, 0x89, 0x99, 0x9A, 0x2, 0x42, 0x0, 0x1, 0x40, 0x89, 0x99, 0x9A, 0x2, 0x42, 0x0, 0x1,
    0x40, 0x89, 0x99, 0x9A, 0x2, 0x42, 0x0, 0x1, 0x40, 0x89, 0x99, 0x9A, 0x2, 0x42, 0x0, 0x1,
    0x40, 0x89, 0x99, 0x9A, 0x2, 0x42, 0x0, 0x1, 0x40, 0x89, 0x99, 0x9A, 0x2, 0x42, 0x0, 0x1,
    0x3F, 0x4C, 0xCC, 0xCD, 0x0, 0xB7, 0x0, 0x2, 0x40, 0x89, 0x99, 0x9A, 0x2, 0x42, 0x0, 0x1,
    0x0,  0x0,  0x0,  0x0,  0x0, 0x0,  0x0, 0x0};
ActorData D_80800CB8_chboggyboy = {402, 320, 0x759, 1, D_80800C30_chboggyboy, func_808000B8_chboggyboy, func_8080086C_chboggyboy,
    func_80101870, 0x9C4, 0, 1.0f, 0x8C, 0, {{16388, 288}}, func_808007F4_chboggyboy,
    func_80108ED0, 0x24, 0, func_8080000C_chboggyboy, func_80107C2C, {{-32752, 20500}},
    func_80800570_chboggyboy, 0, 0};
subaddiedialog_UnkStruct2 D_80800D00_chboggyboy = {0xB8, 0, 0x190, 59, 0, 0xE, 0, 0, 4};
f32 D_80800D10_chboggyboy[4] = {1.6e+02f, 1.4e+02f, 1.4e+02f, 7e+01f};
s32 D_80800D20_chboggyboy[4] = {0x1304A4, 0xA0140, 0, 0};

ActorData* chboggyboy_entrypoint_0()
{
    return &D_80800CB8_chboggyboy;
}
void func_8080000C_chboggyboy(Actor* arg0)
{
    BoggyBoyMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (!_chboggykids_entrypoint_0(arg0)) {
        actor_mark_delete(arg0);
        return;
    }
    BOGGY_BOY_DATA(arg0)->unkC = 300.0f;
    if (!flag_getValue(FLAG_0B8_FTT_WW_MOGGY)) {
        actor_disableCollision(arg0);
    } else {
        mem->unk14_14 = TRUE;
    }
    _subaddieDll_entrypoint_1(arg0);
    _subaddierouteDll_entrypoint_3(arg0, mem->unk8, arg0->position);
    mem->unk14 = 0;
    func_8080082C_chboggyboy(arg0);
}

// Per-frame behaviour: follows the spline path and reacts to the player.
func_808000B8_chboggyboy(Actor *actor)
{

    char *state;
    s32 timer_done;
    f32 target[3];
    f32 goal[3];
    char *expression;

    state = (char *) actor_getAdditionalMem(actor, 0);
    timer_done = timer_reachedZero_dupe((char *) actor + 0x58);

    expression = (char *) actor_getAdditionalMem(actor, 1);
    if (expression != 0) {
        expression = (char *) actor_getAdditionalMem(actor, 1);
        _suexpression_entrypoint_10(expression, *(s32 *) ((char *) actor + 0), 0);
    }

    switch (((u32) *(u16 *) ((char *) actor + 0x72) >> 10)) {
        case 1:
            if (!_subaddiedialog_entrypoint_8(actor, (char *) actor + 4, ((u16 *)&D_80800D00_chboggyboy),
                                              ((u8 *)&D_80800C00_chboggyboy), 3) &&
                flag_getValue(((u16 *)&D_80800D00_chboggyboy)[0]) && timer_done) {
                func_80102924(actor,
                              *(f32 *) ((char *) actor + 0x48) + rand_fBounded(90.0f, 270.0f));

                func_80102424(actor, 3);
                *(s16 *) (state + 0x14) = 0;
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

            _subaddiedialog_entrypoint_8(actor, (char *) actor + 4, ((u16 *)&D_80800D00_chboggyboy),
                                         ((u8 *)&D_80800C00_chboggyboy), 3);
            break;

        case 2:
            func_80105230(actor, 0);

            if (!_subaddiedialog_entrypoint_8(actor, (char *) actor + 4, ((u16 *)&D_80800D00_chboggyboy),
                                              ((u8 *)&D_80800C00_chboggyboy), 3)) {
                _subaddierouteDll_entrypoint_6(actor, state + 8, *(s16 *) (state + 0x14), 7,
                                               0.7f, 8, 12);

                if (_subaddierouteDll_entrypoint_4(actor)) {
                    _subaddierouteDll_entrypoint_7_raw(
                        actor, state + 8, *(f32 *) ((char *) actor + 0x48),
                        *(f32 *) ((char *) actor + 0x54), 200.0f, 0x4000);

                    *(u16 *) (state + 0x14) = *(u16 *) (state + 0x0E);
                }

                func_80102BF8(actor, 0.2f, 30.0f, 180.0f);

                if (func_8010B990(actor, 0x1305) & 4) {
                    func_80102924(actor, *(f32 *) ((char *) actor + 0x48) + 180.0f);

                    func_80102424(actor, 3);
                    *(s16 *) (state + 0x14) = 0;
                } else if (timer_done) {
                    func_80102424(actor, 1);
                    *(f32 *) ((char *) actor + 0x58) = rand_fBounded(4.0f, 6.0f);
                }
            }
            break;

        case 5: {
            ml_vec3s_to_vec3f(target, state);

            if (func_801028C4(actor, target, 0.2f, 30.0f, 180.0f) < 40.0f) {
                func_80102424(actor, 6);
            }
        } break;

        case 6: {
            ml_vec3s_to_vec3f(goal, state);

            *(f32 *) ((char *) actor + 0x54) = func_80102D78(actor, goal);

            func_80102BF8(actor, 0.2f, 30.0f, 180.0f);

            func_8010B990(actor, 0x1005);

            if (func_800F0064((char *) actor + 4, 100.0f, goal)) {
                func_801058C4(actor, *(s16 *) (state + 6), *(f32 *) ((char *) actor + 0x24),
                              1);

                func_80105BAC(actor);
                func_80102424(actor, 7);
            }
        } break;

        case 14:
            _subaddiefx_entrypoint_0_raw(actor, -1, state + 0x18);

            if (func_80101DDC(actor)) {
                _subaddiefx_entrypoint_1(actor, state + 0x18);

                func_80102424(actor, 4);
            }
    }

    if (((BoyBits14 *) state)->b14) {
        if (func_801022E4(actor) == 0x243) {
            if (func_800D9154(state + 0x20, 3.0f)) {
                _subaddieaudioquick_entrypoint_2(actor, (char *) actor + 4,
                                                 ((u8 *)&D_80800C24_chboggyboy));
            }
        }
    } else if (((BoyBits16 *) state)->b15) {
        if (func_800D9154(state + 0x20, 2.5f)) {
            _subaddieaudioquick_entrypoint_2(actor, (char *) actor + 4, ((u8 *)&D_80800C18_chboggyboy));
        }
    }

    _sudeflect_entrypoint_0_raw((f32 *) ((char *) actor + 4), 100.0f, 50.0f, 10);
}

s32 func_80800570_chboggyboy(Actor* arg0, s32 msg, s32 arg2)
{
    s32 pad;

    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_808006C4_chboggyboy(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case 0x40:
            func_80800978_chboggyboy(arg0, *(s32*)&arg2);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            _subaddierouteDll_entrypoint_1(arg0);
            break;

        case 0x29:
            func_80800A64_chboggyboy(arg0);
            break;

        case 0x52:
            _gcdialogcamera_entrypoint_3(D_80800D10_chboggyboy, arg0->scale);
            break;

        case 0x2D:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800D20_chboggyboy);
            func_800C9C70(1.0f, 0x525, 1.05f, 0x55F0, arg0->position, 200.0f, 3000.0f);
            break;

        case 0x30:
            return 3 - func_800DA980(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED, 3);

        case 0x2A:
            func_80800AD0_chboggyboy(arg0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808006C4_chboggyboy(Actor* arg0, s32 arg1, s32 arg2)
{
    BoggyBoyMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0x108A:
            flag_setValueTrue(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED);
            event_sendToActorsOfType(0x13F, 0x23, 0);
            func_80102424(arg0, 5);
            _subaddieDll_entrypoint_4(arg0, 1);
            func_808009F4_chboggyboy(arg0);
            break;

        case 0x1098:
        case 0x1099:
            mem->unk14_13 = FALSE;
            break;

        default:
            switch (_subaddiedialog_entrypoint_9(arg0, arg1, D_80800C00_chboggyboy, 3)) {
                case 1:
                    actor_enableCollision(arg0);
                    mem->unk14_14 = TRUE;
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

void func_808007F4_chboggyboy(Actor* arg0)
{
    _subaddiefx_entrypoint_1(arg0, &((BoggyBoyMem*)actor_getAdditionalMem(arg0, 0))->unk18);
    func_80800AD0_chboggyboy(arg0);
}

void func_8080082C_chboggyboy(Actor* arg0)
{
    BoggyBoyMem* mem;
    f32 pos[3];

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk6 = _glsplinefind_entrypoint_0(0x3A1, pos);
    ml_vec3f_to_vec3s(mem->unk0, pos);
}

void func_8080086C_chboggyboy(Actor* arg0)
{
    BoggyBoyMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk14_15 && func_800D9154(&mem->unk20, 1.6f)) {
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800C18_chboggyboy);
    }
    if (arg0->unk70_10 == 0x10) {
        if (!mem->unk14_13) {
            actor_mark_delete(arg0);
        }
    } else {
        func_80105834(arg0);
        _sudeflect_entrypoint_0(arg0->position, 100.0f, 50.0f, 0xA);
        func_80105230(arg0, NULL);
        if (func_80105A5C(arg0)) {
            if (mem->unk14_13) {
                func_80102424(arg0, 0x10);
                arg0->unk64_16 = FALSE;
            } else {
                actor_mark_delete(arg0);
            }
        }
    }
}

void func_80800978_chboggyboy(Actor* arg0, s32 arg1)
{
    BoggyBoyMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _subaddiedialog_entrypoint_11(arg0->unk0, 0x108A, 0xE, arg0->position, 0x3B);
    func_80102424(arg0, 0xE);
    actor_disableCollision(arg0);
    mem->unk14_15 = TRUE;
    mem->unk14_14 = FALSE;
}

void func_808009F4_chboggyboy(Actor* arg0)
{
    _subaddiedialog_entrypoint_11(arg0->unk0, (func_800DA980(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED, 3) == 3) ? 0x1099 : 0x1098, 0xF, arg0->position, 0x3B);
    ((BoggyBoyMem*)actor_getAdditionalMem(arg0, 0))->unk14_13 = TRUE;
}

void func_80800A64_chboggyboy(Actor* arg0)
{
    if (!actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_7(arg0, 1, 0x3B);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 20.0f);
        _suexpression_entrypoint_17((s32)actor_getAdditionalMem(arg0, 1), 1000);
    }
}

void func_80800AD0_chboggyboy(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 1) != 0) {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
