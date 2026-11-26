#ifndef __CORE1_1E2B200_H__
#define __CORE1_1E2B200_H__

#include <ultra64.h>

f32 ml_normalizeAngleRad_f(f32);
f32 ml_cos_rad(f32);
f32 ml_acosf_deg(f32);
f32 ml_normalizeAngle_f(f32); // mlNormalizeAngle() 0 to 360
f32 ml_absNormalizeAngle_f(f32);  //mlAbsNormalized() -180 to 180
f32 ml_cachedCos2f(void); // of the angle last passed to ml_sin2f_deg
f32 ml_cosf_deg(f32);
f32 ml_cachedSinf(void); // of the angle last passed to ml_cosf_deg
f32 ml_sin2f_rad(f32);
f32 ml_sin2f_deg(f32);
f32 ml_sin_deg(f32);
f32 ml_tan_deg(f32);
f32 ml_asinf_deg(f32);
f32 func_80013B70(f32 y, f32 x, f32 amplitude); //atan2?
f32 ml_atan2_deg(f32, f32);
f32 func_80013C48(f32, f32);
#endif // __CORE1_1E2B200_H__
