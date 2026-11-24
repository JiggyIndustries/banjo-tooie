#include "ch/tnt/box.h"

void func_808003F0_chtntbox(Actor* this, f32 pos[3]);
void func_808004F8_chtntbox(Actor* this);
void func_808007B0_chtntbox(Actor* this);
void func_80800824_chtntbox(f32 pos[3], f32 scale);

#define TNTBOX_DATA(a) ((TntBoxData*)(a)->actorData)

void func_80800044_chtntbox(Actor* this);
void func_80800358_chtntbox(Actor* this, void* arg1);
void func_80800018_chtntbox(Actor* this);
s32 func_808002FC_chtntbox(Actor* this, s32 msg, s32 arg2);
void func_80800624_chtntbox(Actor* this);

s32 D_808008D0_chtntbox[9] = {0xC0050, 0x230200, 0x2B0100, 0x1190015, 0xB300CC, 0x1D09BB, 0x180000, 0x90C00, 0xC000000};
s32 D_808008F4_chtntbox[17] = {0x1D09EA, 0xE000F, 0x14002D, 0x2580320, 0x1BFB50, 0xFC180024, 0x230042, 0x2A0000,
    0x200CC, 0x1330015, 89, 0x160004, 0x190001, 0x60027, 0xFED4FED4, 0x12C012C, 0};
s32 D_80800938_chtntbox[5] = {0x130413, 0xD00E6, 0x1000001, 0x3E81964, 0};
u32 D_8080094C_chtntbox[10] = {0x0,       0x0, 0x3F99999A, 0x1EC0044,  0x3F99999A,
                               0x1EC0002, 0x0, 0x0,        0x3F99999A, 0x1EC0044};
u32 D_80800974_chtntbox[5] = {0x10000, 0x0, 0x0, 0x30000, 0x40000};
int D_80800988_chtntbox[18] = {0x90119,
                               0x68F0001,
                               (u32) &D_8080094C_chtntbox,
                               (u32) func_80800044_chtntbox,
                               (u32) func_80105834,
                               (u32) func_80800358_chtntbox,
                               0x0,
                               0x0,
                               0x0,
                               0x40000838,
                               0x0,
                               (u32) func_80108ED0,
                               0x0,
                               (u32) func_80800018_chtntbox,
                               (u32) func_80107C2C,
                               -0x7FDFDBEF,
                               (u32) func_808002FC_chtntbox,
                               (u32) &D_80800974_chtntbox};
ActorData D_808009D0_chtntbox = {62, 512, 0x64B, 1, NULL, func_80800624_chtntbox, func_80105834, func_80101870, 0,
    0, 0.8f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, NULL, func_80107C2C, {{-32768,
    16}}, NULL, 0, 0};
s32 D_80800A18_chtntbox[9] = {0x1D06A3, 0x14002D, 0x2580320, 0x220066, 0x800033, 0x4C001E, 0x140014, 0xD003C, 0};
s32 D_80800A3C_chtntbox[15] = {0x1D09DD, 0x2B0100, 0x1660022, 0x1800200, 0x4800500, 0x150000, 0x990027, 0xFF9CFF9C,
    0x640064, 0x190000, 0x7002D, 0xFA015E, 0x20C0C0, 0xC0C0011A, 0};
s32 D_80800A78_chtntbox[2] = {0x1304AC, 0};
s32 D_80800A80_chtntbox[18] = {0x1100015, 51, 0x2CFFE2, 0x3CFFE2, 0x1E0064, 0x1E001B, 0xFFEC001E, 0xAFFF6, 65526,
    0xA0000, 0xA0022, 0xF0019, 0x23002E, 0x2B004C, 0x800015, 0x6600B3, 0x160004,
    0};
u32 D_80800AC8_chtntbox[6] = {0xFF, 0xFF, 0xE0, 0, 0, 0};

ActorData* chtntbox_entrypoint_0()
{
    return &D_80800988_chtntbox;
}
ActorData* chtntbox_entrypoint_1()
{
    return &D_808009D0_chtntbox;
}
void func_80800018_chtntbox(Actor* this)
{
    this->unk7C = this->unk74_7 * 10 + 800;
    this->unk94_16 = TRUE;
}

void func_80800044_chtntbox(Actor* this)
{
    s32 triggered;

    switch (this->unk70_10)
    {
    case 1:
        if (this->unk58 > 0.0f)
        {
            this->unk58 -= time_getDelta();
        }
        else
        {
            if (this->unk64_29)
            {
                triggered = _subaddiejoy_entrypoint_6(this, 1) == 1;
            }
            else
            {
                triggered = func_8010C9B0(this->position, this->unk74_7 * 10);
            }
            if (triggered)
            {
                func_80102424(this, 2);
            }
        }
        break;
    case 2:
        if (func_80101E14(this, 0.3f))
        {
            func_80108B04(this, 0);
        }
        if (func_80101DDC(this))
        {
            func_80102424(this, 1);
            this->unk58 = 0.8f;
        }
        break;
    }
}

