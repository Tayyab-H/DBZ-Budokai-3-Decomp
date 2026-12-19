#include "m2c_prelude.h"

typedef struct { s32 a; s32 b; s32 c; volatile float d; s32 e; float f; } Params;
typedef struct { s32 (*f[10])(Params *); } Table;
typedef struct { s32 value; char pad[36]; } Entry;
extern Table D_00456A30;
extern Entry D_005C2074[];
extern void FUN_001e9b00(s32, s32, s32, s32, float, float);

void FUN_002cf750(s32 arg0, s32 arg1, s32 arg2)
{
    Table table = D_00456A30;
    Params p;
    s32 (*fn)(Params *) = table.f[arg1];
    if (fn) {
        p.a = arg0;
        p.b = arg2;
        if (fn(&p)) {
            FUN_001e9b00(0, p.c, p.e, D_005C2074[arg0].value, p.d, p.f);
        }
    } else {
        FUN_001e9b00(0, arg1, 0, 0, 0.0f, 1.0f);
    }
}
