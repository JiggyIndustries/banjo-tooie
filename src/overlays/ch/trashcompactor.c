#include "ch/trashcompactor.h"

typedef struct {
    /* 0x00 */ f32 home[3];
    /* 0x0C */ u8 pad0C[4];
    /* 0x10 */ f32 target[3];
    /* 0x1C */ f32 height;
} TrashCompactorData;

#define TRASHCOMPACTOR_DATA(a) ((TrashCompactorData*)(a)->actorData)

extern ActorAnimation D_8011A270[];
extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);

void func_808000BC_chtrashcompactor(Actor* this);
void func_80800030_chtrashcompactor(Actor* this);
s32 func_80800684_chtrashcompactor(Actor* this, s32 msg, s32 arg2);
void func_808007A4_chtrashcompactor(Actor* this);
s32 func_808007DC_chtrashcompactor(Actor* this, s32 msg, s32 arg2);
void func_8080081C_chtrashcompactor(Actor* this);

ActorData D_808008D0_chtrashcompactor = {MARKER_319_GI_TRASH_COMPACTOR, PROP_3B4_GI_TRASH_COMPACTOR, ASSET_746_MODEL_GI_TRASH_COMPACTOR, 1, NULL, func_808000BC_chtrashcompactor, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 1024}}, NULL, NULL, 0, 0, func_80800030_chtrashcompactor,
    actor_new, {{-32760, 1042}}, func_80800684_chtrashcompactor, NULL};
ActorData D_80800918_chtrashcompactor = {MARKER_31A_GI_TRASH_COMPACTOR_PART, PROP_3B5_GI_TRASH_COMPACTOR_PART, ASSET_747_MODEL_GI_TRASH_COMPACTOR_PART, 1, NULL, func_80102EC0, func_80105834, actor_draw, 0, 0, 0.0f,
    0, 0, {{0, 1028}}, NULL, NULL, 0, 0, NULL, actor_new, {{-32760, 2066}}, NULL,
    NULL};
ActorData D_80800960_chtrashcompactor = {MARKER_343_SWITCH, PROP_3B6_TRASH_COMPACTOR_BANJO_SWITCH, ASSET_7B8_MODEL_BANJO_SWITCH, 1, D_8011A270, _chswitch_update, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{16384, 2056}}, NULL, NULL, 0, 0, func_808007A4_chtrashcompactor,
    actor_new, {{-32760, 11282}}, func_808007DC_chtrashcompactor, NULL};
ActorData D_808009A8_chtrashcompactor = {MARKER_0AC_DOOR, PROP_3B7_GI_TRASH_COMPACTOR_DOOR, ASSET_7A3_MODEL_GI_TRASH_COMPACTOR_DOOR, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{2, 2048}}, NULL, NULL, 0, 0, func_8080081C_chtrashcompactor,
    actor_new, {{-32760, 9234}}, _chdoor_eventHandler, NULL};
f32 D_808009F0_chtrashcompactor[3] = {0.0f, 1e+03f, 0.0f};
s16 D_808009FC_chtrashcompactor[8] = {19, SFX_4CE_SLAM, 13, 192, 217, 24, 2, 0};
s16 D_80800A0C_chtrashcompactor[18] = {19, SFX_4DC_SIZZLING_NOISE, 12, 0, 217, 332, 281, 21, 0, 217, 51, 2, 0, 0, 0, 0, 0, 0};

ActorData* chtrashcompactor_entrypoint_0(void)
{
    return &D_808008D0_chtrashcompactor;
}
ActorData* chtrashcompactor_entrypoint_1(void)
{
    return &D_80800918_chtrashcompactor;
}
ActorData* chtrashcompactor_entrypoint_2(void)
{
    return &D_80800960_chtrashcompactor;
}
ActorData* chtrashcompactor_entrypoint_3(void)
{
    return &D_808009A8_chtrashcompactor;
}
void func_80800030_chtrashcompactor(Actor* this)
{
    s32 color[3];

    ml_vec3f_copy(TRASHCOMPACTOR_DATA(this)->home, this->position);
    ml_vec3f_copy(TRASHCOMPACTOR_DATA(this)->target, this->position);
    TRASHCOMPACTOR_DATA(this)->target[1] = 0.0f;
    if (this->unk74_7 == 0x32) {
        *(s32*)&this->unk50 = 0x8000000;
    } else {
        *(s32*)&this->unk50 = 0x10000000;
    }
    TRASHCOMPACTOR_DATA(this)->height = 800.0f;
    func_800C87DC(color);
    _subaddiefade_entrypoint_11(this, color);
}

