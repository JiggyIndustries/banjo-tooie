#include "ch/jadesnake.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ u8 padC[0x4];
    /* 0x10 */ f32 unk10[3];
} JadesnakeData;

#define JADESNAKE_DATA(a) ((JadesnakeData *) (a)->actorData)

void func_80800150_chjadesnake(Actor* arg0);
void func_80800770_chjadesnake(Actor* arg0, GraphicsBuffers *arg1);
void func_80800000_chjadesnake(Actor* arg0);
s32 func_808007DC_chjadesnake(Actor* arg0, s32 arg1, s32 arg2);

s16 D_80800910_chjadesnake[8] = {19, SFX_4AA_UNKNOWN, 13, 243, 268, 22, 31000, 0};
s16 D_80800920_chjadesnake[6] = {19, SFX_3E9_UNKNOWN, 22, 21000, 0, 0};
s16 D_8080092C_chjadesnake[6] = {19, SFX_4A4_UNKNOWN, 22, 31000, 0, 0};
s16 D_80800938_chjadesnake[8] = {19, SFX_430_UNKNOWN, 10, 307, 22, 31000, 0, 0};
s16 D_80800948_chjadesnake[8] = {19, SFX_51F_SSSLUMBER_IDLE_LOOP, 22, 24000, 1, 500, 5000, 0};
s16 D_80800958_chjadesnake[6] = {19, SFX_51E_SSSLUMBER_IDLE, 22, 24000, 0, 0};
s16 D_80800964_chjadesnake[6] = {33, 13, 294, 320, 0, 0};
ActorAnimation D_80800970_chjadesnake[10] = {
    {0.0f, 0, 0},
    {9.0f, ASSET_193_ANIM_SSSLUMBER_SLEEP, 1},
    {1.4f, ASSET_194_ANIM_SSSLUMBER_WAKE, 2},
    {8.0f, ASSET_195_ANIM_SSSLUMBER_IDLE, 1},
    {5.36f, ASSET_196_ANIM_SSSLUMBER_SLEEP_ENTER, 2},
    {8.0f, ASSET_195_ANIM_SSSLUMBER_IDLE, 1},
    {8.0f, ASSET_195_ANIM_SSSLUMBER_IDLE, 1},
    {5.36f, ASSET_196_ANIM_SSSLUMBER_SLEEP_ENTER, 2},
    {5.36f, ASSET_196_ANIM_SSSLUMBER_SLEEP_ENTER, 2},
    {8.0f, ASSET_195_ANIM_SSSLUMBER_IDLE, 1},
};
f32 D_808009C0_chjadesnake[7] = {0.1f, 0.25f, 0.4f, 0.55f, 0.75f, 0.9f, -1.0f};
f32 D_808009DC_chjadesnake[2] = {0.64f, -1.0f};
f32 D_808009E4_chjadesnake[4] = {3.8e+02f, 0.0f, 2.7e+02f, 0.0f};
ActorData D_808009F4_chjadesnake = {MARKER_154_SSSLUMBER, PROP_10C_SSSLUMBER, ASSET_65F_MODEL_SSSLUMBER, 1, D_80800970_chjadesnake, func_80800150_chjadesnake, func_80105834,
    func_80800770_chjadesnake, 0, 0, 0.0f, 0, 0, {{8, 46}}, NULL, func_80108ED0,
    0, 0, func_80800000_chjadesnake, actor_new, {{-32768, 8192}}, func_808007DC_chjadesnake,
    NULL};

void func_80800000_chjadesnake(Actor* arg0)
{
    func_8010A85C(arg0, 2);
    if (_glcutDll_entrypoint_20() != 0)
    {
        func_80102424(arg0, 9);
        func_8010A85C(arg0, 1);
    }
}

void func_80800048_chjadesnake(Actor* arg0)
{
    collectable_spawnItem(JIGGY_A_MT_SSSLUMBER, TYPE_1_JIGGY, JADESNAKE_DATA(arg0)->unk10, 3U, arg0->unk0);
    _subaddieaudioquick_entrypoint_2(arg0, JADESNAKE_DATA(arg0)->unk10, D_80800938_chjadesnake);
}

