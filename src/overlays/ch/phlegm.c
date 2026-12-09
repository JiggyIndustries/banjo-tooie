#include "ch/phlegm.h"

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 velocity[3];
} PhlegmData;

#define PHLEGM_DATA(a) ((PhlegmData*)(a)->actorData)

void func_80800748_chphlegm(Actor* arg0, f32 arg1, s32 arg2);
void func_808007EC_chphlegm(Actor* arg0, s32 arg1);
void func_80800A58_chphlegm(Actor* arg0);

void func_808000C4_chphlegm(Actor* arg0);
void func_80800024_chphlegm(Actor* arg0);
s32 func_8080026C_chphlegm(Actor* arg0, s32 msg, s32 arg2);
void func_808003B4_chphlegm(Actor* arg0);
void func_80800704_chphlegm(Actor* arg0, GraphicsBuffers* arg1);
void func_80800354_chphlegm(Actor* arg0);
s32 func_808005E4_chphlegm(Actor* arg0, s32 msg, s32 arg2);
void func_80800850_chphlegm(Actor* arg0);
void func_80800848_chphlegm(Actor *arg0);
s32 func_808009DC_chphlegm(Actor* arg0, s32 msg, s32 arg2);

ActorAnimation D_80800B40_chphlegm[3] = {{0.0f, 0, 0}, {0.87f, ASSET_1BC_ANIM_MUCOID_SPAWN, 2}, {0.55f, ASSET_1BD_ANIM_MUCOID_WALK, 1}};
ActorData D_80800B58_chphlegm = {MARKER_2FB_TERRY_PHLEGM, PROP_398_TERRY_PHLEGM, 0xFFFF, 1, NULL, func_808000C4_chphlegm, func_80105834, actor_draw,
    0, 0x752F, 0.8f, 0, 0, {{20, 1028}}, NULL, func_80108ED0, 0, 0, func_80800024_chphlegm,
    actor_new, {{-32704, 0}}, func_8080026C_chphlegm, NULL};
ActorData D_80800BA0_chphlegm = {MARKER_2FC_MUCOID, PROP_399_MUCOID, ASSET_6DD_MODEL_MUCOID, 1, D_80800B40_chphlegm, func_808003B4_chphlegm, func_80105834,
    func_80800704_chphlegm, 0, 0, 0.8f, 0, 0, {{788, 1316}}, NULL, func_80108ED0,
    0, 0, func_80800354_chphlegm, actor_new, {{-32736, 15}}, func_808005E4_chphlegm,
    NULL};
ActorData D_80800BE8_chphlegm = {MARKER_30A_TERRY_SPIT_CONTROLLER, PROP_3A0_TERRY_SPIT_CONTROLLER, 0, 1, NULL, func_80800850_chphlegm, func_80105834, func_8010A730, 0, 0,
    0.0f, FLAG_0E5_TDL_TERRY_DEFEATED, 0, {{0, 0}}, NULL, NULL, 0, 0, func_80800848_chphlegm, actor_new,
    {{-32768, 1538}}, func_808009DC_chphlegm, NULL};
Vec2f D_80800C30_chphlegm[4] = {{0.0f, 0.75f}, {0.3f, 0.5f}, {0.8f, 1.0f}, {1.0f, 0.75f}};
s16 D_80800C50_chphlegm[6] = {68, 69, 70, 71, 72, -1};
s16 D_80800C5C_chphlegm[22] = {20, 22, 6018, 34, 25, 51, 12, 25, 43, 153, 204, 45, 600, 800, 7, 0, 14, 10, 20, 2586, 0, 0};
s16 D_80800C88_chphlegm[8] = {19, SFX_41F_ORANGE_SPLAT, 2, 13, 243, 268, 0, 0};
s16 D_80800C98_chphlegm[22] = {22, 4608, 34, 25, 51, 12, 25, 43, 76, 102, 21, 25, 153, 14, 10, 30, 27, -400, -300, 538, 0, 0};
s16 D_80800CC4_chphlegm[10] = {19, SFX_538_TERRY_ATTACK, 2, 22, 30000, 13, 243, 268, 0, 0};
f32 D_80800CD8_chphlegm[3] = {0.0f, 8e+03f, -1.5e+03f};

ActorData* chphlegm_entrypoint_0(void)
{
    return &D_80800B58_chphlegm;
}
ActorData* chphlegm_entrypoint_1(void)
{
    return &D_80800BA0_chphlegm;
}
ActorData* chphlegm_entrypoint_2(void)
{
    return &D_80800BE8_chphlegm;
}

void func_80800024_chphlegm(Actor* arg0)
{
    if (rand_percentChance(0.5f)) {
        arg0->unk50 = 600.0f;
    } else {
        arg0->unk50 = -600.0f;
    }
    if (rand_percentChance(0.5f)) {
        arg0->unk54 = 50.0f;
    } else {
        arg0->unk54 = -50.0f;
    }
    if (arg0->unk64_20) {
        actor_disableCollision(arg0);
    }
}

