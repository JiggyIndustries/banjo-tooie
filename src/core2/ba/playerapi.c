#include "ba/playerapi.h"

typedef struct {
    /* 0x00 */ s32 size;
    /* 0x04 */ s32 (*getSize)(void);
} BaModuleEntry;

extern s32 _baalarm_get_size(void);
extern s32 _baattach_entrypoint_0(void);
extern s32 func_8008E4B0(void);
extern s32 _bababykaz_entrypoint_0(void);
extern s32 func_8008ED80(void);
extern s32 _baboost_entrypoint_0(void);
extern s32 func_80090B90(void);
extern s32 func_80090E40(void);
extern s32 _babuzz_entrypoint_0(void);
extern s32 func_800A3B70(void);
extern s32 baenablemask_getStructSize(void);
extern s32 func_80091EA0(void);
extern s32 func_80092010(void);
extern s32 _baduo_entrypoint_0(void);
extern s32 _badust_entrypoint_0(void);
extern s32 func_80094340(void);
extern s32 _baeggcursor_entrypoint_0(void);
extern s32 _baeggsetup_entrypoint_0(void);
extern s32 func_80094E70(void);
extern s32 func_80094F80(void);
extern s32 _baflameline_entrypoint_0(void);
extern s32 _baflamethrower_entrypoint_0(void);
extern s32 _bafly_entrypoint_0(void);
extern s32 _bafpctrl_entrypoint_0(void);
extern s32 func_80095790(void);
extern s32 func_800967C0(void);
extern s32 func_800A3040(void);
extern s32 _bainvisible_entrypoint_0(void);
extern s32 func_80098210(void);
extern s32 _bakaztorpedo_entrypoint_0(void);
extern s32 func_800A21C0(void);
extern s32 func_800995B0(void);
extern s32 _bamoveledge_entrypoint_0(void);
extern s32 _bamum_entrypoint_0(void);
extern s32 func_8009BD30(void);
extern s32 _bapackctrl_entrypoint_0(void);
extern s32 bapitch_getStructSize(void);
extern s32 func_80098530(void);
extern s32 _bapulse_entrypoint_0(void);
extern s32 _bareact_entrypoint_0(void);
extern s32 func_8009CC10(void);
extern s32 func_8009CF90(void);
extern s32 _basetup_entrypoint_0(void);
extern s32 func_8009D3D0(void);
extern s32 func_800A1960(void);
extern s32 _bashoes_entrypoint_0(void);
extern s32 _basnowball_entrypoint_0(void);
extern s32 func_8009E130(void);
extern s32 _baspin_entrypoint_0(void);
extern s32 _basquash_entrypoint_0(void);
extern s32 func_800A26B0(void);
extern s32 bastick_getStructSize(void);
extern s32 _basub_entrypoint_0(void);
extern s32 _baswim_entrypoint_0(void);
extern s32 _batranslate_entrypoint_0(void);
extern s32 _bavan_entrypoint_0(void);
extern s32 _bawandglow_entrypoint_0(void);
extern s32 _bawasher_entrypoint_0(void);
extern s32 _bawobble_entrypoint_0(void);

