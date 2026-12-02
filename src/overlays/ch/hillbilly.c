#include "ch/hillbilly.h"
#include "ch/newfreezy.h"

typedef struct {
    /* 0x00 */ s16 position[3];
    /* 0x06 */ s16 unk6[3];
} HillbillyCoaster;

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} HillbillyData;

#define HILLBILLY_DATA(a) ((HillbillyData*)(a)->actorData)

s32 func_808002F0_chhillbilly(Actor* arg0);
void func_80800348_chhillbilly(Actor* arg0);
s32 func_808003C8_chhillbilly(Actor* arg0);
s32 func_8080042C_chhillbilly(Actor* arg0);
void func_8080046C_chhillbilly(Actor* arg0);
void func_808004D0_chhillbilly(Actor* arg0);
s32 func_808006B4_chhillbilly(Actor* arg0, s32 arg1, s32 arg2);
void func_80800894_chhillbilly(Actor* arg0, s32 state);
void func_80800944_chhillbilly(Actor* arg0);
void func_808009D8_chhillbilly(Actor* arg0, s32 model, s32 arg2);

extern void _sucoaster_entrypoint_1(Actor *);
extern CallbackTable *_sucoasterhit_entrypoint_0(void);

void func_80800064_chhillbilly(Actor* arg0);
void func_80800298_chhillbilly(Actor* arg0, GraphicsBuffers* arg1);
void func_8080000C_chhillbilly(Actor* arg0);
s32 func_80800540_chhillbilly(Actor *actor, s32 msg, s32 msg_data);

Unk80107388Entry D_80800B40_chhillbilly[5] = {{22, 1}, {14, 1}, {13, 1}, {16, 1}, {22, 1}};
FreezyConfig D_80800B54_chhillbilly[7] = {
    {42, 1.25f, 0, 43},
    {30, 1.3f, 2, 28},
    {16, 1.3f, 2, 14},
    {28, 1.3f, 1, 14},
    {20, 1.2f, 2, 24},
    {6, 1.2f, 2, 10},
    {1, 1.5f, 1, 18},
};
ActorAnimation D_80800BA8_chhillbilly[23] = {
    {0.0f, 0, 0},
    {0.6f, ASSET_21D_ANIM_HILLBILLY_IDLE, 1},
    {0.6f, ASSET_21D_ANIM_HILLBILLY_IDLE, 1},
    {1.5f, ASSET_21A_ANIM_HILLBILLY_WALK, 1},
    {1.0f, ASSET_21A_ANIM_HILLBILLY_WALK, 1},
    {1.5f, ASSET_21A_ANIM_HILLBILLY_WALK, 1},
    {1.5f, ASSET_21A_ANIM_HILLBILLY_WALK, 1},
    {0.0f, 0, 0},
    {1.5f, ASSET_21A_ANIM_HILLBILLY_WALK, 1},
    {1.2f, ASSET_3E1_ANIM_HILLBILLY_ATTACK, 2},
    {1.5f, ASSET_21A_ANIM_HILLBILLY_WALK, 1},
    {0.5f, ASSET_3E2_ANIM_HILLBILLY_OW, 2},
    {1.4f, ASSET_21B_ANIM_HILLBILLY_DIE, 2},
    {1.4f, ASSET_21B_ANIM_HILLBILLY_DIE, 132},
    {0.6f, ASSET_21D_ANIM_HILLBILLY_IDLE, 1},
    {1.5f, ASSET_21A_ANIM_HILLBILLY_WALK, 32},
    {0.0f, 0, 0},
    {1.1f, ASSET_21C_ANIM_HILLBILLY_HIDE_IDLE, 1},
    {1.5f, ASSET_21A_ANIM_HILLBILLY_WALK, 1},
    {0.9f, ASSET_218_ANIM_HILLBILLY_EMERGE, 2},
    {1.1f, ASSET_219_ANIM_HILLBILLY_HIDE, 2},
    {0.8f, ASSET_21A_ANIM_HILLBILLY_WALK, 1},
    {1.1f, ASSET_21C_ANIM_HILLBILLY_HIDE_IDLE, 1},
};
ActorData D_80800C60_chhillbilly = {
    MARKER_1A1_HILLBILLY, PROP_150_HILLBILLY, ASSET_78A_MODEL_HILLBILLY_UNKNOWN, 22, D_80800BA8_chhillbilly, func_80800064_chhillbilly, func_80105834,
    func_80800298_chhillbilly, 0xBB8, 0, 1.0f, 0, 0, {{17157, 865}}, _sucoaster_entrypoint_1,
    _sucoasterhit_entrypoint_0, 0, 0, func_8080000C_chhillbilly, actor_new, {{-31694, 21533}},
    func_80800540_chhillbilly, D_80800B40_chhillbilly
};
s16 D_80800CA8_chhillbilly[6] = {19, SFX_4CF_HILLBILLY_EMERGE, 13, 243, 268, 0};
s16 D_80800CB4_chhillbilly[30] = {
    29, ASSET_78A_MODEL_HILLBILLY_UNKNOWN, 39, 100, 200, 200, 400, 27, -800, -700, 21, 0, 102, 43, 768, 1024, 44, -150, 300,
    -150, 150, 400, 150, 7, 3, 4, 128, 22, 386, 0
};
s16 D_80800CF0_chhillbilly[32] = {
    29, ASSET_6A4_MODEL_UNKNOWN, 22, 4482, 27, -600, -600, 39, -600, -600, 600, 600, 45, 150, 200, 34, 12, 25, 0, 0,
    43, 153, 204, 21, 0, 179, 11, 50, 60, -10, -20, 0
};

