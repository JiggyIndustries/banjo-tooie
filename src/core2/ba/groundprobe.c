#include "ba/groundprobe.h"


extern void func_800C68E8(UNKfunc_800C68A0_ARG0 *, s32, f32);
extern void func_800D4584(ba_unknown_94_s *, f32 *, f32 *, f32 *);

void func_80095798(PlayerState* arg0);

s32 func_80095790(void) 
{
    return sizeof(ba_unknown_94_s);
}

void func_80095798(PlayerState* arg0) {
    f32 sp3C[3];
    f32 sp38;
    f32 temp_f0;
    f32 sp30;
    f32 var_f2;

    sp38 = player_getPoleBottomHeight(arg0);
    temp_f0 = player_getPoleTopHeight(arg0);
    var_f2 = arg0->unk94->unk78[1];
    if (temp_f0 < var_f2) {
        arg0->unk94->unk78[1] = temp_f0;
        var_f2 = arg0->unk94->unk78[1];
    }
    if (var_f2 < sp38) {
        arg0->unk94->unk78[1] = sp38;
    }
    player_getPoleBottom(arg0, sp3C);
    func_800F1E6C(arg0->unk94->unk78, sp3C, &sp30);
    if (mlAbsF(mlDiffDegF(sp30, yaw_get(arg0))) > 1.0f) {
        yaw_setIdeal(arg0, sp30);
        yaw_applyIdeal(arg0);
    }
}

void func_80095870(PlayerState* arg0, f32* arg1, f32* arg2) {
    *arg1 = arg0->unk94->unk4;
    *arg2 = arg0->unk94->unk8;
}

s32 func_8009588C(PlayerState* arg0) {
    return arg0->unk94->unk14;
}

u8 func_80095898(PlayerState* arg0) {
    return arg0->unk94->unkA2;
}

