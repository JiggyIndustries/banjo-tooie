#include "ch/coderoombits.h"

typedef struct {
    /* 0x00 */ char* code;
    /* 0x04 */ u16 type;
    /* 0x06 */ u16 id;
    /* 0x08 */ u16 text;
    /* 0x0A */ u8 unkA;
} CodeRoomBitsEntry;

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 timer;
    /* 0x08 */ s32 state;
} CodeRoomBitsLetter;

typedef struct {
    /* 0x000 */ SubGame game;
    /* 0x018 */ u8 unk18;
    /* 0x019 */ u8 unk19;
    /* 0x01C */ CodeRoomBitsLetter letters[26];
    /* 0x154 */ s16 progress[23];
} CodeRoomBitsMem;

void func_8080040C_chcoderoombits(Actor* this, s32 text, s16 arg2);
void func_808004B8_chcoderoombits(Actor* this);
s32 func_8080077C_chcoderoombits(Actor* this, CodeRoomBitsEntry* entry);
void func_8080091C_chcoderoombits(Actor* this);
void func_80800998_chcoderoombits(Actor* this);
s32 func_80800B40_chcoderoombits(Actor* this, CodeRoomBitsEntry* entry);
void func_80800BF4_chcoderoombits(Actor* this);
void func_80800D90_chcoderoombits(Actor* this, s32 index);
void func_80800E28_chcoderoombits(Actor* this);
s32 func_80800FDC_chcoderoombits(void);

int func_8080052C_chcoderoombits(Actor *actor, u8 *cell);
void func_80800058_chcoderoombits(Actor* this);
void func_8080000C_chcoderoombits(Actor* this);
s32 func_8080033C_chcoderoombits(Actor* this, s32 msg, s32 arg2);

ActorData D_80801170_chcoderoombits = {MARKER_32E_CODE_ROOM_BITS, PROP_3CE_CODE_ROOM_BITS, 0, 1, NULL, func_80800058_chcoderoombits, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 0}}, NULL, NULL, 0x154, 0, func_8080000C_chcoderoombits,
    actor_new, {{-32768, 1026}}, func_8080033C_chcoderoombits, NULL};
u8 D_808011B8_chcoderoombits[5][6][2] = {{{0xFF, 0}, {0x4D, 0x17}, {0x54, 0x18}, {0x5A, 0x19}, {0x4A, 0x1A}, {0xFF, 0}},
    {{0x4B, 0x11}, {0x4F, 0x12}, {0x53, 0x13}, {0x42, 0x14}, {0x49, 0x15}, {0x59,
    0x16}}, {{0x41, 0xB}, {0x58, 0xC}, {0x55, 0xD}, {0x48, 0xE}, {0x50, 0xF}, {0x46,
    0x10}}, {{0x47, 5}, {0x56, 6}, {0x52, 7}, {0x45, 8}, {0x4C, 9}, {0x43, 0xA}},
    {{0xFF, 0}, {0x57, 1}, {0x51, 2}, {0x44, 3}, {0x4E, 4}, {0xFF, 0}}};
