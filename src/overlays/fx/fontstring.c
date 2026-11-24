#include "fx/fontstring.h"

char* func_80800000_fxfontstring(char* str)
{
    while (*str != '\0') {
        str++;
    }
    return str;
}

void fxfontstring_entrypoint_0(char* str, s32 high)
{
    char* p;

    p = func_80800000_fxfontstring(str);
    *p++ = 0xFD;
    *p++ = high ? 'h' : 'l';
    *p = '\0';
}

void fxfontstring_entrypoint_1(char* str, s32 alpha)
{
    char* p;

    p = func_80800000_fxfontstring(str);
    *p++ = 0xFD;
    *p++ = 'a';
    *p++ = (alpha <= 0) ? 1 : (alpha > 0xFF) ? 0xFF : alpha;
    *p = '\0';
}

void fxfontstring_entrypoint_2(char* str, s32 r, s32 g, s32 b)
{
    char* p;

    p = func_80800000_fxfontstring(str);
    *p++ = 0xFD;
    *p++ = 'c';
    *p++ = (r <= 0) ? 1 : (r > 0xFF) ? 0xFF : r;
    *p++ = (g <= 0) ? 1 : (g > 0xFF) ? 0xFF : g;
    *p++ = (b <= 0) ? 1 : (b > 0xFF) ? 0xFF : b;
    *p = '\0';
}

void fxfontstring_entrypoint_3(char* str, s32 id, s32 arg2)
{
    char* p;

    p = func_80800000_fxfontstring(str);
    *p++ = 0xFD;
    *p++ = 'i';
    *p++ = id & 0xFF;
    *p++ = (id >> 8) & 0xFF;
    *p++ = arg2 + 1;
    *p = '\0';
}
