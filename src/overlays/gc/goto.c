#include "gc/goto.h"

extern UNKD_801275C0 D_801275C0;

s8 D_80800710_gcgoto[16] = {3, 15, 1, 2, 14, 13, 30, 4, 5, 0, 6, 9, -1, 0, 0, 0};
s8 D_80800720_gcgoto[12] = {39, 32, 10, 17, 18, 12, 31, 7, -1, 0, 0, 0};
s8 D_8080072C_gcgoto[16] = {27, 20, 19, 34, 36, 37, 21, 23, 40, 35, 22, 33, 16, 11, -1, 0};
s8 D_8080073C_gcgoto[4] = {8, 38, -1, 0};
s32 D_80800740_gcgoto[4] = {PROP_24D_TRANSITION_WALK_TARGET, PROP_24E_TRANSITION_WALK_DIRECTION, PROP_24F_TRANSITION_WALK_DIRECTION_FLAT, -1};

s32 func_80800000_gcgoto(s8* list, s16 id)
{
    s32 i;

    for (i = 0; list[i] != -1; )
    {
        if (id == list[i++])
        {
            return TRUE;
        }
    }
    return FALSE;
}

void gcgoto_entrypoint_0(MapId *map, s32* exit)
{
    if (*map == 0xFB)
    {
        if (func_80800000_gcgoto(D_80800710_gcgoto, *exit))
        {
            *map = MAP_1A7_JRL_JOLLY_ROGERS_LAGOON;
        }
        else if (func_80800000_gcgoto(D_80800720_gcgoto, *exit))
        {
            *map = MAP_1A8_JRL_ATLANTIS;
        }
        else if (func_80800000_gcgoto(D_8080072C_gcgoto, *exit))
        {
            *map = MAP_1A9_JRL_SEA_BOTTOM;
        }
        else if (func_80800000_gcgoto(D_8080073C_gcgoto, *exit))
        {
            *map = MAP_1A6_JRL_SMUGGLERS_CAVERN;
        }
    }
}

void func_8080011C_gcgoto(MapId arg0, s32 arg1, s32 arg2, s32 arg3)
{
    if (D_801275C0.unk0 == 0)
    {
        if ((arg0 == 0xCE) && (arg1 == 4))
        {
            flag_setValueTrue(FLAG_503_GGM_WATERFALL_CAVERN_GATE_OPEN);
        }
        gcgoto_entrypoint_0(&arg0, &arg1);
        transitionToMap(arg0, arg1, arg3);
        func_800EA334(arg2);
        gcgoto_entrypoint_14(1);
    }
}

// Takes the player to a map, arriving at the given exit.
void gcgoto_entrypoint_1(u32 a0, u32 a1)
{
    func_8080011C_gcgoto(a0, a1, 0, 1);
}

void gcgoto_entrypoint_2(MapId map, s32 exit, s32 arg2)
{
    func_8080011C_gcgoto(map, exit, 0, arg2);
}

void func_808001E0_gcgoto(f32* arg0, s32 map, s32 exit, s32 arg3)
{
    f32 playerPos[3];
    f32 propPos[3];
    Prop* prop;
    f32 dist;

    if (D_801275C0.unk0 == 0)
    {
        if (arg0 != NULL)
        {
            prop = _gccubesearch_entrypoint_5(D_80800740_gcgoto, arg0);
        }
        else
        {
            prop = NULL;
        }
        activePlayer_getCoords(playerPos);
        if (prop != NULL)
        {
            _gspropctrl_entrypoint_11(prop, propPos);
            if (arg3)
            {
                dist = 500.0f;
                if (prop->PropID == 0x24F)
                {
                    dist = 1000.0f;
                }
            }
            else
            {
                dist = 1000.0f;
            }
            if (ml_vec3f_distance(arg0, propPos) < dist)
            {
                if (prop->PropID == 0x24D)
                {
                    _plcamera_entrypoint_11(character_getActiveIndex(), propPos);
                    func_8080011C_gcgoto(map, exit, 1, 1);
                    func_800A1618(1);
                    func_80090358(propPos, 1.0f, NULL, NULL);
                    return;
                }
                if (prop->PropID == 0x24E)
                {
                    gcgoto_entrypoint_4(map, exit, propPos[1], prop->FlagOrRotation, prop->unkC_0);
                    return;
                }
                gcgoto_entrypoint_4(map, exit, playerPos[1], prop->FlagOrRotation, prop->unkC_0);
                return;
            }
        }
        func_8080011C_gcgoto(map, exit, 0, 1);
    }
}