void func_808000C4_chphlegm(Actor* arg0)
{
    s32 flags;
    f32 dt;
    s32 asset;

    switch (arg0->unk70_10) {
        case 1:
            flags = func_8010B990(arg0, 0x404007);
            dt = time_getDelta();
            asset = arg0->unk64_20 ? ASSET_95C_SPRITE_PARTICLE_UNKNOWN : ASSET_95D_SPRITE_PARTICLE_UNKNOWN;
            func_808007EC_chphlegm(arg0, asset);
            arg0->rotation[0] = ml_normalizeAngle_f(arg0->rotation[0] + dt * arg0->unk50);
            arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1] + dt * arg0->unk54);
            if (flags & 0x28) {
                func_80800748_chphlegm(arg0, -20.0f, asset);
                actor_disableCollision(arg0);
                func_80101FDC(arg0, 2);
                _subaddiefade_entrypoint_3(arg0);
                if (arg0->unk64_20) {
                    actor_queueSpawnCall(arg0, 0);
                }
            }
            if (!arg0->unk64_19 && (arg0->position[1] < -2000.0f || ml_vec3f_magnitude(arg0->position) > 20000.0f)) {
                actor_mark_delete(arg0);
            }
            break;

        case 2:
            arg0->position[1] -= arg0->scale * time_getDelta() * 25.0f;
            break;
    }
}

