#include "ch/kingjinjobits.h"

void func_80800354_chkingjinjobits(Actor* arg0);
void func_80800744_chkingjinjobits(Actor* arg0, s32 arg1, s32 arg2);

void func_80800014_chkingjinjobits(Actor* arg0);
void func_8080000C_chkingjinjobits(Actor *arg0);
s32 func_8080029C_chkingjinjobits(Actor* arg0, s32 msg, s32 arg2);

ActorData D_80800A80_chkingjinjobits = {MARKER_158_GENERIC, PROP_4EB_KING_JINJO_BITS, 0, 1, NULL, func_80800014_chkingjinjobits, func_80105834, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_8080000C_chkingjinjobits,
    actor_new, {{-32768, 9730}}, func_8080029C_chkingjinjobits, NULL};
f32 D_80800AC8_chkingjinjobits[3] = {0.0f, 1.8e+03f, 0.0f};

ActorData* chkingjinjobits_entrypoint_0(void)
{
    return &D_80800A80_chkingjinjobits;
}
void func_8080000C_chkingjinjobits(Actor *arg0)
{
}

void func_80800014_chkingjinjobits(Actor* arg0)
{
    s32 sp24;
    s32 sp20;

    switch (arg0->unk70_10) {
        case 2:
            if (func_8010D23C() && func_8010C500(arg0)) {
                flag_setValueTrue(FLAG_367_JIGGYWIGGY_TEMPLE_OVER_THERE_CUTSCENE);
                // Flags 0x44 include 0x40, so L+R+B can't skip it.
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1537_DIALOG_JIGGYWIGGY_TEMPLE_INTRO, 0x44, 0, ZOOMBOX_SPRITE_97_JIGGYWIGGY);
                _capod_entrypoint_13(arg0->unk0, 0, 9, 0x10);
                func_80101FDC(arg0, 1);
            }
            break;

        case 3:
            if (arg0->unk64_19 && arg0->unk64_20) {
                func_800F82D4(character_getActiveIndex(), 0);
                _capod_entrypoint_14();
                _glcutDll_entrypoint_0();
                _glcutDll_entrypoint_7(0x18E);
                _glcutDll_entrypoint_22(0x68);
                _glcutDll_entrypoint_12(1);
                _glcutDll_entrypoint_16();
            }
            break;

        case 4:
            if (flag_getValue(FLAG2_67A_CS_JINGALING_PALACE_DRAIN_STARTED)) {
                func_800BF744(3, 1);
                flag_setValueTrue(FLAG_360_JINGALING_LIFE_SAPPED);
                func_80101FDC(arg0, 5);
            }
            break;

        case 5:
            sp24 = timer_reachedZero(&arg0->unk58);
            _glid_entrypoint_0(func_800BEA88(0), 1, (GlIdRunFunc) _chkingjinjobits_entrypoint_1, arg0->unk0);
            if (sp24) {
                func_800BF744(3, 0);
                actor_mark_delete(arg0);
            }
            break;

        case 6:
            if (flag_getValue(FLAG2_67B_CS_JINGALING_PALACE_FIX_STARTED)) {
                func_80101FDC(arg0, 7);
                func_800BF744(3, 1);
            }
            _glid_entrypoint_0(func_800BEA88(0), 1, (GlIdRunFunc) _chkingjinjobits_entrypoint_1, arg0->unk0);
            break;

        case 7:
            sp20 = timer_reachedZero(&arg0->unk58);
            _glid_entrypoint_0(func_800BEA88(0), 1, (GlIdRunFunc) _chkingjinjobits_entrypoint_1, arg0->unk0);
            if (sp20) {
                func_800BF744(1, 1);
                func_800BF744(2, 0);
                func_800BF744(3, 0);
                flag_setValueFalse(FLAG_360_JINGALING_LIFE_SAPPED);
                flag_setValueTrue(FLAG_03B_KING_JINGALING_REVIVED);
                flag_setValueFalse(FLAG_1A5_DIALOG_JV_KING_JINGALING);
                actor_mark_delete(arg0);
            }
            break;
    }
}

