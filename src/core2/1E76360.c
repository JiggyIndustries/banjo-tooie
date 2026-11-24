#include "core2/1E76360.h"

typedef struct {
    s16 id;
    s16 unk2;
    u32 flags;
    void (*(*getHandler)(s32))(PlayerState*);
} BsStateInfo;

extern BsStateInfo D_80117F30[401];

// TU-NOTE: the data below (formerly asm/data/core2/1E76360.data.s) is defined in C. Its tables point
// to functions of this file, and IDO's assembler schedules some of them differently unless the
// tables are in the same unit.
extern void (*_bsstand_entrypoint_3(s32))(PlayerState*);
extern void (*_bswalk_entrypoint_9(s32))(PlayerState*);
extern void (*_bswalk_entrypoint_13(s32))(PlayerState*);
extern void (*_bswalk_entrypoint_17(s32))(PlayerState*);
extern void (*_bsjump_entrypoint_3(s32))(PlayerState*);
extern void (*_bsclaw_entrypoint_3(s32))(PlayerState*);
extern void (*_bscrouch_entrypoint_3(s32))(PlayerState*);
extern void (*_bsbtrot_entrypoint_15(s32))(PlayerState*);
extern void (*_bsbegghead_entrypoint_3(s32))(PlayerState*);
extern void (*_bsbeggass_entrypoint_3(s32))(PlayerState*);
extern void (*_bsturn_entrypoint_3(s32))(PlayerState*);
extern void (*_bstimeout_entrypoint_7(s32))(PlayerState*);
extern void (*_bsow_entrypoint_3(s32))(PlayerState*);
extern void (*_bsbbuster_entrypoint_0(s32))(PlayerState*);
extern void (*_bsbflap_entrypoint_3(s32))(PlayerState*);
extern void (*_bsbpeck_entrypoint_3(s32))(PlayerState*);
extern void (*_bsbflip_entrypoint_3(s32))(PlayerState*);
extern void (*_bsbbarge_entrypoint_0(s32))(PlayerState*);
extern void (*_bsbtrot_entrypoint_3(s32))(PlayerState*);
extern void (*_bsbtrot_entrypoint_7(s32))(PlayerState*);
extern void (*_bsbtrot_entrypoint_11(s32))(PlayerState*);
extern void (*_bsbtrot_entrypoint_19(s32))(PlayerState*);
extern void (*_bsbfly_entrypoint_7(s32))(PlayerState*);
extern void (*_bsbswim_entrypoint_2(s32))(PlayerState*);
extern void (*_bsbwhirl_entrypoint_3(s32))(PlayerState*);
extern void (*_bsbwhirl_entrypoint_7(s32))(PlayerState*);
extern void (*_bsbwhirl_entrypoint_11(s32))(PlayerState*);
extern void (*_bsbwhirl_entrypoint_15(s32))(PlayerState*);
extern void (*_bsbwhirl_entrypoint_19(s32))(PlayerState*);
extern void (*_bswalk_entrypoint_5(s32))(PlayerState*);
extern void (*_bsstand_entrypoint_7(s32))(PlayerState*);
extern void (*_bsbshock_entrypoint_3(s32))(PlayerState*);
extern void (*_bsbshock_entrypoint_7(s32))(PlayerState*);
extern void (*_bsbfly_entrypoint_0(s32))(PlayerState*);
extern void (*_bsbfly_entrypoint_1(s32))(PlayerState*);
extern void (*_bsblongleg_entrypoint_3(s32))(PlayerState*);
extern void (*_bsblongleg_entrypoint_7(s32))(PlayerState*);
extern void (*_bsblongleg_entrypoint_11(s32))(PlayerState*);
extern void (*_bsblongleg_entrypoint_19(s32))(PlayerState*);
extern void (*_bsblongleg_entrypoint_15(s32))(PlayerState*);
extern void (*_bsbfly_entrypoint_2(s32))(PlayerState*);
extern void (*_bsbswim_entrypoint_0(s32))(PlayerState*);
extern void (*_bsbswim_entrypoint_1(s32))(PlayerState*);
extern void (*_bsswim_entrypoint_0(s32))(PlayerState*);
extern void (*_bsswim_entrypoint_1(s32))(PlayerState*);
extern void (*_bsjump_entrypoint_7(s32))(PlayerState*);
extern void (*_bsbswim_entrypoint_7(s32))(PlayerState*);
extern void (*_bstwirl_entrypoint_0(s32))(PlayerState*);
extern void (*_bswasher_entrypoint_9(s32))(PlayerState*);
extern void (*_bswasher_entrypoint_5(s32))(PlayerState*);
extern void (*_bsjig_entrypoint_11(s32))(PlayerState*);
extern void (*_bswasher_entrypoint_4(s32))(PlayerState*);
extern void (*_bswasher_entrypoint_3(s32))(PlayerState*);
extern void (*_bswasher_entrypoint_10(s32))(PlayerState*);
extern void (*_bswasher_entrypoint_11(s32))(PlayerState*);
extern void (*_bsbswim_entrypoint_3(s32))(PlayerState*);
extern void (*_bscarry_entrypoint_1(s32))(PlayerState*);
extern void (*_bscarry_entrypoint_2(s32))(PlayerState*);
extern void (*_bstalk_entrypoint_3(s32))(PlayerState*);
extern void (*_bsjump_entrypoint_20(s32))(PlayerState*);
extern void (*_bswasher_entrypoint_6(s32))(PlayerState*);
extern void (*_bsjump_entrypoint_15(s32))(PlayerState*);
extern void (*_bscarry_entrypoint_3(s32))(PlayerState*);
extern void (*_bsdie_entrypoint_3(s32))(PlayerState*);
extern void (*_bssilowait_entrypoint_0(s32))(PlayerState*);
extern void (*_bswasher_entrypoint_1(s32))(PlayerState*);
extern void (*_bsjig_entrypoint_6(s32))(PlayerState*);
extern void (*_bsbtrot_entrypoint_23(s32))(PlayerState*);
extern void (*_bssub_entrypoint_5(s32))(PlayerState*);
extern void (*_bskazstilt_entrypoint_3(s32))(PlayerState*);
extern void (*_bskazstilt_entrypoint_7(s32))(PlayerState*);
extern void (*_bskazstilt_entrypoint_11(s32))(PlayerState*);
extern void (*_bskazstilt_entrypoint_19(s32))(PlayerState*);
extern void (*_bskazstilt_entrypoint_15(s32))(PlayerState*);
extern void (*_bsbswim_entrypoint_10(s32))(PlayerState*);
extern void (*_bskazstilt_entrypoint_23(s32))(PlayerState*);
extern void (*_bskazstilt_entrypoint_27(s32))(PlayerState*);
extern void (*_bsclimb_entrypoint_3(s32))(PlayerState*);
extern void (*_bsclimb_entrypoint_7(s32))(PlayerState*);
extern void (*_bsjump_entrypoint_11(s32))(PlayerState*);
extern void (*_bstimeout_entrypoint_3(s32))(PlayerState*);
extern void (*_bsbswim_entrypoint_8(s32))(PlayerState*);
extern void (*_bsblongleg_entrypoint_23(s32))(PlayerState*);
extern void (*_bsrebound_entrypoint_0(s32))(PlayerState*);
extern void (*_bsbfly_entrypoint_3(s32))(PlayerState*);
extern void (*_bsbfly_entrypoint_4(s32))(PlayerState*);
extern void (*_bsbfly_entrypoint_5(s32))(PlayerState*);
extern void (*_bsthrow_entrypoint_3(s32))(PlayerState*);
extern void (*_bskazstilt_entrypoint_31(s32))(PlayerState*);
extern void (*_bswasher_entrypoint_2(s32))(PlayerState*);
extern void (*_bsbanshack_entrypoint_4(s32))(PlayerState*);
extern void (*_bsbanshack_entrypoint_5(s32))(PlayerState*);
extern void (*_bsbansnooze_entrypoint_3(s32))(PlayerState*);
extern void (*_bsbansnooze_entrypoint_4(s32))(PlayerState*);
extern void (*_bsblongleg_entrypoint_27(s32))(PlayerState*);
extern void (*_bstntswim_entrypoint_4(s32))(PlayerState*);
extern void (*_bstntswim_entrypoint_3(s32))(PlayerState*);
extern void (*_bskazpaddle_entrypoint_4(s32))(PlayerState*);
extern void (*_bskazpaddle_entrypoint_5(s32))(PlayerState*);
extern void (*_bskazegghead_entrypoint_3(s32))(PlayerState*);
extern void (*_bskazeggass_entrypoint_3(s32))(PlayerState*);
extern void (*_bssplitup_entrypoint_19(s32))(PlayerState*);
extern void (*_bssplitup_entrypoint_15(s32))(PlayerState*);
extern void (*_bsbeemain_entrypoint_10(s32))(PlayerState*);
extern void (*_bsbanbflip_entrypoint_3(s32))(PlayerState*);
extern void (*_bsbanswim_entrypoint_0(s32))(PlayerState*);
extern void (*_bsbansack_entrypoint_6(s32))(PlayerState*);
extern void (*_bstaxi_entrypoint_6(s32))(PlayerState*);
extern void (*_bsstatue_entrypoint_5(s32))(PlayerState*);
extern void (*_bsbtrot_entrypoint_27(s32))(PlayerState*);
extern void (*_bssplat_entrypoint_1(s32))(PlayerState*);
extern void (*_bsrest_entrypoint_4(s32))(PlayerState*);
extern void (*_bsrest_entrypoint_12(s32))(PlayerState*);
extern void (*_bsrest_entrypoint_8(s32))(PlayerState*);
extern void (*_bsbfly_entrypoint_8(s32))(PlayerState*);
extern void (*_bsswim_entrypoint_2(s32))(PlayerState*);
extern void (*_bsbswim_entrypoint_9(s32))(PlayerState*);
extern void (*_bsbtrot_entrypoint_31(s32))(PlayerState*);
extern void (*_bswalk_entrypoint_21(s32))(PlayerState*);
extern void (*_bsbtrot_entrypoint_35(s32))(PlayerState*);
extern void (*_bsride_entrypoint_0(s32))(PlayerState*);
extern void (*_bsbansack_entrypoint_4(s32))(PlayerState*);
extern void (*_bsbansack_entrypoint_5(s32))(PlayerState*);
extern void (*_bsbswim_entrypoint_4(s32))(PlayerState*);
extern void (*_bsbansack_entrypoint_7(s32))(PlayerState*);
extern void (*_bsbanswim_entrypoint_1(s32))(PlayerState*);
extern void (*_bsbanswim_entrypoint_2(s32))(PlayerState*);
extern void (*_bssub_entrypoint_4(s32))(PlayerState*);
extern void (*_bsbswim_entrypoint_14(s32))(PlayerState*);
extern void (*_bsbeemain_entrypoint_0(s32))(PlayerState*);
extern void (*_bsbeemain_entrypoint_1(s32))(PlayerState*);
extern void (*_bsbeemain_entrypoint_2(s32))(PlayerState*);
extern void (*_bsbeemain_entrypoint_3(s32))(PlayerState*);
extern void (*_bsbeemain_entrypoint_7(s32))(PlayerState*);
extern void (*_bsbeemain_entrypoint_9(s32))(PlayerState*);
extern void (*_bsbeefly_entrypoint_0(s32))(PlayerState*);
extern void (*_bsbeefly_entrypoint_1(s32))(PlayerState*);
extern void (*_bsbeefly_entrypoint_2(s32))(PlayerState*);
extern void (*_bswasher_entrypoint_7(s32))(PlayerState*);
extern void (*_bskazstill_entrypoint_10(s32))(PlayerState*);
extern void (*_bsbanswim_entrypoint_3(s32))(PlayerState*);
extern void (*_bsbfly_entrypoint_6(s32))(PlayerState*);
extern void (*_bswasher_entrypoint_8(s32))(PlayerState*);
extern void (*_bskazstill_entrypoint_9(s32))(PlayerState*);
extern void (*_bsbabykaz_entrypoint_12(s32))(PlayerState*);
extern void (*_bsbtrot_entrypoint_47(s32))(PlayerState*);
extern void (*_bsswim_entrypoint_3(s32))(PlayerState*);
extern void (*_bsbswim_entrypoint_11(s32))(PlayerState*);
extern void (*_bsstand_entrypoint_12(s32))(PlayerState*);
extern void (*_bsbfly_entrypoint_9(s32))(PlayerState*);
extern void (*_bsbtrot_entrypoint_39(s32))(PlayerState*);
extern void (*_bsblongleg_entrypoint_31(s32))(PlayerState*);
extern void (*_bsbtrot_entrypoint_43(s32))(PlayerState*);
extern void (*_bsbeemain_entrypoint_11(s32))(PlayerState*);
extern void (*_bsclimb_entrypoint_11(s32))(PlayerState*);
extern void (*_bscarry_entrypoint_0(s32))(PlayerState*);
extern void (*_bscarry_entrypoint_4(s32))(PlayerState*);
extern void (*_bsfirstp_entrypoint_31(s32))(PlayerState*);
extern void (*_bsbswim_entrypoint_6(s32))(PlayerState*);
extern void (*_bsbeemain_entrypoint_8(s32))(PlayerState*);
extern void (*_bsbwhirl_entrypoint_23(s32))(PlayerState*);
extern void (*_bsbwhirl_entrypoint_27(s32))(PlayerState*);
extern void (*_bsledge_entrypoint_4(s32))(PlayerState*);
extern void (*_bsledge_entrypoint_3(s32))(PlayerState*);
extern void (*_bsledge_entrypoint_2(s32))(PlayerState*);
extern void (*_bsledge_entrypoint_0(s32))(PlayerState*);
extern void (*_bsledge_entrypoint_1(s32))(PlayerState*);
extern void (*_bsstonehead_entrypoint_7(s32))(PlayerState*);
extern void (*_bsstonehead_entrypoint_11(s32))(PlayerState*);
extern void (*_bsstonehead_entrypoint_15(s32))(PlayerState*);
extern void (*_bsstonehead_entrypoint_19(s32))(PlayerState*);
extern void (*_bsstonehead_entrypoint_27(s32))(PlayerState*);
extern void (*_bsstonehead_entrypoint_31(s32))(PlayerState*);
extern void (*_bsstonehead_entrypoint_35(s32))(PlayerState*);
extern void (*_bsstonehead_entrypoint_23(s32))(PlayerState*);
extern void (*_bsstonehead_entrypoint_43(s32))(PlayerState*);
extern void (*_bsstonehead_entrypoint_3(s32))(PlayerState*);
extern void (*_bsstonehead_entrypoint_39(s32))(PlayerState*);
extern void (*_bsbbilldrill_entrypoint_3(s32))(PlayerState*);
extern void (*_bsride_entrypoint_2(s32))(PlayerState*);
extern void (*_bssplitup_entrypoint_11(s32))(PlayerState*);
extern void (*_bssplitup_entrypoint_3(s32))(PlayerState*);
extern void (*_bssplitup_entrypoint_7(s32))(PlayerState*);
extern void (*_bskazstill_entrypoint_3(s32))(PlayerState*);
extern void (*_bskazmove_entrypoint_4(s32))(PlayerState*);
extern void (*_bskazjump_entrypoint_3(s32))(PlayerState*);
extern void (*_bskazglide_entrypoint_0(s32))(PlayerState*);
extern void (*_bsbswim_entrypoint_5(s32))(PlayerState*);
extern void (*_bsbeefly_entrypoint_3(s32))(PlayerState*);
extern void (*_bskazshock_entrypoint_8(s32))(PlayerState*);
extern void (*_bskazwingwhack_entrypoint_1(s32))(PlayerState*);
extern void (*_bskazshock_entrypoint_4(s32))(PlayerState*);
extern void (*_bskazwingwhack_entrypoint_0(s32))(PlayerState*);
extern void (*_bskazhatch_entrypoint_0(s32))(PlayerState*);
extern void (*_bskazspring_entrypoint_0(s32))(PlayerState*);
extern void (*_bskazmove_entrypoint_10(s32))(PlayerState*);
extern void (*_bsfirstp_entrypoint_19(s32))(PlayerState*);
extern void (*_bsfirstp_entrypoint_22(s32))(PlayerState*);
extern void (*_bsfirstp_entrypoint_35(s32))(PlayerState*);
extern void (*_bsfirstp_entrypoint_20(s32))(PlayerState*);
extern void (*_bsfirstp_entrypoint_21(s32))(PlayerState*);
extern void (*_bsfirstp_entrypoint_23(s32))(PlayerState*);
extern void (*_bsfirstp_entrypoint_24(s32))(PlayerState*);
extern void (*_bsfirstp_entrypoint_32(s32))(PlayerState*);
extern void (*_bsfirstp_entrypoint_33(s32))(PlayerState*);
extern void (*_bsfirstp_entrypoint_36(s32))(PlayerState*);
extern void (*_bsfirstp_entrypoint_34(s32))(PlayerState*);
extern void (*_bsfirstp_entrypoint_8(s32))(PlayerState*);
extern void (*_bsfirstp_entrypoint_29(s32))(PlayerState*);
extern void (*_bsfirstp_entrypoint_9(s32))(PlayerState*);
extern void (*_bsfirstp_entrypoint_11(s32))(PlayerState*);
extern void (*_bsfirstp_entrypoint_15(s32))(PlayerState*);
extern void (*_bsfirstp_entrypoint_16(s32))(PlayerState*);
extern void (*_bsfirstp_entrypoint_17(s32))(PlayerState*);
extern void (*_bskazcrouch_entrypoint_4(s32))(PlayerState*);
extern void (*_bskazstill_entrypoint_8(s32))(PlayerState*);
extern void (*_bskazjump_entrypoint_7(s32))(PlayerState*);
extern void (*_bskazjump_entrypoint_15(s32))(PlayerState*);
extern void (*_bskazjump_entrypoint_11(s32))(PlayerState*);
extern void (*_bsbanpackwhack_entrypoint_3(s32))(PlayerState*);
extern void (*_bsmumstill_entrypoint_1(s32))(PlayerState*);
extern void (*_bsmummove_entrypoint_4(s32))(PlayerState*);
extern void (*_bsmummove_entrypoint_3(s32))(PlayerState*);
extern void (*_bsmum_entrypoint_6(s32))(PlayerState*);
extern void (*_bsmum_entrypoint_5(s32))(PlayerState*);
extern void (*_bsmum_entrypoint_7(s32))(PlayerState*);
extern void (*_bsmum_entrypoint_3(s32))(PlayerState*);
extern void (*_bsmum_entrypoint_11(s32))(PlayerState*);
extern void (*_bsbswim_entrypoint_13(s32))(PlayerState*);
extern void (*_bsmum_entrypoint_14(s32))(PlayerState*);
extern void (*_bsmumstill_entrypoint_0(s32))(PlayerState*);
extern void (*_bsmumswim_entrypoint_4(s32))(PlayerState*);
extern void (*_bsmumswim_entrypoint_5(s32))(PlayerState*);
extern void (*_bsmumswim_entrypoint_6(s32))(PlayerState*);
extern void (*_bsmumswim_entrypoint_7(s32))(PlayerState*);
extern void (*_bsmumswim_entrypoint_3(s32))(PlayerState*);
extern void (*_bsmum_entrypoint_4(s32))(PlayerState*);
extern void (*_bsmum_entrypoint_12(s32))(PlayerState*);
extern void (*_bsmumattack_entrypoint_0(s32))(PlayerState*);
extern void (*_bsstatue_entrypoint_7(s32))(PlayerState*);
extern void (*_bsstatue_entrypoint_8(s32))(PlayerState*);
extern void (*_bsstatue_entrypoint_9(s32))(PlayerState*);
extern void (*_bsstatue_entrypoint_3(s32))(PlayerState*);
extern void (*_bsstatue_entrypoint_4(s32))(PlayerState*);
extern void (*_bsstatue_entrypoint_6(s32))(PlayerState*);
extern void (*_bsstatue_entrypoint_2(s32))(PlayerState*);
extern void (*_bsmumsplat_entrypoint_0(s32))(PlayerState*);
extern void (*_bskazow_entrypoint_0(s32))(PlayerState*);
extern void (*_bskazdie_entrypoint_3(s32))(PlayerState*);
extern void (*_bsdie_entrypoint_7(s32))(PlayerState*);
extern void (*_bsdie_entrypoint_11(s32))(PlayerState*);
extern void (*_bstnt_entrypoint_5(s32))(PlayerState*);
extern void (*_bstnt_entrypoint_6(s32))(PlayerState*);
extern void (*_bstnt_entrypoint_7(s32))(PlayerState*);
extern void (*_bstnt_entrypoint_9(s32))(PlayerState*);
extern void (*_bstnt_entrypoint_11(s32))(PlayerState*);
extern void (*_bstnt_entrypoint_12(s32))(PlayerState*);
extern void (*_bstnt_entrypoint_13(s32))(PlayerState*);
extern void (*_bstnt_entrypoint_14(s32))(PlayerState*);
extern void (*_bstnt_entrypoint_15(s32))(PlayerState*);
extern void (*_bstnt_entrypoint_1(s32))(PlayerState*);
extern void (*_bstnt_entrypoint_0(s32))(PlayerState*);
extern void (*_bstntswim_entrypoint_1(s32))(PlayerState*);
extern void (*_bstntswim_entrypoint_2(s32))(PlayerState*);
extern void (*_bstntswim_entrypoint_0(s32))(PlayerState*);
extern void (*_bsvan_entrypoint_4(s32))(PlayerState*);
extern void (*_bsvan_entrypoint_5(s32))(PlayerState*);
extern void (*_bsvan_entrypoint_6(s32))(PlayerState*);
extern void (*_bsvan_entrypoint_7(s32))(PlayerState*);
extern void (*_bsvan_entrypoint_10(s32))(PlayerState*);
extern void (*_bsvan_entrypoint_11(s32))(PlayerState*);
extern void (*_bsvan_entrypoint_12(s32))(PlayerState*);
extern void (*_bsvan_entrypoint_13(s32))(PlayerState*);
extern void (*_bsvan_entrypoint_14(s32))(PlayerState*);
extern void (*_bsvanswim_entrypoint_1(s32))(PlayerState*);
extern void (*_bsvanswim_entrypoint_2(s32))(PlayerState*);
extern void (*_bsvanswim_entrypoint_0(s32))(PlayerState*);
extern void (*_bsmumcast_entrypoint_4(s32))(PlayerState*);
extern void (*_bscrashout_entrypoint_3(s32))(PlayerState*);
extern void (*_bschokedie_entrypoint_3(s32))(PlayerState*);
extern void (*_bsvan_entrypoint_16(s32))(PlayerState*);
extern void (*_bstaxi_entrypoint_10(s32))(PlayerState*);
extern void (*_bstaxi_entrypoint_22(s32))(PlayerState*);
extern void (*_bstaxi_entrypoint_31(s32))(PlayerState*);
extern void (*_bstaxi_entrypoint_35(s32))(PlayerState*);
extern void (*_bstaxi_entrypoint_18(s32))(PlayerState*);
extern void (*_bstaxi_entrypoint_26(s32))(PlayerState*);
extern void (*_bstaxi_entrypoint_5(s32))(PlayerState*);
extern void (*_bstaxi_entrypoint_14(s32))(PlayerState*);
extern void (*_bsride_entrypoint_1(s32))(PlayerState*);
extern void (*_bsride_entrypoint_3(s32))(PlayerState*);
extern void (*_bssub_entrypoint_2(s32))(PlayerState*);
extern void (*_bssub_entrypoint_3(s32))(PlayerState*);
extern void (*_bssub_entrypoint_0(s32))(PlayerState*);
extern void (*_bssub_entrypoint_6(s32))(PlayerState*);
extern void (*_bssub_entrypoint_1(s32))(PlayerState*);
extern void (*_bssub_entrypoint_7(s32))(PlayerState*);
extern void (*_bsbabykaz_entrypoint_2(s32))(PlayerState*);
extern void (*_bsbabykaz_entrypoint_7(s32))(PlayerState*);
extern void (*_bsbabykaz_entrypoint_8(s32))(PlayerState*);
extern void (*_bsbabykaz_entrypoint_10(s32))(PlayerState*);
extern void (*_bsbabykaz_entrypoint_11(s32))(PlayerState*);
extern void (*_bsbabykaz_entrypoint_9(s32))(PlayerState*);
extern void (*_bsbabykaz_entrypoint_6(s32))(PlayerState*);
extern void (*_bsfirstp_entrypoint_30(s32))(PlayerState*);
extern void (*_bskazow_entrypoint_1(s32))(PlayerState*);
extern void (*_bstrexsmall_entrypoint_0(s32))(PlayerState*);
extern void (*_bstrexsmall_entrypoint_4(s32))(PlayerState*);
extern void (*_bstrexsmall_entrypoint_5(s32))(PlayerState*);
extern void (*_bstrexsmall_entrypoint_6(s32))(PlayerState*);
extern void (*_bstrexsmall_entrypoint_8(s32))(PlayerState*);
extern void (*_bstrexsmall_entrypoint_9(s32))(PlayerState*);
extern void (*_bstrexsmall_entrypoint_10(s32))(PlayerState*);
extern void (*_bstrexsmall_entrypoint_11(s32))(PlayerState*);
extern void (*_bstrexsmall_entrypoint_12(s32))(PlayerState*);
extern void (*_bstrexsmall_entrypoint_13(s32))(PlayerState*);
extern void (*_bstrexsmall_entrypoint_14(s32))(PlayerState*);
extern void (*_bstrexsmall_entrypoint_15(s32))(PlayerState*);
extern void (*_bstrexlarge_entrypoint_0(s32))(PlayerState*);
extern void (*_bstrexlarge_entrypoint_4(s32))(PlayerState*);
extern void (*_bstrexlarge_entrypoint_5(s32))(PlayerState*);
extern void (*_bstrexlarge_entrypoint_6(s32))(PlayerState*);
extern void (*_bstrexlarge_entrypoint_8(s32))(PlayerState*);
extern void (*_bstrexlarge_entrypoint_9(s32))(PlayerState*);
extern void (*_bstrexlarge_entrypoint_10(s32))(PlayerState*);
extern void (*_bstrexlarge_entrypoint_11(s32))(PlayerState*);
extern void (*_bstrexlarge_entrypoint_12(s32))(PlayerState*);
extern void (*_bstrexlarge_entrypoint_13(s32))(PlayerState*);
extern void (*_bstrexlarge_entrypoint_14(s32))(PlayerState*);
extern void (*_bstrexlarge_entrypoint_15(s32))(PlayerState*);
extern void (*_bskaztorpedo_entrypoint_0(s32))(PlayerState*);
extern void (*_bskaztorpedo_entrypoint_1(s32))(PlayerState*);
extern void (*_bskaztorpedo_entrypoint_2(s32))(PlayerState*);
extern void (*_bskaztorpedo_entrypoint_3(s32))(PlayerState*);
extern void (*_bsbswim_entrypoint_12(s32))(PlayerState*);
extern void (*_bskaztorpedo_entrypoint_4(s32))(PlayerState*);
extern void (*_bskaztorpedo_entrypoint_5(s32))(PlayerState*);
extern void (*_bskaztorpedo_entrypoint_6(s32))(PlayerState*);
extern void (*_bskazglide_entrypoint_1(s32))(PlayerState*);
extern void (*_bskazglide_entrypoint_2(s32))(PlayerState*);
extern void (*_bskazpaddle_entrypoint_2(s32))(PlayerState*);
extern void (*_bskazpaddle_entrypoint_1(s32))(PlayerState*);
extern void (*_bskazpaddle_entrypoint_3(s32))(PlayerState*);
extern void (*_bskazpaddle_entrypoint_0(s32))(PlayerState*);
extern void (*_bskazfly_entrypoint_0(s32))(PlayerState*);
extern void (*_bskazfly_entrypoint_1(s32))(PlayerState*);
extern void (*_bsbansack_entrypoint_1(s32))(PlayerState*);
extern void (*_bsbansack_entrypoint_2(s32))(PlayerState*);
extern void (*_bsbansack_entrypoint_9(s32))(PlayerState*);
extern void (*_bsbansack_entrypoint_8(s32))(PlayerState*);
extern void (*_bsbansack_entrypoint_0(s32))(PlayerState*);
extern void (*_bskaztorpedo_entrypoint_7(s32))(PlayerState*);
extern void (*_bsbansack_entrypoint_3(s32))(PlayerState*);
extern void (*_bsbanshack_entrypoint_0(s32))(PlayerState*);
extern void (*_bsbanshack_entrypoint_1(s32))(PlayerState*);
extern void (*_bsbanshack_entrypoint_6(s32))(PlayerState*);
extern void (*_bsbanshack_entrypoint_3(s32))(PlayerState*);
extern void (*_bsbanshack_entrypoint_2(s32))(PlayerState*);
extern void (*_bsbansnooze_entrypoint_5(s32))(PlayerState*);
extern void (*_bsbansnooze_entrypoint_2(s32))(PlayerState*);
extern void (*_bsbansnooze_entrypoint_0(s32))(PlayerState*);
extern void (*_bsbansnooze_entrypoint_1(s32))(PlayerState*);
extern void (*_bskazfly_entrypoint_7(s32))(PlayerState*);
extern void (*_bskazfly_entrypoint_2(s32))(PlayerState*);
extern void (*_bskazfly_entrypoint_3(s32))(PlayerState*);
extern void (*_bskazfly_entrypoint_4(s32))(PlayerState*);
extern void (*_bskazfly_entrypoint_5(s32))(PlayerState*);
extern void (*_bskazfly_entrypoint_8(s32))(PlayerState*);
extern void (*_bskazfly_entrypoint_6(s32))(PlayerState*);
extern void (*_bskazfly_entrypoint_9(s32))(PlayerState*);
extern void (*_bsbtrot_entrypoint_55(s32))(PlayerState*);
extern void (*_bsbtrot_entrypoint_51(s32))(PlayerState*);
extern void (*_bssnowball_entrypoint_11(s32))(PlayerState*);
extern void (*_bssnowball_entrypoint_7(s32))(PlayerState*);
extern void (*_bssnowball_entrypoint_6(s32))(PlayerState*);
extern void (*_bssnowball_entrypoint_5(s32))(PlayerState*);
extern void (*_bssnowball_entrypoint_8(s32))(PlayerState*);
extern void (*_bssnowball_entrypoint_3(s32))(PlayerState*);
extern void (*_bssnowball_entrypoint_4(s32))(PlayerState*);
extern void (*_bssnowball_entrypoint_9(s32))(PlayerState*);
extern void (*_bssnowball_entrypoint_10(s32))(PlayerState*);
extern void (*_bskazshoesspringjump_entrypoint_3(s32))(PlayerState*);
extern void (*_bskazshoessuckspline_entrypoint_8(s32))(PlayerState*);
extern void (*_bskazshoessuckspline_entrypoint_4(s32))(PlayerState*);
extern void (*_bsbreegullbash_entrypoint_3(s32))(PlayerState*);
extern void (*_bsbkflamethrower_entrypoint_4(s32))(PlayerState*);
extern void (*_bskazflamethrower_entrypoint_4(s32))(PlayerState*);
extern void (*_bsbeefly_entrypoint_4(s32))(PlayerState*);
extern void (*_bskazglide_entrypoint_3(s32))(PlayerState*);
extern void (*_bskazglide_entrypoint_4(s32))(PlayerState*);
extern void (*_bsledge_entrypoint_8(s32))(PlayerState*);

