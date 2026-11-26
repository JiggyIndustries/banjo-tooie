#include "core2/1E7EDB0.h"

void func_800A54C0(f32* arg0)
{
    NcFixPosRot *fixposrot = func_8011001C(func_8008FFE8());

    if (fixposrot != NULL) {
        _ncfixposrot_entrypoint_2(fixposrot, arg0);
    }
}

void func_800A54F8(s32 arg0)
{
    _ncfixposrot_entrypoint_8(func_8008FFE8(),arg0);
}

void func_800A5524(void)
{
    _ncfixposrot_entrypoint_9(func_8008FFE8());
}