BaModuleEntry D_801235D0[86] = {{-1, _baalarm_get_size}, {-1, baanim_get_size}, {-1, _baattach_entrypoint_0}, {-1,
    func_8008E4B0}, {-1, _bababykaz_entrypoint_0}, {-1, _babackpack_get_size}, {-1,
    func_8008ED80}, {-1, _babee_entrypoint_0}, {-1, func_800908A0}, {-1, _baboost_entrypoint_0},
    {-1, _babounce_entrypoint_0}, {-1, func_80090B90}, {-1, func_80090E40}, {-1,
    _babuzz_entrypoint_0}, {-1, func_800A3B70}, {-1, bastatetimerList_getSize}, {-1,
    bakey_getStructSize}, {-1, _bacough_entrypoint_0}, {-1, baenablemask_getStructSize}, {-1,
    func_80091EA0}, {-1, func_80092010}, {-1, _badrone_entrypoint_0}, {-1, _baduo_entrypoint_0},
    {-1, _badust_entrypoint_0}, {-1, _baeggaim_entrypoint_0}, {-1, func_80094340},
    {-1, _baeggcursor_entrypoint_0}, {-1, _baeggfire_entrypoint_0}, {-1, _baeggsetup_entrypoint_0},
    {-1, func_80094E70}, {-1, func_80094F80}, {-1, bafalldamage_getStructSize}, {-1, baflag_getStuctSize},
    {-1, _baflameline_entrypoint_0}, {-1, _baflamethrower_entrypoint_0}, {-1, _bafly_entrypoint_0},
    {-1, _bafpctrl_entrypoint_0}, {-1, func_80095790}, {-1, func_800967C0}, {-1,
    _bahold_entrypoint_0}, {-1, func_800A3040}, {-1, bainput_getStructSize}, {-1,
    _bainvisible_entrypoint_0}, {-1, func_80098210}, {-1, _bakaztorpedo_entrypoint_0},
    {-1, func_800A21C0}, {-1, func_80098BA0}, {-1, func_80098890}, {-1, func_800995B0},
    {-1, func_8009AD70}, {-1, baphysics_getStructSize}, {-1, _bamoveledge_entrypoint_0}, {-1,
    _bamum_entrypoint_0}, {-1, func_8009BD30}, {-1, _bapackctrl_entrypoint_0}, {-1,
    bapitch_getStructSize}, {-1, func_80098530}, {-1, func_8009C030}, {-1, _bapulse_entrypoint_0},
    {-1, _bareact_entrypoint_0}, {-1, func_8009CC10}, {-1, baroll_getStructSize},
    {-1, yaw_size}, {-1, func_8009CF90}, {-1, _basetup_entrypoint_0}, {-1, func_8009D3D0},
    {-1, func_800A1960}, {-1, _bashoes_entrypoint_0}, {-1, _basnowball_entrypoint_0},
    {-1, func_8009E130}, {-1, _baspin_entrypoint_0}, {-1, _basquash_entrypoint_0},
    {-1, bs_getStructSize}, {-1, func_800A26B0}, {-1, bastick_getStructSize}, {-1, func_8009F300},
    {-1, _basub_entrypoint_0}, {-1, _baswim_entrypoint_0}, {-1, func_800A06E0}, {-1,
    _batimer_get_size}, {-1, _batranslate_entrypoint_0}, {-1, _bavan_entrypoint_0},
    {-1, _bawandglow_entrypoint_0}, {-1, _bawasher_entrypoint_0}, {-1, func_800A0E50},
    {-1, _bawobble_entrypoint_0}};

void player_destroy(PlayerState* self)
{
    func_80098E64(self);
    heap_free(self);
}

int func_800F38A8(PlayerState* self, s32 arg1)
{
    return ((arg1 & 4) && func_800F40EC(self) == 2)
        || ((arg1 & 2) && func_800F40EC(self) == 1)
        || ((arg1 & 1) && player_movementGroup(self) == 0xA);
}

s32 func_800F3930(PlayerState* arg0, s32 arg1, s32 arg2)
{
    s32 sp24;

    sp24 = func_800F38A8(arg0, arg2);
    if (func_800F9184() != 0)
    {
        return 0;
    }
    if (func_800F6774(arg0->unk184) == 0)
    {
        return 0;
    }
    if (func_800F6CC8(arg0->unk184) != 0)
    {
        return 0;
    }
    if (func_8008EF3C(arg0, NULL) == 0x13)
    {
        return 0;
    }
    if ((player_isStable(arg0) == 0) && (sp24 == 0))
    {
        return 0;
    }
    if (character_includedInTransformMask(arg0->unk184, ALLOW_CLOCKWORK | ALLOW_GOLDENGOLIATH) != 0)
    {
        return 0;
    }
    if (character_includedInTransformMask(arg0->unk184, arg1) == 0)
    {
        return 0;
    }
    if (baflag_isTrue(arg0, 0x3F) != 0) {
        return 0;
    }
    if (bs_stateHasFlag(arg0, bs_getCurrentState(arg0), 0x20) != 0)
    {
        return 0;
    }
    if (demo_isActive() != 0)
    {
        return 0;
    }
    return 1;
}

