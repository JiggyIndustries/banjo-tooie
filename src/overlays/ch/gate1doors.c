#include "ch/gate1doors.h"

void func_80800128_chgate1doors(Actor* arg0);
void func_808000A4_chgate1doors(Actor* arg0);
s32 func_80800000_chgate1doors(Actor* arg0, s32 msg, s32 arg2);
void func_80800334_chgate1doors(Actor* arg0);
void func_808002B0_chgate1doors(Actor* arg0);

s16 D_80800480_chgate1doors[10] = {19, SFX_413_EXPLOSION_1, 10, 230, 22, 28000, 1, 1250, 5000, 0};
s16 D_80800494_chgate1doors[10] = {19, SFX_3F1_RUBBING, 10, 256, 22, 28000, 1, 1250, 5000, 0};
s16 D_808004A8_chgate1doors[8] = {19, SFX_4AD_MOVE_LOOP, 22, 25000, 1, 250, 5000, 0};
ActorData D_808004B8_chgate1doors = {MARKER_056_MT_JADE_SNAKE_GROVE_GATE_1, PROP_128_MT_JADE_SNAKE_GROVE_GATE_1, ASSET_654_MODEL_MT_JADE_SNAKE_GROVE_GATE_1, 1, NULL, func_80800128_chgate1doors, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 3076}}, NULL, func_80108ED0, 0, 0, func_808000A4_chgate1doors,
    actor_new, {{-32768, 11264}}, func_80800000_chgate1doors, NULL};
ActorData D_80800500_chgate1doors = {MARKER_057_MT_JADE_SNAKE_GROVE_GATE_2, PROP_129_MT_JADE_SNAKE_GROVE_GATE_2, ASSET_655_MODEL_MT_JADE_SNAKE_GROVE_GATE_2, 1, NULL, func_80800334_chgate1doors, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 3076}}, NULL, func_80108ED0, 0, 0, func_808002B0_chgate1doors,
    actor_new, {{-32768, 11264}}, func_80800000_chgate1doors, NULL};

s32 func_80800000_chgate1doors(Actor* arg0, s32 msg, s32 arg2)
{
    Actor* other;

    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            other = actorList_getFromMarker(arg0->unk3C);
            if ((s32)arg0->unk70_10 < 3) {
                func_80103110(arg0, 1);
            }
            if ((s32)other->unk70_10 < 3) {
                func_80103110(other, 1);
            }
            actor_disableCollision(arg0);
            actor_disableCollision(other);
            flag_setValueTrue(FLAG_0B1_MT_JADE_SNAKE_GROVE_GATES_OPEN);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808000A4_chgate1doors(Actor* arg0)
{
    Actor* other;

    if (flag_getValue(FLAG_0B1_MT_JADE_SNAKE_GROVE_GATES_OPEN)) {
        arg0->rotation[1] = 90.0f;
        actor_disableCollision(arg0);
        func_80101FDC(arg0, 3);
        return;
    }
    other = _subaddiefind_entrypoint_0(arg0->position, PROP_129_MT_JADE_SNAKE_GROVE_GATE_2, -1, 0);
    if (other != NULL) {
        other->unk3C = arg0->unk0;
        arg0->unk3C = other->unk0;
    }
}

void func_80800128_chgate1doors(Actor* arg0)
{
    f32 vec[3];

    switch (arg0->unk70_10) {
        case 1:
            if (flag_getValue(FLAG_0B1_MT_JADE_SNAKE_GROVE_GATES_OPEN)) {
                ml_vec3f_getVecFromYaw(vec, arg0->rotation[1] - 180.0f, 400.0f);
                ml_vec3f_add(vec, arg0->position);
                func_80109748(vec, 8, -0x28, 0x64, 2.15f, 0xB4, 0x3C, 0x50);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800480_chgate1doors);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800494_chgate1doors);
                func_80101FDC(arg0, 2);
                _subaddieDll_entrypoint_4(arg0, 1);
                arg0->unk74_30 = 0;
                arg0->unk58 = 0.0f;
            }
            break;

        case 2:
            arg0->unk54 = 90.0f;
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808004A8_chgate1doors);
            if (func_80102CF4(arg0, 2.0f)) {
                func_80101FDC(arg0, 3);
                func_80103110(arg0, 0);
                _subaddieaudioloop_entrypoint_2(arg0);
            } else {
                func_80102B2C(arg0, 1.0f);
            }
            break;

        case 3:
            break;
    }
}

void func_808002B0_chgate1doors(Actor* arg0)
{
    Actor* other;

    if (flag_getValue(FLAG_0B1_MT_JADE_SNAKE_GROVE_GATES_OPEN)) {
        arg0->rotation[1] = -90.0f;
        actor_disableCollision(arg0);
        func_80101FDC(arg0, 3);
        return;
    }
    other = _subaddiefind_entrypoint_0(arg0->position, PROP_128_MT_JADE_SNAKE_GROVE_GATE_1, -1, 0);
    if (other != NULL) {
        other->unk3C = arg0->unk0;
        arg0->unk3C = other->unk0;
    }
}

void func_80800334_chgate1doors(Actor* arg0)
{
    f32 vec[3];

    switch (arg0->unk70_10) {
        case 1:
            if (flag_getValue(FLAG_0B1_MT_JADE_SNAKE_GROVE_GATES_OPEN)) {
                ml_vec3f_getVecFromYaw(vec, arg0->rotation[1], 400.0f);
                ml_vec3f_add(vec, arg0->position);
                func_80109748(vec, 8, -0x28, 0x64, 2.15f, 0xB4, 0x3C, 0x50);
                func_80101FDC(arg0, 2);
                func_80103110(arg0, 1);
            }
            break;

        case 2:
            arg0->unk54 = -90.0f;
            if (func_80102CF4(arg0, 2.0f)) {
                func_80101FDC(arg0, 3);
                func_80103110(arg0, 0);
            } else {
                func_80102B2C(arg0, 1.0f);
            }
            break;

        case 3:
            break;
    }
}

ActorData* chgate1doors_entrypoint_0(void)
{
    return &D_808004B8_chgate1doors;
}
ActorData* chgate1doors_entrypoint_1(void)
{
    return &D_80800500_chgate1doors;
}
