#include "m2c_prelude.h"

void apply_render_parameter_pair_if_second_nonzero(void *, f32, f32);

void FUN_001f5be0(void *arg0)
{
    u8 *state;
    s32 key;
    u8 *object;
    u8 *cache;
    s32 i;
    s32 offset;

    state = *((u8 **)((u8 *)arg0 + 8));
    if (state != 0) {
        *((s32 *)(state + 0x18)) = 1;
        key = ((*((s32 *)(state + 8)) + 1) << 16) | *((s32 *)(state + 0x10));
        object = *((u8 **)state);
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
        *((f32 *)(*((u8 **)state) + 0x424)) = *((f32 *)(state + 4));
        apply_render_parameter_pair_if_second_nonzero(*((void **)state), 0.0f, *((f32 *)(state + 0x1C)));
    }
}
