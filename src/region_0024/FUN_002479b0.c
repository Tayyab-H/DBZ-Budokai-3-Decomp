#include "m2c_prelude.h"
extern void apply_render_parameter_pair_if_second_nonzero(void *, f32, f32);
extern s32 D_00470734;

void FUN_002479b0(void *arg0)
{
    u8 *state;
    u8 *object;
    s32 key;
    u8 *cache;
    s32 i;
    s32 offset;

    state = (u8 *)arg0 + 0x30;
    switch (D_00470734) {
    case 0:
        *((s32 *)(state + 0x14)) = 0x10000;
        break;
    case 1:
        *((s32 *)(state + 0x14)) = 0x10000;
        break;
    case 2:
        *((s32 *)(state + 0x14)) = 0x10001;
        break;
    case 3:
        *((s32 *)(state + 0x14)) = 0x10000;
        break;
    }
    object = *((u8 **)(state + 8));
    key = *((s32 *)(state + 0x14));
    cache = object + 0x41C;
    if (*((s32 *)cache) != key) {
        if (0 < *((s32 *)(object + 0x418))) {
            i = 0;
            offset = 0;
            do {
                i += 1;
                *((s32 *)(*((u8 **)(cache + 0x10)) + offset + 0x30)) = -1;
                *((s32 *)(*((u8 **)(cache + 0x10)) + offset + 0x34)) = -1;
                *((s32 *)(*((u8 **)(cache + 0x10)) + offset + 0x38)) = -1;
                offset += 0x40;
            } while (i < *((s32 *)(object + 0x418)));
        }
        *((f32 *)(cache + 0xC)) = -1.0f;
    }
    *((s32 *)cache) = key;
    *((f32 *)(*((u8 **)(state + 8)) + 0x424)) = 0.0f;
    apply_render_parameter_pair_if_second_nonzero(*((void **)(state + 8)), 0.0f, 1.0f);
}
