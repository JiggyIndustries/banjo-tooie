#include "ch/intro/cam.h"

void chintrocam_update(Actor* arg0);
void func_80800054_chintrocam(Actor *arg0);
void func_80800000_chintrocam(Actor* arg0);
s32 func_808008EC_chintrocam(Actor *arg0, s32 arg1, s32 arg2);

ActorData D_80800A20_chintrocam = {MARKER_158_GENERIC, PROP_1A0_INTRO_CAM, 0, 1, NULL, chintrocam_update, func_80105834, func_8010A730, 0,
    4, 0.0f, 0, 0, {{0, 4}}, func_80800054_chintrocam, NULL, 0, 0, func_80800000_chintrocam,
    actor_new, {{-32768, 2}}, func_808008EC_chintrocam, NULL};

void func_80800000_chintrocam(Actor* arg0)
{
    arg0->unk6C_0 = map_getCurrent();
    _capod_entrypoint_13(arg0->unk0, NULL, (s32)arg0->rotation[1], 0x6822);
}

void func_80800054_chintrocam(Actor *arg0) 
{
}

// func_8080005C_chintrocam
void chintrocam_update(Actor* arg0)
{
    switch (arg0->unk6C_0)
    {
    case MAP_A1_CS_INTRO:
        if (_capod_entrypoint_17(1.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x5D, -2);
        }
        break;
    case MAP_A2_CS_DRILL_START:
        if (_capod_entrypoint_17(1.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x5D, -2);
        }
        if (_capod_entrypoint_17(1400.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x24, -2);
        }
        break;
    case MAP_A3_CS_DRILL_BOULDER:
        if (_capod_entrypoint_17(1.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x5D, -2);
        }
        if (_capod_entrypoint_17(1.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x25, -2);
        }
        if (_capod_entrypoint_17(2300.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x28, -2);
        }
        if (_capod_entrypoint_17(2800.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x2A, -2);
        }
        break;
    case MAP_A4_CS_MAGIC_LIFT_BOULDER:
        if (_capod_entrypoint_17(1.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x5D, -2);
        }
        if (_capod_entrypoint_17(4200.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x68, -2);
        }
        if (_capod_entrypoint_17(4200.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x69, -2);
        }
        if (_capod_entrypoint_17(4195.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x6A, -2);
        }
        break;
    case MAP_A5_CS_REVENGE:
        if (_capod_entrypoint_17(1.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x5D, -2);
        }
        if (_capod_entrypoint_17(550.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x56, -2);
        }
        break;
    case MAP_A6_CS_WITCHES_LEAVE:
        if (_capod_entrypoint_17(1.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x5D, -2);
        }
        if (_capod_entrypoint_17(3085.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x2F, -2);
        }
        if (_capod_entrypoint_17(3200.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x31, -2);
        }
        if (_capod_entrypoint_17(3400.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x32, -2);
        }
        break;
    case MAP_A9_CS_EARTHQUAKE:
        if (_capod_entrypoint_17(1.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x63, -2);
        }
        break;
    case MAP_AC_CS_COME_ON:
        if (_capod_entrypoint_17(2100.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x5E, -2);
        }
        if (_capod_entrypoint_17(2640.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x5F, -2);
        }
        if (_capod_entrypoint_17(2640.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x60, -2);
        }
        if (_capod_entrypoint_17(2640.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x61, -2);
        }
        if (_capod_entrypoint_17(2650.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x62, -2);
        }
        break;
    case MAP_17E_CS_ZOMBIE_JINGALING:
        break;
    case MAP_18E_CS_MEANWHILE:
        if (_capod_entrypoint_17(1000.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x6B, -2);
        }
        break;
    case MAP_18C_CS_BOB_EXPLANATION:
        if (_capod_entrypoint_17(1.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x6C, -2);
        }
        if (_capod_entrypoint_17(2900.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x6D, -2);
        }
        if (_capod_entrypoint_17(9250.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x6E, -2);
        }
        if (_capod_entrypoint_17(9250.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x6F, -2);
        }
        if (_capod_entrypoint_17(9450.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x75, -2);
        }
        if (_capod_entrypoint_17(9450.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x76, -2);
        }
        break;
    case MAP_18F_CS_BOB_FIRING_AT_JV:
        if (_capod_entrypoint_17(1.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x70, -2);
        }
        if (_capod_entrypoint_17(830.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x71, -2);
        }
        break;
    case MAP_190_CS_JINGALING_PALACE_DRAIN:
        if (_capod_entrypoint_17(1.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x72, -2);
        }
        break;
    case MAP_194_CS_ABOUT_TO_BOB:
        if (_capod_entrypoint_17(3500.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x70, -2);
        }
        if (_capod_entrypoint_17(3500.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x6E, -2);
        }
        if (_capod_entrypoint_17(3500.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x6F, -2);
        }
        if (_capod_entrypoint_17(4200.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x75, -2);
        }
        if (_capod_entrypoint_17(4220.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x76, -2);
        }
        break;
    case MAP_197_CS_JINGALING_REVIVE:
        if (_capod_entrypoint_17(1.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x70, -2);
        }
        if (_capod_entrypoint_17(1.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x6E, -2);
        }
        if (_capod_entrypoint_17(625.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x71, -2);
        }
        break;
    case MAP_198_CS_JINGALING_PALACE_FIX:
        if (_capod_entrypoint_17(1.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x71, -2);
        }
        if (_capod_entrypoint_17(320.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x6E, -2);
        }
        break;
    case MAP_195_CS_LETS_FIX_BOTTLES:
        if (_capod_entrypoint_17(2900.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x70, -2);
        }
        if (_capod_entrypoint_17(2900.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x6E, -2);
        }
        if (_capod_entrypoint_17(2930.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x6F, -2);
        }
        if (_capod_entrypoint_17(2950.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x75, -2);
        }
        if (_capod_entrypoint_17(2970.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x76, -2);
        }
        break;
    case MAP_193_CS_BOTTLES_REVIVED:
        if (_capod_entrypoint_17(150.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x73, -2);
        }
        if (_capod_entrypoint_17(150.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0x74, -2);
        }
        break;
    case MAP_196_CS_GRUNTY_HEAD_PLAYING:
        if (_capod_entrypoint_17(4800.0f))
        {
            _indrv_audio_entrypoint_0(arg0->unk0, 0xAD, -2);
        }
        break;
    case MAP_199_CS_JINGALING_CELEBRATE:
        break;
    }
}

s32 func_808008EC_chintrocam(Actor *arg0, s32 arg1, s32 arg2) 
{
    return 0;
}
ActorData* chintrocam_entrypoint_0(void)
{
    return &D_80800A20_chintrocam;
}
