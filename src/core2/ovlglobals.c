// Variables of overlays (and of two core2 files) that last while the overlay is not loaded.
#include "common.h"
#include "ch/bounce.h"
#include "ch/credits.h"
#include "core2/fx/weather_snow.h"
#include "core2/map/cutscene_triggers.h"
#include "gc/goto.h"
#include "gl/cutDll.h"
#include "gl/dialog.h"
#include "gl/introsyncDll.h"
#include "gl/savegame.h"
#include "su/quiz.h"

u8 D_80127120; // fx/spgold
Struct_80127128 D_80127128; // core2/fx/weather_snow
Unk80127188 D_80127188; // ch/bounce
s32 D_80127194; // ch/honey
u8 *D_80127198[0x10A]; // co/sectionstor
UNKD_801275C0 D_801275C0; // gc/goto
s16 D_801275C8; // ch/flysaucer
s16 D_801275CA; // ch/nastycavemen
// D_801275D0
IntroSyncState gIntroSyncState; // gl/introsyncDll
CutsceneInformation D_801275E8; // gl/cutDll
GlDialogState D_80127600; // gl/dialog
s32 D_80127608;
D_8012760C_unk D_8012760C; // core2/map/cutscene_triggers
s16 D_8012760E;
Unk80127610 D_80127610; // ch/credits
QuizState *D_80127614; // su/quiz
SaveGameSlots D_80127618; // gl/savegame
u8 D_8012762C; // gc/level
u8 D_8012762D; // gc/level
