#include "common.h"
#include "core2/particle/particleupdate.h"
#include "core2/particle/particle.h"
#include "core2/sfx/source.h"
#include "core2/map/gsworld.h"
#include "core2/ml.h"
#include "core2/actoranim.h"
#include "core2/rand.h"
#include "su/baddieskeleton.h"

void func_80800A28_chdinofamilyfx(f32 *param_0, f32 param_1, s32 param_2, s16 *param_3);

extern s16 D_80800BD0_chdinofamilyfx[20];
extern s16 D_80800BF8_chdinofamilyfx[20];
extern s16 D_80800C20_chdinofamilyfx[24];

// Plays footstep sounds and spawns dust at the feet, depending on the current animation.
// Map 0x118 (family cave) adds extra dust; 0x114 (train station) uses the dust too.
void chdinofamilyfx_entrypoint_0(Actor *actor)
{
    switch (func_801022E4(actor)) {
        case 0x3F7: {
            f32 bone_pos[3];
            f32 foot_pos[3];
            s32 in_cave;
            if (func_80101E14(actor, 0.04f)) {
                sfx_playFadeShorthand(0x7FEDA800 + SFX_502_BIG_AL_SERVE_3, actor->position, 0x07D0012C);
            } else if (func_80101E14(actor, 0.17f)) {
                sfx_playFadeShorthand(0x930DA800 + SFX_502_BIG_AL_SERVE_3, actor->position, 0x07D0012C);
            }

            if (func_80101E14(actor, 0.37f)) {
                _subaddieskeleton_entrypoint_0(actor, 0x2B, bone_pos);

                func_80800A28_chdinofamilyfx(bone_pos, actor->rotation[1], 2,
                                             D_80800BD0_chdinofamilyfx);

                sfx_playFadeShorthand(0xA62FA000 + SFX_503_BIG_AL_SERVE_4, actor->position, 0x07D0012C);
            }

            if (func_80101E14(actor, 0.4f)) {
                in_cave = map_getCurrent() == MAP_118_TDL_STYRACOSAURUS_FAMILY_CAVE;

                _subaddieskeleton_entrypoint_0(actor, 0x10, foot_pos);

                func_80800A28_chdinofamilyfx(foot_pos, actor->rotation[1] + 45.0f, 1,
                                             D_80800BF8_chdinofamilyfx);

                if (in_cave) {
                    func_80800A28_chdinofamilyfx(foot_pos,
                                                 actor->rotation[1] + 45.0f, 1,
                                                 D_80800C20_chdinofamilyfx);
                }

                _subaddieskeleton_entrypoint_0(actor, 6, foot_pos);

                func_80800A28_chdinofamilyfx(foot_pos, actor->rotation[1] + 135.0f,
                                             1, D_80800BF8_chdinofamilyfx);

                if (in_cave) {
                    func_80800A28_chdinofamilyfx(foot_pos,
                                                 actor->rotation[1] + 135.0f, 1,
                                                 D_80800C20_chdinofamilyfx);
                }

                _subaddieskeleton_entrypoint_0(actor, 0x14, foot_pos);

                func_80800A28_chdinofamilyfx(foot_pos, actor->rotation[1] + 225.0f,
                                             1, D_80800BF8_chdinofamilyfx);

                if (in_cave) {
                    func_80800A28_chdinofamilyfx(foot_pos,
                                                 actor->rotation[1] + 225.0f, 1,
                                                 D_80800C20_chdinofamilyfx);
                }

                _subaddieskeleton_entrypoint_0(actor, 0x1E, foot_pos);

                func_80800A28_chdinofamilyfx(foot_pos, actor->rotation[1] + 315.0f,
                                             1, D_80800BF8_chdinofamilyfx);

                if (in_cave) {
                    func_80800A28_chdinofamilyfx(foot_pos,
                                                 actor->rotation[1] + 315.0f, 1,
                                                 D_80800C20_chdinofamilyfx);
                }

                sfx_playFadeShorthand(0x7FF38800 + SFX_44A_WALKING_NOISE_1, actor->position, 0x07D0012C);
            }
            break;
        }
        case 0x14D: {
            f32 times[4] = {0.34f, 0.7f, 0.82f, -1.0f};

            if (func_80101E14(actor, 0.34f) || func_80101E14(actor, 0.64f)) {
                sfx_playFadeShorthand(0x99738800 + SFX_551_UNKNOWN, actor->position, 0x07D0012C);
                break;
            }

            if (func_80101E14(actor, 0.76f)) {
                sfx_playFadeShorthand(((u16) (u32) (rand_fBounded(1.0f, 1.1f) * 1023.0f) << 21) + 0xDA800 + SFX_533_UNKNOWN,
                              actor->position, 0x07D0012C);
            }
            break;
        }
        case 0x14C: {
            s32 in_cave;
            s32 has_dust_map;
            f32 pos_bone_1e[3];
            f32 pos_bone_14[3];
            f32 pos_bone_10[3];
            f32 pos_bone_6[3];
            in_cave = map_getCurrent() == MAP_118_TDL_STYRACOSAURUS_FAMILY_CAVE;
            has_dust_map = map_getCurrent() == MAP_114_TDL_TRAIN_STATION || in_cave;

            if (func_80101E14(actor, 0.49f)) {
                _subaddieskeleton_entrypoint_0(actor, 0x1E, pos_bone_1e);

                if (has_dust_map) {
                    func_80800A28_chdinofamilyfx(pos_bone_1e,
                                                 actor->rotation[1] + 180.0f, 1,
                                                 D_80800BF8_chdinofamilyfx);
                }

                if (in_cave) {
                    func_80800A28_chdinofamilyfx(pos_bone_1e,
                                                 actor->rotation[1] + 180.0f, 3,
                                                 D_80800C20_chdinofamilyfx);
                }

                sfx_playFadeShorthand(0x7FF38800 + SFX_44B_WALKING_NOISE_2, pos_bone_1e, 0x07D0012C);
                break;
            }

            if (func_80101E14(actor, 0.72f)) {
                _subaddieskeleton_entrypoint_0(actor, 0x14, pos_bone_14);

                if (has_dust_map) {
                    func_80800A28_chdinofamilyfx(pos_bone_14,
                                                 actor->rotation[1] + 180.0f, 1,
                                                 D_80800BF8_chdinofamilyfx);
                }

                if (in_cave) {
                    func_80800A28_chdinofamilyfx(pos_bone_14,
                                                 actor->rotation[1] + 180.0f, 3,
                                                 D_80800C20_chdinofamilyfx);
                }

                sfx_playFadeShorthand(0x7FF38800 + SFX_44B_WALKING_NOISE_2, pos_bone_14, 0x07D0012C);
                break;
            }

            if (func_80101E14(actor, 0.55f)) {
                _subaddieskeleton_entrypoint_0(actor, 0x10, pos_bone_10);

                if (has_dust_map) {
                    func_80800A28_chdinofamilyfx(pos_bone_10,
                                                 actor->rotation[1] + 180.0f, 1,
                                                 D_80800BF8_chdinofamilyfx);
                }

                if (in_cave) {
                    func_80800A28_chdinofamilyfx(pos_bone_10,
                                                 actor->rotation[1] + 180.0f, 3,
                                                 D_80800C20_chdinofamilyfx);
                }
                break;
            }

            if (func_80101E14(actor, 0.6f)) {
                _subaddieskeleton_entrypoint_0(actor, 6, pos_bone_6);

                if (has_dust_map) {
                    func_80800A28_chdinofamilyfx(pos_bone_6,
                                                 actor->rotation[1] + 180.0f, 1,
                                                 D_80800BF8_chdinofamilyfx);
                }

                if (in_cave) {
                    func_80800A28_chdinofamilyfx(pos_bone_6,
                                                 actor->rotation[1] + 180.0f, 3,
                                                 D_80800C20_chdinofamilyfx);
                }
            }
            break;
        }
        case 0x3F8: {
            s32 sound_variant;
            s32 burst_kind;
            f32 bone_pos[3];
            s32 in_cave;

            if (func_80101E14(actor, 0.19f) || func_80101E14(actor, 0.46f)) {
                sound_variant = SFX_44B_WALKING_NOISE_2;
                burst_kind = 1;
            } else if (func_80101E14(actor, 0.8f)) {
                sound_variant = SFX_44A_WALKING_NOISE_1;
                burst_kind = 2;
            } else {
                sound_variant = 0;
            }

            if (sound_variant != 0) {
                in_cave = map_getCurrent() == MAP_118_TDL_STYRACOSAURUS_FAMILY_CAVE;

                _subaddieskeleton_entrypoint_0(actor, 0x10, bone_pos);

                func_80800A28_chdinofamilyfx(bone_pos, actor->rotation[1] + 45.0f,
                                             burst_kind, D_80800BF8_chdinofamilyfx);

                if (in_cave) {
                    func_80800A28_chdinofamilyfx(bone_pos,
                                                 actor->rotation[1] + 45.0f, 3,
                                                 D_80800C20_chdinofamilyfx);
                }

                _subaddieskeleton_entrypoint_0(actor, 6, bone_pos);

                func_80800A28_chdinofamilyfx(bone_pos, actor->rotation[1] + 135.0f,
                                             burst_kind, D_80800BF8_chdinofamilyfx);

                if (in_cave) {
                    func_80800A28_chdinofamilyfx(bone_pos,
                                                 actor->rotation[1] + 135.0f, 3,
                                                 D_80800C20_chdinofamilyfx);
                }

                _subaddieskeleton_entrypoint_0(actor, 0x14, bone_pos);

                func_80800A28_chdinofamilyfx(bone_pos, actor->rotation[1] + 225.0f,
                                             burst_kind, D_80800BF8_chdinofamilyfx);

                if (in_cave) {
                    func_80800A28_chdinofamilyfx(bone_pos,
                                                 actor->rotation[1] + 225.0f, 3,
                                                 D_80800C20_chdinofamilyfx);
                }

                _subaddieskeleton_entrypoint_0(actor, 0x1E, bone_pos);

                func_80800A28_chdinofamilyfx(bone_pos, actor->rotation[1] + 315.0f,
                                             burst_kind, D_80800BF8_chdinofamilyfx);

                if (in_cave) {
                    func_80800A28_chdinofamilyfx(bone_pos,
                                                 actor->rotation[1] + 315.0f, 3,
                                                 D_80800C20_chdinofamilyfx);
                }

                sfx_playFadeShorthand((sound_variant & 0x7FF) + 0x7FF38800, actor->position, 0x07D0012C);
            }

            if (func_80101E14(actor, 0.65f)) {
                sfx_playFadeShorthand(0x7FEDA800 + SFX_61F_UNKNOWN, actor->position, 0x07D0012C);
            }
        }
    }
}