ActorData* chhillbilly_entrypoint_0(void)
{
    return &D_80800C60_chhillbilly;
}

void func_8080000C_chhillbilly(Actor* arg0)
{
    HillbillyCoaster* coaster;

    if (_sucoaster_entrypoint_0(arg0, 0xC)) {
        coaster = _sucoaster_entrypoint_3(arg0);
        ml_vec3f_to_vec3s(coaster->unk6, arg0->position);
        ml_vec3f_to_vec3s(coaster->position, arg0->position);
    }
}

void func_80800064_chhillbilly(Actor* arg0)
{
    f32 position[3];
    f32 target[3];

    _sucoaster_update(arg0);
    if (arg0->unk7A_2) {
        return;
    }
    _subaddieskeleton_entrypoint_3(arg0->unk0, 4, position);
    ml_vec3f_to_vec3s(_sucoaster_entrypoint_3(arg0), position);
    switch (arg0->unk70_10) {
        case 2:
        case 3:
        case 8:
            if (func_8080042C_chhillbilly(arg0)) {
                _sucoaster_entrypoint_10(arg0, 0x14);
                HILLBILLY_DATA(arg0)->unkC = 0.0f;
            }
            break;

        case 0x13:
            func_80800944_chhillbilly(arg0);
            arg0->unk54 = func_8010CD28(arg0);
            func_80102BF8(arg0, 0.2f, 60.0f, 300.0f);
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800CA8_chhillbilly, 0.2f);
            if (func_80101DDC(arg0)) {
                _sucoaster_entrypoint_10(arg0, arg0->unk74_24 ? 0x12 : arg0->unk64_29 ? 2 : 8);
            }
            break;

        case 0x14:
            _sucoaster_entrypoint_19(arg0);
            if (func_80101DDC(arg0)) {
                func_808009D8_chhillbilly(arg0, ASSET_78A_MODEL_HILLBILLY_UNKNOWN, 0);
                _sucoaster_entrypoint_10(arg0, 0x16);
            }
            break;

        case 0x15:
            _sucoaster_entrypoint_19(arg0);
            if (!_sucoaster_entrypoint_13(arg0)) {
                if (func_808002F0_chhillbilly(arg0)) {
                    _sucoaster_entrypoint_10(arg0, 0x14);
                    HILLBILLY_DATA(arg0)->unkC = 0.0f;
                    break;
                }
                if (_subaddierouteDll_entrypoint_4(arg0)) {
                    ml_vec3s_to_vec3f(target, ((HillbillyCoaster*)_sucoaster_entrypoint_3(arg0))->unk6);
                    arg0->unk54 = func_80102D78(arg0, target);
                }
            }
            _sucoaster_entrypoint_7(arg0, 0x5802, 30.0f);
            break;

        case 0x16:
            if (func_808003C8_chhillbilly(arg0)) {
                func_808009D8_chhillbilly(arg0, ASSET_789_MODEL_HILLBILLY, 0);
                _sucoaster_entrypoint_10(arg0, 0x13);
            }
            break;
    }
}

