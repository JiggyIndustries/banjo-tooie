#include "ch/weldarboss/fusebox.h"

void func_80800140_chweldarbossfusebox(Actor* this);
void func_8080032C_chweldarbossfusebox(Actor* this);
void func_80800384_chweldarbossfusebox(Actor* this);
void func_808005F8_chweldarbossfusebox(Actor* this);

void func_80800024_chweldarbossfusebox(Actor* this);
s32 func_80800098_chweldarbossfusebox(Actor* this, s32 msg, s32 arg2);
void func_808001BC_chweldarbossfusebox(Actor* this);
s32 func_80800268_chweldarbossfusebox(Actor* this, s32 msg, s32 arg2);
void func_8080049C_chweldarbossfusebox(Actor* this);
void func_808003F8_chweldarbossfusebox(Actor* this);
s32 func_808005C0_chweldarbossfusebox(Actor* this, s32 msg, s32 arg2);

s16 D_80800660_chweldarbossfusebox[8] = {19, 1043, 10, 230, 22, 28000, 2, 0};
ActorData D_80800670_chweldarbossfusebox = {344, 837, 0x86C, 1, NULL, func_80102EC0, func_80105834, func_80101870, 0, 0, 0.0f,
    0, 0, {{0, 1028}}, NULL, NULL, 0, 0, func_80800024_chweldarbossfusebox, func_80107C2C,
    {{-32760, 11282}}, func_80800098_chweldarbossfusebox, 0, 0};
ActorData D_808006B8_chweldarbossfusebox = {344, 942, 0x871, 1, NULL, func_80102EC0, func_80105834, func_80101870, 0, 0, 0.0f,
    0, 0, {{0, 1028}}, NULL, NULL, 0, 0, func_808001BC_chweldarbossfusebox, func_80107C2C,
    {{-32760, 11282}}, func_80800268_chweldarbossfusebox, 0, 0};
ActorData D_80800700_chweldarbossfusebox = {344, 1130, 0, 1, NULL, func_80102EC0, func_8080049C_chweldarbossfusebox, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_808003F8_chweldarbossfusebox,
    func_80107C2C, {{-32768, 3586}}, func_808005C0_chweldarbossfusebox, 0, 0};
s32 D_80800748_chweldarbossfusebox[18] = {0x8100016, 0x200001D, 0x9DD002D, 0xFA012C, 0x1B003C, 0x50000A, 0xFF060000, 250,
    0xA000A, 0x60020022, 0x1800200, 0x4000580, 0x150000, 0x99002A, 0x190026, 0x1990200,
    0x280600, 0};
f32 D_80800790_chweldarbossfusebox[2] = {3e+02f, 6e+02f};
u32 D_80800798_chweldarbossfusebox[2][3] = {{0xC0, 0xC0, 0xFF}, {0x80, 0x80, 0xA0}};
s16 D_808007B0_chweldarbossfusebox[6] = {19, 1326, 22, 28000, 2, 0};
s32 D_808007BC_chweldarbossfusebox[13] = {0x1D09CD, 0x1BFF6A, 0xFF9C000E, 0x500064, 0x230066, 0x2B0080, 0x990015, 128, 0x161200, 0, 0, 0, 0};

ActorData* chweldarbossfusebox_entrypoint_0()
{
    return &D_80800670_chweldarbossfusebox;
}
ActorData* chweldarbossfusebox_entrypoint_1()
{
    return &D_808006B8_chweldarbossfusebox;
}
ActorData* chweldarbossfusebox_entrypoint_2()
{
    return &D_80800700_chweldarbossfusebox;
}
void func_80800024_chweldarbossfusebox(Actor* this)
{
    func_800BF744(2, flag_getValue(FLAG_18C_UNK));
    ml_vec3f_assign_value(this->position, -1800.0f, 1200.0f, -2200.0f);
    func_80103014(this);
    _subaddiefade_entrypoint_14(this);
    if (flag_getValue(FLAG_18C_UNK)) {
        actor_mark_delete(this);
    }
}

