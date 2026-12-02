#include "ch/spiralgrill.h"

void func_8080000C_chspiralgrill(Actor* arg0);
s32 func_8080003C_chspiralgrill(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800180_chspiralgrill = {MARKER_00B_SPIRAL_GRILL, PROP_4FA_SPIRAL_GRILL, ASSET_952_MODEL_SM_PINK_SNS_EGG_GRATE, 1, NULL, func_80102EC0, func_80102EC0, actor_draw, 0, 0, 0.0f,
    FLAG_033_SM_PINK_SNS_EGG_GRATE_BROKEN, 0, {{0, 3072}}, NULL, func_80108ED0, 0, 0, func_8080000C_chspiralgrill,
    actor_new, {{-32768, 3072}}, func_8080003C_chspiralgrill, NULL};
s16 D_808001C8_chspiralgrill[12] = {19, SFX_4C8_BREAK, 22, 24000, 1, 200, 6000, 10, 332, 0, 0, 0};

ActorData* chspiralgrill_entrypoint_0(void)
{
    return &D_80800180_chspiralgrill;
}

void func_8080000C_chspiralgrill(Actor* arg0) {
    func_8010A800(arg0, 0);
    func_80109EEC(arg0, 0x40);
}

s32 func_8080003C_chspiralgrill(Actor* arg0, s32 msg, s32 arg2) {
    f32 position[3];
    s32 podArg;
    Actor* found;
    Actor* exploder;

    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            podArg = 0x10;
            ml_vec3f_copy(position, arg0->position);
            ml_translateAngleDist(position, arg0->rotation[1], 300.0f);
            position[1] += 120.0f;
            _chexploder_entrypoint_3(arg0, position, 0xC);
            found = _subaddiefind_entrypoint_2(PROP_51A_BK_CART, 0);
            if (found != NULL) {
                podArg = 0x11;
            }
            _capod_entrypoint_13((found != NULL) ? found->unk0 : arg0->unk0, arg0->unk0, 0x1A, podArg);
            flag_setValueTrue(FLAG_033_SM_PINK_SNS_EGG_GRATE_BROKEN);
            break;

        case EVENT_90_EXPLODER_CREATED:
            exploder = actorList_getFromMarker(event_getPointer());
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808001C8_chspiralgrill);
            _chexploder_entrypoint_6(exploder, 600.0f, 800.0f);
            _chexploder_entrypoint_14(exploder, 3);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}
