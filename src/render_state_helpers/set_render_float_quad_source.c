#include "m2c_prelude.h"

extern float D_004542B0[];
extern float D_004542B4[];
extern float D_004542B8[];
extern float D_004542BC[];
#define D_004542B0 (*D_004542B0)
#define D_004542B4 (*D_004542B4)
#define D_004542B8 (*D_004542B8)
#define D_004542BC (*D_004542BC)

void set_render_float_quad_source(float *arg0) {
    if (arg0 != NULL) {
        D_004542B0 = arg0[0];
        D_004542B4 = arg0[1];
        D_004542B8 = arg0[2];
        D_004542BC = arg0[3];
        return;
    }
    D_004542B0 = 0.0f;
    D_004542B4 = 0.0f;
    D_004542BC = 1.0f;
    D_004542B8 = 0.0f;
}