s32 func_8009CA70(PlayerState* self, BanjoStateId state, s32 mask) {
    return (D_80117F30[state].flags & mask) ? TRUE : FALSE;
}

void (*func_8009CAAC(PlayerState* self, BanjoStateId state))(PlayerState*) {
    if (D_80117F30[state].getHandler != NULL) {
        return D_80117F30[state].getHandler(0);
    }
    return NULL;
}

void (*func_8009CAF8(PlayerState* self, BanjoStateId state))(PlayerState*) {
    if (D_80117F30[state].getHandler != NULL) {
        return D_80117F30[state].getHandler(1);
    }
    return NULL;
}

void (*func_8009CB44(PlayerState* self, BanjoStateId state))(PlayerState*) {
    if (D_80117F30[state].getHandler != NULL) {
        return D_80117F30[state].getHandler(3);
    }
    return NULL;
}

void (*func_8009CB90(PlayerState* self, BanjoStateId state))(PlayerState*) {
    if (D_80117F30[state].getHandler != NULL) {
        return D_80117F30[state].getHandler(2);
    }
    return NULL;
}

s32 func_8009CBDC(PlayerState* self, s32 state) {
    return D_80117F30[state].unk2;
}

void func_8009CBFC(PlayerState* self) {
}

BsStateInfo D_80117F30[401] = {
    { 0x0, 0, 0x0, NULL },
    { 0x1, 0, 0x500000, _bsstand_entrypoint_3 },
    { 0x2, 0, 0x500000, _bswalk_entrypoint_9 },
    { 0x3, 0, 0x500000, _bswalk_entrypoint_13 },
    { 0x4, 0, 0x500000, _bswalk_entrypoint_17 },
    { 0x5, 0, 0x500000, _bsjump_entrypoint_3 },
    { 0x6, 0, 0x500000, _bsclaw_entrypoint_3 },
    { 0x7, 0, 0x508000, _bscrouch_entrypoint_3 },
    { 0x8, 0, 0x5000C0, _bsbtrot_entrypoint_15 },
    { 0x9, 0, 0x180000, _bsbegghead_entrypoint_3 },
    { 0xA, 0, 0x180000, _bsbeggass_entrypoint_3 },
    { 0xB, 0, 0x0, NULL },
    { 0xC, 0, 0x500000, _bsturn_entrypoint_3 },
    { 0xD, 0, 0x500000, _bstimeout_entrypoint_7 },
    { 0xE, 0, 0x402000, _bsow_entrypoint_3 },
    { 0xF, 0, 0x500000, _bsbbuster_entrypoint_0 },
    { 0x10, 0, 0x500000, _bsbflap_entrypoint_3 },
    { 0x11, 0, 0x500000, _bsbpeck_entrypoint_3 },
    { 0x12, 0, 0x500000, _bsbflip_entrypoint_3 },
    { 0x13, 0, 0x500000, _bsbbarge_entrypoint_0 },
    { 0x14, 0, 0x500040, _bsbtrot_entrypoint_3 },
    { 0x15, 0, 0x5000C0, _bsbtrot_entrypoint_7 },
    { 0x16, 0, 0x5000C0, _bsbtrot_entrypoint_11 },
    { 0x17, 0, 0x5000C0, _bsbtrot_entrypoint_19 },
    { 0x18, 9, 0x0, _bsbfly_entrypoint_7 },
    { 0x19, 11, 0x100002, _bsbswim_entrypoint_2 },
    { 0x1A, 0, 0x500000, _bsbwhirl_entrypoint_3 },
    { 0x1B, 0, 0x500000, _bsbwhirl_entrypoint_7 },
    { 0x1C, 0, 0x500000, _bsbwhirl_entrypoint_11 },
    { 0x1D, 0, 0x500000, _bsbwhirl_entrypoint_15 },
    { 0x1E, 0, 0x500000, _bsbwhirl_entrypoint_19 },
    { 0x1F, 0, 0x501000, _bswalk_entrypoint_5 },
    { 0x20, 0, 0x500000, _bsstand_entrypoint_7 },
    { 0x21, 0, 0x100000, _bsbshock_entrypoint_3 },
    { 0x22, 0, 0x100000, _bsbshock_entrypoint_7 },
    { 0x23, 0, 0x0, _bsbfly_entrypoint_0 },
    { 0x24, 9, 0x0, _bsbfly_entrypoint_1 },
    { 0x25, 8, 0x0, _bsblongleg_entrypoint_3 },
    { 0x26, 8, 0x0, _bsblongleg_entrypoint_7 },
    { 0x27, 8, 0x0, _bsblongleg_entrypoint_11 },
    { 0x28, 8, 0x0, _bsblongleg_entrypoint_19 },
    { 0x29, 8, 0x0, _bsblongleg_entrypoint_15 },
    { 0x2A, 9, 0x0, _bsbfly_entrypoint_2 },
    { 0x2B, 11, 0x100002, _bsbswim_entrypoint_0 },
    { 0x2C, 11, 0x100002, _bsbswim_entrypoint_1 },
    { 0x2D, 0, 0x100001, _bsswim_entrypoint_0 },
    { 0x2E, 0, 0x100001, _bsswim_entrypoint_1 },
    { 0x2F, 0, 0x500000, _bsjump_entrypoint_7 },
    { 0x30, 11, 0x100002, _bsbswim_entrypoint_7 },
    { 0x31, 0, 0x500000, _bstwirl_entrypoint_0 },
    { 0x32, 21, 0x0, _bswasher_entrypoint_9 },
    { 0x33, 21, 0x0, _bswasher_entrypoint_5 },
    { 0x34, 0, 0x0, _bsjig_entrypoint_11 },
    { 0x35, 21, 0x0, _bswasher_entrypoint_4 },
    { 0x36, 21, 0x0, _bswasher_entrypoint_3 },
    { 0x37, 21, 0x0, _bswasher_entrypoint_10 },
    { 0x38, 21, 0x0, _bswasher_entrypoint_11 },
    { 0x39, 11, 0x100002, _bsbswim_entrypoint_3 },
    { 0x3A, 0, 0x100400, _bscarry_entrypoint_1 },
    { 0x3B, 0, 0x100400, _bscarry_entrypoint_2 },
    { 0x3C, 0, 0x0, _bstalk_entrypoint_3 },
    { 0x3D, 0, 0x0, _bsjump_entrypoint_20 },
    { 0x3E, 21, 0x2000, _bswasher_entrypoint_6 },
    { 0x3F, 0, 0x0, _bsjump_entrypoint_15 },
    { 0x40, 0, 0x408, _bscarry_entrypoint_3 },
    { 0x41, 0, 0x4, _bsdie_entrypoint_3 },
    { 0x42, 0, 0x0, _bssilowait_entrypoint_0 },
    { 0x43, 21, 0x4, _bswasher_entrypoint_1 },
    { 0x44, 0, 0x0, _bsjig_entrypoint_6 },
    { 0x45, 0, 0x1000C0, _bsbtrot_entrypoint_23 },
    { 0x46, 15, 0x2, _bssub_entrypoint_5 },
    { 0x47, 8, 0x0, _bskazstilt_entrypoint_3 },
    { 0x48, 8, 0x0, _bskazstilt_entrypoint_7 },
    { 0x49, 8, 0x0, _bskazstilt_entrypoint_11 },
    { 0x4A, 8, 0x0, _bskazstilt_entrypoint_19 },
    { 0x4B, 8, 0x0, _bskazstilt_entrypoint_15 },
    { 0x4C, 0, 0x140002, _bsbswim_entrypoint_10 },
    { 0x4D, 8, 0x0, _bskazstilt_entrypoint_23 },
    { 0x4E, 8, 0x0, _bskazstilt_entrypoint_27 },
    { 0x4F, 10, 0x0, _bsclimb_entrypoint_3 },
    { 0x50, 10, 0x0, _bsclimb_entrypoint_7 },
    { 0x51, 0, 0x0, _bsjump_entrypoint_11 },
    { 0x52, 0, 0x0, NULL },
    { 0x53, 0, 0x0, _bstimeout_entrypoint_3 },
    { 0x54, 11, 0x2, _bsbswim_entrypoint_8 },
    { 0x55, 8, 0x0, _bsblongleg_entrypoint_23 },
    { 0x56, 0, 0x0, _bsrebound_entrypoint_0 },
    { 0x57, 9, 0x0, _bsbfly_entrypoint_3 },
    { 0x58, 0, 0x0, _bsbfly_entrypoint_4 },
    { 0x59, 9, 0x2000, _bsbfly_entrypoint_5 },
    { 0x5A, 0, 0x0, NULL },
    { 0x5B, 0, 0x0, _bsthrow_entrypoint_3 },
    { 0x5C, 8, 0x8, _bskazstilt_entrypoint_31 },
    { 0x5D, 21, 0x8, _bswasher_entrypoint_2 },
    { 0x5E, 19, 0x8, _bsbanshack_entrypoint_4 },
    { 0x5F, 19, 0x10, _bsbanshack_entrypoint_5 },
    { 0x60, 20, 0x8, _bsbansnooze_entrypoint_3 },
    { 0x61, 20, 0x10, _bsbansnooze_entrypoint_4 },
    { 0x62, 8, 0x10, _bsblongleg_entrypoint_27 },
    { 0x63, 12, 0x8, _bstntswim_entrypoint_4 },
    { 0x64, 12, 0x10, _bstntswim_entrypoint_3 },
    { 0x65, 0, 0x100001, _bskazpaddle_entrypoint_4 },
    { 0x66, 0, 0x100009, _bskazpaddle_entrypoint_5 },
    { 0x67, 0, 0x180000, _bskazegghead_entrypoint_3 },
    { 0x68, 0, 0x180000, _bskazeggass_entrypoint_3 },
    { 0x69, 0, 0x0, _bssplitup_entrypoint_19 },
    { 0x6A, 0, 0x0, _bssplitup_entrypoint_15 },
    { 0x6B, 1, 0x10, _bsbeemain_entrypoint_10 },
    { 0x6C, 0, 0x500000, _bsbanbflip_entrypoint_3 },
    { 0x6D, 11, 0x100002, _bsbanswim_entrypoint_0 },
    { 0x6E, 18, 0x8, _bsbansack_entrypoint_6 },
    { 0x6F, 14, 0x8000, _bstaxi_entrypoint_6 },
    { 0x70, 7, 0x10, _bsstatue_entrypoint_5 },
    { 0x71, 0, 0xC0, _bsbtrot_entrypoint_27 },
    { 0x72, 0, 0x0, _bssplat_entrypoint_1 },
    { 0x73, 0, 0x10, _bsrest_entrypoint_4 },
    { 0x74, 0, 0x10, _bsrest_entrypoint_12 },
    { 0x75, 0, 0x10, _bsrest_entrypoint_8 },
    { 0x76, 9, 0x10, _bsbfly_entrypoint_8 },
    { 0x77, 0, 0x100011, _bsswim_entrypoint_2 },
    { 0x78, 11, 0x100012, _bsbswim_entrypoint_9 },
    { 0x79, 0, 0xD0, _bsbtrot_entrypoint_31 },
    { 0x7A, 0, 0x100000, _bswalk_entrypoint_21 },
    { 0x7B, 0, 0x20C0, _bsbtrot_entrypoint_35 },
    { 0x7C, 0, 0x2000, _bsride_entrypoint_0 },
    { 0x7D, 18, 0x2000, _bsbansack_entrypoint_4 },
    { 0x7E, 18, 0x0, _bsbansack_entrypoint_5 },
    { 0x7F, 11, 0x2002, _bsbswim_entrypoint_4 },
    { 0x80, 18, 0x10, _bsbansack_entrypoint_7 },
    { 0x81, 11, 0x100002, _bsbanswim_entrypoint_1 },
    { 0x82, 11, 0x100002, _bsbanswim_entrypoint_2 },
    { 0x83, 15, 0x100002, _bssub_entrypoint_4 },
    { 0x84, 11, 0x108002, _bsbswim_entrypoint_14 },
    { 0x85, 1, 0x0, _bsbeemain_entrypoint_0 },
    { 0x86, 1, 0x0, _bsbeemain_entrypoint_1 },
    { 0x87, 1, 0x0, _bsbeemain_entrypoint_2 },
    { 0x88, 1, 0x0, _bsbeemain_entrypoint_3 },
    { 0x89, 1, 0x2000, _bsbeemain_entrypoint_7 },
    { 0x8A, 1, 0x4, _bsbeemain_entrypoint_9 },
    { 0x8B, 1, 0x0, _bsbeefly_entrypoint_0 },
    { 0x8C, 1, 0x4000, _bsbeefly_entrypoint_1 },
    { 0x8D, 1, 0x4010, _bsbeefly_entrypoint_2 },
    { 0x8E, 21, 0x0, _bswasher_entrypoint_7 },
    { 0x8F, 0, 0x90, _bskazstill_entrypoint_10 },
    { 0x90, 11, 0x100002, _bsbanswim_entrypoint_3 },
    { 0x91, 9, 0x2000, _bsbfly_entrypoint_6 },
    { 0x92, 21, 0x10, _bswasher_entrypoint_8 },
    { 0x93, 0, 0x100088, _bskazstill_entrypoint_9 },
    { 0x94, 0, 0x2020, _bsbabykaz_entrypoint_12 },
    { 0x95, 0, 0x1000C0, _bsbtrot_entrypoint_47 },
    { 0x96, 0, 0x100009, _bsswim_entrypoint_3 },
    { 0x97, 11, 0x10000A, _bsbswim_entrypoint_11 },
    { 0x98, 0, 0x100008, _bsstand_entrypoint_12 },
    { 0x99, 9, 0x8, _bsbfly_entrypoint_9 },
    { 0x9A, 0, 0xC8, _bsbtrot_entrypoint_39 },
    { 0x9B, 8, 0x8, _bsblongleg_entrypoint_31 },
    { 0x9C, 0, 0x1000C0, _bsbtrot_entrypoint_43 },
    { 0x9D, 1, 0x8, _bsbeemain_entrypoint_11 },
    { 0x9E, 10, 0x10, _bsclimb_entrypoint_11 },
    { 0x9F, 0, 0x1400, _bscarry_entrypoint_0 },
    { 0xA0, 0, 0x400, _bscarry_entrypoint_4 },
    { 0xA1, 5, 0x20020, _bsfirstp_entrypoint_31 },
    { 0xA2, 11, 0x2, _bsbswim_entrypoint_6 },
    { 0xA3, 1, 0x0, _bsbeemain_entrypoint_8 },
    { 0xA4, 0, 0x8, _bsbwhirl_entrypoint_23 },
    { 0xA5, 0, 0x10, _bsbwhirl_entrypoint_27 },
    { 0xA6, 2, 0x0, _bsledge_entrypoint_4 },
    { 0xA7, 2, 0x0, _bsledge_entrypoint_3 },
    { 0xA8, 2, 0x0, _bsledge_entrypoint_2 },
    { 0xA9, 2, 0x0, _bsledge_entrypoint_0 },
    { 0xAA, 2, 0x0, _bsledge_entrypoint_1 },
    { 0xAB, 3, 0x4, _bsstonehead_entrypoint_7 },
    { 0xAC, 3, 0x100008, _bsstonehead_entrypoint_11 },
    { 0xAD, 3, 0x100000, _bsstonehead_entrypoint_15 },
    { 0xAE, 3, 0x100000, _bsstonehead_entrypoint_19 },
    { 0xAF, 3, 0x2000, _bsstonehead_entrypoint_27 },
    { 0xB0, 3, 0x0, _bsstonehead_entrypoint_31 },
    { 0xB1, 3, 0x10, _bsstonehead_entrypoint_35 },
    { 0xB2, 3, 0x100000, _bsstonehead_entrypoint_23 },
    { 0xB3, 3, 0x100000, _bsstonehead_entrypoint_43 },
    { 0xB4, 3, 0x100000, _bsstonehead_entrypoint_3 },
    { 0xB5, 3, 0x100000, _bsstonehead_entrypoint_39 },
    { 0xB6, 0, 0x100000, _bsbbilldrill_entrypoint_3 },
    { 0xB7, 0, 0x0, _bsride_entrypoint_2 },
    { 0xB8, 0, 0x0, _bssplitup_entrypoint_11 },
    { 0xB9, 0, 0x0, _bssplitup_entrypoint_3 },
    { 0xBA, 0, 0x0, _bssplitup_entrypoint_7 },
    { 0xBB, 0, 0x500080, _bskazstill_entrypoint_3 },
    { 0xBC, 0, 0x500080, _bskazmove_entrypoint_4 },
    { 0xBD, 0, 0x500080, _bskazjump_entrypoint_3 },
    { 0xBE, 0, 0x400200, _bskazglide_entrypoint_0 },
    { 0xBF, 11, 0x2, _bsbswim_entrypoint_5 },
    { 0xC0, 1, 0x4000, _bsbeefly_entrypoint_3 },
    { 0xC1, 0, 0x100000, _bskazshock_entrypoint_8 },
    { 0xC2, 0, 0x500000, _bskazwingwhack_entrypoint_1 },
    { 0xC3, 0, 0x100000, _bskazshock_entrypoint_4 },
    { 0xC4, 0, 0x100000, _bskazwingwhack_entrypoint_0 },
    { 0xC5, 0, 0x8000, _bskazhatch_entrypoint_0 },
    { 0xC6, 0, 0x500000, _bskazspring_entrypoint_0 },
    { 0xC7, 0, 0x500080, _bskazmove_entrypoint_10 },
    { 0xC8, 5, 0x0, _bsfirstp_entrypoint_19 },
    { 0xC9, 5, 0x0, _bsfirstp_entrypoint_22 },
    { 0xCA, 5, 0x10000, _bsfirstp_entrypoint_35 },
    { 0xCB, 5, 0x0, _bsfirstp_entrypoint_20 },
    { 0xCC, 5, 0x0, _bsfirstp_entrypoint_21 },
    { 0xCD, 5, 0x8, _bsfirstp_entrypoint_23 },
    { 0xCE, 5, 0x8, _bsfirstp_entrypoint_24 },
    { 0xCF, 5, 0x0, _bsfirstp_entrypoint_32 },
    { 0xD0, 5, 0x0, _bsfirstp_entrypoint_33 },
    { 0xD1, 5, 0x10000, _bsfirstp_entrypoint_36 },
    { 0xD2, 5, 0x0, _bsfirstp_entrypoint_34 },
    { 0xD3, 0, 0x0, NULL },
    { 0xD4, 0, 0x0, NULL },
    { 0xD5, 0, 0x0, NULL },
    { 0xD6, 5, 0x10000, _bsfirstp_entrypoint_8 },
    { 0xD7, 5, 0x20000, _bsfirstp_entrypoint_29 },
    { 0xD8, 5, 0x10000, _bsfirstp_entrypoint_9 },
    { 0xD9, 5, 0x0, _bsfirstp_entrypoint_11 },
    { 0xDA, 5, 0x0, _bsfirstp_entrypoint_15 },
    { 0xDB, 5, 0x4, _bsfirstp_entrypoint_16 },
    { 0xDC, 5, 0x4, _bsfirstp_entrypoint_17 },
    { 0xDD, 0, 0x508000, _bskazcrouch_entrypoint_4 },
    { 0xDE, 0, 0x500080, _bskazstill_entrypoint_8 },
    { 0xDF, 0, 0x80, _bskazjump_entrypoint_7 },
    { 0xE0, 0, 0x0, _bskazjump_entrypoint_15 },
    { 0xE1, 0, 0x0, _bskazjump_entrypoint_11 },
    { 0xE2, 0, 0x0, NULL },
    { 0xE3, 0, 0x0, NULL },
    { 0xE4, 0, 0x0, _bsbanpackwhack_entrypoint_3 },
    { 0xE5, 6, 0x500000, _bsmumstill_entrypoint_1 },
    { 0xE6, 6, 0x500000, _bsmummove_entrypoint_4 },
    { 0xE7, 6, 0x500000, _bsmummove_entrypoint_3 },
    { 0xE8, 6, 0x500000, _bsmum_entrypoint_6 },
    { 0xE9, 6, 0x500000, _bsmum_entrypoint_5 },
    { 0xEA, 6, 0x402000, _bsmum_entrypoint_7 },
    { 0xEB, 6, 0x4, _bsmum_entrypoint_3 },
    { 0xEC, 6, 0x400000, _bsmum_entrypoint_11 },
    { 0xED, 11, 0x8102, _bsbswim_entrypoint_13 },
    { 0xEE, 6, 0x0, _bsmum_entrypoint_14 },
    { 0xEF, 6, 0x500000, _bsmumstill_entrypoint_0 },
    { 0xF0, 6, 0x100001, _bsmumswim_entrypoint_4 },
    { 0xF1, 6, 0x100001, _bsmumswim_entrypoint_5 },
    { 0xF2, 6, 0x100011, _bsmumswim_entrypoint_6 },
    { 0xF3, 6, 0x100009, _bsmumswim_entrypoint_7 },
    { 0xF4, 6, 0x140002, _bsmumswim_entrypoint_3 },
    { 0xF5, 6, 0x100008, _bsmum_entrypoint_4 },
    { 0xF6, 6, 0x10, _bsmum_entrypoint_12 },
    { 0xF7, 6, 0x500000, _bsmumattack_entrypoint_0 },
    { 0xF8, 7, 0x0, _bsstatue_entrypoint_7 },
    { 0xF9, 7, 0x0, _bsstatue_entrypoint_8 },
    { 0xFA, 7, 0x0, _bsstatue_entrypoint_9 },
    { 0xFB, 7, 0x0, _bsstatue_entrypoint_3 },
    { 0xFC, 7, 0x0, _bsstatue_entrypoint_4 },
    { 0xFD, 7, 0x0, _bsstatue_entrypoint_6 },
    { 0xFE, 7, 0x8, _bsstatue_entrypoint_2 },
    { 0xFF, 6, 0x0, _bsmumsplat_entrypoint_0 },
    { 0x100, 0, 0x2080, _bskazow_entrypoint_0 },
    { 0x101, 0, 0x4, _bskazdie_entrypoint_3 },
    { 0x102, 0, 0x4, _bsdie_entrypoint_7 },
    { 0x103, 0, 0x4, _bsdie_entrypoint_11 },
    { 0x104, 12, 0x4, _bstnt_entrypoint_5 },
    { 0x105, 12, 0x8, _bstnt_entrypoint_6 },
    { 0x106, 12, 0x0, _bstnt_entrypoint_7 },
    { 0x107, 12, 0x0, _bstnt_entrypoint_9 },
    { 0x108, 12, 0x0, _bstnt_entrypoint_11 },
    { 0x109, 12, 0x2000, _bstnt_entrypoint_12 },
    { 0x10A, 12, 0x0, _bstnt_entrypoint_13 },
    { 0x10B, 12, 0x10, _bstnt_entrypoint_14 },
    { 0x10C, 12, 0x0, _bstnt_entrypoint_15 },
    { 0x10D, 12, 0x0, _bstnt_entrypoint_1 },
    { 0x10E, 12, 0x0, _bstnt_entrypoint_0 },
    { 0x10F, 12, 0x100001, _bstntswim_entrypoint_1 },
    { 0x110, 12, 0x100001, _bstntswim_entrypoint_2 },
    { 0x111, 12, 0x140002, _bstntswim_entrypoint_0 },
    { 0x112, 13, 0x4, _bsvan_entrypoint_4 },
    { 0x113, 13, 0x8, _bsvan_entrypoint_5 },
    { 0x114, 13, 0x0, _bsvan_entrypoint_6 },
    { 0x115, 13, 0x0, _bsvan_entrypoint_7 },
    { 0x116, 13, 0x0, _bsvan_entrypoint_10 },
    { 0x117, 13, 0x2000, _bsvan_entrypoint_11 },
    { 0x118, 13, 0x0, _bsvan_entrypoint_12 },
    { 0x119, 13, 0x10, _bsvan_entrypoint_13 },
    { 0x11A, 13, 0x0, _bsvan_entrypoint_14 },
    { 0x11B, 13, 0x1, _bsvanswim_entrypoint_1 },
    { 0x11C, 13, 0x1, _bsvanswim_entrypoint_2 },
    { 0x11D, 13, 0x40002, _bsvanswim_entrypoint_0 },
    { 0x11E, 6, 0x0, _bsmumcast_entrypoint_4 },
    { 0x11F, 0, 0x0, _bscrashout_entrypoint_3 },
    { 0x120, 0, 0x4, _bschokedie_entrypoint_3 },
    { 0x121, 13, 0x0, _bsvan_entrypoint_16 },
    { 0x122, 14, 0x108000, _bstaxi_entrypoint_10 },
    { 0x123, 14, 0x108000, _bstaxi_entrypoint_22 },
    { 0x124, 14, 0x108000, _bstaxi_entrypoint_31 },
    { 0x125, 14, 0x108000, _bstaxi_entrypoint_35 },
    { 0x126, 14, 0x108000, _bstaxi_entrypoint_18 },
    { 0x127, 14, 0x108000, _bstaxi_entrypoint_26 },
    { 0x128, 14, 0x108000, _bstaxi_entrypoint_5 },
    { 0x129, 14, 0x108000, _bstaxi_entrypoint_14 },
    { 0x12A, 0, 0x2000, _bsride_entrypoint_1 },
    { 0x12B, 0, 0x2000, _bsride_entrypoint_3 },
    { 0x12C, 15, 0x2, _bssub_entrypoint_2 },
    { 0x12D, 15, 0x2002, _bssub_entrypoint_3 },
    { 0x12E, 15, 0x6, _bssub_entrypoint_0 },
    { 0x12F, 15, 0x12, _bssub_entrypoint_6 },
    { 0x130, 15, 0xA, _bssub_entrypoint_1 },
    { 0x131, 15, 0x2, _bssub_entrypoint_7 },
    { 0x132, 0, 0x20, _bsbabykaz_entrypoint_2 },
    { 0x133, 0, 0x20, _bsbabykaz_entrypoint_7 },
    { 0x134, 0, 0x20, _bsbabykaz_entrypoint_8 },
    { 0x135, 0, 0x20, _bsbabykaz_entrypoint_10 },
    { 0x136, 0, 0x20, _bsbabykaz_entrypoint_11 },
    { 0x137, 0, 0x30, _bsbabykaz_entrypoint_9 },
    { 0x138, 0, 0x28, _bsbabykaz_entrypoint_6 },
    { 0x139, 5, 0x20020, _bsfirstp_entrypoint_30 },
    { 0x13A, 0, 0x0, _bskazow_entrypoint_1 },
    { 0x13B, 16, 0x0, _bstrexsmall_entrypoint_0 },
    { 0x13C, 16, 0x4, _bstrexsmall_entrypoint_4 },
    { 0x13D, 16, 0x8, _bstrexsmall_entrypoint_5 },
    { 0x13E, 16, 0x0, _bstrexsmall_entrypoint_6 },
    { 0x13F, 16, 0x0, _bstrexsmall_entrypoint_8 },
    { 0x140, 16, 0x2000, _bstrexsmall_entrypoint_9 },
    { 0x141, 16, 0x0, _bstrexsmall_entrypoint_10 },
    { 0x142, 16, 0x10, _bstrexsmall_entrypoint_11 },
    { 0x143, 16, 0x200000, _bstrexsmall_entrypoint_12 },
    { 0x144, 16, 0x0, _bstrexsmall_entrypoint_13 },
    { 0x145, 16, 0x0, _bstrexsmall_entrypoint_14 },
    { 0x146, 16, 0x0, _bstrexsmall_entrypoint_15 },
    { 0x147, 17, 0x0, _bstrexlarge_entrypoint_0 },
    { 0x148, 17, 0x4, _bstrexlarge_entrypoint_4 },
    { 0x149, 17, 0x8, _bstrexlarge_entrypoint_5 },
    { 0x14A, 17, 0x0, _bstrexlarge_entrypoint_6 },
    { 0x14B, 17, 0x0, _bstrexlarge_entrypoint_8 },
    { 0x14C, 17, 0x2000, _bstrexlarge_entrypoint_9 },
    { 0x14D, 17, 0x0, _bstrexlarge_entrypoint_10 },
    { 0x14E, 17, 0x10, _bstrexlarge_entrypoint_11 },
    { 0x14F, 17, 0x200000, _bstrexlarge_entrypoint_12 },
    { 0x150, 17, 0x0, _bstrexlarge_entrypoint_13 },
    { 0x151, 17, 0x0, _bstrexlarge_entrypoint_14 },
    { 0x152, 17, 0x0, _bstrexlarge_entrypoint_15 },
    { 0x153, 0, 0x8102, _bskaztorpedo_entrypoint_0 },
    { 0x154, 0, 0x8102, _bskaztorpedo_entrypoint_1 },
    { 0x155, 0, 0x8112, _bskaztorpedo_entrypoint_2 },
    { 0x156, 0, 0x810A, _bskaztorpedo_entrypoint_3 },
    { 0x157, 11, 0x8102, _bsbswim_entrypoint_12 },
    { 0x158, 0, 0x8102, _bskaztorpedo_entrypoint_4 },
    { 0x159, 0, 0x8102, _bskaztorpedo_entrypoint_5 },
    { 0x15A, 0, 0xA102, _bskaztorpedo_entrypoint_6 },
    { 0x15B, 0, 0x2200, _bskazglide_entrypoint_1 },
    { 0x15C, 0, 0x0, _bskazglide_entrypoint_2 },
    { 0x15D, 0, 0x100001, _bskazpaddle_entrypoint_2 },
    { 0x15E, 0, 0x100001, _bskazpaddle_entrypoint_1 },
    { 0x15F, 0, 0x100001, _bskazpaddle_entrypoint_3 },
    { 0x160, 0, 0x140002, _bskazpaddle_entrypoint_0 },
    { 0x161, 0, 0x0, _bskazfly_entrypoint_0 },
    { 0x162, 9, 0x0, _bskazfly_entrypoint_1 },
    { 0x163, 18, 0x0, _bsbansack_entrypoint_1 },
    { 0x164, 18, 0x0, _bsbansack_entrypoint_2 },
    { 0x165, 18, 0x0, _bsbansack_entrypoint_9 },
    { 0x166, 18, 0x0, _bsbansack_entrypoint_8 },
    { 0x167, 18, 0x1, _bsbansack_entrypoint_0 },
    { 0x168, 0, 0x8102, _bskaztorpedo_entrypoint_7 },
    { 0x169, 18, 0x0, _bsbansack_entrypoint_3 },
    { 0x16A, 19, 0x0, _bsbanshack_entrypoint_0 },
    { 0x16B, 19, 0x0, _bsbanshack_entrypoint_1 },
    { 0x16C, 19, 0x0, _bsbanshack_entrypoint_6 },
    { 0x16D, 19, 0x0, _bsbanshack_entrypoint_3 },
    { 0x16E, 19, 0x0, _bsbanshack_entrypoint_2 },
    { 0x16F, 20, 0x0, _bsbansnooze_entrypoint_5 },
    { 0x170, 20, 0x0, _bsbansnooze_entrypoint_2 },
    { 0x171, 20, 0x0, _bsbansnooze_entrypoint_0 },
    { 0x172, 20, 0x0, _bsbansnooze_entrypoint_1 },
    { 0x173, 9, 0x0, _bskazfly_entrypoint_7 },
    { 0x174, 9, 0x0, _bskazfly_entrypoint_2 },
    { 0x175, 9, 0x0, _bskazfly_entrypoint_3 },
    { 0x176, 0, 0x0, _bskazfly_entrypoint_4 },
    { 0x177, 9, 0x2000, _bskazfly_entrypoint_5 },
    { 0x178, 9, 0x10, _bskazfly_entrypoint_8 },
    { 0x179, 9, 0x2000, _bskazfly_entrypoint_6 },
    { 0x17A, 9, 0x8, _bskazfly_entrypoint_9 },
    { 0x17B, 0, 0x8C0, _bsbtrot_entrypoint_55 },
    { 0x17C, 0, 0x8C0, _bsbtrot_entrypoint_51 },
    { 0x17D, 22, 0x0, _bssnowball_entrypoint_11 },
    { 0x17E, 22, 0x0, _bssnowball_entrypoint_7 },
    { 0x17F, 22, 0x0, _bssnowball_entrypoint_6 },
    { 0x180, 22, 0x0, _bssnowball_entrypoint_5 },
    { 0x181, 22, 0x2000, _bssnowball_entrypoint_8 },
    { 0x182, 22, 0x0, _bssnowball_entrypoint_3 },
    { 0x183, 22, 0x8, _bssnowball_entrypoint_4 },
    { 0x184, 22, 0x0, _bssnowball_entrypoint_9 },
    { 0x185, 22, 0x10, _bssnowball_entrypoint_10 },
    { 0x186, 0, 0x80, _bskazshoesspringjump_entrypoint_3 },
    { 0x187, 0, 0x880, _bskazshoessuckspline_entrypoint_8 },
    { 0x188, 0, 0x880, _bskazshoessuckspline_entrypoint_4 },
    { 0x189, 0, 0x100000, _bsbreegullbash_entrypoint_3 },
    { 0x18A, 0, 0x0, _bsbkflamethrower_entrypoint_4 },
    { 0x18B, 0, 0x0, _bskazflamethrower_entrypoint_4 },
    { 0x18C, 1, 0x4000, _bsbeefly_entrypoint_4 },
    { 0x18D, 0, 0x210, _bskazglide_entrypoint_3 },
    { 0x18E, 0, 0x208, _bskazglide_entrypoint_4 },
    { 0x18F, 2, 0x0, _bsledge_entrypoint_8 },
    { -1, 0, 0x0, NULL },
};
