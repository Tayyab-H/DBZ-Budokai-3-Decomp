#include "m2c_prelude.h"
typedef struct WeightedVecState {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
} WeightedVecState;
extern f32 D_004542B0[];
extern f32 D_004542B4[];
extern f32 D_004542B8[];
extern f32 D_004542BC[];
extern f32 D_004542C0[];
extern f32 D_004542C4[];
extern f32 D_004542C8[];
extern f32 D_004542CC[];

void set_weighted_vec4_state(WeightedVecState *arg0)
{
    WeightedVecState temp;
    if (arg0 != 0) {
        *D_004542C0 = arg0->unk_0;
        *D_004542C4 = arg0->unk_4;
        *D_004542C8 = arg0->unk_8;
        *D_004542CC = arg0->unk_C;
        temp.unk_0 = arg0->unk_0 * arg0->unk_C;
        temp.unk_4 = arg0->unk_4 * arg0->unk_C;
        temp.unk_8 = arg0->unk_8 * arg0->unk_C;
        temp.unk_C = 1.0f;
        arg0 = &temp;
    } else {
        *D_004542C0 = 1.0f;
        *D_004542C4 = 1.0f;
        *D_004542C8 = 1.0f;
        *D_004542CC = 1.0f;
    }
    if (arg0 != 0) {
        *D_004542B0 = arg0->unk_0;
        *D_004542B4 = arg0->unk_4;
        *D_004542B8 = arg0->unk_8;
        *D_004542BC = arg0->unk_C;
        return;
    }
    *D_004542BC = 1.0f;
    *D_004542B0 = 0.0f;
    *D_004542B4 = 0.0f;
    *D_004542B8 = 0.0f;
}