s32 func_800F3A78(PlayerState* self, s32 arg1, s32 arg2)
{
    s32 sp24;

    if (func_800F3930(self, arg1, arg2) == 0)
    {
        return 0;
    }
    if (bs_currentStateHasFlag(self, 0x8000) != 0)
    {
        return 0;
    }
    sp24 = func_800F38A8(self, arg2);
    if ((bastick_distance(self) != 0.0f) && (sp24 == 0))
    {
        return 0;
    }
    if (func_800F5FA8(self->unk184) == 0)
    {
        return 0;
    }
    if (demo_isActive() != 0)
    {
        return 0;
    }
    return 1;
}

f32 func_800F3B3C(PlayerState* self, f32* arg1, s32 arg2)
{
    s32* sp1C;

    func_8009E154(self, arg2, arg1);
    func_8008E9B8(self, &sp1C);
    return (f32)sp1C[arg2];
}

f32 func_800F3B90(PlayerState* self, f32* arg1)
{
    return func_800F3B3C(self, arg1, 0);
}

void player_getCoords_Dupe(PlayerState* self, f32* arg1)
{
    player_getCoords(self,arg1);
}

void func_800F3BD0(PlayerState* self, s32 arg1, f32 arg2[3])
{
    switch (arg1)
    {
        case 1:
            func_80092D44(self, arg2);
            break;
        case 2:
            func_80092E5C(self, arg2);
            break;
        case 3:
            func_80092C00(self, arg2);
            break;
        case 4:
            func_80092C24(self, arg2);
            break;
        case 6:
            func_80092C48(self, arg2);
            break;
        case 5:
            player_getCoords(self, arg2);
            switch (player_getTransformation(self))
            {
                case TRANSFORM_2_SNOWBALL:
                    arg2[1] += 85.0f;
                    break;
                case TRANSFORM_F_DETONATOR:
                    arg2[1] += 90.0f;
                    break;
                case TRANSFORM_6_BEE:
                    arg2[1] += 85.0f;
                    break;
                case TRANSFORM_7_WASHING_MACHINE:
                    arg2[1] += 130.0f;
                    break;
                case TRANSFORM_E_GOLDEN_GOLIATH:
                    arg2[1] += 575.0f;
                    break;
                case TRANSFORM_10_VAN:
                    arg2[1] += 130.0f;
                    break;
                case TRANSFORM_C_SUB:
                    arg2[1] += 45.0f;
                    break;
                case TRANSFORM_11_CLOCKWORK:
                    arg2[1] += 40.0f;
                    break;
                case TRANSFORM_12_T_REX_SMALL:
                    arg2[1] += 130.0f;
                    break;
                case TRANSFORM_13_T_REX_LARGE:
                    arg2[1] += 400.0f;
                    break;
                case TRANSFORM_B_KAZOOIE:
                    arg2[1] += 55.0f;
                    break;
                case TRANSFORM_1_BK:
                    if (func_800F40EC(self) == 2 || func_800F6720(self->unk184))
                    {
                        arg2[1] += 70.0f;
                    }
                    else
                    {
                        arg2[1] += 100.0f;
                    }
                    break;
                default:
                    arg2[1] += 100.0f;
                    break;
            }
            break;
        case 7:
            func_80092DC0(self, arg2);
            break;
        case 8:
            player_getOlderCoords(self, arg2);
            break;
        case 9:
            func_80092D9C(self, arg2);
            break;
        case 0:
        default:
            player_getCoords_Dupe(self, arg2);
            break;
    }
}

// func_800F3E84
void player_getRotation(PlayerState* self, f32 arg1[3])
{
    arg1[0] = bapitch_get(self);
    arg1[1] = yaw_get(self);
    arg1[2] = baroll_get(self);
}