void func_8080015C_chtntbox(Actor* this, s32 arg1)
{
    f32 pos[3];

    ml_vec3f_copy(pos, this->position);
    pos[1] += 80.0f;
    func_800BBCB8(pos, NULL, this->scale * 1.2f, 4, D_808008D0_chtntbox);
    func_800BBCB8(pos, pos, this->scale * 1.2f, 0x10, D_808008F4_chtntbox);
    func_800BBCB8(pos, pos, this->scale, 0xA, D_80800A18_chtntbox);
    func_808003F0_chtntbox(this, pos);
    func_80800824_chtntbox(pos, 1.2f);
    _subaddieaudioquick_entrypoint_2(this, pos, D_80800938_chtntbox);
    func_800E1610(0, 20.0f, 0.9f, pos);
    func_80018820(0, 2.0f, 0.25f);
    if (func_8010CEF8(this, this->scale * 300.0f))
    {
        func_800F7A7C(character_getActiveIndex(), -1, 2, 5, this->position);
    }
    if (!func_80107070(this, 3))
    {
        actor_mark_delete(this);
    }
}

s32 func_808002FC_chtntbox(Actor* this, s32 msg, s32 arg2)
{
    switch (msg)
    {
    case 0x40:
        func_8080015C_chtntbox(this, *(s32*)&arg2);
        break;
    case 0x3D:
        func_808004F8_chtntbox(this);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void func_80800358_chtntbox(Actor* this, void* arg1)
{
    func_80101870(this, arg1);
    if (this->unk7C_12)
    {
        func_80101970(this);
        func_800DF830(3);
        func_800DF410(_subaddiefade_entrypoint_0(this));
        func_800DE448(this->position, func_801027F4(this), this->scale * 0.25f, NULL, (s32)asset_load(0x6AC));
    }
}

void func_808003F0_chtntbox(Actor* this, f32 pos[3])
{
    s32 i;
    f32 offset[3];
    s32 handle;

    handle = func_800B53A4(8);
    for (i = 0; i < 8; i++)
    {
        ml_vec3f_getVecFromYaw(offset, i * 45.0f, rand_fBounded(60.0f, 80.0f));
        ml_vec3f_add(offset, pos);
        func_800BABB8(handle, offset, pos, 0.6f, D_80800A3C_chtntbox);
    }
}

void func_808004F8_chtntbox(Actor* this)
{
    Actor* box;
    f32 dist;
    f32 dy;
    s32 pad[2];
    f32 reach;
    s32 color[4];

    box = func_801084B0(0x200, &this);
    func_8010D254(TNTBOX_DATA(box)->target);
    box->position[1] += 180.0f;
    reach = func_80103EAC(this);
    dist = ml_max_f(reach, func_800EFB8C(box->position, TNTBOX_DATA(box)->target));
    dy = box->position[1] - TNTBOX_DATA(box)->target[1];
    if (dy <= -dist)
    {
        dy = dist - 10.0f;
    }
    box->rotation[1] = func_80102D78(box, TNTBOX_DATA(box)->target);
    func_800EEC30(TNTBOX_DATA(box)->velocity, 45.0f, box->rotation[1], sqrtf((dist * dist * 3800.0f) / (dist + dy)));
    _subaddiefade_entrypoint_9(this, color);
    _subaddiefade_entrypoint_11(box, color);
    _subaddieaudioquick_entrypoint_2(this, box->position, D_80800A78_chtntbox);
}

void func_80800624_chtntbox(Actor* this)
{
    f32 dt;
    f32 pos[3];

    dt = time_getDelta();
    this->rotation[0] += 750.0f * dt;
    this->rotation[2] += 40.0f * dt;
    func_808007B0_chtntbox(this);
    if (func_8010B990(this, 0x400007) & 0x20)
    {
        ml_vec3f_copy(pos, this->position);
        pos[1] += 80.0f;
        func_800BBCB8(pos, NULL, this->scale, 4, D_808008D0_chtntbox);
        func_800BBCB8(pos, pos, this->scale, 0x10, D_808008F4_chtntbox);
        func_80800824_chtntbox(pos, 1.0f);
        _subaddieaudioquick_entrypoint_2(this, pos, D_80800938_chtntbox);
        func_800E1610(0, 20.0f, 0.9f, this->position);
        func_80018820(0, 2.0f, 0.25f);
        if (func_8010CEF8(this, 0xA0))
        {
            func_80090494(5, this->position);
        }
        actor_mark_delete(this);
    }
    else if (!func_800BFA1C(this->position))
    {
        actor_mark_delete(this);
    }
    else
    {
        TNTBOX_DATA(this)->velocity[1] += -3800.0f * dt;
    }
}

void func_808007B0_chtntbox(Actor* this)
{
    s32 handle;

    handle = func_800BABB8(0, this->position, NULL, 1.4f, D_80800A80_chtntbox);
    func_800BA3FC(handle, (func_8001211C() & 1) ? 0x9E3 : 0x9E2);
    func_800BA22C(handle, 1);
}

void func_80800824_chtntbox(f32 pos[3], f32 scale)
{
    s32 light;

    light = func_800C8A98();
    func_800C8CB8(light, pos);
    func_800C8E84(light, D_80800AC8_chtntbox);
    func_800C8E54(light, scale * 400.0f, scale * 800.0f);
    _chlightfader_entrypoint_1(light, 1.4f, 5);
}
