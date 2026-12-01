#include "ch/dino/roargrill.h"

typedef struct {
    u8 pad0[0x10];
    f32 progress;  /* Actor 0x28: index of the next roar in D_80800250 */
} RoarGrillData;

#define ROARGRILL_DATA(a) ((RoarGrillData*)(a)->actorData)

void chdinoroargrill_update(Actor* arg0);
void func_80800000_chdinoroargrill(Actor* arg0);
s32 chdinoroargrill_eventHandler(Actor* arg0, s32 msg, s32 arg2);

/* roar messages to send in order (0x1D, 0x1E), 0-terminated */
u8 D_80800250_chdinoroargrill[8] = {EVENT_1D_T_REX_SHORT_ROAR, EVENT_1D_T_REX_SHORT_ROAR, EVENT_1E_T_REX_LONG_ROAR, EVENT_1D_T_REX_SHORT_ROAR, EVENT_1E_T_REX_LONG_ROAR, EVENT_1E_T_REX_LONG_ROAR, 0, 0};
ActorData D_80800258_chdinoroargrill = {MARKER_0AC_DOOR, PROP_4A2_TDL_ROAR_GRILL, ASSET_7C4_MODEL_GRILL_1, 1, NULL, chdinoroargrill_update, func_80105834, actor_draw,
    0, 0, 0.0f, FLAG3_A22_TDL_ROAR_GRILL_OPEN, 0, {{16384, 2048}}, NULL, NULL, 0, 0, func_80800000_chdinoroargrill,
    actor_new, {{-32768, 9234}}, chdinoroargrill_eventHandler, NULL};

void func_80800000_chdinoroargrill(Actor* arg0)
{
    ROARGRILL_DATA(arg0)->progress = 0.0f;
    func_8010A800(arg0, 0);
}

// func_80800028_chdinoroargrill
void chdinoroargrill_update(Actor* arg0)
{
    if (D_80800250_chdinoroargrill[(s32)ROARGRILL_DATA(arg0)->progress] == 0) {
        if (!func_80102F44(arg0)) {
            func_80101FDC(arg0, 3);
            arg0->unk58 = 1.9f;
            _capod_entrypoint_13(arg0->unk0, arg0->unk0, 0x4C, 0x810);
            if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, arg0->scale * 170.0f, 0, -1)) {
                _chdoormake_entrypoint_8(arg0, 0xE);
            }
        }
        _chdoor_update(arg0);
    } else if (func_8010C710(arg0) >= 0xC5C11) {
        ROARGRILL_DATA(arg0)->progress = 0.0f;
    }
}

// func_80800124_chdinoroargrill
s32 chdinoroargrill_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    s32 expected;

    switch (msg) {
        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg2 == 0x4C) {
                flag_setValueTrue(FLAG3_A22_TDL_ROAR_GRILL_OPEN);
                actor_mark_delete(arg0);
            }
            return 3;

        case EVENT_1D_T_REX_SHORT_ROAR:
        case EVENT_1E_T_REX_LONG_ROAR:
            expected = D_80800250_chdinoroargrill[(s32)ROARGRILL_DATA(arg0)->progress];
            if (expected != 0) {
                if (msg == expected) {
                    ROARGRILL_DATA(arg0)->progress += 1.0f;
                    if (D_80800250_chdinoroargrill[(s32)ROARGRILL_DATA(arg0)->progress] == 0) {
                        coMusicPlayer_playMusic(0x10, -1);
                        return TRUE;
                    }
                } else {
                    ROARGRILL_DATA(arg0)->progress = 0.0f;
                }
            }
            return TRUE;

        case EVENT_95_ACTOR_SPAWNED:
            arg0->unk79_2 = FALSE;
            return TRUE;
    }
    return FALSE;
}

ActorData* chdinoroargrill_entrypoint_0(void)
{
    return &D_80800258_chdinoroargrill;
}
