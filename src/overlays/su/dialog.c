#include "su/dialog.h"

typedef struct {
    s16 flag;
    s16 dialog;
} FirstTimeDialog;

FirstTimeDialog D_808000E0_sudialog[20] = {{41, ASSET_CDB_DIALOG_NOTE_MEET}, {42, ASSET_CDC_DIALOG_GLOWBO_MEET}, {43, ASSET_CDD_DIALOG_EGG_MEET}, {44, ASSET_CDE_DIALOG_RED_FEATHER_MEET}, {45, ASSET_CDF_DIALOG_GOLD_FEATHER_MEET}, {47, ASSET_CE0_DIALOG_HONEYCOMB_MEET}, {50, ASSET_CE1_DIALOG_EMPTY_HONEYCOMB_MEET},
    {232, ASSET_D8C_DIALOG_CLOCKWORK_KAZOOIE_INSTRUCTIONS}, {415, ASSET_10C4_DIALOG_BIG_TOP_TICKET_MEET}, {357, ASSET_1013_DIALOG_DOUBLOON_MEET}, {868, ASSET_1369_DIALOG_MR_TANNOY_TINTOPS_INTRO}, {1269, ASSET_D81_DIALOG_SPLIT_UP_FIRST_TIME}, {80, ASSET_11E7_DIALOG_MUMBO_MT_GOLDEN_GOLIATH},
    {78, ASSET_121F_DIALOG_JAMJARS_SPRINGY_STEP_SHOES_MEET}, {79, ASSET_1220_DIALOG_JAMJARS_CLAW_CLAMBER_BOOTS_MEET}, {46, ASSET_D04_DIALOG_TREBLE_CLEF_MEET}, {-1, -1}, {0, 0}, {0, 0}, {0, 0}};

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
