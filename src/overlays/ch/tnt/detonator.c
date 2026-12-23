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

ActorAnimation D_80800690_chtntdetonator[3] = {{0.0f, 0, 0}, {1.0f, ASSET_9B_ANIM_TNT_PLUNGER_PRESS, 68}, {1.0f, ASSET_9B_ANIM_TNT_PLUNGER_PRESS, 2}};
ActorData D_808006A8_chtntdetonator = {MARKER_158_GENERIC, PROP_149_TNT_DETONATOR, ASSET_6A1_MODEL_DETONATOR_TNT, 1, D_80800690_chtntdetonator, func_80800054_chtntdetonator, func_80105834,
    func_80800148_chtntdetonator, 0x320, 0, 0.0f, 0, 0, {{0, 6}}, NULL, NULL, 0,
    0, func_8080000C_chtntdetonator, actor_new, {{-32744, 9218}}, func_80800400_chtntdetonator,
    NULL};
s16 D_808006F0_chtntdetonator[10] = {19, SFX_413_EXPLOSION_1, 10, 230, 24, 1, 1250, 2500, 0, 0};
s16 D_80800704_chtntdetonator[40] = {
    29, ASSET_6A3_MODEL_CRATE_PIECE, 44, -1000, 400, -1000, 1000, 650, 1000, 10, -20, 0, -20, 20, 75, 20, 27, -800, -1000,
    4, 153, 7, 2, 43, 384, 512, 21, 38, 204, 39, 200, 200, 400, 400, 34, 153, 179, 102, 128, 0
};
s16 D_80800754_chtntdetonator[30] = {
    29, ASSET_9E2_SPRITE_GOLD_SPARKLE, 22, 4096, 4, 153, 7, 4, 21, 0, 204, 43, 384, 512, 34, 76, 89, 38, 51, 44, -250, 400,
    -250, 250, 600, 250, 27, -2000, -1200, 0
};
s16 D_80800790_chtntdetonator[4] = {10, 12, 6, 14};
s16 D_80800798_chtntdetonator[12] = {19, SFX_4E2_UNKNOWN, 22, 28000, 0, 0, 0, 0, 0, 0, 0, 0};

ActorData* chtntdetonator_entrypoint_0(void)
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
            target = (this->unk3C != NULL) ? actorList_getFromMarker(this->unk3C) : NULL;
            if (target != NULL)
            {
                event_sendToActor(target, EVENT_05_EXPLODE, 0);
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

    actor_draw(this, gfx);
    if (this->unk7C_12)
    {
        func_800DBEFC(func_80104130(), 4, TNTDETONATOR_DATA(this)->unk0);
        if (this->unk70_10 == 2)
        {
            image = asset_load(ASSET_9C6_SPRITE_FUSE_SPARK);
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
            if (ml_vec3f_horizontal_distance_squared_zero_likely(TNTDETONATOR_DATA(this)->unk0, playerPos) < 4900.0f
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
    sfx_playCommandList(this->position, D_808006F0_chtntdetonator);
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
    case EVENT_05_EXPLODE:
        if (this->unk3C != NULL)
        {
            target = actorList_getFromMarker(this->unk3C);
        }
        else
        {
            target = NULL;
        }
        cameraId = -1;
        switch (target->unk6C_9)
        {
        case PROP_145_TNT_BLOCKAGE:
            idx = target->unk74_7 - 0x32;
            cameraId = D_80800790_chtntdetonator[idx];
            break;
        case PROP_14B_TNT_MINE_CELL_DOOR:
            cameraId = 0;
            break;
        case PROP_14A_TNT_HUT:
            cameraId = 0x41;
            break;
        }
        if (cameraId != -1)
        {
            marker = NULL;
            if (target->unk6C_9 == PROP_145_TNT_BLOCKAGE)
            {
                idx = target->unk74_7 - 0x32;
                if (idx == 2)
                {
                    found = _subaddiefind_entrypoint_2(PROP_2A3_SAUCER_OF_PERIL_CRATE, 0);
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
    case EVENT_06_GET_POSITION:
        event_setVec3(ml_vec3f_is_zero(TNTDETONATOR_DATA(this)->unk0) ? this->position : TNTDETONATOR_DATA(this)->unk0);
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
        if (_subaddiefind_entrypoint_7(this, PROP_149_TNT_DETONATOR, 800) != -1)
        {
            actorMarker_mark_delete(this->unk3C);
        }
        actor_mark_delete(this);
        return FALSE;
    }
    plunger = _subaddiefind_entrypoint_7(this, PROP_149_TNT_DETONATOR, 800) ? actorList_getFromMarker(this->unk3C) : NULL;
    if (plunger != NULL)
    {
        plunger->unk3C = this->unk0;
    }
    return TRUE;
}
