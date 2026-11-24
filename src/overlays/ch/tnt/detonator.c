#include "ch/tnt/detonator.h"

void func_8080021C_chtntdetonator(Actor* this);
void func_808002D8_chtntdetonator(Actor* this);
void func_80800380_chtntdetonator(Actor* this);
void func_808003C0_chtntdetonator(Actor* this);
void func_80800588_chtntdetonator(Actor* this);

#define TNTDETONATOR_DATA(a) ((TntDetonatorData*)(a)->actorData)

void func_80800054_chtntdetonator(Actor* this);
void func_80800148_chtntdetonator(Actor* this, GraphicsBuffers* gfx);
void func_8080000C_chtntdetonator(Actor* this);
s32 func_80800400_chtntdetonator(Actor* this, s32 msg, s32 arg2);

u32 D_80800690_chtntdetonator[6] = {0x0, 0x0, 0x3F800000, 0x9B0044, 0x3F800000, 0x9B0002};
ActorData D_808006A8_chtntdetonator = {344, 329, 0x6A1, 1, D_80800690_chtntdetonator, func_80800054_chtntdetonator, func_80105834,
    func_80800148_chtntdetonator, 0x320, 0, 0.0f, 0, 0, {{0, 6}}, NULL, NULL, 0,
    0, func_8080000C_chtntdetonator, func_80107C2C, {{-32744, 9218}}, func_80800400_chtntdetonator,
    0, 0};
s32 D_808006F0_chtntdetonator[5] = {0x130413, 0xA00E6, 0x180001, 0x4E209C4, 0};
s32 D_80800704_chtntdetonator[20] = {0x1D06A3, 0x2CFC18, 0x190FC18, 0x3E8028A, 0x3E8000A, 0xFFEC0000, 0xFFEC0014, 0x4B0014,
    0x1BFCE0, 0xFC180004, 0x990007, 0x2002B, 0x1800200, 0x150026, 0xCC0027, 0xC800C8,
    0x1900190, 0x220099, 0xB30066, 0x800000};
s32 D_80800754_chtntdetonator[15] = {0x1D09E2, 0x161000, 0x40099, 0x70004, 0x150000, 0xCC002B, 0x1800200, 0x22004C, 0x590026,
    0x33002C, 0xFF060190, 0xFF0600FA, 0x25800FA, 0x1BF830, 0xFB500000};
s16 D_80800790_chtntdetonator[4] = {10, 12, 6, 14};
u32 D_80800798_chtntdetonator[6] = {0x1304E2, 0x166D60, 0, 0, 0, 0};

ActorData* chtntdetonator_entrypoint_0()
{
    return &D_808006A8_chtntdetonator;
}
void func_8080000C_chtntdetonator(Actor* this)
{
    func_80102FDC(this, this->scale * 0.5f);
    _subaddiefade_entrypoint_14(this);
    func_8010A63C(this);
}

void func_80800054_chtntdetonator(Actor* this)
{
    Actor* target;

    func_80800588_chtntdetonator(this);
    switch (this->unk70_10)
    {
    case 1:
        func_8080021C_chtntdetonator(this);
        break;
    case 2:
        this->unk50 += time_getDelta() * 40.0f;
        if (14.0f <= this->unk50)
        {
            this->unk50 = 0.0f;
        }
        if (func_80101DDC(this))
        {
            func_808002D8_chtntdetonator(this);
            target = (this->unk3C != NULL) ? func_80106790(this->unk3C) : NULL;
            if (target != NULL)
            {
                event_sendToActor(target, 5, 0);
            }
            actor_mark_delete(this);
        }
        break;
    }
}

void func_80800148_chtntdetonator(Actor* this, GraphicsBuffers* gfx)
{
    f32 scale[3];
    ImageStruct* image;

    func_80101870(this, gfx);
    if (this->unk7C_12)
    {
        func_800DBEFC((void*)func_80104130(), 4, TNTDETONATOR_DATA(this)->unk0);
        if (this->unk70_10 == 2)
        {
            image = asset_load(0x9C6);
            ml_vec3f_assign_value(scale, 0.4f, 0.4f, 0.4f);
            func_800E2588(1);
            func_800E24D8(1);
            func_800E2AA4(gfx, image, (s32)this->unk50, 0, TNTDETONATOR_DATA(this)->unk0, scale);
        }
    }
}

