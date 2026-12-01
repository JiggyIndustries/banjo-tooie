#include "ch/mermaidstatue.h"

s32 func_80800150_chmermaidstatue(void);
void func_808001B0_chmermaidstatue(Actor* arg0);

extern void _chdoor_update(Actor *);
extern s32 _chdoor_eventHandler(Actor *, s32, s32);

void func_80800094_chmermaidstatue(Actor *arg0);
void func_8080009C_chmermaidstatue(Actor* arg0, GraphicsBuffers* arg1);
void func_80800018_chmermaidstatue(Actor* arg0);
s32 func_808000E0_chmermaidstatue(Actor* arg0, s32 msg, s32 arg2);
void func_808002C8_chmermaidstatue(Actor* arg0);

s16 D_80800330_chmermaidstatue[3][6] = {{0, 3, 0, 0, 1, 2}, {1, 0, 2, 0, 3, 3}, {2, 1, 3, 0, 2, 1}};
ActorData D_80800354_chmermaidstatue = {MARKER_324_JRL_MERMAID_STATUE, PROP_3C0_JRL_MERMAID_STATUE, ASSET_6E9_MODEL_JRL_MERMAID_STATUE, 1, NULL, func_80800094_chmermaidstatue, func_80105834, func_8080009C_chmermaidstatue,
    0x5DC, 0, 0.0f, 0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_80800018_chmermaidstatue,
    actor_new, {{-32768, 9296}}, func_808000E0_chmermaidstatue, NULL};
ActorData D_8080039C_chmermaidstatue = {MARKER_0AC_DOOR, PROP_3C1_JRL_MERMAID_PUZZLE_DOOR, ASSET_6FF_MODEL_JRL_MERMAID_PUZZLE_DOOR, 1, NULL, _chdoor_update, func_80105834, actor_draw, 0,
    0, 0.0f, 0, 0, {{0, 2048}}, NULL, func_80108ED0, 0, 0, func_808002C8_chmermaidstatue,
    actor_new, {{-32768, 11266}}, _chdoor_eventHandler, NULL};

ActorData* chmermaidstatue_entrypoint_0(void)
{
    return &D_80800354_chmermaidstatue;
}
ActorData* chmermaidstatue_entrypoint_1(void)
{
    return &D_8080039C_chmermaidstatue;
}

void func_80800018_chmermaidstatue(Actor* arg0)
{
    u32 sect;

    sect = _subaddiesect_entrypoint_1(arg0);
    arg0->actorData[6] = sect;
    _subaddiesect_entrypoint_2(arg0, sect, 0);
    flag_setMultipleValue(FLAG2_6B1_JRL_MERMAID_PUZZLE_CURRENT_PLAYER_INPUT, 0, 3);
    func_80109EEC(arg0, 0x40);
    if (flag_getValue(FLAG_18D_JRL_MERMAID_PUZZLE_COMPLETE)) {
        actor_disableCollision(arg0);
        func_80101FDC(arg0, 2);
    }
}

void func_80800094_chmermaidstatue(Actor *arg0) 
{
}

void func_8080009C_chmermaidstatue(Actor* arg0, GraphicsBuffers* arg1)
{
    modelRender_setAppendageVisibility(3, arg0->unk74_7 - 0x31);
    actor_draw(arg0, arg1);
}

s32 func_808000E0_chmermaidstatue(Actor* arg0, s32 msg, s32 arg2)
{
    switch (msg) {
        case EVENT_40_ACTOR_KILLED:
            func_808001B0_chmermaidstatue(arg0);
            break;

        case EVENT_95_ACTOR_SPAWNED:
            func_800BF744(1, func_80800150_chmermaidstatue() + 1);
            break;

        default:
            return FALSE;
    }
    return TRUE;
}

s32 func_80800150_chmermaidstatue(void)
{
    s32 puzzle;

    if (!flag_getValue(FLAG2_6AE_JRL_MERMAID_PUZZLE_PATTERN_SET)) {
        puzzle = rand_iBounded(0, 3);
        flag_setMultipleValue(FLAG2_6AF_JRL_MERMAID_PUZZLE_PATTERN, puzzle, 2);
        flag_setValueTrue(FLAG2_6AE_JRL_MERMAID_PUZZLE_PATTERN_SET);
        return puzzle;
    }
    return flag_getMultipleValue(FLAG2_6AF_JRL_MERMAID_PUZZLE_PATTERN, 2);
}

void func_808001B0_chmermaidstatue(Actor* arg0)
{
    s32 statue;
    s32 puzzle;
    s32 input;

    statue = arg0->unk74_7 - 0x32;
    input = flag_getMultipleValue(FLAG2_6B1_JRL_MERMAID_PUZZLE_CURRENT_PLAYER_INPUT, 3);
    if (input != 6) {
        puzzle = func_80800150_chmermaidstatue();
        if (statue == D_80800330_chmermaidstatue[puzzle][input]) {
            input++;
            flag_setMultipleValue(FLAG2_6B1_JRL_MERMAID_PUZZLE_CURRENT_PLAYER_INPUT, input, 3);
            if (input == 6) {
                if (!flag_getValue(FLAG_18D_JRL_MERMAID_PUZZLE_COMPLETE)) {
                    func_800FC660(0x10);
                    _capod_entrypoint_13(arg0->unk0, NULL, 0x1E, 0x10);
                    event_sendToActorsOfType(PROP_3C1_JRL_MERMAID_PUZZLE_DOOR, EVENT_07_ACTIVATE, 0);
                    flag_setValueTrue(FLAG_18D_JRL_MERMAID_PUZZLE_COMPLETE);
                }
            } else {
                func_800FC660(0xE);
            }
        } else {
            flag_setMultipleValue(FLAG2_6B1_JRL_MERMAID_PUZZLE_CURRENT_PLAYER_INPUT, 0, 3);
            func_800FC660(0xF);
        }
    }
}

void func_808002C8_chmermaidstatue(Actor* arg0)
{
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 400.0f, 1, FLAG_18D_JRL_MERMAID_PUZZLE_COMPLETE)) {
        _chdoormake_entrypoint_8(arg0, 0xD);
        _chdoormake_entrypoint_5(arg0, 2.0f);
        _chdoormake_entrypoint_6(arg0, 3.0f);
    }
}