s32 func_800958A4(PlayerState* arg0, f32 arg1, f32 arg2) {
    s32 var_v1;
    f32 sp28[3];
    f32 sp1C[3];

    player_getCoords(arg0, sp28);
    sp28[1] += arg1;
    if (func_800C6C94(sp28, arg2, sp1C, arg0->unk94->unk14) != 0) {
        var_v1 = 1;
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

void func_8009590C(PlayerState* arg0, f32 arg1) {
    if (arg1 == 0.0f) {
        func_800C68A0(arg0->unk94->unk0, 56.0f);
        return;
    }
    func_800C68A0(arg0->unk94->unk0, arg1);
}

void func_80095964(PlayerState* arg0, s32 arg1) {
    if (arg1 != 0) {
        func_80095A08(arg0, 8, 1);
        func_80095A08(arg0, 4, 0);
        return;
    }
    func_80095A08(arg0, 8, 0);
    func_80095A08(arg0, 4, 1);
}

void func_800959C8(PlayerState* arg0, f32 arg1, f32 arg2) {
    arg0->unk94->unk64 = arg1;
    arg0->unk94->unk4 = arg0->unk94->unk64;
    arg0->unk94->unk68 = arg2;
    arg0->unk94->unk8 = arg0->unk94->unk68;
}

void func_800959FC(PlayerState* arg0, s32 arg1) {
    arg0->unk94->unk14 = arg1;
}

void func_80095A08(PlayerState* arg0, s32 arg1, s32 arg2) {
    ba_unknown_94_s* temp_v0;
    ba_unknown_94_s* temp_v0_2;

    if (arg2 != 0) {
        temp_v0 = arg0->unk94;
        temp_v0->unk14 |= arg1;
        return;
    }
    temp_v0_2 = arg0->unk94;
    temp_v0_2->unk14 &= ~arg1;
}

void func_80095A40(PlayerState* arg0) {
    func_800959C8(arg0, 80.0f, 35.0f);
}

void func_80095A64(ba_unknown_94_s* arg0) {
    arg0->unk50 = NULL;
}

void func_80095A6C(ActorMarker *arg0, ba_unknown_94_s* arg1) {
    arg1->unk50 = arg0;
}

void func_80095A74(PlayerState* arg0, s32 arg1) {
    if (map_getCurrent() == MAP_B8_MT_MAYAHEM_TEMPLE) {
        if (arg1 != 0) {
            func_80095A08(arg0, 8, 1);
            return;
        }
        func_80095A08(arg0, 8, 0);
    }
}

void func_80095AD0(PlayerState* arg0) {
    u8 temp_v0;

    arg0->unk94->unkA3 = 0;
    temp_v0 = arg0->unk94->unkA3;
    arg0->unk94->unk54 = temp_v0;
    arg0->unk94->atSurface = temp_v0;
    arg0->unk94->unk18[0] = temp_v0;
    arg0->unk94->unk56 = temp_v0;
    arg0->unk94->touchingWater = temp_v0;
    func_800959FC(arg0, 0x400005);
    arg0->unk94->unk0 = func_800C5A38();
    ml_vec3f_clear(arg0->unk94->unk90);
    ml_vec3f_clear(arg0->unk94->unk78);
    ml_vec3f_clear(arg0->unk94->unk84);
    ml_vec3f_clear(arg0->unk94->unk44);
    arg0->unk94->unk1C = NULL;
    arg0->unk94->unkA2 = 0;
    func_80095A40(arg0);
    arg0->unk94->unk4 = arg0->unk94->unk64;
    arg0->unk94->unk8 = arg0->unk94->unk68;
    func_80096254(arg0, 1);
    func_8009590C(arg0, 0.0f);
    arg0->unk94->unk9C = 0;
    func_800961AC(arg0, 1);
    baflag_clear(arg0, BA_FLAG_1_ON_FLIGHT_PAD);
    baflag_clear(arg0, BA_FLAG_2_ON_SPRING_PAD);
    arg0->unk94->unkC = func_80095A6C;
    arg0->unk94->unk10 = func_80095A64;
    arg0->unk94->unkA4 = 0;
}

void func_80095C10(PlayerState* arg0) {
    func_800C5BA4(arg0->unk94->unk0);
}

f32 func_80095C34(f32 arg0, f32 arg1, f32 arg2) {
    if (arg1 < arg0) {
        arg1 = ml_min_f(arg0, arg1 + arg2);
    } else if (arg0 < arg1) {
        arg1 = ml_max_f(arg0, arg1 - arg2);
    }
    return arg1;
}

// Per-frame update: sweep the player against the world, derive the medium, notify the stood-on actor.
void func_80095C94(PlayerState *player)
{
    f32 saved_pos[3];
    f32 pos[3];
    f32 prev_pos[3];
    f32 unk_0;
    f32 water_level;

    player->unk94->unkA4 = 1;
    player->unk94->unk50 = NULL;
    if (!baenablemask_isEnabled(player, 4))
        return;
    if (!func_8008E454(player))
        return;

    player_getCoords(player, saved_pos);
    if (func_800BEAAC(saved_pos, &unk_0)) {
        func_800C68E8(player->unk94->unk0, 1, unk_0);
    } else {
        func_800C68E8(player->unk94->unk0, 0, unk_0);
    }
    player->unk94->atSurface = 0;
    player->unk94->unk54 = 0;
    player->unk94->unk55 = 0;
    player->unk94->unk1C = NULL;
    player->unk94->unk18[0] = player->unk94->unk56;
    func_800CB840(1, player->unk184);
    player->unk94->unk4 =
        func_80095C34(player->unk94->unk64, player->unk94->unk4, 1.0f);
    player->unk94->unk8 =
        func_80095C34(player->unk94->unk68, player->unk94->unk8, 1.0f);

    // Dispatch on collision mode.
    switch (player->unk94->unk9C) {
        // Normal sweep (modes 1, 3, 4, 9); mode 3 also clamps below the water surface.
        case 1:
        case 3:
        case 4:
        case 9:
            player_getCoords(player, player->unk94->unk78);
            player_getPrevCoords(player, player->unk94->unk84);

            if (player->unk94->unk9C == 3) {
                UNKfunc_800C68A0_ARG0 *floor_info = player->unk94->unk0;
                if (func_800C670C(floor_info)) {
                    f32 water_y = func_800C67D8(floor_info);
                    f32 offset = func_800A0E58(player);
                    if (water_y - offset < player->unk94->unk78[1]) {
                        player->unk94->unk78[1] = water_y - offset;
                        player->unk94->atSurface = 1;
                        baphysics_set_vertical_velocity(player, 1.0f);
                    }
                }
            }

            ml_getdiff_vec3f(player->unk94->unk58, player->unk94->unk78,
                          player->unk94->unk84);
            func_800D4584(player->unk94, player->unk94->unk84,
                          player->unk94->unk78, player->unk94->unk58);
            player_setCoords(player, player->unk94->unk78);
            break;
        // Climbing clamp.
        case 5:
            player_getCoords(player, player->unk94->unk78);
            player_getPrevCoords(player, player->unk94->unk84);
            ml_getdiff_vec3f(player->unk94->unk58, player->unk94->unk78,
                          player->unk94->unk84);
            func_800D4584(player->unk94, player->unk94->unk84,
                          player->unk94->unk78, player->unk94->unk58);
            func_80095798(player);
            player_setCoords(player, player->unk94->unk78);
            break;
        // Ledge.
        case 7:
            func_800978A4(player);
            break;
        // Alternate.
        case 8:
            func_80096768(player);
            break;
        // Hit spline (falls through to clear the hit flags).
        case 10:
            _bahitspline_entrypoint_2(player);
        case 2:
        case 6:
            player->unk94->unk54 = 0;
            player->unk94->unk55 = 0;
            player->unk94->unk56 = 0;
    }
    if (func_800C670C(player->unk94->unk0)) {
        water_level = func_800C67D8(player->unk94->unk0);
        player->unk94->touchingWater = player->unk94->unk78[1] < water_level;
    }
    if (func_80096530(player))
        player->unk94->unk56 = 1;
    if (player->unk94->touchingWater &&
        player->unk94->unk78[1] <
            func_800C67D8(player->unk94->unk0) - func_800A0E58(player)) {
        func_80096254(player, 3);

        if (player->unk94->unk56 && baphysics_get_vertical_velocity(player) < 0.0f) {
            baphysics_set_vertical_velocity(player, -1.0f);
        }

    } else if (player->unk94->unk56) {
        func_80096260(player);

        if (baphysics_get_vertical_velocity(player) < 0.0f) {
            if (!(player_getFloorProperties(player) & 0x8000))
                baphysics_set_vertical_velocity(player, -1.0f);
        }

    } else {
        func_80096254(player, 1);
    }
    if (player->unk94->unkA2)
        player_setCoords(player, saved_pos);
    func_800CB870();
    if (player->unk94->unk54) {
        player->unk94->unkA3 = ml_min_i(player->unk94->unkA3 + 1, 3);
    } else {
        player->unk94->unkA3 = 0;
    }
    player_getPrevCoords(player, prev_pos);
    player_getCoords(player, pos);
    ml_getdiff_vec3f(player->unk94->unk90, pos, prev_pos);
    if (player->unk94->unk1C) {
        collisionTri_copy(&player->unk94->unk6C, player->unk94->unk1C);
        player->unk94->unk1C = &player->unk94->unk6C;
    }
    baflag_clear(player, BA_FLAG_1_ON_FLIGHT_PAD);
    baflag_clear(player, BA_FLAG_2_ON_SPRING_PAD);
    if (player->unk94->unk50 && player_isStable(player)) {
        event_sendToActorByMarker(player->unk94->unk50, EVENT_91_ACTOR_STOOD_ON, player->unk184);
    }
}

void func_800961A0(PlayerState* arg0, s32 arg1) {
    arg0->unk94->unkA2 = (u8) arg1;
}

void func_800961AC(PlayerState* arg0, s32 arg1) {
    switch (arg0->unk94->unk9C) {
    case 7:
        func_80097858(arg0);
        break;
    case 0xA:
        _bahitspline_entrypoint_0(arg0);
        break;
    }
    arg0->unk94->unk9C = arg1;
    switch (arg1) {
    case 7:
        func_8009788C(arg0);
        break;
    case 0xA:
        _bahitspline_entrypoint_1(arg0);
        break;
    }
}

void func_80096254(PlayerState* arg0, s32 arg1) {
    arg0->unk94->unkA8 = arg1;
}

void func_80096260(PlayerState* arg0) {
    if (func_800C84B0(player_getFloorProperties(arg0)) == 0x18) {
        func_80096254(arg0, 4);
    } else {
        func_80096254(arg0, 2);
    }
}

void func_800962B0(PlayerState* arg0, s32 arg1) {
    func_800C68D4(arg0->unk94->unk0, arg1);
}

f32 func_800962D4(PlayerState* arg0) {
    f32 sp1C;

    sp1C = player_getCoordVertical(arg0);
    return sp1C - func_800C6784(arg0->unk94->unk0);
}

f32 func_8009630C(PlayerState* arg0) {
    f32 temp;
    f32 sp20;
    f32 sp1C;

    sp1C = player_getCoordVertical(arg0);
    sp20 = func_800C6784(arg0->unk94->unk0);
    return sp1C - ml_max_f(temp = sp20, func_800C67D8(arg0->unk94->unk0));
}

//Get the height of the ground beneath the player's feet
f32 player_getGroundHeight(PlayerState* arg0) {
    return func_800C6784(arg0->unk94->unk0);
}

s32 func_80096388(PlayerState* arg0) {
    return arg0->unk94->unk9C;
}

// func_80096394
void player_getMovementDelta(PlayerState* arg0, f32* arg1) {
    ml_vec3f_copy(arg1, arg0->unk94->unk90);
}

// func_800963C0
void player_getFloorNormal(PlayerState* arg0, f32 arg1[3]) {
    func_800C675C(arg0->unk94->unk0, arg1);
}

f32 player_getSlopeAngle(PlayerState* arg0) {
    f32 sp1C[3];

    player_getFloorNormal(arg0, sp1C);
    return ml_acosf_deg(sp1C[1]);
}

s32 func_8009640C(PlayerState* arg0) {
    ba_unknown_94_s* temp_v1;
    s32 var_v0;

    temp_v1 = arg0->unk94;
    var_v0 = (u32)temp_v1->unk18[0] < 1;
    if (var_v0 != 0) {
        var_v0 = temp_v1->unk56 != 0;
        return temp_v1->unk56 != 0;
    }
#ifdef AVOID_UB
    return var_v0;
#endif
}

s32 func_80096434(PlayerState* arg0) {
    return arg0->unk94->unk6C.flags;
}

// func_80096440
void player_getWallTouchNormal(PlayerState* arg0, f32* arg1) {
    ml_vec3f_copy(arg1, arg0->unk94->unk44);
}

// func_8009646C
void player_getWallTouchVertices(PlayerState* arg0, f32 arg1[3][3]) {
    s32 i;

    for (i = 0; i < 3; i++) {
        ml_vec3f_copy(arg1[i], arg0->unk94->unk20[i]);
    }
}

s32 func_800964D0(PlayerState* arg0) {
    return arg0->unk94->unkA8;
}

//Get the water level beneath or above the player
f32 player_getWaterHeight(PlayerState* arg0) {
    return func_800C67D8(arg0->unk94->unk0);
}

s32 player_atWaterSurface(PlayerState* arg0) {
    return arg0->unk94->atSurface;
}

// func_8009650C
s32 player_touchingWall(PlayerState* arg0) {
    return (s32) arg0->unk94->unk55;
}

s32 func_80096518(PlayerState* arg0) {
    return (s32) arg0->unk94->unk56;
}

s32 player_touchingWater(PlayerState* arg0) {
    return arg0->unk94->touchingWater;
}

s32 func_80096530(PlayerState* arg0) {
    return arg0->unk94->unkA3 == 3;
}

s32 func_80096544(PlayerState* arg0) {
    return func_800C670C(arg0->unk94->unk0);
}

s32 func_80096568(PlayerState* arg0, s32 arg1) {
    return arg1 == (collisions_getFloorProperties(arg0->unk94->unk0) & 0x1F00);
}

s32 player_floorHasGivenProperty(PlayerState* arg0, s32 arg1) {
    return collisions_getFloorProperties(arg0->unk94->unk0) & arg1;
}

s32 func_800965C8(PlayerState* arg0) {
    return arg0->unk94->unkA4;
}

// func_800965D4
ActorMarker* player_getFloorMarker(PlayerState* arg0) {
    return arg0->unk94->unk50;
}

void func_800965E0(PlayerState* arg0, void* arg1) {
    func_800C67F8(arg0->unk94->unk0, arg1);
}

// func_80096604
void player_getFloorVertices(PlayerState* arg0, f32 arg1[3][3]) {
    func_800C6840(arg0->unk94->unk0, arg1);
}

s32 player_getFloorProperties(PlayerState* arg0) {
    return collisions_getFloorProperties(arg0->unk94->unk0);
}

s32 func_8009664C(PlayerState* arg0) {
    return func_800C674C(arg0->unk94->unk0);
}

struct ModelBin *func_80096670(PlayerState* arg0) {
    return func_800C67C8(arg0->unk94->unk0);
}

s32 func_80096694(PlayerState* a0)
{
    return func_800C84B0(player_getFloorProperties(a0));
}

s32 func_800966BC(PlayerState* arg0) {
    return func_800C67E0(arg0->unk94->unk0);
}

CollisionTri *func_800966E0(PlayerState* arg0) {
    return func_800C67E8(arg0->unk94->unk0);
}

void func_80096704(PlayerState* arg0) {
    func_800C5B84(arg0->unk94->unk0);
}

void func_80096728(PlayerState* arg0) {
    if (arg0->unk94->unk0 != 0) {
        arg0->unk94->unk0 = func_800C5BC4(arg0->unk94->unk0);
    }
}

void func_80096768(PlayerState* arg0) {
    f32 sp1C[3];

    player_getCoords(arg0, sp1C);
    func_800D4D5C(sp1C, arg0->unk94);
}

void func_8009679C(PlayerState* arg0) {
    func_800C68DC(arg0->unk94->unk0);
}
