#include "common.h"
#include "core2/flags_bitfield.h"
#include "core2/ml.h"
#include "memory.h"
#include "core2/model/volumelist.h"
#include "core2/model/modelbin.h"
#include "core2/map/mapModel.h"
#include "core2/vtx/gclights.h"
#include "core2/assetcache.h"
#include "core2/asset.h"
#include "core2/vec3farray.h"
#include "core2/map/gsworld.h"
#include "db/tex.h"
#include "gl/id.h"
#include "gl/idmake.h"
#include "db/light.h"
#include "gl/zone.h"
#include "id/worldmake.h"
#include "rt/light.h"
#include "vp/module.h"
#include "gc/mapsects.h"

extern u8 *_glzone_entrypoint_0(DbZone *);
extern void func_800B2464(VertexList *, s32[3], VertexList *);
extern void _gcmapsects_entrypoint_15(MapSects *);
typedef struct {
    s16 map;
    s16 region;
} MapRegionRecord;

MapEnt D_80800F10_gcmapDll[229] = {
    {0xA1, {ASSET_1CF9_MODEL_SM_SPIRAL_MOUNTAIN_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xA2, {ASSET_1CF9_MODEL_SM_SPIRAL_MOUNTAIN_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xA3, {ASSET_1CF9_MODEL_SM_SPIRAL_MOUNTAIN_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xA4, {ASSET_1CF9_MODEL_SM_SPIRAL_MOUNTAIN_OPA, ASSET_1CFA_MODEL_SM_SPIRAL_MOUNTAIN_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xA5, {ASSET_1CF9_MODEL_SM_SPIRAL_MOUNTAIN_OPA, ASSET_1CFA_MODEL_SM_SPIRAL_MOUNTAIN_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xA6, {ASSET_1CF9_MODEL_SM_SPIRAL_MOUNTAIN_OPA, ASSET_1CFA_MODEL_SM_SPIRAL_MOUNTAIN_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xA7, {ASSET_1CF9_MODEL_SM_SPIRAL_MOUNTAIN_OPA, ASSET_1CFA_MODEL_SM_SPIRAL_MOUNTAIN_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x18B, {ASSET_1CF9_MODEL_SM_SPIRAL_MOUNTAIN_OPA, ASSET_1CFA_MODEL_SM_SPIRAL_MOUNTAIN_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x193, {ASSET_1CF9_MODEL_SM_SPIRAL_MOUNTAIN_OPA, ASSET_1CFA_MODEL_SM_SPIRAL_MOUNTAIN_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xA8, {ASSET_1CFB_MODEL_CS_BANJOS_HOUSE_OPA, ASSET_1CFC_MODEL_CS_POKER_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xA9, {ASSET_1CFB_MODEL_CS_BANJOS_HOUSE_OPA, ASSET_1CFC_MODEL_CS_POKER_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xAA, {ASSET_1CFB_MODEL_CS_BANJOS_HOUSE_OPA, ASSET_1CFC_MODEL_CS_POKER_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xAB, {ASSET_1CFB_MODEL_CS_BANJOS_HOUSE_OPA, ASSET_1CFC_MODEL_CS_POKER_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xAC, {ASSET_1CFB_MODEL_CS_BANJOS_HOUSE_OPA, ASSET_1CFC_MODEL_CS_POKER_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x18C, {ASSET_1DBB_MODEL_CS_BOB_EXPLANATION_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x18D, {ASSET_1DBB_MODEL_CS_BOB_EXPLANATION_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x194, {ASSET_1DBB_MODEL_CS_BOB_EXPLANATION_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x195, {ASSET_1DBB_MODEL_CS_BOB_EXPLANATION_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x18E, {ASSET_1DB9_MODEL_CK_CAULDRON_KEEP_OPA, ASSET_1DBA_MODEL_CK_CAULDRON_KEEP_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x18F, {ASSET_1DB9_MODEL_CK_CAULDRON_KEEP_OPA, ASSET_1DBA_MODEL_CK_CAULDRON_KEEP_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x196, {ASSET_1DB9_MODEL_CK_CAULDRON_KEEP_OPA, ASSET_1DBA_MODEL_CK_CAULDRON_KEEP_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x197, {ASSET_1DB9_MODEL_CK_CAULDRON_KEEP_OPA, ASSET_1DBA_MODEL_CK_CAULDRON_KEEP_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x190, {ASSET_1DC1_MODEL_CS_JINGALING_PALACE_DRAIN_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x198, {ASSET_1DC1_MODEL_CS_JINGALING_PALACE_DRAIN_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x17E, {ASSET_1DD2_MODEL_JV_ZOMBIE_THRONE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x199, {ASSET_1DD1_MODEL_JV_JINGALING_THRONE_ROOM_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x191, {ASSET_1DD0_MODEL_JV_BOTTLES_HOUSE_OPA, ASSET_1DD3_MODEL_JV_BOTTLES_HOUSE_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x192, {ASSET_1DD0_MODEL_JV_BOTTLES_HOUSE_OPA, ASSET_1DD3_MODEL_JV_BOTTLES_HOUSE_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x19C, {ASSET_1DBD_MODEL_CK_QUIZ_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x19D, {ASSET_1DBD_MODEL_CK_QUIZ_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x158, {ASSET_80B_MODEL_GAME_SELECT_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x159, {0x0, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xAF, {ASSET_1CF9_MODEL_SM_SPIRAL_MOUNTAIN_OPA, ASSET_1CFA_MODEL_SM_SPIRAL_MOUNTAIN_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x173, {ASSET_1D08_MODEL_SM_BANJOS_HOUSE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xAE, {ASSET_1CFE_MODEL_SM_BEHIND_THE_WATERFALL_OPA, ASSET_1CFF_MODEL_SM_BEHIND_THE_WATERFALL_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xAD, {ASSET_1CFD_MODEL_SM_GRUNTILDAS_LAIR_ENTRANCE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x141, {ASSET_1D04_MODEL_SM_DIGGER_TUNNEL_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xB6, {ASSET_1D00_MODEL_MT_WUMBAS_OPA, ASSET_1D05_MODEL_MT_WUMBAS_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xB7, {ASSET_1D01_MODEL_MT_MUMBO_OPA, ASSET_1D02_MODEL_MT_MUMBO_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xB8, {ASSET_1D0A_MODEL_MT_MAYAHEM_TEMPLE_OPA, ASSET_1D0B_MODEL_MT_MAYAHEM_TEMPLE_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xB9, {ASSET_1D0C_MODEL_MT_PRISON_COMPOUND_OPA, ASSET_1D0D_MODEL_MT_PRISON_COMPOUND_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xBA, {ASSET_1D0E_MODEL_MT_COLUMNS_VAULT_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xBB, {ASSET_1D0F_MODEL_MT_MAYAN_KICKBALL_STADIUM_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xBC, {ASSET_1D10_MODEL_MT_CODE_CHAMBER_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xC4, {ASSET_1D11_MODEL_MT_JADE_SNAKE_GROVE_OPA, ASSET_1D12_MODEL_MT_JADE_SNAKE_GROVE_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xC5, {ASSET_1D13_MODEL_MT_TREASURE_CHAMBER_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xC6, {ASSET_1D14_MODEL_MT_MAYAN_KICKBALL_1_OPA, 0x0}, {0, -1, 0}, {0, 0, 0}, {0, 0}},
    {0xC8, {ASSET_1D14_MODEL_MT_MAYAN_KICKBALL_1_OPA, 0x0}, {0, -1, 0}, {0, 0, 0}, {0, 0}},
    {0xC9, {ASSET_1D14_MODEL_MT_MAYAN_KICKBALL_1_OPA, 0x0}, {0, -1, 0}, {0, 0, 0}, {0, 0}},
    {0x177, {ASSET_1D15_MODEL_MT_SLIGHTLY_SACRED_CHAMBER_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x178, {ASSET_1D16_MODEL_MT_INSIDE_TARGITZAN_TEMPLE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x179, {ASSET_1D17_MODEL_MT_TARGITZAN_TEMPLE_LOBBY_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x17A, {ASSET_1D15_MODEL_MT_SLIGHTLY_SACRED_CHAMBER_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x17F, {ASSET_1D14_MODEL_MT_MAYAN_KICKBALL_1_OPA, 0x0}, {0, -1, 0}, {0, 0, 0}, {0, 0}},
    {0xC7, {ASSET_1D25_MODEL_GGM_GLITTER_GULCH_MINE_OPA, ASSET_1D36_MODEL_GGM_GLITTER_GULCH_MINE_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xCA, {ASSET_1D19_MODEL_GGM_FUEL_DEPOT_OPA, ASSET_1D32_MODEL_GGM_FUEL_DEPOT_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xCB, {ASSET_1D1A_MODEL_GGM_CRUSHING_SHED_OPA, ASSET_1D28_MODEL_GGM_CRUSHING_SHED_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xCC, {ASSET_1D1B_MODEL_GGM_FLOODED_CAVES_OPA, ASSET_1D2D_MODEL_GGM_FLOODED_CAVES_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xCD, {ASSET_1D1C_MODEL_GGM_WATER_STORAGE_OPA, ASSET_1D30_MODEL_GGM_WATER_STORAGE_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xCE, {ASSET_1D1D_MODEL_GGM_WATERFALL_CAVERN_OPA, ASSET_1D26_MODEL_GGM_WATERFALL_CAVERN_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xCF, {ASSET_1D1E_MODEL_GGM_POWER_HUT_BASEMENT_OPA, ASSET_1D2B_MODEL_GGM_POWER_HUT_BASEMENT_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xD0, {ASSET_1D1F_MODEL_GGM_CHUFFYS_CAB_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xD1, {ASSET_1D20_MODEL_GGM_INSIDE_CHUFFY_BOILER_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xD2, {ASSET_1D21_MODEL_GGM_GLOOMY_CAVERNS_OPA, ASSET_1D2A_MODEL_GGM_GLOOMY_CAVERNS_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xD3, {ASSET_1D22_MODEL_GGM_GENERATOR_CAVERN_OPA, ASSET_1D2E_MODEL_GGM_GENERATOR_CAVERN_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xD4, {ASSET_1D23_MODEL_GGM_POWER_HUT_OPA, ASSET_1D29_MODEL_GGM_POWER_HUT_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xD7, {ASSET_1D24_MODEL_GGM_TRAIN_STATION_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xD9, {ASSET_1D01_MODEL_MT_MUMBO_OPA, ASSET_1D02_MODEL_MT_MUMBO_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xD8, {ASSET_1D2C_MODEL_GGM_PROSPECTORS_HUT_OPA, ASSET_1D37_MODEL_GGM_PROSPECTORS_HUT_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xDA, {ASSET_1D2F_MODEL_GGM_TOXIC_GAS_CAVE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xDB, {ASSET_1D27_MODEL_GGM_CANARY_CAVE_OPA, ASSET_1D31_MODEL_GGM_CANARY_CAVE_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xDC, {ASSET_1D34_MODEL_GGM_ORDNANCE_STORAGE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x163, {ASSET_1D35_MODEL_GGM_ORDNANCE_STORAGE_ENTRANCE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xE9, {ASSET_1D00_MODEL_MT_WUMBAS_OPA, ASSET_1D05_MODEL_MT_WUMBAS_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x121, {ASSET_1D33_MODEL_GGM_INSIDE_CHUFFY_WAGON_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x16F, {ASSET_1D25_MODEL_GGM_GLITTER_GULCH_MINE_OPA, ASSET_1D36_MODEL_GGM_GLITTER_GULCH_MINE_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x170, {ASSET_1D25_MODEL_GGM_GLITTER_GULCH_MINE_OPA, ASSET_1D36_MODEL_GGM_GLITTER_GULCH_MINE_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xD6, {ASSET_1D38_MODEL_WW_WITCHYWORLD_OPA, ASSET_1D44_MODEL_WW_WITCHYWORLD_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x124, {ASSET_1D38_MODEL_WW_WITCHYWORLD_OPA, ASSET_1D44_MODEL_WW_WITCHYWORLD_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xD5, {ASSET_1D00_MODEL_MT_WUMBAS_OPA, ASSET_1D05_MODEL_MT_WUMBAS_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xDD, {ASSET_1D41_MODEL_WW_DODGEM_LOBBY_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xDE, {ASSET_1D42_MODEL_WW_DODGEM_1V1_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xDF, {ASSET_1D42_MODEL_WW_DODGEM_1V1_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xE0, {ASSET_1D42_MODEL_WW_DODGEM_1V1_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xE1, {ASSET_1D39_MODEL_WW_CRAZY_CASTLE_STOCKADE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x13B, {ASSET_1D39_MODEL_WW_CRAZY_CASTLE_STOCKADE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xE2, {ASSET_1D3B_MODEL_WW_CRAZY_CASTLE_LOBBY_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {1, 0}},
    {0xE3, {ASSET_1D3A_MODEL_WW_CASTLE_PUMP_ROOM_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xE4, {ASSET_1D46_MODEL_WW_BALLOON_BURST_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {1, 0}},
    {0x17B, {ASSET_1D4B_MODEL_MP_BALLOONS_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xE5, {ASSET_1D46_MODEL_WW_BALLOON_BURST_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {1, 0}},
    {0x17C, {ASSET_1D4B_MODEL_MP_BALLOONS_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xE6, {ASSET_1D40_MODEL_WW_STAR_SPINNER_OPA, ASSET_1D45_MODEL_WW_STAR_SPINNER_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x13C, {ASSET_1D40_MODEL_WW_STAR_SPINNER_OPA, ASSET_1D45_MODEL_WW_STAR_SPINNER_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xE7, {ASSET_1D3C_MODEL_WW_INFERNO_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xEA, {ASSET_1D3D_MODEL_WW_CAVE_OF_HORRORS_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xEB, {ASSET_1D3E_MODEL_WW_HAUNTED_CAVERN_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xEC, {ASSET_1D3F_MODEL_WW_TRAIN_STATION_OPA, ASSET_1D4A_MODEL_WW_TRAIN_STATION_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xF9, {ASSET_1D43_MODEL_WW_INSIDE_BIG_TOP_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x176, {ASSET_1D01_MODEL_MT_MUMBO_OPA, ASSET_1D02_MODEL_MT_MUMBO_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x186, {ASSET_1D42_MODEL_WW_DODGEM_1V1_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xED, {ASSET_1D57_MODEL_JRL_JOLLYS_OPA, ASSET_1D63_MODEL_JRL_JOLLYS_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xEE, {ASSET_1D59_MODEL_JRL_PAWNO_OPA, ASSET_1D5A_MODEL_JRL_PAWNO_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xEF, {ASSET_1D01_MODEL_MT_MUMBO_OPA, ASSET_1D02_MODEL_MT_MUMBO_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xF1, {ASSET_1D4C_MODEL_JRL_UFO_OPA, ASSET_1D64_MODEL_JRL_UFO_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xF4, {ASSET_1D4D_MODEL_JRL_ANCIENT_SWIMMING_BATHS_OPA, ASSET_1D4E_MODEL_JRL_ANCIENT_SWIMMING_BATHS_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xF6, {ASSET_1D4F_MODEL_JRL_ELECTRIC_EELS_LAIR_OPA, ASSET_1D50_MODEL_JRL_ELECTRIC_EELS_LAIR_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xF7, {ASSET_1D51_MODEL_JRL_SEAWEED_SANCTUM_OPA, ASSET_1D52_MODEL_JRL_SEAWEED_SANCTUM_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xF8, {ASSET_1D53_MODEL_JRL_INSIDE_BIG_FISH_OPA, ASSET_1D54_MODEL_JRL_INSIDE_BIG_FISH_XLU}, {0, 0, 0}, {0, 0, 0}, {1, 0}},
    {0xFA, {ASSET_1D55_MODEL_JRL_TEMPLE_OF_FISHES_OPA, ASSET_1D5D_MODEL_JRL_TEMPLE_OF_FISHES_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0xFC, {ASSET_1D58_MODEL_JRL_LORD_WOO_FAK_FAK_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0xFF, {ASSET_1D5B_MODEL_JRL_BLUBBERS_SHOP_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x120, {ASSET_1D00_MODEL_MT_WUMBAS_OPA, ASSET_1D07_MODEL_JRL_WUMBA_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x181, {ASSET_1D60_MODEL_JRL_SEA_BOTTOM_CAVERN_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x182, {ASSET_1D60_MODEL_JRL_SEA_BOTTOM_CAVERN_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x125, {ASSET_1D5F_MODEL_JRL_WATER_SUPPLY_PIPE_GI_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x126, {ASSET_1D5E_MODEL_JRL_WATER_SUPPLY_PIPE_GGM_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x184, {ASSET_1D61_MODEL_UNUSED_PIPE_OPA, ASSET_1D62_MODEL_UNUSED_PIPE_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x1A7, {0x0, ASSET_1D5C_MODEL_JRL_JOLLY_ROGERS_LAGOON_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x1A6, {ASSET_729_MODEL_JRL_SMUGGLERS_CAVERN_OPA, ASSET_736_MODEL_JRL_SMUGGLERS_CAVERN_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x1A8, {0x0, ASSET_1D5C_MODEL_JRL_JOLLY_ROGERS_LAGOON_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x1A9, {0x0, ASSET_1D5C_MODEL_JRL_JOLLY_ROGERS_LAGOON_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x112, {ASSET_1D66_MODEL_TDL_TERRYDACTYLAND_OPA, ASSET_1D72_MODEL_TDL_TERRYDACTYLAND_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x113, {ASSET_1D6B_MODEL_TDL_TERRYS_NEST_OPA, ASSET_1D75_MODEL_TDL_TERRYS_NEST_XLU}, {0, 3, 0}, {0, -4, 0}, {0, 1}},
    {0x114, {ASSET_1D6E_MODEL_TDL_TRAIN_STATION_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x115, {ASSET_1D6F_MODEL_TDL_OOGLE_BOOGLE_CAVE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x116, {ASSET_1D69_MODEL_TDL_INSIDE_MOUNTAIN_OPA, ASSET_1D6A_MODEL_TDL_INSIDE_MOUNTAIN_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x117, {ASSET_1D6C_MODEL_TDL_RIVER_PASSAGE_OPA, ASSET_1D6D_MODEL_TDL_RIVER_PASSAGE_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x118, {ASSET_1D68_MODEL_TDL_STYRACOSAURUS_FAMILY_CAVE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x119, {ASSET_1D70_MODEL_TDL_UNGA_BUNGAS_CAVE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x11A, {ASSET_1D71_MODEL_TDL_STOMPING_PLAINS_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x11B, {ASSET_1D67_MODEL_TDL_BONFIRE_CAVERN_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x11E, {ASSET_1D00_MODEL_MT_WUMBAS_OPA, ASSET_1D05_MODEL_MT_WUMBAS_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x122, {ASSET_1D03_MODEL_TDL_BIG_WUMBA_OPA, ASSET_1D06_MODEL_TDL_BIG_WUMBA_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x123, {ASSET_1D73_MODEL_TDL_INSIDE_CHOMPAS_BELLY_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x183, {ASSET_1D73_MODEL_TDL_INSIDE_CHOMPAS_BELLY_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x171, {ASSET_1D01_MODEL_MT_MUMBO_OPA, ASSET_1D02_MODEL_MT_MUMBO_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x100, {ASSET_1D76_MODEL_GI_OUTSIDE_OPA, ASSET_1D88_MODEL_GI_OUTSIDE_XLU}, {4, 0, 4}, {-3, 1, -3}, {0, 0}},
    {0x101, {ASSET_1D77_MODEL_GI_FLOOR_1_OPA, ASSET_1D87_MODEL_GI_FLOOR_1_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x102, {ASSET_1D7D_MODEL_GI_TRAIN_STATION_OPA, ASSET_1D8C_MODEL_GI_TRAIN_STATION_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x103, {ASSET_1D82_MODEL_GI_WORKERS_QUARTERS_OPA, ASSET_1D95_MODEL_GI_WORKERS_QUARTERS_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x104, {ASSET_1D7E_MODEL_GI_TRASH_COMPACTOR_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x105, {ASSET_1D7B_MODEL_GI_ELEVATOR_SHAFT_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x106, {ASSET_1D78_MODEL_GI_FLOOR_2_OPA, ASSET_1D8F_MODEL_GI_FLOOR_2_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x107, {ASSET_1D80_MODEL_GI_FLOOR_2_ELECTROMAGNET_CHAMBER_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x108, {ASSET_1D79_MODEL_GI_FLOOR_3_OPA, ASSET_1D90_MODEL_GI_FLOOR_3_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x109, {ASSET_1D7F_MODEL_GI_FLOOR_3_BOILER_PLANT_OPA, ASSET_1D94_MODEL_GI_FLOOR_3_BOILER_PLANT_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x10A, {ASSET_1D8A_MODEL_GI_FLOOR_3_PACKING_ROOM_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x10B, {ASSET_1D7A_MODEL_GI_FLOOR_4_OPA, ASSET_1D91_MODEL_GI_FLOOR_4_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x10C, {ASSET_1D84_MODEL_GI_FLOOR_4_CABLE_ROOM_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x10D, {ASSET_1D85_MODEL_GI_FLOOR_4_QUALITY_CONTROL_OPA, ASSET_1D89_MODEL_GI_FLOOR_4_QUALITY_CONTROL_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x10E, {ASSET_1D83_MODEL_GI_FLOOR_5_OPA, ASSET_1D92_MODEL_GI_FLOOR_5_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x10F, {ASSET_1D7C_MODEL_GI_BASEMENT_OPA, ASSET_1D93_MODEL_GI_BASEMENT_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x110, {ASSET_1D8B_MODEL_GI_BASEMENT_REPAIR_DEPOT_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x111, {ASSET_1D81_MODEL_GI_BASEMENT_WASTE_DISPOSAL_OPA, ASSET_1D86_MODEL_GI_BASEMENT_WASTE_DISPOSAL_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x11F, {ASSET_1D00_MODEL_MT_WUMBAS_OPA, ASSET_1D05_MODEL_MT_WUMBAS_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x172, {ASSET_1D01_MODEL_MT_MUMBO_OPA, ASSET_1D02_MODEL_MT_MUMBO_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x17D, {ASSET_1D8A_MODEL_GI_FLOOR_3_PACKING_ROOM_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x162, {ASSET_1D8D_MODEL_GI_FLOOR_4_CLINKERS_CAVERN_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x187, {ASSET_1D8E_MODEL_GI_FLOOR_4_SEWER_ENTRANCE_OPA, ASSET_1D96_MODEL_GI_FLOOR_4_SEWER_ENTRANCE_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x127, {ASSET_1D99_MODEL_HFP_LAVA_SIDE_OPA, ASSET_1D9A_MODEL_HFP_LAVA_SIDE_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x128, {ASSET_1D9B_MODEL_HFP_ICY_SIDE_OPA, ASSET_1D9C_MODEL_HFP_ICY_SIDE_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x129, {ASSET_1DA0_MODEL_HFP_LAVA_TRAIN_STATION_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x12A, {ASSET_1D9E_MODEL_HFP_ICE_TRAIN_STATION_OPA, ASSET_1D9F_MODEL_HFP_ICE_TRAIN_STATION_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x12B, {ASSET_1DA5_MODEL_HFP_CHILLI_BILLI_OPA, ASSET_1DA9_MODEL_HFP_CHILLI_BILLI_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x12C, {ASSET_1DA6_MODEL_HFP_CHILLY_WILLY_OPA, ASSET_1DAA_MODEL_HFP_CHILLY_WILLY_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x12D, {ASSET_1DA3_MODEL_HFP_COLOSSEUM_KICKBALL_LOBBY_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x12E, {ASSET_1DA7_MODEL_HFP_COLOSSEUM_KICKBALL_1_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x12F, {ASSET_1DA7_MODEL_HFP_COLOSSEUM_KICKBALL_1_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x130, {ASSET_1DA7_MODEL_HFP_COLOSSEUM_KICKBALL_1_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x131, {ASSET_1D9D_MODEL_HFP_BOGGYS_IGLOO_OPA, ASSET_1DA8_MODEL_HFP_BOGGYS_IGLOO_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x132, {ASSET_1DA1_MODEL_HFP_ICICLE_GROTTO_OPA, ASSET_1DA2_MODEL_HFP_ICICLE_GROTTO_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x133, {ASSET_1DA4_MODEL_HFP_INSIDE_VOLCANO_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {1, 0}},
    {0x134, {ASSET_1D01_MODEL_MT_MUMBO_OPA, ASSET_1D02_MODEL_MT_MUMBO_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x135, {ASSET_1D00_MODEL_MT_WUMBAS_OPA, ASSET_1D05_MODEL_MT_WUMBAS_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x180, {ASSET_1DA7_MODEL_HFP_COLOSSEUM_KICKBALL_1_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x136, {ASSET_1DAB_MODEL_CCL_CLOUD_CUCKOOLAND_OPA, ASSET_1DB3_MODEL_CCL_CLOUD_CUCKOOLAND_XLU}, {-3, 0, -3}, {3, 1, 0}, {0, 0}},
    {0x137, {ASSET_1DB1_MODEL_CCL_TRASH_CAN_OPA, ASSET_1DB2_MODEL_CCL_TRASH_CAN_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x138, {ASSET_1DB0_MODEL_CCL_CHEESE_WEDGE_OPA, ASSET_1DB6_MODEL_CCL_CHEESE_WEDGE_XLU}, {0, 0, 0}, {0, 0, 0}, {1, 0}},
    {0x139, {ASSET_1DB5_MODEL_CCL_ZUBBAS_NEST_OPA, ASSET_1DB7_MODEL_CCL_ZUBBAS_NEST_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x13A, {ASSET_1DAC_MODEL_CCL_CENTRAL_CAVERN_OPA, ASSET_1DB4_MODEL_CCL_CENTRAL_CAVERN_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x13D, {ASSET_1DAD_MODEL_CCL_POT_O_GOLD_OPA, ASSET_1DAE_MODEL_CCL_POT_O_GOLD_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x13E, {ASSET_1D01_MODEL_MT_MUMBO_OPA, ASSET_1D02_MODEL_MT_MUMBO_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x13F, {ASSET_1D01_MODEL_MT_MUMBO_OPA, ASSET_1D02_MODEL_MT_MUMBO_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x140, {ASSET_1D00_MODEL_MT_WUMBAS_OPA, ASSET_1D05_MODEL_MT_WUMBAS_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x185, {ASSET_1DB1_MODEL_CCL_TRASH_CAN_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x188, {ASSET_1DB5_MODEL_CCL_ZUBBAS_NEST_OPA, ASSET_1DB7_MODEL_CCL_ZUBBAS_NEST_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x161, {ASSET_1DAB_MODEL_CCL_CLOUD_CUCKOOLAND_OPA, ASSET_1DB3_MODEL_CCL_CLOUD_CUCKOOLAND_XLU}, {-3, 0, -3}, {3, 1, 0}, {0, 0}},
    {0x15D, {ASSET_1DB9_MODEL_CK_CAULDRON_KEEP_OPA, ASSET_1DBA_MODEL_CK_CAULDRON_KEEP_XLU}, {0, 0, 0}, {0, 0, 0}, {1, 0}},
    {0x19A, {ASSET_1DBF_MODEL_CK_CAULDRON_KEEP_HAG_1_OPA, ASSET_1DBA_MODEL_CK_CAULDRON_KEEP_XLU}, {0, 0, 0}, {0, 1, 0}, {0, 1}},
    {0x15E, {ASSET_1DBC_MODEL_CK_GATEHOUSE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x15F, {ASSET_1DBD_MODEL_CK_QUIZ_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x160, {ASSET_1DBB_MODEL_CS_BOB_EXPLANATION_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x189, {ASSET_1DBD_MODEL_CK_QUIZ_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x18A, {ASSET_1DBE_MODEL_CK_INSIDE_DIGGER_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x142, {ASSET_1DC1_MODEL_CS_JINGALING_PALACE_DRAIN_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x143, {ASSET_1DD0_MODEL_JV_BOTTLES_HOUSE_OPA, ASSET_1DD3_MODEL_JV_BOTTLES_HOUSE_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x144, {ASSET_1DD1_MODEL_JV_JINGALING_THRONE_ROOM_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x19B, {ASSET_1DD2_MODEL_JV_ZOMBIE_THRONE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x145, {ASSET_1DCF_MODEL_JV_GREEN_JINJO_HOUSE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x146, {ASSET_1DCF_MODEL_JV_GREEN_JINJO_HOUSE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x147, {ASSET_1DCF_MODEL_JV_GREEN_JINJO_HOUSE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x148, {ASSET_1DCF_MODEL_JV_GREEN_JINJO_HOUSE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x149, {ASSET_1DCF_MODEL_JV_GREEN_JINJO_HOUSE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x14A, {ASSET_1DCF_MODEL_JV_GREEN_JINJO_HOUSE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x14B, {ASSET_1DCF_MODEL_JV_GREEN_JINJO_HOUSE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x14C, {ASSET_1DCF_MODEL_JV_GREEN_JINJO_HOUSE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x14D, {ASSET_1DCF_MODEL_JV_GREEN_JINJO_HOUSE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x14E, {ASSET_1DCF_MODEL_JV_GREEN_JINJO_HOUSE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x14F, {ASSET_1DC2_MODEL_IOH_WOODED_HOLLOW_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x150, {ASSET_1DC7_MODEL_IOH_HEGGYS_EGG_SHED_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x151, {ASSET_1DC3_MODEL_IOH_JIGGYWIGGY_TEMPLE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x152, {ASSET_1DC4_MODEL_IOH_PLATEAU_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x153, {ASSET_1DCE_MODEL_IOH_HONEY_B_HIVE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x154, {ASSET_1DC5_MODEL_IOH_PINE_GROVE_OPA, ASSET_1DC6_MODEL_IOH_PINE_GROVE_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x157, {ASSET_1D00_MODEL_MT_WUMBAS_OPA, ASSET_1D05_MODEL_MT_WUMBAS_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x155, {ASSET_1DC8_MODEL_IOH_CLIFF_TOP_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {1, 0}},
    {0x156, {ASSET_1D01_MODEL_MT_MUMBO_OPA, ASSET_1D02_MODEL_MT_MUMBO_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x15A, {ASSET_1DC9_MODEL_IOH_WASTELAND_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x15B, {ASSET_1DCC_MODEL_IOH_ANOTHER_DIGGER_TUNNEL_OPA, ASSET_1DCD_MODEL_IOH_ANOTHER_DIGGER_TUNNEL_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x15C, {ASSET_1DCA_MODEL_IOH_QUAGMIRE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x165, {ASSET_1D34_MODEL_GGM_ORDNANCE_STORAGE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x164, {ASSET_1D8D_MODEL_GI_FLOOR_4_CLINKERS_CAVERN_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x166, {ASSET_1D16_MODEL_MT_INSIDE_TARGITZAN_TEMPLE_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x167, {ASSET_1D0A_MODEL_MT_MAYAHEM_TEMPLE_OPA, ASSET_1D0B_MODEL_MT_MAYAHEM_TEMPLE_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 1}},
    {0x168, {ASSET_1D9B_MODEL_HFP_ICY_SIDE_OPA, ASSET_1D9C_MODEL_HFP_ICY_SIDE_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x169, {ASSET_1DD0_MODEL_JV_BOTTLES_HOUSE_OPA, ASSET_1DD3_MODEL_JV_BOTTLES_HOUSE_XLU}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x16A, {ASSET_1DBB_MODEL_CS_BOB_EXPLANATION_OPA, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
    {0x0, {0x0, 0x0}, {0, 0, 0}, {0, 0, 0}, {0, 0}},
};
s16 D_80801B98_gcmapDll[4] = {1, 0, 2, 1};
s16 D_80801BA0_gcmapDll[4] = {1, 1, 2, 0};
s16 D_80801BA8_gcmapDll[4] = {1, 0, 2, 1};
s16 D_80801BB0_gcmapDll[4] = {1, 1, 2, 0};
s16 D_80801BB8_gcmapDll[8] = {1, 1, 2, 0, 3, 1, 4, 0};
s16 D_80801BC8_gcmapDll[8] = {1, 0, 2, 1, 3, 0, 4, 1};
s16 D_80801BD8_gcmapDll[8] = {1, 0, 2, 0, 3, 1, 4, 0};
MapRegionRecord D_80801BE8_gcmapDll[26] = {
    0xB8,  0x5DC, 0x178, 0x320, 0x166, 0x320, 0xDC,  0x320, 0xF9,  0x898, 0x181, 0xA28, 0xFC,
    0x708, 0x1A7, 0x6D6, 0x1A8, 0x6D6, 0x1A9, 0x6D6, 0x112, 0x5DC, 0x123, 0x3E8, 0x106, 0x44C,
    0x108, 0x44C, 0x10B, 0x44C, 0x10E, 0x3E8, 0x162, 0x320, 0x128, 0x3E8, 0x136, 0x5DC, 0x139,
    0x640, 0x143, 0x320, 0x183, 0x3E8, 0x164, 0x320, 0x165, 0x320, -0x1,  0x514, 0x0,   0x0};

// Returns the 14-byte record for map_id, or 0 if there is none.
MapEnt *func_80800000_gcmapDll(s32 map_id)
{
    MapEnt *entry = D_80800F10_gcmapDll;

    while (entry->id != 0) {
        if (entry->id == map_id) {
            return entry;
        }
        entry++;
    }
    return NULL;
}

s32 gcmapDll_entrypoint_0(s32 map_id)
{
    MapEnt *entry;
    for (entry = D_80800F10_gcmapDll; entry->id != 0; entry++) {
        if (map_id == entry->id) {
            return 1;
        }
    }
    return 0;
}

// Sets up lighting, vertex modules, effect groups and textures for both model layers (A and B).
void gcmapDll_entrypoint_1(MapSects *lights)
{
    s32 tint[3];
    void *light_data;
    void *has_effect;

    func_800C87DC(tint);
    if (lights->unk0[0].unkC != NULL && func_800A946C() < 3) {
        light_data = func_800B27BC(lights->unk0[0].unkC);
    } else {
        light_data = NULL;
    }
    if (light_data != NULL) {
        _dblight_entrypoint_0(light_data, lights->unk0[0].unk10[0], tint);
        _dblight_entrypoint_1(light_data, lights->unk0[0].unk10[0], func_800B27A0(lights->unk0[0].unkC));
    }
    if (light_data != NULL) {
        lights->unk0[0].unk8 = _rtlight_entrypoint_1(light_data, lights->unk0[0].unk10[0], func_800B27A0(lights->unk0[0].unkC));
    } else {
        lights->unk0[0].unk8 = NULL;
    }
    if (lights->unk0[1].unkC != NULL && func_800A946C() < 3) {
        light_data = func_800B27BC(lights->unk0[1].unkC);
    } else {
        light_data = NULL;
    }
    if (light_data != NULL) {
        _dblight_entrypoint_0(light_data, lights->unk0[1].unk10[0], tint);
        _dblight_entrypoint_1(light_data, lights->unk0[1].unk10[0], func_800B27A0(lights->unk0[1].unkC));
    }
    if (light_data != NULL) {
        lights->unk0[1].unk8 = _rtlight_entrypoint_1(light_data, lights->unk0[1].unk10[0], func_800B27A0(lights->unk0[1].unkC));
    } else {
        lights->unk0[1].unk8 = NULL;
    }
    if (lights->unk0[0].unkC != NULL && func_800A946C() < 3 &&
        (lights->unk0[0].unk18 = func_800B2868(lights->unk0[0].unkC)) != NULL) {
        lights->unk0[0].unk1C = _vpmodule_entrypoint_0(lights->unk0[0].unk18, lights->unk0[0].unk10[0], tint);
    } else {
        lights->unk0[0].unk1C = NULL;
    }
    if (lights->unk0[1].unkC != NULL && func_800A946C() < 3 &&
        (lights->unk0[1].unk18 = func_800B2868(lights->unk0[1].unkC)) != NULL) {
        lights->unk0[1].unk1C = _vpmodule_entrypoint_0(lights->unk0[1].unk18, lights->unk0[1].unk10[0], tint);
    } else {
        lights->unk0[1].unk1C = NULL;
    }
    if (lights->unk0[0].unkC != NULL && lights->unk0[0].unk18 == NULL && lights->unk0[0].unk8 == NULL) {
        func_800B2464(lights->unk0[0].unk10[0], tint, lights->unk0[0].unk10[0]);
    }
    if (lights->unk0[1].unkC != NULL && lights->unk0[1].unk18 == NULL && lights->unk0[1].unk8 == NULL) {
        func_800B2464(lights->unk0[1].unk10[0], tint, lights->unk0[1].unk10[0]);
    }
    if (lights->unk0[0].unkC != NULL && func_800A946C() < 3) {
        has_effect = func_800B274C(lights->unk0[0].unkC);
    } else {
        has_effect = NULL;
    }
    if (has_effect != NULL) {
        lights->unk0[0].unk4 = _glidmake_entrypoint_5(lights->unk58.model[0], 0);
    } else {
        lights->unk0[0].unk4 = NULL;
    }
    if (lights->unk0[0].unk4 != NULL) {
        _idworldmake_entrypoint_0(lights->unk0[0].unk4, 1);
    }
    if (lights->unk0[1].unkC != NULL && func_800A946C() < 3) {
        has_effect = func_800B274C(lights->unk0[1].unkC);
    } else {
        has_effect = NULL;
    }
    if (has_effect != NULL) {
        lights->unk0[1].unk4 = _glidmake_entrypoint_5(lights->unk58.model[1], 0);
    } else {
        lights->unk0[1].unk4 = NULL;
    }
    if (lights->unk0[1].unk4 != NULL) {
        _idworldmake_entrypoint_0(lights->unk0[1].unk4, 1);
    }
    if (lights->unk0[0].unk10[0] != NULL && lights->unk58.unkC[0] != 0) {
        lights->unk0[0].unk10[1] = vtxList_clone(lights->unk0[0].unk10[0], 1);
    } else {
        lights->unk0[0].unk10[1] = NULL;
    }
    if (lights->unk0[1].unk10[0] != NULL && lights->unk58.unkC[1] != 0) {
        lights->unk0[1].unk10[1] = vtxList_clone(lights->unk0[1].unk10[0], 1);
    } else {
        lights->unk0[1].unk10[1] = NULL;
    }
    if (lights->unk0[0].unk4 != NULL && lights->unk0[0].unk10[1] != NULL) {
        _glid_entrypoint_6(lights->unk0[0].unk4, lights->unk0[0].unk10[1]);
    }
    if (lights->unk0[1].unk4 != NULL && lights->unk0[1].unk10[1] != NULL) {
        _glid_entrypoint_6(lights->unk0[1].unk4, lights->unk0[1].unk10[1]);
    }
}

// Layer bounds: from the model header, else hard-coded boxes for the JRL maps and map 0x159.
void func_8080045C_gcmapDll(MapSects *param_0, s32 param_1, s32 *param_2, s32 *param_3)
{
    if (param_0->unk0[param_1].unk10[0]) {
        func_800B2198(param_0->unk0[param_1].unk10[0], param_2, param_3);
        return;
    }
    switch (map_getCurrent()) {
        case 0x1A7:
            param_2[0] = -18000;
            param_2[1] = -6000;
            param_2[2] = -16000;
            param_3[0] = 3000;
            param_3[1] = 12000;
            param_3[2] = 15000;
            return;
        case 0x1A8:
            param_2[0] = -20000;
            param_2[1] = -8000;
            param_2[2] = -3000;
            param_3[0] = 7000;
            param_3[1] = 2000;
            param_3[2] = 15000;
            return;
        case 0x1A9:
            param_2[0] = 1000;
            param_2[1] = -12000;
            param_2[2] = -13000;
            param_3[0] = 17000;
            param_3[1] = 0;
            param_3[2] = 12000;
            return;
        case 0x159:
            param_2[0] = param_2[1] = param_2[2] = -100;
            param_3[0] = 100;
            param_3[1] = 100;
            param_3[2] = 100;
    }
}

// Computes the combined bounds of both layers.
void func_808005A8_gcmapDll(MapSects *param_0)
{
    func_8080045C_gcmapDll(param_0, 0, param_0->unk180, param_0->unk18C);
    ml_vec3i_copy(param_0->unk198, param_0->unk180);
    ml_vec3i_copy(param_0->unk1A4, param_0->unk18C);
    if (param_0->unk0[1].unkC) {
        s32 local_2;
        s32 local_0[3];
        s32 local_1[3];

        func_8080045C_gcmapDll(param_0, 1, local_0, local_1);
        for (local_2 = 0; local_2 < 3; local_2++) {
            if (local_0[local_2] < param_0->unk198[local_2]) {
                param_0->unk198[local_2] = local_0[local_2];
            }
            if (param_0->unk1A4[local_2] < local_1[local_2]) {
                param_0->unk1A4[local_2] = local_1[local_2];
            }
        }
    }
}

void func_80800668_gcmapDll(MapSects *param_0, s16 *param_1, s32 param_2)
{
    s32 local_2;
    for (local_2 = 0; local_2 < param_2; local_2++) {
        func_800BF744(param_1[local_2 * 2], param_1[local_2 * 2 + 1]);
    }
}

// Applies the per-map func_800BF744 option pairs.
void gcmapDll_entrypoint_2(MapSects *param_0)
{
    s32 local_0;

    local_0 = map_getCurrent();

    switch (local_0) {
        case 0xA1:
        case 0xA2:
        case 0xA3:
        case 0xA4:
        case 0xA5:
        case 0xA6:
        case 0x18B:
            func_80800668_gcmapDll(param_0, D_80801B98_gcmapDll, 2);
            return;
        case 0xA7:
        case 0xAF:
        case 0x193:
            func_80800668_gcmapDll(param_0, D_80801BA0_gcmapDll, 2);
            return;
        case 0xB7:
        case 0xD9:
        case 0xEF:
        case 0x13E:
        case 0x13F:
        case 0x156:
        case 0x171:
        case 0x172:
        case 0x176:
            func_80800668_gcmapDll(param_0, D_80801BB0_gcmapDll, 2);
            return;
        case 0x134:
            func_80800668_gcmapDll(param_0, D_80801BA8_gcmapDll, 2);
            return;
        case 0x160:
            if (flag_getValue(FLAG_360_JINGALING_LIFE_SAPPED) != 0) {
                func_80800668_gcmapDll(param_0, D_80801BC8_gcmapDll, 4);
                return;
            }
            func_80800668_gcmapDll(param_0, D_80801BB8_gcmapDll, 4);
            return;
        case 0x18C:
            func_80800668_gcmapDll(param_0, D_80801BB8_gcmapDll, 4);
            return;
        case 0x18D:
            func_80800668_gcmapDll(param_0, D_80801BD8_gcmapDll, 4);
            return;
        case 0x194:
        case 0x195:
            func_80800668_gcmapDll(param_0, D_80801BC8_gcmapDll, 4);
    }
}

void gcmapDll_entrypoint_3(MapSects *this)
{
    s32 i;

    for (i = 0; i < 60; i++) {
        this->unk88[i] = 0;
    }
    func_800BF744(1, 0);
    gcmapDll_entrypoint_2(this);
    this->unk85 = this->unk86 = this->unk87 = 0xFF;
    this->unk17C = NULL;
    rare_memcpy(&this->unk58, func_80800000_gcmapDll(map_getCurrent()), 0xE);
    this->unk0[1].unk29 = 0;
    this->unk0[0].unk29 = 0;
    this->unk0[1].unk10[1] = NULL;
    this->unk0[0].unk10[1] = NULL;
    if (this->unk58.model[0]) {
        this->unk0[0].unkC = asset_load(this->unk58.model[0]);
        func_800D70D0(1);
        func_800D71F4(1);
        this->unk0[0].unk0 = func_800B2720(this->unk0[0].unkC);
        this->unk0[0].unk10[0] = modelbin_getVtxList(this->unk0[0].unkC);
        this->unk0[0].unk20 = func_800B284C(this->unk0[0].unkC);

        if (1) {
        }
        if (this->unk0[0].unk20 && func_800EA068(0x80)) {
            this->unk17C = _glzone_entrypoint_0(this->unk0[0].unk20);
        }

    } else {
        this->unk0[0].unkC = NULL;
        this->unk0[0].unk0 = NULL;
        this->unk0[0].unk10[0] = NULL;
        this->unk0[0].unk20 = NULL;
    }
    this->unk1B0 = NULL;
    if (this->unk58.model[1]) {
        this->unk0[1].unkC = asset_load(this->unk58.model[1]);
        func_800D70D0(1);
        func_800D71F4(1);
        this->unk0[1].unk0 = func_800B2720(this->unk0[1].unkC);
        this->unk0[1].unk10[0] = modelbin_getVtxList(this->unk0[1].unkC);
        this->unk0[1].unk20 = func_800B284C(this->unk0[1].unkC);
    } else {
        this->unk0[1].unkC = NULL;
        this->unk0[1].unk0 = NULL;
        this->unk0[1].unk10[0] = NULL;
        this->unk0[1].unk20 = NULL;
    }
    this->unk178 = func_800DBFF8();
    if (this->unk0[0].unkC) {
        this->unk0[0].unk28 = func_800D731C(this->unk58.model[0]);
    } else {
        this->unk0[0].unk28 = 0;
    }
    if (this->unk0[1].unkC) {
        this->unk0[1].unk28 = func_800D731C(this->unk58.model[1]);
    } else {
        this->unk0[1].unk28 = 0;
    }
    if (this->unk0[0].unk0) {
        this->unk0[0].unk2A = 1;
    } else {
        this->unk0[0].unk2A = 0;
    }
    if (this->unk0[1].unk0) {
        this->unk0[1].unk2A = 1;
    } else {
        this->unk0[1].unk2A = 0;
    }
    _gcmapsects_entrypoint_15(this);
    func_808005A8_gcmapDll(this);
    this->unk0[0].unk2B = this->unk0[1].unk2B = 1;
}

void func_80800A94_gcmapDll(MapSects *param_0, s32 param_1)
{
    MapSectsModel *local_0;
    local_0 = &param_0->unk0[param_1];
    if (local_0->unk24 != NULL) {
        _dbtex_entrypoint_1(local_0->unk24);
        local_0->unk24 = NULL;
    }
    if (local_0->unk10[1] != NULL)
        func_800B23E0(local_0->unk10[1]);
    if (local_0->unk4 != NULL)
        _glidmake_entrypoint_4(local_0->unk4);
    if (local_0->unk8 != NULL) {
        _rtlight_entrypoint_0(local_0->unk8);
        local_0->unk8 = NULL;
    }
    if (local_0->unk1C != NULL) {
        _vpmodule_entrypoint_1(local_0->unk1C, local_0->unk18);
        local_0->unk1C = NULL;
    }
}

void gcmapDll_entrypoint_4(MapSects *param_0)
{
    s32 local_0;
    for (local_0 = 0; local_0 < 2; local_0++) {
        func_80800A94_gcmapDll(param_0, local_0);
    }

    if (param_0->unk0[0].unkC != NULL) {
        func_800D70F8(param_0->unk58.model[0], 0);
        func_800D721C(param_0->unk58.model[0], 0);
        func_800D6CEC(param_0->unk58.model[0]);
        param_0->unk0[0].unkC = NULL;
    }
    if (param_0->unk0[1].unkC != NULL) {
        func_800D70F8(param_0->unk58.model[1], 0);
        func_800D721C(param_0->unk58.model[1], 0);
        func_800D6CEC(param_0->unk58.model[1]);
        param_0->unk0[1].unkC = NULL;
    }
    if (param_0->unk17C != NULL) {
        _glzone_entrypoint_1(param_0->unk17C);
    }
    func_800DBFD8(param_0->unk178);
    if (param_0->unk77 != 0) {
        _gcmapsects_entrypoint_16(param_0);
    }
}

s32 gcmapDll_entrypoint_5(void)
{
    s32 local_0;
    s32 local_1;

    local_0 = map_getCurrent();
    for (local_1 = 0; D_80801BE8_gcmapDll[local_1].map != -1; local_1++) {
        if (local_0 == D_80801BE8_gcmapDll[local_1].map) {
            break;
        }
    }
    return D_80801BE8_gcmapDll[local_1].region;
}

void gcmapDll_entrypoint_6(MapSects *param_0, s32 param_1)
{
    MapEnt *local_0;
    local_0 = func_80800000_gcmapDll(param_1);
    if (local_0->model[0] != 0) {
        func_800D5B24();
        param_0->unk0[0].unk24 =
            _dbtex_entrypoint_0(func_800B27FC(asset_load(local_0->model[0])));
    }
    if (local_0->model[1] != 0) {
        func_800D5B24();
        param_0->unk0[1].unk24 =
            _dbtex_entrypoint_0(func_800B27FC(asset_load(local_0->model[1])));
    }
}
