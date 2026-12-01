#include "ch/cheatopage.h"

void func_80800194_chcheatopage(Actor* arg0, Unk80132ED0* arg1);
s32 func_808002F0_chcheatopage(Actor* arg0);

void func_80800070_chcheatopage(Actor* arg0);
void func_808002A0_chcheatopage(Actor* arg0, GraphicsBuffers *arg1);
void func_8080000C_chcheatopage(Actor* arg0);
s32 func_80800124_chcheatopage(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800330_chcheatopage = {MARKER_187_CHEATO_PAGE, PROP_136_CHEATO_PAGE_REAL, ASSET_7F3_MODEL_CHEATO_PAGE, 1, NULL, func_80800070_chcheatopage, func_80105834, func_808002A0_chcheatopage,
    0, 0, 0.8f, 0, 0, {{16384, 4}}, NULL, func_80108ED0, 0, 0, func_8080000C_chcheatopage,
    actor_new, {{-31728, 8208}}, func_80800124_chcheatopage, NULL};
u8 D_80800378_chcheatopage[1] = {0x18};

ActorData* chcheatopage_entrypoint_0(void)
{
    return &D_80800330_chcheatopage;
}

void func_8080000C_chcheatopage(Actor* arg0)
{
    func_80103110(arg0, 0);
    actor_setCollision(arg0, !flag_getValue(FLAG2_666_ANTI_TAMPER_CHEATO_PAGE));
    if (arg0->unk64_20) {
        func_800FC660(0x77);
        arg0->unk64_20 = FALSE;
    }
}

void func_80800070_chcheatopage(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 1:
            arg0->rotation[1] += 186.0f * time_getDelta();
            func_80103110(arg0, 0);
            break;

        case 2:
            if (timer_reachedZero(&arg0->unk58)) {
                func_800F82D4(character_getActiveIndex(), 0);
                actor_mark_delete(arg0);
                _glcutDll_entrypoint_6(MAP_AD_SM_GRUNTILDAS_LAIR_ENTRANCE, 1);
            }
            break;
    }
}

s32 func_80800124_chcheatopage(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_3E_ACTOR_TOUCHED:
            func_80800194_chcheatopage(arg0, (Unk80132ED0*)arg2);
            return TRUE;

        case EVENT_13_SET_ITEM_FLAG:
            *(s32*)&arg0->unk50 = *(s32*)&arg2;
            break;

        case EVENT_14_PLAY_APPEAR_JINGLE:
            arg0->unk64_20 = TRUE;
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800194_chcheatopage(Actor* arg0, Unk80132ED0* arg1)
{
    if (func_8010A6B0(arg0, arg1->unk18_5)) {
        _fxsparkle_entrypoint_1(arg0->position, 0x14);
        inventory_incrementValue(ITEM_4A_CHEATO_PAGE);
        collectable_collectItem(*(s32*)&arg0->unk50, TYPE_4_CHEATO);
        func_800FC660(0x72);
        if (collectable_getCollectedTotal(TYPE_4_CHEATO) == 5) {
            _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_114A_DIALOG_CHEATO_FIVE_PAGES_COLLECTED, 4, NULL, 0);
        }
        if (!func_808002F0_chcheatopage(arg0) && !flag_getAndSetValue(FLAG_067_DIALOG_CHEATO_PAGE, 1)) {
            func_800F82D4(character_getActiveIndex(), 2);
            actor_disableCollision(arg0);
            func_80101FDC(arg0, 2);
            arg0->unk58 = 0.75f;
            func_80103110(arg0, 1);
            arg0->unk64_16 = FALSE;
            arg0->unk74_20 = FALSE;
        } else {
            actor_mark_delete(arg0);
        }
    }
}

void func_808002A0_chcheatopage(Actor* arg0, GraphicsBuffers *arg1)
{
    actor_draw(arg0, arg1);
    if (arg0->unk7C_12 && arg0->unk70_10 == 1) {
        func_80103110(arg0, 1);
    }
}

s32 func_808002F0_chcheatopage(Actor* arg0)
{
    s32 i;

    for (i = 0; i < 1; i++) {
        if (D_80800378_chcheatopage[i] == *(s32*)&arg0->unk50) {
            return TRUE;
        }
    }
    return FALSE;
}