void func_808000BC_chtrashcompactor(Actor* this)
{
    s32 player;
    s32 skip;
    s32 deflect;
    f32 pos[3];

    player = character_getActiveIndex();
    skip = character_includedInTransformMask(player, ALLOW_CLOCKWORK);
    deflect = FALSE;
    if (!skip && !flag_getValue(FLAG_1A0_DIALOG_GI_TRASH_COMPACTOR_INTRUDER)) {
        if (func_800F6438(player) && func_800F6478(player) && this->unk74_7 == 0x33) {
            character_getCoords(player, pos);
            if (-2500.0f < pos[0] && -800.0f < pos[2]) {
                this->unk64_19 = TRUE;
                _capod_entrypoint_13(this->unk0, NULL, 8, 0x10);
                event_sendToActorsOfType(PROP_3A7_GI_LIGHT, EVENT_0A_TRIGGER, 1);
                _chmrtannoy_entrypoint_0();
                _subaddiedialog_entrypoint_11(this->unk0, ASSET_1334_DIALOG_MR_TANNOY_TRASH_COMPACTOR_INTRUDER, 0x44, this->position, ZOOMBOX_SPRITE_A3_MR_TANNOY);
                flag_setValueTrue(FLAG_1A0_DIALOG_GI_TRASH_COMPACTOR_INTRUDER);
                func_80101FDC(this, 2);
                this->unk58 = 8.0f;
            }
        }
        skip = TRUE;
    }
    this->unk54 = _subaddieaudioloop_entrypoint_8(this, D_808009F0_chtrashcompactor, this->unk70_10 != 1, this->unk54);
    switch (this->unk70_10) {
        case 1:
            deflect = TRUE;
            if (!skip && activePlayer_isStable() && (activePlayer_getFloorProperties() & *(s32*)&this->unk50) && func_80090150()) {
                func_80090708(2);
                this->unk64_19 = TRUE;
                _capod_entrypoint_13(this->unk0, NULL, (this->unk74_7 == 0x32) ? 2 : 4, 0x20);
                func_80101FDC(this, 3);
                this->unk58 = 0.45f;
            }
            break;

        case 2:
            if (timer_reachedZero(&this->unk58)) {
                this->unk64_20 = TRUE;
                func_80101FDC(this, 3);
                this->unk58 = 0.45f;
            }
            break;

        case 3: {
            s32 done;
            f32 t;

            done = timer_reachedZero(&this->unk58);
            t = func_800F12D4(this->unk58, 0.0f, 0.45f, 1.0f, 0.0f);
            ml_vec3f_interpolate(this->position, TRASHCOMPACTOR_DATA(this)->home, TRASHCOMPACTOR_DATA(this)->target, t);
            if (done) {
                _subaddieaudioquick_entrypoint_2(this, this->position, D_808009FC_chtrashcompactor);
                _subaddieaudioquick_entrypoint_2(this, this->position, D_80800A0C_chtrashcompactor);
                func_800E15CC(2, 80.0f, 0.85f);
                func_800187B4(0, 2.0f, 1.0f, 1.0f);
                func_80101FDC(this, 4);
                if (!this->unk64_20) {
                    func_800904C8(0x9A);
                }
                this->unk58 = 0.85f;
            }
            break;
        }

        case 4: {
            s32 done;

            done = timer_reachedZero(&this->unk58);
            TRASHCOMPACTOR_DATA(this)->height = ml_map_f(this->unk58, 0.0f, 0.85f, 400.0f, 800.0f);
            if (done) {
                func_80101FDC(this, 5);
                this->unk58 = 0.8f;
            }
            break;
        }

        case 5: {
            s32 done;

            done = timer_reachedZero(&this->unk58);
            if (done) {
                func_80101FDC(this, 6);
                this->unk58 = 0.15f;
            }
            break;
        }

        case 6: {
            s32 done;

            done = timer_reachedZero(&this->unk58);
            TRASHCOMPACTOR_DATA(this)->height = ml_map_f(this->unk58, 0.0f, 0.15f, 800.0f, 400.0f);
            if (done) {
                if (!this->unk64_20) {
                    func_80090708(0);
                    func_800904C8(0x5A);
                    func_80090658(1);
                }
                func_80101FDC(this, 7);
                this->unk58 = 1.0f;
            }
            break;
        }

        case 7: {
            s32 done;
            f32 t;

            done = timer_reachedZero(&this->unk58);
            t = func_800F12D4(this->unk58, 0.0f, 0.45f, 0.0f, 1.0f);
            ml_vec3f_interpolate(this->position, TRASHCOMPACTOR_DATA(this)->home, TRASHCOMPACTOR_DATA(this)->target, t);
            if (done) {
                if (!this->unk64_20) {
                    func_80090658(0);
                    if (this->unk64_19) {
                        _capod_entrypoint_14();
                        this->unk64_19 = FALSE;
                    }
                }
                this->unk64_20 = FALSE;
                func_80101FDC(this, 8);
                this->unk58 = 3.5f;
            }
            break;
        }

        case 8:
            deflect = TRUE;
            if (timer_reachedZero(&this->unk58)) {
                func_80101FDC(this, 1);
            }
            break;
    }
    if (this->unk3C != NULL) {
        Actor* other;

        other = actorList_getFromMarker(this->unk3C);
        ml_vec3f_copy(other->position, this->position);
        other->position[1] += TRASHCOMPACTOR_DATA(this)->height;
    }
    if (deflect) {
        f32 min[3];
        f32 max[3];

        func_80104004(this, min, max);
        ml_vec3f_add(min, this->position);
        ml_vec3f_add(max, this->position);
        _sudeflect_entrypoint_2(min, max, 0xA);
    }
}

