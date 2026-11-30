#include "core1/n_audio/n_auxbus.h"

extern AudioSynth* n_syn;

const ConstF32 D_80041D90 = {26755.0f};

Acmd *n_alEnvmixerPull(SndVoice *voice_in, s32 start_time, Acmd *cmd_in);

// func_8002BD40
Acmd* n_alAuxBusPull(s32 sampleOffset, Acmd* p, s32 bus, s32* count) {
    Acmd* ptr = p;
    AudioAuxBus* m = &n_syn->auxBus[bus];
    SndVoice** sources = m->sources;
    u32 i;
    s32 n = 0;
    u32 max = 1;
    u32 ratio;

    aClearBuffer(ptr++, 0x7C0, 0x2E0);
    *count = 0;
    for (i = 0; i < m->sourceCount; i++) {
        if (sources[i]->vvoice != NULL && sources[i]->vvoice->unk18 == bus && sources[i]->vvoice->voice != NULL
            && sources[i]->vvoice->voice->distortion >= 0x40) {
            ptr = n_alEnvmixerPull(sources[i], sampleOffset, ptr);
            (*count)++;
            n++;
            if (sources[i]->vvoice->voice->distortion > max) {
                max = sources[i]->vvoice->voice->distortion;
            }
        }
    }
    // Opcode 0, distortion, on main L and R for the voices pulled above. If each of them was restarted while
    // being pulled, max is still 1 and wraps here, and the ratio comes out 0.
    if (n != 0) {
        max -= 0x3E;
        if (max >= 7) {
            ratio = D_80041D90.x / sqrtf(max);
        } else {
            ratio = 65536.0f / max;
        }
        {
            Acmd* _a = ptr++;
            _a->words.w0 = 0x4E0;
            _a->words.w1 = ((ratio & 0xFFFF) << 16) | (max & 0xFFFF);
        }
        {
            Acmd* _a = ptr++;
            _a->words.w0 = 0x650;
            _a->words.w1 = ((ratio & 0xFFFF) << 16) | (max & 0xFFFF);
        }
    }
    for (i = 0; i < m->sourceCount; i++) {
        if ((sources[i]->vvoice != NULL && sources[i]->vvoice->unk18 == bus
             && (sources[i]->vvoice->voice == NULL || sources[i]->vvoice->voice->distortion < 0x40))
            || (sources[i]->vvoice == NULL && bus == 0)) {
            Acmd* prev = ptr;

            ptr = n_alEnvmixerPull(sources[i], sampleOffset, ptr);
            if (ptr != prev) {
                (*count)++;
            }
        }
    }
    return ptr;
}
