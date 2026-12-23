#include "ch/tnt/box.h"
#include "core2/actorrespawn.h"

void func_808003F0_chtntbox(Actor* this, f32 pos[3]);
void func_808004F8_chtntbox(Actor* this);
void func_808007B0_chtntbox(Actor* this);
void func_80800824_chtntbox(f32 pos[3], f32 scale);

#define TNTBOX_DATA(a) ((TntBoxData*)(a)->actorData)

void func_80800044_chtntbox(Actor* this);
void func_80800358_chtntbox(Actor* this, GraphicsBuffers *arg1);
void func_80800018_chtntbox(Actor* this);
s32 func_808002FC_chtntbox(Actor* this, s32 msg, s32 arg2);
void func_80800624_chtntbox(Actor* this);

s16 D_808008D0_chtntbox[18] = {12, 80, 35, 512, 43, 256, 281, 21, 179, 204, 29, ASSET_9BB_SPRITE_PROP_UNKNOWN, 24, 0, 9, 3072, 3072, 0};
s16 D_808008F4_chtntbox[34] = {
    29, ASSET_9EA_SPRITE_DARK_ORANGE_SPARKLE, 14, 15, 20, 45, 600, 800, 27, -1200, -1000, 36, 35, 66, 42, 0, 2, 204, 307, 21, 0, 89,
    22, 4, 25, 1, 6, 39, -300, -300, 300, 300, 0, 0
};
s16 D_80800938_chtntbox[10] = {19, SFX_413_EXPLOSION_1, 13, 230, 256, 1, 1000, 6500, 0, 0};
ActorAnimation D_8080094C_chtntbox[5] = {{0.0f, 0, 0}, {1.2f, ASSET_1EC_ANIM_TNT_BOX_ATTACK, 68}, {1.2f, ASSET_1EC_ANIM_TNT_BOX_ATTACK, 2}, {0.0f, 0, 0}, {1.2f, ASSET_1EC_ANIM_TNT_BOX_ATTACK, 68}};
Unk80107388Entry D_80800974_chtntbox[5] = {{1, 0}, {0, 0}, {0, 0}, {3, 0}, {4, 0}};
ActorData D_80800988_chtntbox = {
    MARKER_009_TNT_BOX, PROP_119_TNT_BOX, ASSET_68F_MODEL_GGM_TNT_BOX, 1, D_8080094C_chtntbox, func_80800044_chtntbox, func_80105834,
    func_80800358_chtntbox, 0, 0, 0.0f, 0, 0, {{16384, 2104}}, NULL, func_80108ED0, 0, 0,
    func_80800018_chtntbox, actor_new, {{-32736, 9233}}, func_808002FC_chtntbox,
    D_80800974_chtntbox
};
ActorData D_808009D0_chtntbox = {MARKER_03E_TNT_BOX_PROJECTILE, PROP_200_TNT_BOX_PROJECTILE, ASSET_64B_MODEL_GGM_TNT_BOX_PROJECTILE, 1, NULL, func_80800624_chtntbox, func_80105834, actor_draw, 0,
    0, 0.8f, 0, 0, {{0, 4}}, NULL, func_80108ED0, 0, 0, NULL, actor_new, {{-32768,
    16}}, NULL, NULL};
s16 D_80800A18_chtntbox[18] = {29, ASSET_6A3_MODEL_CRATE_PIECE, 20, 45, 600, 800, 34, 102, 128, 51, 76, 30, 20, 20, 13, 60, 0, 0};
s16 D_80800A3C_chtntbox[30] = {
    29, ASSET_9DD_SPRITE_SMOKE_1, 43, 256, 358, 34, 384, 512, 1152, 1280, 21, 0, 153, 39, -100, -100, 100, 100, 25, 0,
    7, 45, 250, 350, 32, -16192, -16192, 282, 0, 0
};
s16 D_80800A78_chtntbox[4] = {19, SFX_4AC_SHOOT, 0, 0};
s16 D_80800A80_chtntbox[36] = {
    272, 21, 0, 51, 44, -30, 60, -30, 30, 100, 30, 27, -20, 30, 10, -10, 0, -10, 10, 0, 10, 34, 15,
    25, 35, 46, 43, 76, 128, 21, 102, 179, 22, 4, 0, 0
};
s32 D_80800AC8_chtntbox[6] = {0xFF, 0xFF, 0xE0, 0, 0, 0};

ActorData* chtntbox_entrypoint_0(void)
{
    return &D_80800988_chtntbox;
}
ActorData* chtntbox_entrypoint_1(void)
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
            actor_queueSpawnCall(this, 0);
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
    case EVENT_40_ACTOR_KILLED:
        func_8080015C_chtntbox(this, *(s32*)&arg2);
        break;
    case EVENT_3D_SPAWN_QUEUE_CALL:
        func_808004F8_chtntbox(this);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void func_80800358_chtntbox(Actor* this, GraphicsBuffers *arg1)
{
    actor_draw(this, arg1);
    if (this->unk7C_12)
    {
        func_80101970(this);
        modelRender_setDepthMode(3);
        modelRender_setAlpha(_subaddiefade_entrypoint_0(this));
        func_800DE448(this->position, func_801027F4(this), this->scale * 0.25f, NULL, asset_load(ASSET_6AC_MODEL_SHADOW_2));
    }
}

void func_808003F0_chtntbox(Actor* this, f32 pos[3])
{
    s32 i;
    f32 offset[3];
    Emitter *handle;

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

    box = spawn_child_actor(PROP_200_TNT_BOX_PROJECTILE, &this);
    func_8010D254(TNTBOX_DATA(box)->target);
    box->position[1] += 180.0f;
    reach = func_80103EAC(this);
    dist = ml_max_f(reach, ml_vec3f_horizontal_distance_zero_likely(box->position, TNTBOX_DATA(box)->target));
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
    Emitter *handle;

    handle = func_800BABB8(0, this->position, NULL, 1.4f, D_80800A80_chtntbox);
    func_800BA3FC(handle, (globalTimer_getTime() & 1) ? ASSET_9E3_SPRITE_ORANGE_SPARKLE : ASSET_9E2_SPRITE_GOLD_SPARKLE);
    func_800BA22C(handle, 1);
}

void func_80800824_chtntbox(f32 pos[3], f32 scale)
{
    s32 light;

    light = light_createNew();
    light_setPosition(light, pos);
    light_setColors(light, D_80800AC8_chtntbox);
    func_800C8E54(light, scale * 400.0f, scale * 800.0f);
    _chlightfader_entrypoint_1(light, 1.4f, 5);
}
