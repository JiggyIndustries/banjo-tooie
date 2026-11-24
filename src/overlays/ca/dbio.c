#include "ca/dbio.h"

void func_80800000_cadbio(File* file)
{
    f32 vec[3];
    f32 value;
    s16 sp36;
    s32 sp30;
    s32 sp2C;
    s32 sp28;

    while (!_gsmaker_entrypoint_16(file, 0)) {
        if (_gsmaker_entrypoint_21(file, 1, &sp28)) {
        } else if (_gsmaker_entrypoint_21(file, 2, &sp2C)) {
            func_800A58A8(sp28, sp2C);
        } else if (_gsmaker_entrypoint_20(file, 3, vec, 3)) {
            if (!_cadbfunc_entrypoint_1(vec)) {
            }
        } else if (_gsmaker_entrypoint_20(file, 4, vec, 3)) {
            if (!_cadbfunc_entrypoint_3(vec)) {
            }
        } else if (_gsmaker_entrypoint_20(file, 5, vec, 3)) {
            if (!_cadbfunc_entrypoint_5(vec)) {
            }
        } else if (_gsmaker_entrypoint_20(file, 6, vec, 2)) {
            if (!_cadbfunc_entrypoint_7(vec[0], vec[1])) {
            }
        } else if (_gsmaker_entrypoint_20(file, 7, vec, 2)) {
            if (!_cadbfunc_entrypoint_9(vec[0], vec[1])) {
            }
        } else if (_gsmaker_entrypoint_20(file, 8, &value, 1)) {
            if (!_cadbfunc_entrypoint_11(value)) {
            }
        } else if (_gsmaker_entrypoint_20(file, 9, &value, 1)) {
            if (!_cadbfunc_entrypoint_13(value)) {
            }
        } else if (_gsmaker_entrypoint_20(file, 0x11, &value, 1)) {
            if (!_cadbfunc_entrypoint_15(value)) {
            }
        } else if (_gsmaker_entrypoint_24(file, 0xA, &sp36)) {
            if (!_cadbfunc_entrypoint_17(sp36)) {
            }
        } else if (_gsmaker_entrypoint_19(file, 0xB, &value)) {
            if (!_cadbfunc_entrypoint_19(value)) {
            }
        } else if (_gsmaker_entrypoint_19(file, 0xC, &value)) {
            if (!_cadbfunc_entrypoint_21(value)) {
            }
        } else if (_gsmaker_entrypoint_21(file, 0xD, &sp30)) {
            if (!_cadbfunc_entrypoint_31(sp30)) {
            }
        } else if (_gsmaker_entrypoint_21(file, 0xE, &sp30)) {
            if (!_cadbfunc_entrypoint_23(sp30)) {
            }
        } else if (_gsmaker_entrypoint_21(file, 0xF, &sp30)) {
            if (!_cadbfunc_entrypoint_25(sp30)) {
            }
        } else if (_gsmaker_entrypoint_21(file, 0x10, &sp30)) {
            if (!_cadbfunc_entrypoint_27(sp30)) {
            }
        } else if (_gsmaker_entrypoint_20(file, 0x12, &value, 1)) {
            if (!_cadbfunc_entrypoint_33(value)) {
            }
        } else if (_gsmaker_entrypoint_21(file, 0x13, &sp30)) {
            _cadbfunc_entrypoint_35(sp30);
        }
    }
}

void cadbio_entrypoint_0(File* file)
{
    s32 sp24;

    func_800A5630();
    if (!_gsmaker_entrypoint_21(file, 0x14, &sp24)) {
        sp24 = 0x7D;
    }
    func_800A5608(sp24);
    while (!_gsmaker_entrypoint_16(file, 0)) {
        func_80800000_cadbio(file);
    }
}