void func_80800298_chhillbilly(Actor* arg0, GraphicsBuffers* arg1)
{
    modelRender_setAppendageVisibility(3, arg0->unk0->unk28_13 ? 0 : 1);
    _sucoaster_entrypoint_20(arg0, arg1);
}

s32 func_808002F0_chhillbilly(Actor* arg0)
{
    f32 position[3];

    ml_vec3s_to_vec3f(position, ((HillbillyCoaster*)_sucoaster_entrypoint_3(arg0))->unk6);
    return ml_vec3f_horizontal_distance_squared_zero_likely(arg0->position, position) < 10000.0f;
}

void func_80800348_chhillbilly(Actor* arg0)
{
    f32 position[3];

    if (arg0->unk70_10 == 0x16) {
        ml_vec3f_copy(position, arg0->position);
    } else {
        ml_vec3s_to_vec3f(position, _sucoaster_entrypoint_3(arg0));
    }
    func_800BBCB8(position, NULL, arg0->scale, 1, D_80800CB4_chhillbilly);
}

s32 func_808003C8_chhillbilly(Actor* arg0)
{
    if (arg0->unk64_29) {
        return _subaddiejoy_entrypoint_6(arg0, 0) == 1;
    }
    if (arg0->unk74_24) {
        return TRUE;
    }
    return _sucoaster_entrypoint_13(arg0) == 1;
}

s32 func_8080042C_chhillbilly(Actor* arg0)
{
    if (arg0->unk64_29) {
        return _subaddiejoy_entrypoint_6(arg0, 0) == 1;
    }
    return FALSE;
}

void func_8080046C_chhillbilly(Actor* arg0)
{
    switch (arg0->unk70_10) {
        case 0x15:
            _sucoaster_entrypoint_10(arg0, 3);
            break;

        case 0x16:
            func_808009D8_chhillbilly(arg0, ASSET_789_MODEL_HILLBILLY, 0);
            _sucoaster_entrypoint_10(arg0, 0x13);
            break;
    }
}

void func_808004D0_chhillbilly(Actor* arg0)
{
    s32 state;

    switch (arg0->unk70_10) {
        case 2:
        case 3:
        case 8:
            state = _subaddieDll_entrypoint_3(arg0) ? 0x15 : 0xE;
            _sucoaster_entrypoint_6(arg0, 200.0f);
            _sucoaster_entrypoint_10(arg0, state);
            break;
    }
}

// Message handler.
s32 func_80800540_chhillbilly(Actor *actor, s32 msg, s32 msg_data)
{
    s32 result;
    s32 unk_0;

    switch (msg) {
        case EVENT_01_EVIL_SPIRIT_POSSESS:
        case EVENT_02_EVIL_SPIRIT_RELEASE:
            result = _sucoaster_eventHandler(actor, msg, msg_data);
            if (!actor->unk78_2) {
                if (actor->unk64_29) {
                    func_8080046C_chhillbilly(actor);
                } else {
                    func_808004D0_chhillbilly(actor);
                }
                return 1;
            }
            break;
        case EVENT_42_COASTER_STATE_REQUEST:
            result = func_808006B4_chhillbilly(actor, ((s16 *) &msg_data)[0], ((u8 *) &msg_data)[2]);
            break;
        case EVENT_8F_RESPAWN_STATE:
            unk_0 = msg_data;
            if (unk_0 == 0 || unk_0 == 4) {
                func_808009D8_chhillbilly(actor, ASSET_78A_MODEL_HILLBILLY_UNKNOWN, 0);
                actor->unk0->unk28_13 = 0;
            }
            result = 1;
            break;
        case EVENT_95_ACTOR_SPAWNED:
            func_808009D8_chhillbilly(
                actor, (actor->unk70_10 == 0x16 || actor->unk70_10 == 0x10) ? ASSET_78A_MODEL_HILLBILLY_UNKNOWN : ASSET_789_MODEL_HILLBILLY, 1);
            result = _sucoaster_eventHandler(actor, msg, msg_data);
            break;
        case EVENT_38_GET_FREEZY_CONFIG:
            event_setPointer(D_80800B54_chhillbilly);
            return 7;
        default:
            result = _sucoaster_eventHandler(actor, msg, msg_data);
    }

    return result;
}