// func_800F3ED0
s32 player_movementGroup(PlayerState* self)
{
    BanjoStateId state;

    state = bs_getCurrentState(self);
    if (baflag_isTrue(self, BA_FLAG_1B_TRANSFORMING))
    {
        return 0xD;
    }
    if (baflag_isTrue(self, BA_FLAG_17_FIRST_PERSON_VIEW))
    {
        return 4;
    }
    if (bs_getStateType(self, state) == BS_STATETYPE_9_FLYING)
    {
        return 0xA;
    }
    if (bs_getStateType(self, state) == BS_STATETYPE_12_BANSACK)
    {
        return 0xC;
    }
    if (bs_getStateType(self, state) == BS_STATETYPE_13_BANSHACK)
    {
        return 0xE;
    }
    if (bs_getStateType(self, state) == BS_STATETYPE_8_STILT)
    {
        return 9;
    }
    if (bs_getStateType(self, state) == BS_STATETYPE_A_CLIMB)
    {
        return 5;
    }
    if (baflag_isTrue(self, BA_FLAG_9))
    {
        return 1;
    }
    if (bs_currentStateHasFlag(self, 0x80))
    {
        switch (_bashoes_entrypoint_1(self))
        {
            case SHOETYPE_TURBO_TRAINER:
                return 6;
            case SHOETYPE_CLAW_CLAMBER:
                return 0x10;
            case SHOETYPE_SPRINGY_STEP:
                return 0xF;
        }
    }
    switch (state)
    {
        case 0xE:
        case 0x34:
        case 0x3C:
        case 0x3F:
        case BS_STATE_41_FALL_DEATH:
        case 0x44:
        case 0x120:
            return 1;
        case BS_STATE_1A_WONDERWING_START:
        case BS_STATE_1B_WONDERWING_IDLE:
        case BS_STATE_1C_WONDERWING_WALK:
        case BS_STATE_1D_WONDERWING_JUMP:
        case BS_STATE_1E_WONDERWING_EXIT:
        case 0xA4:
        case 0xA5:
            return 3;
        case BS_STATE_8_TTROT_JUMP:
        case 0x15:
        case BS_STATE_16_TTROT_WALK:
        case BS_STATE_17_TTROT_EXIT:
        case 0x45:
            if (bastatetimer_isActive(self, BA_STATE_TIMER_ID_3_TURBO_TALON))
            {
                return 6;
            }
            return 8;
        case 0xB:
            return 2;
        default:
            if (func_8008EF3C(self, NULL))
            {
                return 0xB;
            }
            return 0;
    }
}

s32 func_800F40EC(PlayerState* self)
{
    BanjoStateId state;
    f32 waterHeight;

    state = bs_getCurrentState(self);
    if (player_getTransformation(self) == TRANSFORM_C_SUB)
    {
        if (func_80096544(self) == 0)
        {
            return 0;
        }
        waterHeight = player_getWaterHeight(self);
        if (waterHeight - player_getGroundHeight(self) < 50.0f)
        {
            return 0;
        }
    }
    if (bs_stateHasFlag(self, state, 1) || bs_stateHasFlag(self, state, 0x40000))
    {
        return 1;
    }
    if (state == BS_STATE_5_JUMP)
    {
        if (_bsjump_entrypoint_16(self))
        {
            return 1;
        }
        return 0;
    }
    if (bs_stateHasFlag(self, state, 2))
    {
        return 2;
    }
    return 0;
}

void func_800F4200(PlayerState* self, f32 arg1[3])
{
    f32 pos[3];
    f32 sp18[3];

    player_getCoords(self, pos);
    func_8009C1CC(self, sp18);
    ml_vec3f_sum(arg1, pos, sp18);
}

s32 func_800F4244(PlayerState* self)
{
    return self->unk17C;
}

s32 func_800F424C(PlayerState* self)
{
    s32 index;
    s32 sp20;
    s32 isClockwork;

    if (self->unk17C == 0)
    {
        return 0;
    }
    if (bs_currentStateHasFlag(self, 4) != 0)
    {
        return 0;
    }
    if (bs_currentStateHasFlag(self, 0x2000) != 0)
    {
        return 0;
    }
    if (bs_isUncontrolled(self) != 0)
    {
        return 0;
    }
    if (func_8008E974(self) == 0)
    {
        return 0;
    }
    if (func_800F8004(self->unk184) != 0)
    {
        return 0;
    }
    if (func_8008DAA8(self) == 0)
    {
        index = character_getActiveIndex();
        if (index != -1)
        {
            isClockwork = character_getTransform(index) == TRANSFORM_11_CLOCKWORK;
            sp20 = func_800F6D24(index);
            if (isClockwork && sp20)
            {
                return 0;
            }
        }
    }
    return 1;
}