void func_8080021C_chtntdetonator(Actor* this)
{
    f32 playerPos[3];

    if (func_8010D278() == 0xF)
    {
        if (!ml_vec3f_is_zero(TNTDETONATOR_DATA(this)->unk0))
        {
            func_8010D254(playerPos);
            if (func_800EFC7C(TNTDETONATOR_DATA(this)->unk0, playerPos) < 4900.0f
                && playerPos[1] < TNTDETONATOR_DATA(this)->unk0[1] + 140.0f
                && TNTDETONATOR_DATA(this)->unk0[1] + -50.0f < playerPos[1])
            {
                func_800904F4(0x42, this->unk0);
            }
        }
    }
}

void func_808002D8_chtntdetonator(Actor* this)
{
    f32 pos[3];

    ml_vec3f_copy(pos, this->position);
    pos[1] += 270.0f;
    func_800BBCB8(pos, NULL, 1.5f, 1, _fxgenlist_entrypoint_2());
    func_808003C0_chtntdetonator(this);
    func_80800380_chtntdetonator(this);
    func_800C4AF0(this->position, D_808006F0_chtntdetonator);
    func_800E1610(0, 30.0f, 0.9f, this->position);
    func_80018820(0, 3.0f, 0.25f);
}

void func_80800380_chtntdetonator(Actor* this)
{
    func_800BBCB8(this->position, NULL, this->scale, 0xC, D_80800704_chtntdetonator);
}

void func_808003C0_chtntdetonator(Actor* this)
{
    func_800BBCB8(this->position, NULL, this->scale, 0xF, D_80800754_chtntdetonator);
}

s32 func_80800400_chtntdetonator(Actor* this, s32 msg, s32 arg2)
{
    Actor* target;
    s16 cameraId;
    Actor* found;
    Unk80132ED0* marker;
    s32 idx;

    switch (msg)
    {
    case 5:
        if (this->unk3C != NULL)
        {
            target = func_80106790(this->unk3C);
        }
        else
        {
            target = NULL;
        }
        cameraId = -1;
        switch (target->unk6C_9)
        {
        case 0x145:
            idx = target->unk74_7 - 0x32;
            cameraId = D_80800790_chtntdetonator[idx];
            break;
        case 0x14B:
            cameraId = 0;
            break;
        case 0x14A:
            cameraId = 0x41;
            break;
        }
        if (cameraId != -1)
        {
            marker = NULL;
            if (target->unk6C_9 == 0x145)
            {
                idx = target->unk74_7 - 0x32;
                if (idx == 2)
                {
                    found = _subaddiefind_entrypoint_2(0x2A3, 0);
                    if (found != NULL)
                    {
                        marker = found->unk0;
                    }
                }
            }
            _capod_entrypoint_13(this->unk0, marker, cameraId, 0x10);
        }
        func_80102424(this, 2);
        _subaddieDll_entrypoint_4(this, 1);
        break;
    case 6:
        func_80101010(ml_vec3f_is_zero(TNTDETONATOR_DATA(this)->unk0) ? this->position : TNTDETONATOR_DATA(this)->unk0);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void func_80800588_chtntdetonator(Actor* this)
{
    s32 active;

    active = this->unk70_10 == 2;
    if (active || (!active && this->unk5F))
    {
        _subaddieaudioloop_entrypoint_4(this, TNTDETONATOR_DATA(this)->unk0, active, D_80800798_chtntdetonator);
    }
}

s32 chtntdetonator_entrypoint_1(Actor* this, s32 flag)
{
    Actor* plunger;

    if (flag_getValue(flag))
    {
        if (_subaddiefind_entrypoint_7(this, 0x149, 800) != -1)
        {
            func_800FFA88(this->unk3C);
        }
        actor_mark_delete(this);
        return FALSE;
    }
    plunger = _subaddiefind_entrypoint_7(this, 0x149, 800) ? func_80106790(this->unk3C) : NULL;
    if (plunger != NULL)
    {
        plunger->unk3C = this->unk0;
    }
    return TRUE;
}