s32 func_80800098_chweldarbossfusebox(Actor* this, s32 msg, s32 arg2)
{
    f32 pos[3];

    switch (msg) {
        case 5:
            ml_vec3f_copy(pos, this->position);
            ml_translateAngleDist(pos, this->rotation[1], -400.0f);
            _chexploder_entrypoint_3(this, pos, 0xB);
            event_sendToActorsOfType(0x33D, 0xA, 0);
            break;

        case 0x90:
            func_80800140_chweldarbossfusebox(this);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800140_chweldarbossfusebox(Actor* this)
{
    Actor* exploder;

    exploder = func_80106790(func_80101080());
    _chexploder_entrypoint_6(exploder, 1800.0f, 2000.0f);
    _chexploder_entrypoint_7(exploder, -1400.0f, -1200.0f);
    _chexploder_entrypoint_15((s32)exploder, 2, 1.5f);
    _subaddieaudioquick_entrypoint_2(this, this->position, D_80800660_chweldarbossfusebox);
    func_800BF744(2, 1);
}

void func_808001BC_chweldarbossfusebox(Actor* this)
{
    MarkerRecord record;

    func_800BF744(4, flag_getValue(FLAG_18C_UNK));
    ml_vec3f_assign_value(this->position, 0.0f, 4900.0f, -2300.0f);
    func_80103014(this);
    _subaddiefade_entrypoint_14(this);
    if (flag_getValue(FLAG_18C_UNK)) {
        actor_mark_delete(this);
        return;
    }
    if (_subaddiemarker_entrypoint_1(this, 0x320, 0x35, &record, 1)) {
        ml_vec3f_copy((f32*)this->actorData, record.position);
    }
}

s32 func_80800268_chweldarbossfusebox(Actor* this, s32 msg, s32 arg2)
{
    switch (msg) {
        case 5:
            if (++this->unk6C_0 == 2) {
                _chexploder_entrypoint_3(this, this->position, 0xB);
                event_sendToActorsOfType(0x465, 7, 0);
                event_sendToActorsOfType(0x3B3, 0x4F, 0);
                func_80800384_chweldarbossfusebox(this);
            }
            break;

        case 0x90:
            func_8080032C_chweldarbossfusebox(this);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080032C_chweldarbossfusebox(Actor* this)
{
    _chexploder_entrypoint_15((s32)func_80106790(func_80101080()), 2, 1.5f);
    _subaddieaudioquick_entrypoint_2(this, this->position, D_80800660_chweldarbossfusebox);
    func_800BF744(4, 1);
}

void func_80800384_chweldarbossfusebox(Actor* this)
{
    f32 pos[3];

    ml_vec3f_copy(pos, (f32*)this->actorData);
    pos[1] += 400.0f;
    pos[2] -= 100.0f;
    func_800BABB8(0, (f32*)this->actorData, pos, 1.0f, D_80800748_chweldarbossfusebox);
}

void func_808003F8_chweldarbossfusebox(Actor* this)
{
    if (flag_getValue(FLAG_18C_UNK)) {
        actor_mark_delete(this);
        return;
    }
    this->unk58 = (this->unk74_7 == 0x32) ? 0.0f : 0.5f;
    func_80105A9C(this, (this->unk74_7 == 0x32) ? 750.0f : 700.0f);
}

void func_8080049C_chweldarbossfusebox(Actor* this)
{
    f32 pos[3];

    if (!timer_reachedZero_dupe(&this->unk58)) {
        return;
    }
    if (this->actorData[4] == 0) {
        f32 range[2] = D_80800790_chweldarbossfusebox;

        this->actorData[4] = func_800C8A98();
        func_800C8D4C(this->actorData[4], range);
    }
    ml_vec3f_copy(pos, this->position);
    pos[2] += 200.0f;
    func_800C8CB8(this->actorData[4], pos);
    func_800C8E84(this->actorData[4], D_80800798_chweldarbossfusebox[func_8001210C(1)]);
    func_80105834(this);
    func_808005F8_chweldarbossfusebox(this);
    _subaddieaudioloop_entrypoint_4(this, this->position, 1, D_808007B0_chweldarbossfusebox);
    if (func_80105A5C(this)) {
        func_800C8B84(this->actorData[4]);
        this->actorData[4] = 0;
        event_sendToActorsOfType(0x3AE, 5, 0);
        actor_mark_delete(this);
    }
}

s32 func_808005C0_chweldarbossfusebox(Actor* this, s32 msg, s32 arg2)
{
    if (msg == 0xA) {
        func_80103110(this, 1);
        return TRUE;
    }
    return FALSE;
}

void func_808005F8_chweldarbossfusebox(Actor* this)
{
    if (func_8001210C(3)) {
        func_800BBCB8(this->position, NULL, 1.0f, 2, D_808007BC_chweldarbossfusebox);
    }
}
