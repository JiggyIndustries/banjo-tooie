#include "ch/fantasy/onion.h"

typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u8 pad4[0x8];
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
} OnionData;

#define ONION_DATA(a) ((OnionData*)(a)->actorData)

void chfantasyonion_update(Actor* arg0);
void func_80800624_chfantasyonion(Actor* arg0, GraphicsBuffers* arg1);
void func_808006E0_chfantasyonion(Actor* arg0);
void func_808000BC_chfantasyonion(Actor* arg0);

ActorAnimation D_80800730_chfantasyonion[3] = {{0.0f, 0, 0}, {1.3f, ASSET_40A_ANIM_CCL_ONION_IDLE, 1}, {1.3f, ASSET_40A_ANIM_CCL_ONION_IDLE, 1}};
f32 D_80800748_chfantasyonion[3] = {0.0f, 0.0f, 0.0f};
ActorData D_80800754_chfantasyonion = {MARKER_158_GENERIC, PROP_47F_CCL_ONION, ASSET_89F_MODEL_CCL_ONION, 1, D_80800730_chfantasyonion, chfantasyonion_update, func_80105834,
    func_80800624_chfantasyonion, 0, 0, 0.0f, 0, 0, {{128, 2080}}, func_808006E0_chfantasyonion,
    func_80108ED0, 0, 0, func_808000BC_chfantasyonion, actor_new, {{-32736, 17410}},
    NULL, NULL};

f32 func_80800000_chfantasyonion(Actor* arg0)
{
    f32 top[3];
    f32 bottom[3];
    f32 normal[3];

    ml_vec3f_copy(bottom, arg0->position);
    ml_vec3f_copy(top, arg0->position);
    top[1] += 250.0f;
    bottom[1] -= 1400.0f;
    mapModel_intersectLine(top, bottom, normal, 0);
    if (ONION_DATA(arg0)->unk0 == 0) {
        ONION_DATA(arg0)->unk0 = func_800E8714(1);
        func_800E8870(ONION_DATA(arg0)->unk0, 300.0f);
    }
    func_800E8830(ONION_DATA(arg0)->unk0, bottom);
    return bottom[1];
}

void func_808000BC_chfantasyonion(Actor* arg0)
{
    f32 start[3];
    f32 end[3];

    if (func_8010568C(arg0, 0)) {
        func_80105634(arg0);
        arg0->unk74_4 = FALSE;
        if (arg0->rotation[1] > 99.0f) {
            arg0->unk64_20 = TRUE;
        } else {
            arg0->unk64_20 = FALSE;
        }
        ONION_DATA(arg0)->unkC = ml_map_f(ml_remainder_f(arg0->rotation[1], 100.0f), 0.0f, 99.0f, 0.0f, (s32)arg0->unk74_7 / 10);
        ONION_DATA(arg0)->unk1C = _glsplinefind_entrypoint_3(arg0->position);
        func_800C7A68(func_800D7520(ONION_DATA(arg0)->unk1C), 0.0f, start);
        func_800C7A68(func_800D7520(ONION_DATA(arg0)->unk1C), 1.0f, end);
        if (ml_vec3f_is_within_range(start, end, 200.0f)) {
            arg0->unk64_19 = TRUE;
            func_800D8648(ONION_DATA(arg0)->unk1C, end);
        } else {
            arg0->unk64_19 = FALSE;
        }
        func_80101FDC(arg0, 2);
    }
    ONION_DATA(arg0)->unk10 = func_80800000_chfantasyonion(arg0);
    func_80101EE4(arg0, rand_f());
}