s32 func_808006B4_chhillbilly(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg2) {
        case 0:
            if (arg0->unk70_10 == 0x16) {
                return FALSE;
            }
            switch (arg1) {
                case 2:
                case 3:
                    func_80800894_chhillbilly(arg0, (arg0->unk0->unk14 == ASSET_78A_MODEL_HILLBILLY_UNKNOWN) ? 0x16 : 0x15);
                    return FALSE;

                case 4:
                    func_80800894_chhillbilly(arg0, 0x15);
                    return FALSE;

                case 5:
                case 8:
                case 9:
                case 0x12:
                    return TRUE;

                case 7:
                    _sucoaster_entrypoint_10(arg0, 8);
                    return FALSE;
            }
            break;

        case 2:
        case 7:
            func_80800894_chhillbilly(arg0, 0x15);
            return FALSE;

        case 3:
            arg0->unk6C_0 = time_secondsToFrames(2.0f);
            func_8010297C(arg0, arg0->unk54, 70.0f, 120.0f);
            if (arg0->unk70_10 == 8) {
                func_80800894_chhillbilly(arg0, 0x15);
            }
            return FALSE;

        case 4:
            if (arg0->unk0->unk14 == ASSET_789_MODEL_HILLBILLY) {
                return TRUE;
            }
            break;

        case 1:
        case 6:
            return TRUE;

        case 5:
            func_80800894_chhillbilly(arg0, 0xC);
            return FALSE;

        case 8:
            if (arg1 == 0x11) {
                func_808009D8_chhillbilly(arg0, ASSET_78A_MODEL_HILLBILLY_UNKNOWN, 0);
                func_801020DC(arg0, 0);
            }
            arg0->unk0->unk28_13 = FALSE;
            return TRUE;

        case 9:
            if (arg0->unk64_29) {
                _sucoaster_entrypoint_10(arg0, 2);
                return FALSE;
            }
            return TRUE;
    }
    return FALSE;
}

void func_80800894_chhillbilly(Actor* arg0, s32 state)
{
    switch (state) {
        case 0xC:
            func_80800348_chhillbilly(arg0);
            func_808009D8_chhillbilly(arg0, ASSET_789_MODEL_HILLBILLY, 0);
            actor_disableCollision(arg0);
            _sucoaster_entrypoint_10(arg0, 0xC);
            arg0->unk0->unk28_13 = TRUE;
            break;

        case 0x15:
            _sucoaster_entrypoint_10(arg0, 0x15);
            _sucoaster_entrypoint_6(arg0, 200.0f);
            break;

        case 0x16:
            _sucoaster_entrypoint_10(arg0, 0x16);
            break;
    }
}

void func_80800944_chhillbilly(Actor* arg0)
{
    f32 end[3];
    f32 start[3];

    if (arg0->unk7C_12 && !globalTimer_getTimeMasked(1)) {
        ml_vec3s_to_vec3f(start, _sucoaster_entrypoint_3(arg0));
        ml_vec3f_copy(end, start);
        end[1] -= 20.0f;
        func_800BBCB8(start, end, 1.0f, 3, D_80800CF0_chhillbilly);
    }
}

void func_808009D8_chhillbilly(Actor* arg0, s32 model, s32 arg2)
{
    if (arg2) {
        func_801032B0(arg0, model, arg0->unk0->unk16);
    } else {
        func_80103140(arg0, model, arg0->unk0->unk16);
    }
    switch (model) {
        case ASSET_789_MODEL_HILLBILLY:
            func_8010A3E8(arg0, 0.75f);
            break;

        case ASSET_78A_MODEL_HILLBILLY_UNKNOWN:
            func_8010A3E8(arg0, 1.0f);
            break;
    }
}
