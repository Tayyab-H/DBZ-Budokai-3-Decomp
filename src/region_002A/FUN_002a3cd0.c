#include "m2c_prelude.h"

typedef struct {
    s32 a;
    f32 b;
    f32 c;
    s32 d;
} T16;
extern void FUN_002a3b50(T16 *);
extern f32 D_00470410;
extern s32 FUN_002a3c30(void *, void *);

typedef struct { u8 pad[0x10]; s32 (*callback)(void *, void *); u8 pad14[0x18]; f32 time; f32 limit; f32 unk34; f32 scale; } Obj;

s32 FUN_002a3cd0(Obj *arg0, void *arg1)
{
    T16 v;
    f32 temp_f21;
    f32 temp_f20;

    temp_f20 = *((f32 *)((s8 *)arg0 + 0x2C)) * *((f32 *)((s8 *)arg0 + 0x38));
    temp_f21 = *(*((f32 **)(((s8 *)arg1) + 0x2C)));
    v.a = 0;
    v.b = temp_f20 - 60.0f;
    v.c = temp_f21;
    v.d = 0x3F800000;
    FUN_002a3b50(&v);
    v.a = 0;
    v.b = 2.0f + (D_00470410 - temp_f20);
    v.c = temp_f21;
    v.d = 0x3F800000;
    FUN_002a3b50(&v);
    arg0->time += 1.0f;
    if (arg0->limit <= arg0->time) {
        arg0->callback = FUN_002a3c30;
        return 3;
    }
    return 3;
}