s32 func_8080029C_chkingjinjobits(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_95_ACTOR_SPAWNED:
            func_80800354_chkingjinjobits(arg0);
            break;

        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_80800744_chkingjinjobits(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case EVENT_32_PLAYER_GOTO_DONE:
            arg0->unk64_20 = TRUE;
            func_800F82D4(character_getActiveIndex(), 1);
            break;

        case EVENT_0B_CAMERA_PATH_ENDED:
            if (map_getCurrent() == MAP_14F_IOH_WOODED_HOLLOW) {
                actor_mark_delete(arg0);
            }
            return 3;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_80800354_chkingjinjobits(Actor* arg0)
{
    s32 keep;
    s32 lifeSapped;
    s32 towerFinished;
    s32 collected;
    s32 flags;
    MarkerRecord record;
    s32 player;

    keep = FALSE;
    lifeSapped = flag_getValue(FLAG_360_JINGALING_LIFE_SAPPED);
    towerFinished = flag_getValue(FLAG_03B_KING_JINGALING_REVIVED);
    collected = collectable_isCollected(JIGGY_5A_IOH_JV_KING_JINGALING_INTRO, TYPE_1_JIGGY);
    switch (map_getCurrent()) {
        case MAP_142_JV_JINJO_VILLAGE:
            if (_glcutDll_entrypoint_19(0x66)) {
                flags = 0x900;
                if (func_800EA364() == MAP_143_JV_BOTTLES_HOUSE) {
                    flags = 0x2900;
                }
                _capod_entrypoint_13(arg0->unk0, 0, 0x4B, flags);
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_154D_DIALOG_KING_JINGALING_PALACE_INTRO, 0x44, 0, ZOOMBOX_SPRITE_AE_KING_JINGALING);
                keep = TRUE;
            } else if (!func_800DB9B0() && !lifeSapped && !towerFinished && map_getCurrentExit() == 1 && collected) {
                player = character_getActiveIndex();
                _subaddiemarker_entrypoint_1(arg0, PROP_154_POINT_A_UNKNOWN, 0x32, &record, 1);
                func_800F497C(player);
                func_800F49A8(player, 1);
                func_800F49D4(player, actor_sendGotoDone, arg0->unk0);
                func_800F4A58(player, record.position, 200.0f);
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_154C_DIALOG_LEAVE_KING_JINGALING_PALACE, 0x44, 0, ZOOMBOX_SPRITE_AE_KING_JINGALING);
                func_80101FDC(arg0, 3);
                _capod_entrypoint_13(arg0->unk0, 0, 0x4C, 0x2030);
                keep = TRUE;
            }
            func_800BF744(1, !lifeSapped);
            func_800BF744(2, lifeSapped);
            func_800BF744(3, 0);
            break;

        case MAP_145_JV_GREEN_JINJO_HOUSE:
        case 0x146:
        case 0x147:
        case 0x148:
        case 0x149:
        case 0x14A:
        case 0x14B:
        case 0x14C:
        case 0x14D:
        case 0x14E:
            if (!collected && !func_800DB9B0() && !flag_getAndSetValue(FLAG2_67D_DIALOG_JV_KING_JINGALING_EMPTY_HOUSE, 1)) {
                keep = TRUE;
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_1536_DIALOG_KING_JINGALING_EMPTY_HOUSE, 0xE, 0, ZOOMBOX_SPRITE_AE_KING_JINGALING);
            }
            break;

        case MAP_14F_IOH_WOODED_HOLLOW:
            keep = !flag_getValue(FLAG_367_JIGGYWIGGY_TEMPLE_OVER_THERE_CUTSCENE);
            func_80101FDC(arg0, 2);
            _subaddieDll_entrypoint_1(arg0);
            break;

        case MAP_190_CS_JINGALING_PALACE_DRAIN:
            keep = TRUE;
            func_80101FDC(arg0, 4);
            arg0->unk6C_0 = 0;
            arg0->unk58 = 12.0f;
            func_800BF744(1, 0);
            func_800BF744(2, 1);
            func_800BF744(3, 1);
            break;

        case MAP_198_CS_JINGALING_PALACE_FIX:
            keep = TRUE;
            func_80101FDC(arg0, 6);
            arg0->unk6C_0 = 1;
            arg0->unk58 = 12.0f;
            func_800BF744(1, 0);
            func_800BF744(2, 1);
            func_800BF744(3, 1);
            break;

        case MAP_160_CK_GUN_CHAMBER:
            if (map_getCurrentExit() == 4) {
                keep = TRUE;
                _capod_entrypoint_2(arg0->unk0, 0x15, 0x2000);
                _capod_entrypoint_8(1);
                _gcdialogcamera_entrypoint_8();
                _capod_entrypoint_7(5, 1);
                _subaddiedialog_entrypoint_11(arg0->unk0, ASSET_14D7_DIALOG_BANJO_CK_GUN_CHAMBER_AFTER_CREDITS, 0xC, 0, ZOOMBOX_SPRITE_22_GRUNTY);
                func_80101FDC(arg0, 8);
            }
            break;
    }
    if (!keep) {
        actor_mark_delete(arg0);
    }
}

void func_80800744_chkingjinjobits(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case ASSET_1536_DIALOG_KING_JINGALING_EMPTY_HOUSE:
            _glcutDll_entrypoint_6(MAP_142_JV_JINJO_VILLAGE, 0x66);
            break;

        case ASSET_154C_DIALOG_LEAVE_KING_JINGALING_PALACE:
            arg0->unk64_19 = TRUE;
            break;

        case ASSET_14D7_DIALOG_BANJO_CK_GUN_CHAMBER_AFTER_CREDITS:
            _capod_entrypoint_3(0);
            actor_mark_delete(arg0);
            break;
    }
}

void chkingjinjobits_entrypoint_1(s32 arg0, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* arg4)
{
    Actor* actor;
    Vtx* end;
    f32 radius;
    f32 pos[3];
    f32 dist;
    f32 alpha;

    actor = actorList_getFromMarker(arg4);
    if (actor->unk6C_0) {
        radius = func_800F12D4(actor->unk58, 0.0f, 12.0f, 10.0f, 3000.0f);
    } else {
        radius = func_800F12D4(actor->unk58, 0.0f, 12.0f, 3000.0f, 10.0f);
    }
    for (end = src + count; src < end; src++, dst++) {
        ml_vec3s_to_vec3f(pos, src->v.ob);
        dist = ml_vec3f_distance(pos, D_80800AC8_chkingjinjobits);
        if (dist < radius) {
            dst->v.cn[3] = 0;
        } else if (radius + 200.0f < dist) {
            dst->v.cn[3] = 0xFF;
        } else {
            alpha = ml_map_f(dist - radius, 0.0f, 200.0f, 0, 255.0f);
            dst->v.cn[3] = alpha;
        }
    }
}
