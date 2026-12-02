#include "ch/talontorpedoboulder.h"

typedef struct {
    /* 0x0 */ s16 index;
    /* 0x2 */ s16 value;
} TalonTorpedoBoulderEntry;

s32 func_808001CC_chtalontorpedoboulder(Actor* arg0);
s32 func_808001F8_chtalontorpedoboulder(Actor* arg0);

typedef struct {
    s16 id;
    s16 val;
} TalonEntry;

void func_80800194_chtalontorpedoboulder(Actor* arg0, GraphicsBuffers *arg1);
void func_8080000C_chtalontorpedoboulder(Actor* arg0);
s32 func_80800070_chtalontorpedoboulder(Actor* arg0, s32 msg, s32 arg2);

s16 D_80800240_chtalontorpedoboulder[58] = {
    1040, 22, -0x8000, 29, ASSET_9DD_SPRITE_SMOKE_1, 43, 2048, 2560, 34, 384, 512, 1152, 1536, 21, 0, 38, 25, 0, 7, 45,
    50, 100, 32, -8537, 29120, 10, -100, 25, -100, 100, 75, 100, 1050, 3856, 29, ASSET_92F_MODEL_TALON_TORPEDO_BOULDER_PIECE, 20, 22,
    -31354, 45, 400, 600, 27, -800, -600, 34, 179, 204, 179, 179, 30, 50, 50, 13, 75, 3866, 0, 0
};
ActorData D_808002B4_chtalontorpedoboulder = {MARKER_10B_TALON_TORPEDO_BOULDER, PROP_472_TALON_TORPEDO_BOULDER, ASSET_92A_MODEL_TALON_TORPEDO_BOULDER, 1, NULL, func_80102EC0, func_80105834, func_80800194_chtalontorpedoboulder,
    0, 0, 0.0f, 0, 0, {{16384, 2048}}, NULL, func_80108ED0, 0, 0, func_8080000C_chtalontorpedoboulder,
    actor_new, {{-32760, 3088}}, func_80800070_chtalontorpedoboulder, NULL};
s16 D_808002FC_chtalontorpedoboulder[12] = {27, 19, SFX_413_EXPLOSION_1, 10, 230, 22, 28000, 1, 1250, 2500, 0, 0};
TalonTorpedoBoulderEntry D_80800314_chtalontorpedoboulder[1] = {{0, 2}};
TalonEntry D_80800318_chtalontorpedoboulder[2] = {0x0, 0x0, 0x0, 0x0};

ActorData* chtalontorpedoboulder_entrypoint_0(void)
{
    return &D_808002B4_chtalontorpedoboulder;
}

void func_8080000C_chtalontorpedoboulder(Actor* arg0)
{
    s32 flag;

    flag = func_808001CC_chtalontorpedoboulder(arg0);
    if (flag && flag_getValue(flag)) {
        actor_mark_delete(arg0);
    } else {
        func_80102FDC(arg0, arg0->scale + arg0->scale);
    }
}

s32 func_80800070_chtalontorpedoboulder(Actor* arg0, s32 msg, s32 arg2)
{
    s32 flag;
    s32 value;
    Actor* actor;

    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            flag = func_808001CC_chtalontorpedoboulder(arg0);
            value = func_808001F8_chtalontorpedoboulder(arg0);
            _chexploder_entrypoint_3(arg0, arg0->position, 0xF);
            func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800240_chtalontorpedoboulder);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808002FC_chtalontorpedoboulder);
            if (flag) {
                flag_setValueTrue(flag);
            }
            if (value != -1) {
                _capod_entrypoint_13(arg0->unk0, NULL, value, 0x10);
            }
            break;

        case EVENT_90_EXPLODER_CREATED:
            actor = actorList_getFromMarker(event_getPointer());
            _chexploder_entrypoint_9(actor, 1, 2);
            _chexploder_entrypoint_9(actor, 2, 0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800194_chtalontorpedoboulder(Actor* arg0, GraphicsBuffers *arg1)
{
    modelRender_setAppendageVisibility(2, 1);
    actor_draw(arg0, arg1);
}

s32 func_808001CC_chtalontorpedoboulder(Actor* arg0)
{
    s32 index;

    index = arg0->unk74_7 - 0x32;
    if (index < 0 || index >= 5) {
        return 0;
    }
    return index + FLAG_3EF_GGM_WATERFALL_CAVERN_KAZOOIE_BOULDER_SMASHED;
}

s32 func_808001F8_chtalontorpedoboulder(Actor* arg0)
{
    s32 i;

    for (i = 0; i < 1; i++) {
        if (arg0->unk74_7 - 0x32 == D_80800314_chtalontorpedoboulder[i].index) {
            return D_80800314_chtalontorpedoboulder[i].value;
        }
    }
    return -1;
}