// func_80800254_chfantasyonion
void chfantasyonion_update(Actor* arg0)
{
    s32 handle;
    f32 playerPos[3];
    f32 yaw;
    f32 t;
    f32 prevPos[3];
    s32 forward;
    f32 bob;
    f32 playerRot[3];

    handle = _marker_getCharacterOnTop(arg0->unk0);
    if (handle != -1) {
        if (ONION_DATA(arg0)->unk14 == -1.0f && ONION_DATA(arg0)->unk18 == 0.0f) {
            arg0->unk79_4 = viMgr_getRetracesPerFrame();
            viMgr_setRetracesPerFrame(4);
            ONION_DATA(arg0)->unk18 = 3.0f;
        }
        if (func_800F5C94(handle) != 0xC) {
            func_800F79DC(handle, 4, arg0->unk0);
            handle = -1;
        }
        if (handle != -1) {
            character_getCoords(character_getActiveIndex(), playerPos);
            ml_vec3f_subtract(playerPos, arg0->position);
            yaw = arg0->rotation[1];
        }
    } else if (ONION_DATA(arg0)->unk14 != -1.0f) {
        viMgr_setRetracesPerFrame(arg0->unk79_4);
    }

    switch (arg0->unk70_10) {
        case 1:
            break;

        case 2:
            forward = arg0->unk64_20;
            ml_vec3f_copy(prevPos, arg0->position);
            if (timer_reachedZero_dupe(&ONION_DATA(arg0)->unkC)) {
                if (!arg0->unk64_19) {
                    arg0->unk64_20 = !arg0->unk64_20;
                }
                ONION_DATA(arg0)->unkC = (s32)arg0->unk74_7 / 10;
            }
            if (arg0->unk64_20) {
                t = ml_map_f(ONION_DATA(arg0)->unkC, 0.0f, (s32)arg0->unk74_7 / 10, 0.0f, 1.0f);
            } else {
                t = ml_map_f(ONION_DATA(arg0)->unkC, 0.0f, (s32)arg0->unk74_7 / 10, 1.0f, 0.0f);
            }
            func_800C7A68(func_800D7520(ONION_DATA(arg0)->unk1C), t, arg0->position);
            if (forward) {
                arg0->unk54 = func_800F1DF4(prevPos, arg0->position);
            } else {
                arg0->unk54 = func_800F1DF4(arg0->position, prevPos);
            }
            func_80102BAC(arg0, 0.05f, 0.01f, 4.0f);
            break;
    }

    if (!timer_reachedZero_dupe(&ONION_DATA(arg0)->unk18)) {
        bob = ml_map_f(ONION_DATA(arg0)->unk18, 3.0f, 0.0f, 1.0f, 0.0f);
        arg0->position[1] += ml_sin_deg(bob * 2160.0f) * (20.0f * bob);
    }

    if (handle != -1) {
        yaw -= arg0->rotation[1];
        character_getRotation(character_getActiveIndex(), playerRot);
        playerRot[1] -= yaw;
        character_setRotation(character_getActiveIndex(), playerRot);
        ml_vec3f_yaw_rotate_copy(playerPos, playerPos, -yaw);
        ml_vec3f_add(playerPos, arg0->position);
        func_800F8418(character_getActiveIndex(), playerPos);
    }
    ONION_DATA(arg0)->unk14 = handle;
    ONION_DATA(arg0)->unk10 = func_80800000_chfantasyonion(arg0);
}

void func_80800624_chfantasyonion(Actor* arg0, GraphicsBuffers* arg1)
{
    f32 position[3];
    f32 y;
    ModelBin *model;
    f32 scale;

    if (func_800E88E4(ONION_DATA(arg0)->unk0)) {
        y = ONION_DATA(arg0)->unk10;
        ml_vec3f_assign_value(position, arg0->position[0], y, arg0->position[2]);
        modelRender_setDepthMode(0);
        scale = ml_map_f(arg0->position[1] - y, 1400.0f, 0.0f, 0.25f, 1.0f);
        model = asset_load(ASSET_637_MODEL_SHADOW_1);
        modelRender_draw(arg1, position, D_80800748_chfantasyonion, scale, NULL, model);
    }
    actor_draw(arg0, arg1);
}

void func_808006E0_chfantasyonion(Actor* arg0)
{
    if (ONION_DATA(arg0)->unk0) {
        func_800E87E0(ONION_DATA(arg0)->unk0);
        ONION_DATA(arg0)->unk0 = 0;
    }
}

ActorData* chfantasyonion_entrypoint_0(void)
{
    return &D_80800754_chfantasyonion;
}