int func_8080009C_chjadesnake(Actor *arg0)
{
    s32 currentPlayerIndex;
    s32 playerHorizontalUnk;
    s32 isGrounded;
    s32 justLanded;
    s32 currentHitbox;
    s32 unk;

    currentPlayerIndex = character_getActiveIndex();
    playerHorizontalUnk = func_800F651C(currentPlayerIndex);
    isGrounded = character_isStable(currentPlayerIndex);
    justLanded = func_800F72DC(currentPlayerIndex);
    currentHitbox = func_800F56AC(currentPlayerIndex) == 0x10;
    unk = func_800F6478(currentPlayerIndex);
    //This is if we're in the hitbox or above it something to that effect
    if (!currentHitbox) {
        return 0;
    }

    //Wake up the snake
    return unk && (justLanded || isGrounded && !playerHorizontalUnk);
}

void func_80800150_chjadesnake(Actor* arg0)
{
    f32 sp54[3];
    s32 sp50;
    s32 sp4C;
    s32 temp_v0;
    f32 sp44;
    f32 sp38[3];
    Actor* temp_v0_2;

    sp50 = collectable_isCollected(0xAU, TYPE_1_JIGGY);
    sp4C = collectable_isSpawned(0xAU, TYPE_1_JIGGY);
    func_8010D254(sp54);
    switch (arg0->unk70_10)
    {
    case 1:
        if ((arg0->unk7C_12) && (sp50 == 0) && (sp4C == 0))
        {
            collectable_spawnItem(0xAU, TYPE_1_JIGGY, JADESNAKE_DATA(arg0)->unk0, 3U, arg0->unk0);
        }
        temp_v0 = func_80101E4C(arg0, D_808009C0_chjadesnake);
        if (temp_v0 != 0)
        {
            func_800C4B7C(temp_v0 & 1 ? SFX_5C6_SLEEP_1 : SFX_5C7_SLEEP_2);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800964_chjadesnake);
        }
        if ((sp50 == 0) && (sp4C != 0) && (func_8080009C_chjadesnake(arg0) != 0))
        {
            _subaddieaudioquick_entrypoint_2(arg0, sp54, D_80800910_chjadesnake);
            func_80090734(2, arg0->position);
            func_8010A85C(arg0, 1);
            func_80102424(arg0, 2);
            if (flag_getAndSetValue(FLAG2_677_MT_SSSLUMBER_WAKES_CUTSCENE, 1) == 0)
            {
                arg0->unk64_20 = 1;
                _capod_entrypoint_13(arg0->unk0, NULL, 2U, 0x10U);
            }
            else
            {
                arg0->unk64_20 = 0;
            }
        }
        break;
    case 2:
        if (sp50 != 0)
        {
            func_8010A85C(arg0, 2);
            func_80102424(arg0, 1);
            func_80090708(0);
        }
        if (func_80101E14(arg0, 0.73f) != 0)
        {
            func_800D119C(JIGGY_A_MT_SSSLUMBER, TYPE_1_JIGGY);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_8080092C_chjadesnake);
        }
        if (func_80101DDC(arg0) != 0)
        {
            if (flag_getValue(FLAG_434_DIALOG_MT_SSSLUMBER) != 0)
            {
                func_80102424(arg0, 3);
                func_80090708(0);
            }
            else
            {
                flag_setValueTrue(FLAG_434_DIALOG_MT_SSSLUMBER);
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_F3C_DIALOG_SSSLUMBER_FIRST_MEET, 0xCU, arg0->position, ZOOMBOX_SPRITE_46_SSSLUMBER);
                func_80102424(arg0, 5);
            }
        }
        break;
    case 6:
        _capod_entrypoint_14();
        func_80090708(0);
        func_80102424(arg0, 3);
        break;
    case 3:
        sp44 = func_80101F24(arg0);
        func_8010D254(sp38);
        if ((func_800F56AC(character_getActiveIndex()) != 0x10) && (sp38[1] < 1160.0f))
        {
            func_80102424(arg0, 4);
            if (arg0->unk64_20)
            {
                _capod_entrypoint_13(arg0->unk0, NULL, 0U, 0x10U);
            }
        }
        if ((sp44 > 0.13f) && (sp44 < 0.64f))
        {
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1U, D_80800948_chjadesnake);
        }
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80800958_chjadesnake, D_808009DC_chjadesnake);
        break;
    case 4:
        if ((func_80101E14(arg0, 0.18f) != 0) && (sp4C == 0))
        {
            if (flag_getValue(FLAG_435_DIALOG_MT_SSSLUMBER_BACK_TO_SLEEP) != 0)
            {
                func_80800048_chjadesnake(arg0);
            }
            else
            {
                flag_setValueTrue(FLAG_435_DIALOG_MT_SSSLUMBER_BACK_TO_SLEEP);
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_F3D_DIALOG_SSSLUMBER_BACK_TO_SLEEP, 0xCU, arg0->position, ZOOMBOX_SPRITE_46_SSSLUMBER);
                func_80102424(arg0, 7);
            }
        }
        if (func_80101DDC(arg0) != 0)
        {
            if (flag_getValue(FLAG_435_DIALOG_MT_SSSLUMBER_BACK_TO_SLEEP) == 0)
            {
                func_80102424(arg0, 7);
            }
            else
            {
                func_8010A85C(arg0, 2);
                func_80102424(arg0, 1);
            }
        }
        if ((sp50 == 0) && (sp4C != 0) && (func_8080009C_chjadesnake(arg0) != 0))
        {
            _subaddieaudioquick_entrypoint_2(arg0, sp54, D_80800910_chjadesnake);
            func_80090734(2, arg0->position);
            func_8010A85C(arg0, 1);
            func_80102424(arg0, 2);
            func_80101EE4(arg0, 0.57f);
        }
        break;
    case 7:
        if (sp4C == 0)
        {
            func_80800048_chjadesnake(arg0);
        }
        break;
    case 8:
        if (func_80101DDC(arg0) != 0)
        {
            if (sp4C != 0)
            {
                func_8010A85C(arg0, 2);
                func_80102424(arg0, 1);
            }
            else
            {
                func_80800048_chjadesnake(arg0);
                func_80090708(0);
                func_80102424(arg0, 4);
            }
        }
        break;
    }
    if ((arg0->unk6C_0) && (collectable_getMarkerForJiggy(0xAU, TYPE_1_JIGGY) != 0))
    {
        temp_v0_2 = actorList_getFromMarker(collectable_getMarkerForJiggy(0xAU, TYPE_1_JIGGY));
        ml_vec3f_add(temp_v0_2->position, JADESNAKE_DATA(temp_v0_2)->unk10);
        arg0->unk6C_0--;
        if (arg0->unk6C_0 == 2)
        {
            _subaddieaudioquick_entrypoint_2(temp_v0_2, temp_v0_2->position, D_80800920_chjadesnake);
            return;
        }
        if (arg0->unk6C_0 == 0)
        {
            ml_vec3f_copy(temp_v0_2->position, JADESNAKE_DATA(arg0)->unk0);
            func_80102FE8(temp_v0_2, 1);
            func_80103014(temp_v0_2);
        }
    }
}