void func_808003D0_gcgoto(Prop *arg0, s32 arg1)
{
    f32 pos[3];
    s32 map;
    s32 exit;

    if (D_801275C0.unk0 == 0)
    {
        if (arg0 != 0)
        {
            ml_vec3s_to_vec3f(pos, (s16*)arg0);
            map = arg1 >> 8;
            exit = arg1 & 0xFF;
            func_808001E0_gcgoto(pos, map, exit, 0);
        }
        else
        {
            func_808001E0_gcgoto(NULL, arg1 >> 8, arg1 & 0xFF, 1);
        }
    }
}

void gcgoto_entrypoint_3(Prop *arg0, MapId map, s32 exit)
{
    func_808003D0_gcgoto(arg0, (map << 8) + exit);
}

void gcgoto_entrypoint_4(s32 map, s32 exit, f32 y, f32 yaw, s32 arg4)
{
    f32 playerPos[3];
    f32 target[3];
    f32 vec[3];

    activePlayer_getCoords(playerPos);
    ml_vec3f_getVecFromYaw(vec, yaw, ml_map_f(arg4, 0.0f, 200.0f, 10.0f, 800.0f));
    vec[0] += playerPos[0];
    vec[1] += playerPos[1];
    vec[2] += playerPos[2];
    target[0] = vec[0];
    target[1] = y;
    target[2] = vec[2];
    _plcamera_entrypoint_11(character_getActiveIndex(), target);
    func_8080011C_gcgoto(map, exit, 1, 1);
    func_800A1618(1);
    func_80090358(target, 1.0f, NULL, NULL);
}

void gcgoto_entrypoint_5(s32 map, s32 exit, f32 yaw)
{
    f32 playerPos[3];

    activePlayer_getCoords(playerPos);
    gcgoto_entrypoint_4(map, exit, playerPos[1], yaw, 0x25);
}

void gcgoto_entrypoint_6(s32 map, s32 exit)
{
    func_8080011C_gcgoto(map, exit, 0, 1);
}

void gcgoto_entrypoint_7(Prop *arg0, Unk80132ED0 *arg1) {
}

void gcgoto_entrypoint_8(Prop *arg0, Unk80132ED0 *arg1)
{
    if (func_80015FA0(0) == 1)
    {
        game_setMapTransitionWithStyle(1, 2);
        func_800FC1CC(0, 800);
        func_800FE3EC();
        gcgoto_entrypoint_7(arg0, arg1);
    }
}

void gcgoto_entrypoint_9(Prop *arg0, Unk80132ED0 *arg1)
{
    if (activePlayer_getTransformation() == TRANSFORM_8_STONY)
    {
        func_808003D0_gcgoto(arg0, (MAP_BC_MT_CODE_CHAMBER << 8) + 2);
    }
}

void gcgoto_entrypoint_10(Prop *arg0, Unk80132ED0 *arg1)
{
    if (activePlayer_getTransformation() == TRANSFORM_8_STONY)
    {
        func_808003D0_gcgoto(arg0, (MAP_C4_MT_JADE_SNAKE_GROVE << 8) + 3);
    }
}

void gcgoto_entrypoint_11(Prop *arg0, Unk80132ED0 *arg1)
{
    s32 sp1C;
    s32 sp18;

    _sutempleboss_entrypoint_0(arg0, &sp1C, &sp18);
    if (sp1C != 0)
    {
        func_808003D0_gcgoto(arg0, (sp1C << 8) + sp18);
    }
}

void gcgoto_entrypoint_12(void) {
}

// Clear the warp lock.
void gcgoto_entrypoint_13(void)
{
    D_801275C0.unk0 = 0;
    D_801275C0.unk4 = 0;
}

void gcgoto_entrypoint_14(s32 arg0)
{
    D_801275C0.unk0 = arg0;
}

s32 gcgoto_entrypoint_15(void)
{
    return D_801275C0.unk0;
}
