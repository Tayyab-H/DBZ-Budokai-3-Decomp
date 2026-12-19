#include "m2c_prelude.h"

void FUN_00218c40(s32, s32, s32, s32, f32, f32);
extern s32 D_00470570;

s32 FUN_001cc070(void **arg0, void *arg1)
{
    void *data = *arg0;
    void *params = *(void **)((s8 *)arg1 + 0x2C);
    FUN_00218c40(D_00470570 + (*(s32 *)((s8 *)params + 8) << 5) + 0x5C4,
        *(s32 *)((s8 *)data + 0x10),
        *(s32 *)((s8 *)data + 0x14),
        *(s32 *)((s8 *)data + 0x18),
        *(f32 *)((s8 *)params + 4),
        (f32)*(s32 *)params);
    return 1;
}
