#include "m2c_prelude.h"

typedef struct { u8 pad[0x8934]; s32 arr[1]; } S8934;
extern S8934 *D_00470570;

s32 FUN_001cdcd0(void *arg0, void *arg1) {
    void *temp_a2;

    temp_a2 = M2C_FIELD(arg1, void **, 0x2C);
    M2C_FIELD(arg1, f32 *, 0x40) = (f32) M2C_FIELD((D_00470570->arr[M2C_FIELD(temp_a2, s32 *, 4)] + (M2C_FIELD(temp_a2, s32 *, 0) * 0x680)), f32 *, 0xCB8);
    return 1;
}