s32 func_80800684_chtrashcompactor(Actor* this, s32 msg, s32 arg2)
{
    Actor* actor;

    switch (msg) {
        case EVENT_3D_SPAWN_QUEUE_CALL:
            actor = spawn_child_actor(PROP_3B5_GI_TRASH_COMPACTOR_PART, &this);
            if (actor != NULL) {
                func_80108944(actor, this);
                actor->position[1] += TRASHCOMPACTOR_DATA(this)->height;
                this->unk3C = actor->unk0;
            }
            break;

        case EVENT_95_ACTOR_SPAWNED:
            this->unk3C = NULL;
            actor_queueSpawnCall(this, 0);
            if (!flag_getValue(FLAG_1A0_DIALOG_GI_TRASH_COMPACTOR_INTRUDER)) {
                event_sendToActorsOfType(PROP_3A7_GI_LIGHT, EVENT_0A_TRIGGER, 0);
            }
            break;

        case EVENT_0B_CAMERA_PATH_ENDED:
            if (arg2 == 8) {
                this->unk64_19 = FALSE;
            }
            return 3;

        case EVENT_9F_PLAYER_DIED:
            if (this->unk64_19) {
                _capod_entrypoint_14();
                this->unk64_19 = FALSE;
            }
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_808007A4_chtrashcompactor(Actor* this)
{
    _chswitch_entrypoint_7(this, FLAG3_9F5_GI_TRASH_COMPACTOR_BANJO_SWITCH_PRESSED);
    _chswitch_entrypoint_8(this, 0x200);
    _chswitch_entrypoint_9(this);
}

s32 func_808007DC_chtrashcompactor(Actor* this, s32 msg, s32 arg2)
{
    if (msg == EVENT_07_ACTIVATE) {
        return event_sendToActorsOfType(PROP_3B7_GI_TRASH_COMPACTOR_DOOR, EVENT_07_ACTIVATE, 0);
    }
    return _chswitch_entrypoint_10(this, msg, arg2);
}

void func_8080081C_chtrashcompactor(Actor* this)
{
    s32 color[3];

    if (_chdoormake_entrypoint_3(this, 0.0f, 90.0f, 200.0f, 1, FLAG3_9F5_GI_TRASH_COMPACTOR_BANJO_SWITCH_PRESSED)) {
        _chdoormake_entrypoint_9(this, 0, 0, 0x10);
        _chdoormake_entrypoint_8(this, 0xC);
    }
    func_800C87DC(color);
    _subaddiefade_entrypoint_11(this, color);
}
