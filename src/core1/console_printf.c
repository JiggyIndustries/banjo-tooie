#include "core1/console_printf.h"

#ifdef __sgi
/* the original va_start rounds the pointer up to a word */
#define VA_START(ap, last) (ap = (va_list)(((s32)&last + sizeof(last) + 3) & ~3))
#else
#define VA_START(ap, last) va_start(ap, last)
#endif

int _Printf(char *(*out)(char *, const char *, size_t), char *arg, const char *fmt, va_list args);

s32 D_8007D160;

// func_8001D340
char *__console_printfCallback(char *arg, const char *buf, size_t len) {
    if (D_8007D160 & 1) {
        console_write((u8 *) buf, len);
    }
    return (char *) 1;
}


// func_8001D37C
void console_printf(const char* fmt, ...) {
    va_list args;

    VA_START(args, fmt);
    D_8007D160 = 1;
    _Printf(__console_printfCallback, NULL, fmt, args);
}

// func_8001D3D8
void console_printfAt(s16 x, s16 y, const char* fmt, ...) {
    va_list args;

    D_8007D160 = 1;
    console_setCursor(x, y);
    VA_START(args, fmt);
    _Printf(__console_printfCallback, NULL, fmt, args);
}
