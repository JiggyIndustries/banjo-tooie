#include "ch/fantasy/safeswitch.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10[3];
} FantasySafeswitchData;

#define FANTASYSAFESWITCH_DATA(a) ((FantasySafeswitchData *) (a)->actorData)

void chfantasysafeswitch_update(Actor* arg0);
void func_80800000_chfantasysafeswitch(Actor* arg0);
s32 chfantasysafeswitch_eventHandler(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_80800260_chfantasysafeswitch[5] = {{0.0f, 0, 0}, {1.0f, ASSET_D4_ANIM_SWITCH_DOWN, 68}, {1.0f, ASSET_D4_ANIM_SWITCH_DOWN, 2}, {1.0f, ASSET_D4_ANIM_SWITCH_DOWN, 132}, {1.0f, ASSET_D4_ANIM_SWITCH_DOWN, 132}};
ActorData D_80800288_chfantasysafeswitch = {MARKER_121_CCL_SUPERSTASH_SWITCH, PROP_418_CCL_SUPERSTASH_SWITCH, ASSET_8DB_MODEL_CCL_SUPERSTASH_SWITCH, 1, D_80800260_chfantasysafeswitch, chfantasysafeswitch_update,
    func_80105834, actor_drawWithPreDrawEvent, 0, 0, 0.0f, 0, 0, {{0, 2056}}, NULL, func_80108ED0,
    0, 0, func_80800000_chfantasysafeswitch, actor_new, {{-32768, 9216}}, chfantasysafeswitch_eventHandler,
    NULL};

void func_80800000_chfantasysafeswitch(Actor* arg0)
{
    arg0->unk64_20 = FALSE;
    func_80103110(arg0, 0);
}

// func_8080002C_chfantasysafeswitch
void chfantasysafeswitch_update(Actor* arg0)
{
    if (arg0->unk70_10 == 2) {
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 3);
        }
    }
}

// func_80800070_chfantasysafeswitch
s32 chfantasysafeswitch_eventHandler(Actor* arg0, s32 msg, s32 arg2)
{
    Actor* other;
    f32 from[3];
    f32 to[3];

    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            if (arg0->unk70_10 == 1) {
                other = _subaddiefind_entrypoint_2(PROP_2B2_EGGSPLODE, 0);
                if (other) {
                    ml_vec3f_copy(from, other->position);
                    ml_vec3f_assign_value(to, arg0->position[0], arg0->position[1] + 40.0f, arg0->position[2]);
                    if (func_800C6A7C(from, to, FANTASYSAFESWITCH_DATA(arg0)->unk10, 0)) {
                        return FALSE;
                    }
                }
                func_80102424(arg0, 2);
                func_80103110(arg0, 1);
                arg0->unk64_20 = TRUE;
            }
            return TRUE;

        case EVENT_39_CLOCKWORK_EXPLODED:
            if (arg0->unk64_20) {
                if (map_getCurrent() == MAP_13A_CCL_CENTRAL_CAVERN) {
                    event_sendToActorsOfType(PROP_417_SUPERSTASH, EVENT_49_MAP_LOADED, arg0->unk74_7 + 0x1F);
                } else {
                    _glcutDll_entrypoint_6(MAP_13A_CCL_CENTRAL_CAVERN, arg0->unk74_7 + 0x1F);
                }
                arg0->unk64_20 = FALSE;
                func_80102424(arg0, 3);
                return TRUE;
            }
            return FALSE;

        case EVENT_95_ACTOR_SPAWNED:
            if (flag_getValue(arg0->unk74_7 - 0x32 + FLAG_389_CCL_SUPERSTASH_SWITCH_1_PRESSED)) {
                func_80102424(arg0, 3);
                return TRUE;
            }
            func_80102424(arg0, 1);
            return TRUE;

        case EVENT_1F_ACTOR_PRE_DRAW:
            actor_predrawMethod(arg0);
            modelRender_setAppendageVisibility(1, arg0->unk74_7 - 0x31);
            return TRUE;
    }
    return FALSE;
}

ActorData* chfantasysafeswitch_entrypoint_0(void)
{
    return &D_80800288_chfantasysafeswitch;
}