s32 func_8080026C_chphlegm(Actor* arg0, s32 msg, s32 arg2)
{
    s32 pad;
    Unk80132ED0* other;

    switch (msg) {
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80102FDC(spawn_child_actor(PROP_399_MUCOID, &arg0), arg0->scale);
            break;

        case EVENT_40_ACTOR_KILLED:
            other = *(Unk80132ED0**)&arg2;
            actor_disableCollision(arg0);
            func_80800748_chphlegm(arg0, 0.0f, ASSET_95D_SPRITE_PARTICLE_UNKNOWN);
            if (other->unk24_22) {
                actor_mark_delete(arg0);
            }
            break;

        case EVENT_95_ACTOR_SPAWNED:
            func_80103140(arg0, arg0->unk64_20 ? ASSET_6DC_MODEL_TERRY_GOO_BALL : ASSET_876_MODEL_TERRY_PHLEGM, 0);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800354_chphlegm(Actor* arg0)
{
    arg0->rotation[1] = arg0->unk54 = func_8010CD28(arg0);
    PHLEGM_DATA(arg0)->speed = arg0->scale * 150.0f;
    arg0->unk58 = rand_fBounded(0.8f, 1.0f);
}

void func_808003B4_chphlegm(Actor* arg0)
{
    f32 above[3];
    f32 next[3];
    f32 hit[3];
    f32 dist;
    Actor* list[10];
    s32 count;
    s32 i;
    s32 n;
    f32 factor;

    switch (arg0->unk70_10) {
        case 1:
            if (func_80101DDC(arg0)) {
                actor_enableCollision(arg0);
                func_80102424(arg0, 2);
            }
            break;

        case 2:
            if (func_8010D248()) {
                if (arg0->unk64_29) {
                    factor = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3);
                } else {
                    factor = 1.0f;
                    arg0->unk54 = func_8010CD28(arg0);
                }
                func_80102BF8(arg0, 0.15f, 120.0f, 360.0f);
                if (flag_getValue(TDL_TERRYS_NEST_SPECIFIC_FLAG_0_MUCOID_ATTACK_ACTIVE) && timer_reachedZero_dupe(&arg0->unk58)) {
                    n = _subaddiefind_entrypoint_4(PROP_399_MUCOID, list, 10);
                    count = n;
                    for (i = 0; i < n; i++) {
                        if (!list[i]->unk64_30) {
                            count--;
                        }
                    }
                    if (arg0->unk64_29 || count < 4 || _suchase_entrypoint_1(arg0)) {
                        dist = time_getDelta() * (PHLEGM_DATA(arg0)->speed * factor) * func_800F3780(func_80101F24(arg0), D_80800C30_chphlegm, 4);
                        ml_vec3f_copy(next, arg0->position);
                        ml_translateAngleDist(next, arg0->rotation[1], dist);
                        next[1] -= 80.0f;
                        ml_vec3f_copy(above, next);
                        above[1] = arg0->position[1] + 100.0f;
                        if (func_800C6A7C(above, next, hit, arg0->unk14)) {
                            ml_vec3f_copy(arg0->position, next);
                        }
                    }
                }
            }
            break;
    }
}

s32 func_808005E4_chphlegm(Actor* arg0, s32 msg, s32 arg2)
{
    s32 pos[3];
    Actor* other;

    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            if (_subaddiefind_entrypoint_9(arg0->unk6C_9) == 1) {
                func_80103DFC(arg0, (f32*)pos);
                _chbaddiesetup_entrypoint_5((void (*)()) _chbaddiesetup_entrypoint_10, 3, pos[0], pos[1], pos[2], *(s32*)&arg0->rotation[1]);
            }
            func_80800748_chphlegm(arg0, -10.0f, ASSET_95C_SPRITE_PARTICLE_UNKNOWN);
            _chexploder_entrypoint_4(arg0, &((Unk80132ED0 *) arg2)->unk0->unk4, 0x1C);
            break;

        case EVENT_90_EXPLODER_CREATED:
            other = actorList_getFromMarker(event_getPointer());
            _chexploder_entrypoint_9(other, 3, 0);
            _chexploder_entrypoint_9(other, 4, 1);
            _chexploder_entrypoint_10(other, D_80800C50_chphlegm);
            _subaddiefade_entrypoint_3(other);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800704_chphlegm(Actor* arg0, GraphicsBuffers* arg1)
{
    modelRender_setAppendageVisibility(3, 1);
    modelRender_setAppendageVisibility(4, 0);
    actor_draw(arg0, arg1);
}

void func_80800748_chphlegm(Actor* arg0, f32 arg1, s32 arg2)
{
    f32 vec[3];
    Emitter *handle;

    ml_vec3f_copy(vec, arg0->position);
    vec[1] += arg0->scale * arg1;
    handle = func_800B53A4(0xA);
    func_800BA3FC(handle, arg2);
    func_800BABB8(handle, arg0->position, vec, arg0->scale, D_80800C5C_chphlegm);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800C88_chphlegm);
}

void func_808007EC_chphlegm(Actor* arg0, s32 arg1)
{
    Emitter *handle;

    handle = func_800B53A4(2);
    func_800BA3FC(handle, arg1);
    func_800BABB8(handle, arg0->position, NULL, arg0->scale, D_80800C98_chphlegm);
}

void func_80800848_chphlegm(Actor *arg0) 
{
}

void func_80800850_chphlegm(Actor* arg0)
{
    s32 status;

    func_8010D254(PHLEGM_DATA(arg0)->unk0);
    switch (arg0->unk70_10) {
        case 1:
            if (!func_800C954C()) {
                func_80101FDC(arg0, 2);
            }
            break;

        case 2:
            status = func_800F55FC(character_getActiveIndex());
            if (!flag_getValue(FLAG_1A6_DIALOG_TDL_TERRY_STAIRS) && position_isWithinRangeOf(arg0->position, 1000.0f, PHLEGM_DATA(arg0)->unk0)) {
                flag_setValueTrue(FLAG_1A6_DIALOG_TDL_TERRY_STAIRS);
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1800_DIALOG_TERRY_STAIRS, 4, NULL, ZOOMBOX_SPRITE_57_TERRY);
            }
            if ((status & 0x08000000) && func_80090150()) {
                if (!flag_getValue(FLAG_170_DIALOG_TDL_TERRY_SPIT)) {
                    flag_setValueTrue(FLAG_170_DIALOG_TDL_TERRY_SPIT);
                    _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_17FF_DIALOG_TERRY_SPIT, 4, NULL, ZOOMBOX_SPRITE_57_TERRY);
                    func_80101FDC(arg0, 4);
                } else {
                    actor_queueSpawnCall(arg0, 0);
                    func_80101FDC(arg0, 3);
                    arg0->unk58 = rand_fBounded(3.0f, 4.0f);
                }
            }
            break;

        case 3:
            if (timer_reachedZero(&arg0->unk58)) {
                func_80101FDC(arg0, 2);
            }
            break;
    }
}

s32 func_808009DC_chphlegm(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_3D_SPAWN_QUEUE_CALL:
            func_80800A58_chphlegm(arg0);
            break;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80101FDC(arg0, 2);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            func_80101FDC(arg0, 1);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800A58_chphlegm(Actor* arg0)
{
    f32 start[3];
    f32 target[3];
    f32 playerPos[3];
    Actor* spawned;

    _subaddieaudioquick_entrypoint_2(arg0, D_80800CD8_chphlegm, D_80800CC4_chphlegm);
    activePlayer_getCoords(playerPos);
    ml_vec3f_copy(target, playerPos);
    ml_vec3f_copy(start, playerPos);
    start[1] += 2500.0f;
    spawned = func_80108528(PROP_398_TERRY_PHLEGM, start, 0, &arg0);
    func_80102FDC(spawned, rand_fBounded(3.0f, 4.0f));
    ml_getdiff_vec3f(PHLEGM_DATA(spawned)->velocity, target, start);
    ml_vec3f_set_length(PHLEGM_DATA(spawned)->velocity, 3500.0f);
    spawned->unk64_19 = TRUE;
}
