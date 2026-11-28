#include "su/dialog.h"

typedef struct {
    s16 flag;
    s16 dialog;
} FirstTimeDialog;

FirstTimeDialog D_808000E0_sudialog[20] = {{41, 3291}, {42, 3292}, {43, 3293}, {44, 3294}, {45, 3295}, {47, 3296}, {50, 3297},
    {232, 3468}, {415, 4292}, {357, 4115}, {868, 4969}, {1269, 3457}, {80, 4583},
    {78, 4639}, {79, 4640}, {46, 3332}, {-1, -1}, {0, 0}, {0, 0}, {0, 0}};

s32 func_80800000_sudialog(FirstTimeDialog* list, s32 flag)
{
    s32 i;

    for (i = 0; list[i].flag >= 0; i++) {
        if (flag == list[i].flag) {
            return i;
        }
    }
    return -1;
}

s32 sudialog_entrypoint_0(s32 flag, s32 arg1)
{
    s32 i;

    if (flag_getValue(flag)) {
        return FALSE;
    }
    i = func_80800000_sudialog(D_808000E0_sudialog, flag);
    if (i != -1) {
        if (gcdialog_showDialog(D_808000E0_sudialog[i].dialog, arg1, NULL, NULL, 0, 0, 0)) {
            flag_setValueTrue(flag);
        }
        return flag_getValue(flag);
    }
    return FALSE;
}
