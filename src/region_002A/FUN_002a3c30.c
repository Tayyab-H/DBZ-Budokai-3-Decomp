#include "m2c_prelude.h"

M2C_UNK FUN_002a3b50(void *arg);
extern f32 D_00470410;

typedef struct {
    s32 a;
    f32 b;
    f32 c;
    s32 d;
} T16;

s32 FUN_002a3c30(void *arg0, void *arg1)
{
    T16 v;
    f32 temp_f20;

    temp_f20 = *(*((f32 **) (((s8 *) arg1) + 0x2C)));
    v.a = 0;
    v.b = 0.0f;
    v.c = temp_f20;
    v.d = 0x3F800000;
    FUN_002a3b50(&v);
    v.a = 0;
    v.b = 2.0f + (D_00470410 - 60.0f);
    v.c = temp_f20;
    v.d = 0x3F800000;
    FUN_002a3b50(&v);
    return 3;
}
