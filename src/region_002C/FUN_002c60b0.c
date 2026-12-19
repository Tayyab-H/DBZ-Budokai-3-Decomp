#include "m2c_prelude.h"

M2C_UNK build_natural_cubic_spline_coefficients(void);

f32 FUN_002c60b0(void *arg0, f32 fparg0)
{
    s32 low, high, mid;
    f32 *p;
    f32 d;
    if (!(*((s32 *) ((s8 *) arg0 + 0x50)) & 0x100)) {
        build_natural_cubic_spline_coefficients();
    }
    low = 0;
    high = 3;
    do {
        mid = (low + high) / 2;
        if (((f32 *) arg0)[mid] < fparg0) {
            low = mid + 1;
        } else {
            high = mid;
        }
    } while (low < high);
    if (low > 0) {
        low--;
    }
    p = (f32 *) arg0 + low;
    d = fparg0 - p[0];
    return p[4] + p[8] * d + p[12] * d * d + p[16] * d * d * d;
}
