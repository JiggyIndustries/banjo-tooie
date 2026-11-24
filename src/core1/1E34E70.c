#include "core1/1E34E70.h"

/* the original va_start rounds the pointer up to a word */
#define VA_START(ap, last) (ap = (va_list)(((s32)&last + sizeof(last) + 3) & ~3))

int _Printf(s32 (*out)(s32, s32, s32), void* arg, const char* fmt, va_list args);

extern s32 D_8007D160;

s32 func_8001D340(s32 arg0, s32 arg1, s32 arg2) {
    if (D_8007D160 & 1) {
        func_8001DA00(arg1, arg2);
    }
    return 1;
}


void func_8001D37C(const char* fmt, ...) {
    va_list args;

    VA_START(args, fmt);
    D_8007D160 = 1;
    _Printf(func_8001D340, NULL, fmt, args);
}

void func_8001D3D8(s16 x, s16 y, const char* fmt, ...) {
    va_list args;

    D_8007D160 = 1;
    func_8001D9CC(x, y);
    VA_START(args, fmt);
    _Printf(func_8001D340, NULL, fmt, args);
}