s32 func_800F4354(s32 arg0)
{
    if (D_801235D0[arg0].size >= 0)
    {
        return D_801235D0[arg0].size;
    }
    D_801235D0[arg0].size = D_801235D0[arg0].getSize();
    return D_801235D0[arg0].size;
}

PlayerState* func_800F43A8(s32 arg0)
{
    s32 offset;
    PlayerState* self;
    u32 i;
    s32 size;

    offset = sizeof(PlayerState);
    self = heap_alloc(sizeof(PlayerState));
    for (i = 0; i < 0x56; i++)
    {
        size = func_800F4354(i);
        offset += size + ((size % 4) ? 4 - (size % 4) : 0);
        self = heap_realloc(self, offset);
    }
    bzero(self, offset);
    offset = sizeof(PlayerState);
    for (i = 0; i < 0x56; i++)
    {
#ifdef NON_MATCHING
        ((u8 **) self)[i] = (u8 *) self + offset;
#else
        *(u8 **)((u8 *) self + (i << 2)) = (u8 *) self + offset;
#endif
        size = func_800F4354(i);
        offset += size + ((size % 4) ? 4 - (size % 4) : 0);
    }
    self->unk180 = 0;
    self->unk184 = arg0;
    func_80098C48(self);
    func_800F44DC(self, 1);
    return self;
}

void func_800F44DC(PlayerState* self, s32 arg1)
{
    self->unk17C = arg1;
    func_8010F9C0(func_800A4C88(self), arg1 ? 2 : 1);
}

void func_800F4524(PlayerState* self, s32 arg1)
{
    self->unk180 = arg1;
}

void func_800F452C(PlayerState* self, f32* arg1)
{
    func_8009C0BC(self, arg1);
    func_80095C94(self);
    func_800A10A0(self);
    func_800A4030(self);
    func_800A4B08(self);
    func_800A380C(self);
}

void func_800F457C(PlayerState* arg0, s32 arg1)
{
	if (arg1 == 0) {
		func_8009CCA4(arg0);
		return;
	}
	func_8009CCFC(arg0,arg1);
}

void func_800F45B0(PlayerState* self, s32 arg1, f32* arg2)
{
    func_8009CCFC(self, arg1);
    func_8009CD70(self, arg2);
}

// func_800F45E0
void player_setRotation(PlayerState* self, f32 arg1[3])
{
    bapitch_setIdeal(self, arg1[0]);
    yaw_setIdeal(self, arg1[1]);
    baroll_setIdeal(self, arg1[2]);
    bapitch_applyIdeal(self);
    yaw_applyIdeal(self);
    baroll_applyIdeal(self);
}

void func_800F4648(PlayerState* self, f32 arg1[3])
{
    f32 pos[3];
    f32 diff[3];

    player_getCoords(self, pos);
    ml_getdiff_vec3f(diff, arg1, pos);
    func_8009C1F8(self, diff);
}

void player_update(PlayerState* self)
{
    if ((self->unk17C != 0) && (self->unk180 == 0) && (func_800EA09C() == 2))
    {
        player_updateComponents(self);
    }
}

PlayerState* player_defrag(PlayerState* self)
{
    s32 i;
    s32 diff;
    PlayerState* old;

    func_80099544(self);
    old = self;
    self = defrag(self);
    if (old == self)
    {
        return self;
    }
    diff = (u8 *) self - (u8 *) old;
    for (i = 0; i < 0x56; i++)
    {
#ifdef NON_MATCHING
        ((u8 **) self)[i] += diff;
#else
        *(intptr_t *)((intptr_t) self + (i << 2)) += diff;
#endif
    }
    return self;
}