CodeRoomBitsEntry D_808011F4_chcoderoombits[23] = {{"IPWNBZ", 0, 0, 0, 0}, {"CWNBPWDQ", 1, 1, ASSET_1150_DIALOG_CHEATO_CHEAT_FEATHERS_ENTERED, 0}, {"WSSQ", 1, 2, ASSET_1151_DIALOG_CHEATO_CHEAT_EGGS_ENTERED, 0},
    {"CNYYGDZZC", 1, 3, ASSET_1152_DIALOG_CHEATO_CHEAT_FALLPROOF_ENTERED, 0}, {"PZKWFENIH", 1, 4, ASSET_1153_DIALOG_CHEATO_CHEAT_HONEYBACK_ENTERED, 0}, {"AXHWEZU", 1,
    5, ASSET_1154_DIALOG_CHEATO_CHEAT_JUKEBOX_ENTERED, 0}, {"SWBAOSSF", 1, 6, ASSET_1155_DIALOG_CHEATO_CHEAT_GETJIGGY_ENTERED, 0}, {"PZVOKS", 1, 0xC, ASSET_1162_DIALOG_CHEATO_CHEAT_HOMING_ENTERED, 0},
    {"QXGWDENKAZ", 1, 7, ASSET_1156_DIALOG_CHEATO_CHEAT_SUPERBANJO_ENTERED, 1}, {"QXGWDENTTF", 1, 8, ASSET_1157_DIALOG_CHEATO_CHEAT_SUPERBADDY_ENTERED, 1}, {"PZKWFHOKS",
    1, 9, ASSET_1158_DIALOG_CHEATO_CHEAT_HONEYKING_ENTERED, 1}, {"KWQBHOKS", 1, 0xA, ASSET_1159_DIALOG_CHEATO_CHEAT_NESTKING_ENTERED, 1}, {"QDWPBNWC", 1, 1, ASSET_1150_DIALOG_CHEATO_CHEAT_FEATHERS_ENTERED,
    1}, {"QSSW", 1, 2, ASSET_1151_DIALOG_CHEATO_CHEAT_EGGS_ENTERED, 1}, {"CZZDGYYNC", 1, 3, ASSET_1152_DIALOG_CHEATO_CHEAT_FALLPROOF_ENTERED, 1}, {"HINEFWKZP",
    1, 4, ASSET_1153_DIALOG_CHEATO_CHEAT_HONEYBACK_ENTERED, 1}, {"UZEWHXA", 1, 5, ASSET_1154_DIALOG_CHEATO_CHEAT_JUKEBOX_ENTERED, 1}, {"FSSOABWS", 1, 6, ASSET_1155_DIALOG_CHEATO_CHEAT_GETJIGGY_ENTERED, 1},
    {"SKOVZP", 1, 0xC, ASSET_1162_DIALOG_CHEATO_CHEAT_HOMING_ENTERED, 1}, {"AOSSFJOSSFQGWIONY", 1, 0xB, ASSET_115F_DIALOG_CHEATO_CHEAT_JIGGYWIGGY_SPECIAL_ENTERED, 1}, {"INQBYOQB",
    2, 0x85, ASSET_1160_DIALOG_CHEATO_CHEAT_CHARACTER_PARADE_ENTERED, 1}, {"GYNFOBNSNOKQZK", 3, 0, ASSET_1161_DIALOG_CHEATO_CHEAT_FRONT_END_OPTIONS_ENTERED, 1}, {NULL, 0, 0, 0, 0}};
f32 D_80801308_chcoderoombits[4] = {1.5e+02f, 2e+02f, 3e+02f, 0.0f};
u8 D_80801318_chcoderoombits[8] = {0xFF, 0, 0, 0, 0, 0, 0, 0};

ActorData* chcoderoombits_entrypoint_0(void)
{
    return &D_80801170_chcoderoombits;
}
void func_8080000C_chcoderoombits(Actor* this)
{
    CodeRoomBitsMem* mem;

    mem = (CodeRoomBitsMem*)actor_reallocAdditionalMem(this, 0, 0x182);
    _susubgame_entrypoint_0(this, &mem->game, 1);
    _susubgame_entrypoint_12(&mem->game, D_80801308_chcoderoombits);
}

void func_80800058_chcoderoombits(Actor* this)
{
    f32 coords[3];
    CodeRoomBitsMem* mem;
    s32 player;
    s32 text;

    mem = actor_getAdditionalMem(this, 0);
    player = character_getActiveIndex();
    character_getCoords(player, coords);
    switch (this->unk70_10) {
        case 1:
            if (!flag_getValue(FLAG_06A_DIALOG_MT_CODE_CHAMBER_PODIUM)) {
                if (func_8010C9B0(this->position, 0x15E) && character_includedInTransformMask(player, 0x201)) {
                    if (ability_getValue(ABILITY_16_EGG_AIM)) {
                        text = ASSET_1140_DIALOG_CHEATO_MT_CODE_CHAMBER_PODIUM_MEET;
                    } else {
                        text = ASSET_115C_DIALOG_CHEATO_MT_CODE_CHAMBER_PODIUM_NEED_EGG_AIM;
                    }
                    _susubgame_entrypoint_5(this, &mem->game, 4, 0, 0);
                    _subaddiedialog_entrypoint_11(this->unk0, text, 0xE, this->position, 0);
                    flag_setValueTrue(FLAG_06A_DIALOG_MT_CODE_CHAMBER_PODIUM);
                }
            } else if (ability_getValue(ABILITY_16_EGG_AIM) && func_800F6478(player)) {
                if (ml_vec3f_distance(this->position, coords) > 100.0f) {
                    mem->unk18 = FALSE;
                } else if (!mem->unk18 && character_isStable(player) && character_includedInTransformMask(player, 0x201) && func_800F52B8(player, 0) != 6) {
                    func_800F497C(player);
                    func_800F49D4(player, actor_sendGotoDone, this->unk0);
                    func_800F4A8C(player, this->position, 0.6f);
                    func_800F4A00(player, 0);
                    func_800F7F98(player, 1);
                    func_808004B8_chcoderoombits(this);
                    func_80101FDC(this, 2);
                    mem->unk18 = TRUE;
                }
            }
            break;

        case 2:
            if (func_800F5C94(player) == 4) {
                if (!flag_getValue(FLAG_06B_CHEATO_CODE_CHAMBER_INSTRUCTIONS_GIVEN)) {
                    _subaddiedialog_entrypoint_11(this->unk0, ASSET_1141_DIALOG_CHEATO_MT_CODE_CHAMBER_INSTRUCTIONS, 6, NULL, 0);
                    flag_setValueTrue(FLAG_06B_CHEATO_CODE_CHAMBER_INSTRUCTIONS_GIVEN);
                    func_80101FDC(this, 3);
                } else {
                    func_80101FDC(this, 4);
                    func_800F7F98(player, 0);
                }
            }
            break;

        case 3:
            break;

        case 4:
            if (func_800F5C94(player) != 4) {
                func_80101FDC(this, 1);
                func_800946C4(character_getPlayerState(player), 0);
            }
            break;

        case 5:
            if (gcdialog_getCurrentTextId() == -1) {
                func_80101FDC(this, 4);
            }
            break;
    }
    func_80800BF4_chcoderoombits(this);
}