s16 D_80800BD0_chdinofamilyfx[20] = {
    29, ASSET_9DC_SPRITE_SMOKE_2, 43, 256, 384, 34, 128, 256, 512, 1024, 21, 51, 51, 25, 0, 18, 32, -14136, 25715, 0
};
s16 D_80800BF8_chdinofamilyfx[20] = {
    29, ASSET_9C9_SPRITE_PARTICLE_UNKNOWN, 43, 256, 384, 34, 128, 256, 512, 512, 21, 51, 51, 25, 0, 7, 32, -29576, 10370, 0
};
s16 D_80800C20_chdinofamilyfx[24] = {
    29, ASSET_8A2_MODEL_PARTICLE_UNKNOWN, 22, 5124, 43, 384, 512, 34, 512, 384, 256, 256, 21, 25, 230, 39, 100, 100, 200, 200,
    0, 0, 0, 0
};

// Spawns a dust burst at pos.
void func_80800A28_chdinofamilyfx(f32 *pos, f32 param_1, s32 param_2, s16 *particle_cfg)
{
    Emitter *emitter;
    f32 range_a[3];
    f32 range_b[3];
    emitter = func_800B53A4(param_2);
    func_800EEC30(range_a, 10.0f, param_1, 200.0f);
    func_800EEC30(range_b, 25.0f, param_1, 300.0f);
    func_800BA930(emitter, (s16) (s32) range_a[0], (s16) (s32) range_a[1], (s16) (s32) range_a[2],
                  (s32) range_b[0], (s32) range_b[1], (s32) range_b[2]);
    ml_vec3f_apply_scale(range_a, -0.5f);
    ml_vec3f_apply_scale(range_b, -0.5f);
    func_800BA450(emitter, (s16) (s32) range_a[0], -200, (s16) (s32) range_a[2], (s32) range_b[0],
                  -400, (s32) range_b[2]);
    func_800BABB8(emitter, pos, NULL, 1.0f, particle_cfg);
    func_800BA22C(emitter, param_2);
}
