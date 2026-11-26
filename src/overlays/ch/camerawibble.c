#include "ch/camerawibble.h"

typedef struct {
    /* 0x00 */ u8 pad0[0xC];
    /* 0x0C */ f32 unkC;
} CamerawibbleData;

#define CAMERAWIBBLE_DATA(a) ((CamerawibbleData *) (a)->actorData)

void func_8080006C_chcamerawibble(Actor* arg0);

void func_8080004C_chcamerawibble(Actor* arg0);
void func_8080000C_chcamerawibble(Actor* arg0);

ActorData D_808000E0_chcamerawibble = {344, 328, 0, 1, NULL, func_8080004C_chcamerawibble, func_80105834, func_8010A730,
    0, 0, 0.0f, 0, 0, {{0, 4}}, NULL, NULL, 0, 0, func_8080000C_chcamerawibble, func_80107C2C,
    {{-32768, 1538}}, NULL, NULL};

ActorData* chcamerawibble_entrypoint_0(void)
{
    return &D_808000E0_chcamerawibble;
}

void func_8080000C_chcamerawibble(Actor* arg0)
{
    CAMERAWIBBLE_DATA(arg0)->unkC = arg0->unk74_7 * 10.0f;
    arg0->unk54 = arg0->scale;
}

void func_8080004C_chcamerawibble(Actor* arg0)
{
    func_8080006C_chcamerawibble(arg0);
}

void func_8080006C_chcamerawibble(Actor* arg0)
{
    f32 offset;

    offset = func_80013970(arg0->unk58) * arg0->unk54;
    func_800C4B90(0, offset, -offset);
    arg0->unk58 += time_getDelta() * CAMERAWIBBLE_DATA(arg0)->unkC;
}