s32 func_8080033C_chcoderoombits(Actor* this, s32 msg, s32 arg2)
{
    f32 pos[3];

    switch (msg) {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            func_8080040C_chcoderoombits(this, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            break;

        case EVENT_32_PLAYER_GOTO_DONE:
            func_800DBEFC(func_800BEC10(), 4, pos);
            func_800F7CF4(character_getActiveIndex(), 0x39, pos);
            func_800946C4(character_getPlayerState(character_getActiveIndex()), 1);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            func_808004B8_chcoderoombits(this);
            func_80101FDC(this, 1);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

void func_8080040C_chcoderoombits(Actor* this, s32 text, s16 arg2)
{
    switch (text) {
        case ASSET_1140_DIALOG_CHEATO_MT_CODE_CHAMBER_PODIUM_MEET:
        case ASSET_115C_DIALOG_CHEATO_MT_CODE_CHAMBER_PODIUM_NEED_EGG_AIM:
            _susubgame_entrypoint_4(this, actor_getAdditionalMem(this, 0));
            break;

        case ASSET_1141_DIALOG_CHEATO_MT_CODE_CHAMBER_INSTRUCTIONS:
            func_800F7F98(character_getActiveIndex(), 0);
            func_80101FDC(this, 4);
            break;

        case ASSET_115B_DIALOG_CHEATO_CHEAT_SPELLED:
            break;

        default:
            func_800F7F98(character_getActiveIndex(), 0);
            func_80101FDC(this, 4);
            break;
    }
}

void func_808004B8_chcoderoombits(Actor* this)
{
    CodeRoomBitsMem* mem;
    s16* progress;
    CodeRoomBitsEntry* entry;

    mem = actor_getAdditionalMem(this, 0);
    progress = ((CodeRoomBitsMem*)actor_getAdditionalMem(this, 0))->progress;
    for (entry = D_808011F4_chcoderoombits; entry->code != NULL; entry++) {
        *progress = 0;
        progress++;
    }
    mem->unk19 = FALSE;
    func_80800E28_chcoderoombits(this);
}

// Matches a hit letter against the code table.
int func_8080052C_chcoderoombits(Actor *actor, u8 *cell)
{
    CodeRoomBitsEntry *seq;
    CodeRoomBitsMem *progress;
    s16 *step;
    s32 plain_match;
    s32 alt_match;
    s32 glow_started;
    s32 alt_mode;
    s32 idx;
    step = ((CodeRoomBitsMem *) actor_getAdditionalMem(actor, 0))->progress;
    plain_match = 0;
    alt_match = 0;
    glow_started = 0;
    progress = actor_getAdditionalMem(actor, 0);
    for (seq = D_808011F4_chcoderoombits; seq->code;
         seq++, step++) {
        if (func_80800B40_chcoderoombits(actor, seq))
            continue;
        idx = *step;
        if (cell[0] != seq->code[idx]) {
            *step = 0;
            continue;
        }
        if (seq->unkA && !progress->unk19) {
            *step = 0;
            continue;
        }
        if (!seq->unkA && progress->unk19) {
            *step = 0;
            continue;
        }
        if (seq->unkA)
            alt_match = 1;
        else
            plain_match = 1;
        (*step)++;
        // Matching: the "* 1" is needed for the match.
        if (!seq->code[*step * 1]) {
            func_808004B8_chcoderoombits(actor);
            return func_8080077C_chcoderoombits(actor, seq);
        }
        if (!seq->unkA && !glow_started) {
            glow_started = 1;
            func_80800D90_chcoderoombits(actor, cell[1] - 1);
            func_800FC660(0xE);
        }
    }
    alt_mode = progress->unk19;
    if (!alt_match && plain_match && progress->unk19)
        func_8080091C_chcoderoombits(actor);
    if (alt_match && !plain_match) {
        func_80800998_chcoderoombits(actor);
        func_80800E28_chcoderoombits(actor);
    }
    if (!plain_match && !alt_match) {
        func_808004B8_chcoderoombits(actor);
        if (!alt_mode) {
            func_800FC660(0xF);
            if (!flag_getValue(FLAG2_668_DIALOG_CHEATO_CHEAT_MISSPELLED)) {
                flag_setValueTrue(FLAG2_668_DIALOG_CHEATO_CHEAT_MISSPELLED);
                _subaddiedialog_entrypoint_11(actor->unk0, ASSET_115A_DIALOG_CHEATO_CHEAT_MISSPELLED, 6, 0, 0);
                func_800F7F98(character_getActiveIndex(), 1);
                return 1;
            }
        }
    }
    return 0;
}

s32 func_8080077C_chcoderoombits(Actor* this, CodeRoomBitsEntry* entry)
{
    CodeRoomBitsMem* mem;
    s32 i;

    mem = actor_getAdditionalMem(this, 0);
    if (entry == D_808011F4_chcoderoombits) {
        func_800FC660(0xE);
        mem->unk19 = TRUE;
        return FALSE;
    }
    func_800FC660(0x10);
    switch (entry->type) {
        case 1:
            cheat_setAvailable(entry->id);
            break;

        case 2:
            _gcfrontend_entrypoint_9(entry->id);
            break;

        case 3:
            for (i = 0x20; i < 0x2D; i++) {
                _gcfrontend_entrypoint_9(i);
            }
            for (i = 0x60; i < 0x77; i++) {
                _gcfrontend_entrypoint_9(i);
            }
            for (i = 0x80; i < 0x86; i++) {
                _gcfrontend_entrypoint_9(i);
            }
            flag_setValueTrue(GFLAG_C08_KLUNGO_GROWTH_POTION_SEEN);
            flag_setValueTrue(GFLAG_C09_KLUNGO_INVISIBILITY_POTION_SEEN);
            flag_setValueTrue(GFLAG_C0A_KLUNGO_CLONE_POTION_SEEN);
            flag_setValueTrue(GFLAG_C0C_CHEAT_PLAYITAGAINSON_ENTERED);
            break;
    }
    if (entry->text != 0) {
        if (func_80800FDC_chcoderoombits() == 1 && !entry->unkA) {
            _subaddiedialog_entrypoint_11(this->unk0, ASSET_115B_DIALOG_CHEATO_CHEAT_SPELLED, 6, NULL, 0);
        }
        _subaddiedialog_entrypoint_11(this->unk0, entry->text, 6, NULL, 0);
        func_800F7F98(character_getActiveIndex(), 1);
    }
    return TRUE;
}

void func_8080091C_chcoderoombits(Actor* this)
{
    CodeRoomBitsMem* mem;
    s16* progress;
    CodeRoomBitsEntry* entry;

    progress = ((CodeRoomBitsMem*)actor_getAdditionalMem(this, 0))->progress;
    mem = actor_getAdditionalMem(this, 0);
    progress[0] = 0;
    mem->unk19 = FALSE;
    for (entry = D_808011F4_chcoderoombits; entry->code != NULL; entry++, progress++) {
        if (entry->unkA) {
            *progress = 0;
        }
    }
}

void func_80800998_chcoderoombits(Actor* this)
{
    s16* progress;
    CodeRoomBitsEntry* entry;

    progress = ((CodeRoomBitsMem*)actor_getAdditionalMem(this, 0))->progress;
    for (entry = D_808011F4_chcoderoombits; entry->code != NULL; entry++, progress++) {
        if (!entry->unkA) {
            *progress = 0;
        }
    }
}

void chcoderoombits_entrypoint_1(Prop *arg0, Unk80132ED0* marker)
{
    f32 origin[3];
    f32 pos[3];
    s32 col;
    s32 row;
    s32 pad;
    Actor* actor;

    actor = _subaddiefind_entrypoint_2(PROP_3CE_CODE_ROOM_BITS, NULL);
    if (actor->unk70_10 != 4) {
        return;
    }
    func_800DBEFC(func_800BEC10(), 4, origin);
    origin[0] -= 510.0f;
    origin[1] -= 425.0f;
    func_800EC398(marker, pos);
    col = (pos[0] - origin[0]) * (1.0f / 170.0f);
    row = (pos[1] - origin[1]) * (1.0f / 170.0f);
    if (col < 0 || col >= 6) {
        return;
    }
    if (row < 0 || row >= 5) {
        return;
    }
    if (D_808011B8_chcoderoombits[row][col][0] == 0xFF) {
        return;
    }
    if (func_8080052C_chcoderoombits(actor, D_808011B8_chcoderoombits[row][col])) {
        func_80101FDC(actor, 5);
        func_808004B8_chcoderoombits(actor);
    }
}

s32 func_80800B40_chcoderoombits(Actor* this, CodeRoomBitsEntry* entry)
{
    switch (entry->type) {
        case 1:
            if (entry->unkA) {
                if (!cheat_isNotAvailable(entry->id)) {
                    return TRUE;
                }
            } else if (!cheat_canEnter(entry->id)) {
                return TRUE;
            }
            break;

        case 2:
            if (_gcfrontend_entrypoint_3(entry->id)) {
                return TRUE;
            }
            break;

        case 3:
            if (flag_getValue(GFLAG_C0C_CHEAT_PLAYITAGAINSON_ENTERED)) {
                return TRUE;
            }
            break;
    }
    return FALSE;
}

void func_80800BF4_chcoderoombits(Actor* this)
{
    CodeRoomBitsMem* mem;
    Unk80132ED0* marker;
    GlIdMake *model;
    s32 i;

    mem = actor_getAdditionalMem(this, 0);
    marker = this->unk0;
    model = func_800BEA88(0);
    for (i = 0; i < 26; i++) {
        switch (mem->letters[i].state) {
            case 0:
                mem->letters[i].unk0 = 0.0f;
                break;

            case 1:
                if (timer_reachedValueInc(&mem->letters[i].timer, 0.2f)) {
                    mem->letters[i].state = 2;
                }
                mem->letters[i].unk0 = ml_map_f(mem->letters[i].timer, 0.0f, 0.2f, 0.0f, 1.0f);
                break;

            case 2:
                mem->letters[i].unk0 = 1.0f;
                break;

            case 3:
                if (timer_reachedValueInc(&mem->letters[i].timer, 0.6f)) {
                    mem->letters[i].state = 0;
                }
                mem->letters[i].unk0 = ml_map_f(mem->letters[i].timer, 0.0f, 0.6f, 1.0f, 0.0f);
                break;
        }
        if (model) {
            _glid_entrypoint_0(model, i + 1, (GlIdRunFunc) _chcoderoombits_entrypoint_2, marker);
        }
    }
}

void func_80800D90_chcoderoombits(Actor* this, s32 index)
{
    CodeRoomBitsMem* mem;
    f32 t;

    mem = actor_getAdditionalMem(this, 0);
    switch (mem->letters[index].state) {
        case 3:
            t = (0.6f - mem->letters[index].timer) / 0.6f;
            mem->letters[index].state = 1;
            mem->letters[index].timer = t * 0.2f;
            break;

        case 0:
            mem->letters[index].state = 1;
            mem->letters[index].timer = 0.0f;
            break;

        case 1:
        case 2:
            break;
    }
}

void func_80800E28_chcoderoombits(Actor* this)
{
    CodeRoomBitsMem* mem;
    s32 i;
    f32 t;

    mem = actor_getAdditionalMem(this, 0);
    for (i = 0; i < 26; i++) {
        switch (mem->letters[i].state) {
            case 0:
                break;

            case 1:
                t = (0.2f - mem->letters[i].timer) / 0.2f;
                mem->letters[i].state = t * 0.6f;
                break;

            case 2:
                mem->letters[i].state = 3;
                mem->letters[i].timer = 0.0f;
                break;

            case 3:
                break;
        }
    }
}

void chcoderoombits_entrypoint_2(s32 index, Vtx* src, Vtx* dst, s32 count, Unk80132ED0* marker)
{
    Actor* actor;
    CodeRoomBitsMem* mem;
    Vtx* end;
    u8 color[4];

    actor = actorList_getFromMarker(marker);
    mem = actor_getAdditionalMem(actor, 0);
    func_800F3320(color, src->v.cn, D_80801318_chcoderoombits, mem->letters[index - 1].unk0);
    for (end = src + count; src < end; src++, dst++) {
        func_800F2EA0(dst->v.cn, color);
    }
}

s32 func_80800FDC_chcoderoombits(void)
{
    s32 i;
    s32 count;

    count = 0;
    for (i = 1; i < 13; i++) {
        if (cheat_isAvailable(i)) {
            count++;
        }
    }
    return count;
}

