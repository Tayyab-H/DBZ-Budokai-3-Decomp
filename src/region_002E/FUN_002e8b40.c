#include "m2c_prelude.h"

M2C_UNK memcpy_00125740();
M2C_UNK memset_001258f8();

typedef union {
    s128 q;
    struct { s64 a; s64 b; } v;
} Block;
typedef struct {
    u8 pad0[8];
    s64 x08;
    s32 x10;
    u8 pad14[0x6C];
    Block x80;
    Block x90;
    s32 xA0;
} Global;
typedef struct {
    s16 valid;
    s8 a;
    s8 b;
    u8 pad04[12];
    Block x10;
    Block x20;
    s32 x30;
    s64 x38;
    s16 x40;
    s16 x42;
} State;
extern Global D_004B4B40;

void FUN_002e8b40(State *arg0, s64 arg1, s64 arg2)
{
    Global *g = &D_004B4B40;
    if (arg0->valid && arg0->a == (s16)arg1 && arg0->b == (s16)arg2
        && arg0->x10.v.a == g->x80.v.a
        && arg0->x10.v.b == g->x80.v.b
        && arg0->x20.v.a == g->x90.v.a
        && arg0->x20.v.b == g->x90.v.b
        && arg0->x30 == g->xA0) {
    } else {
        arg0->valid = 1;
        arg0->a = arg1;
        arg0->b = arg2;
        arg0->x10 = g->x80;
        arg0->x20 = g->x90;
        arg0->x30 = g->xA0;
        arg0->x38 = g->x08;
        arg0->x40 = g->x10;
        arg0->x42 = 0;
        memcpy_00125740((u8 *)arg0 + 0x42, (u8 *)g + 0x2B240, 0x216);
        memset_001258f8((u8 *)arg0 + 0x258, 0, 0x1C8);
        memcpy_00125740((u8 *)arg0 + 0x446, (u8 *)g + 0x2AFD9, 0x260);
    }
}
