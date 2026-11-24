#include "su/baddiezone.h"

void subaddiezone_entrypoint_0(Actor* arg0)
{
    if (!arg0->unk70_18) {
        arg0->unk78 = _glzone_entrypoint_5(func_800BEC28(0), arg0->position, arg0->unk78);
    }
}

s32 subaddiezone_entrypoint_1(Actor* arg0)
{
    return _glzone_entrypoint_4(func_800BEC1C(), arg0->unk78);
}
