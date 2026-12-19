#include "m2c_prelude.h"

extern s128 D_003F01E0[];

s128 copy_global_render_float_quad(s128 *arg0) {
    return D_003F01E0[0] = *arg0;
}