void func_80800728_chjadesnake(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 != ASSET_F3C_DIALOG_SSSLUMBER_FIRST_MEET)
    {
        if (arg1 == ASSET_F3D_DIALOG_SSSLUMBER_BACK_TO_SLEEP)
        {
            func_80102424(arg0, 8);
        }
    }
    else
    {
        func_80102424(arg0, 6);
    }
}

void func_80800770_chjadesnake(Actor* arg0, GraphicsBuffers *arg1)
{
    actor_draw(arg0, arg1);
    if (arg0->unk7C_12)
    {
        func_800DBEFC(func_80104130(), 4, JADESNAKE_DATA(arg0)->unk0);
        func_800DBEFC(func_80104130(), 5, JADESNAKE_DATA(arg0)->unk10);
    }
}

s32 func_808007DC_chjadesnake(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* temp_v0;
    // FAKE
    if (arg0);

    switch (arg1)
    {
    case EVENT_0D_COLLECTABLE_SPAWNED:
        if ((arg0->unk70_10) != 1)
        {
            temp_v0 = actorList_getFromMarker(event_getPointer());
            ml_getdiff_vec3f(JADESNAKE_DATA(temp_v0)->unk10, JADESNAKE_DATA(arg0)->unk0, JADESNAKE_DATA(arg0)->unk10);
            //Apply Scale
            ml_vec3f_apply_scale(JADESNAKE_DATA(temp_v0)->unk10, 0.14285715f);
            arg0->unk6C_0 = 7;
            func_80102FE8(temp_v0, 0);
        }
        break;
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        func_80800728_chjadesnake(arg0, ((s16*)(&arg2))[0], ((s16*)(&arg2))[1]);
        break;
    case EVENT_52_DIALOG_CAMERA_FRAMING:
        _gcdialogcamera_entrypoint_3(D_808009E4_chjadesnake, arg0->scale);
        break;
    default:
        return 0;
    }
    return 1;
}

ActorData* chjadesnake_entrypoint_0(void) 
{
    return &D_808009F4_chjadesnake;
}
