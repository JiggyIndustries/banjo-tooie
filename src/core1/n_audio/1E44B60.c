#include "core1/1E44B60.h"

Acmd* func_8002D030(SndVoice* voice, s16* arg1, s32 arg2, Acmd* cmdList) {
    Acmd* ptr = cmdList;
    f32 ratio;

    ptr = func_8002D450(voice, arg1, cmdList);
    if (voice->unk8C != 0 && voice->unk8C < 0x40) {
        if (voice->unk8C >= 6) {
            ratio = 26755.0f / sqrtf(voice->unk8C + 1.0f);
        } else {
            ratio = 65536.0f / (voice->unk8C + 1.0f);
        }
        if (ratio < 7723.0f) {
            ratio = 7723.0f;
        }
        {
            Acmd* _a = ptr++;
            _a->words.w0 = *arg1 & 0xFFFF;
            _a->words.w1 = (((u32)ratio & 0xFFFF) << 16) | ((voice->unk8C + 1) & 0xFFFF);
        }
    }
    if (voice->unk90.unk2 > 0) {
        if (voice->unk90.unk28) {
            func_80028C04((PoleFilter *) &voice->unk90, 22050.0f);
        }
        {
            Acmd* _a = ptr++;
            _a->words.w0 = 0x0B000020;
            _a->words.w1 = osVirtualToPhysical(voice->unk90.unk8);
        }
        if (voice->unk90.unk28 == 2) {
            voice->unk90.unk28 = 0;
        }
        {
            Acmd* _a = ptr++;
            _a->words.w0 = 0x0E000000 | ((voice->unk90.unk28 & 0xFF) << 16) | (*arg1 & 0xFFFF);
            _a->words.w1 = osVirtualToPhysical(voice->unk90.unk2C) & 0xFFFFFF & 0xFFFFFF;
        }
        voice->unk90.unk28 = 0;
    }
    return ptr;
}

s32 func_8002D328(SndVoice* voice, s32 paramID, void* param) {
    f32* value = (f32*)&param;

    switch (paramID) {
        case 4:
            voice->unk90.unk2 = 0;
            func_8002CC9C(voice, 4, param);
            break;
        case 0x12:
            voice->unk90.unk2 = (s32)param;
            voice->unk90.unk28 |= 2;
            break;
        case 0x13:
            voice->unk90.unk0 = *value;
            voice->unk90.unk28 |= 2;
            break;
        case 0x11:
            voice->unk8C = (s32)param;
            break;
        default:
            func_8002CC9C(voice, paramID, param);
            break;
    }
    return 0;
}
