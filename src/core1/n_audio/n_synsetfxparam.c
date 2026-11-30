#include "core1/n_audio/n_synsetfxparam.h"

extern AudioSynth* n_syn;

// func_8002AA30
void n_alSynSetFXParam(ReverbFx *fx, s16 paramID, s32 *param) {
    ReverbFx *f = fx;

    n_alFxParamHdl(f, paramID, param);
}

// func_8002AA74
void n_alSynSetFilterParam(PoleFilter* filter, s16 paramID, s32 *param) {
    if (paramID == 8) {
        filter->unk2 = *param * 0.1f;
    } else if (paramID == 9) {
        filter->unk0 = *param;
    }
    _init_resonantLpfilter(filter, n_syn->outputRate);
}
