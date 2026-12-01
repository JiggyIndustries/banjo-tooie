#include "ch/proplighter.h"

typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u32 unk2 : 8;
    /* 0x03 */ u32 unk3 : 8;
    /* 0x04 */ s16 position[3];
    /* 0x0A */ u32 unkA : 8;
    /* 0x0B */ u32 unkB_6 : 2;
    /* 0x0B */ u32 unkB_5 : 1;
    /* 0x0B */ u32 unkB_4 : 1;
    /* 0x0B */ u32 unkB_0 : 4;
} PropLighterRecord;

void func_8080017C_chproplighter(Actor* arg0);
void func_8080000C_chproplighter(Actor* arg0);

ActorData D_808001A0_chproplighter = {MARKER_158_GENERIC, PROP_44B_PROP_LIGHTER, 0xFFFF, 1, NULL, func_8080017C_chproplighter, func_80105834, actor_draw,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_8080000C_chproplighter, actor_new,
    {{-32760, 11282}}, NULL, NULL};

ActorData* chproplighter_entrypoint_0(void)
{
    return &D_808001A0_chproplighter;
}

void func_8080000C_chproplighter(Actor* arg0)
{
    Cube *sp44;
    PropLighterRecord* sp40;
    s32 pos[3];
    PropLighterRecord* record;

    ml_vec3f_to_vec3i(pos, arg0->position);
    if (_gccubesearch_entrypoint_16(pos, &sp44, (Prop **) &sp40, 2, 500)) {
        record = sp40;
        record->unkB_5 = 1;
        record->unkB_4 = 0;
        ml_vec3s_to_vec3f(arg0->position, record->position);
        arg0->rotation[1] = ml_normalizeAngle_f(record->unk2 * 2.0f);
        arg0->rotation[0] = ml_normalizeAngle_f(record->unk3 * 2.0f);
        func_80103140(arg0, (u16)_gsproplookup_entrypoint_0((PropLookupKey *) record), 0);
        func_80102FDC(arg0, record->unkA * 0.01f);
        func_80103014(arg0);
        func_80108944(arg0, arg0);
        if (!func_80105010(arg0)) {
            func_80104E78(arg0);
        }
        func_8010A63C(arg0);
    } else {
        actor_mark_delete(arg0);
    }
}

void func_8080017C_chproplighter(Actor* arg0)
{
}
