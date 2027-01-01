#include "m2c_prelude.h"

typedef struct {
    u8 pad00[0x10];
    f32 x, y, z;
} MenuViewPosition;

typedef union {
    u128 packed;
    f32 value[4];
    u8 bytes[16];
} MenuVector;

extern u8 *D_00470974;
extern s8 D_005CA030[], D_005D0082[];
extern s16 D_0046B560[];
extern MenuViewPosition D_00455920[];
extern s32 D_004553A0[];
extern s32 queue_file_read_by_id(u32, void *, s32);
extern void FUN_00284960(s32, s32, s32, s32);
extern void set_render_source_vector(const f32 *);
extern void *FUN_0029e9b0(s32, s32, s32, s32, s32, s32, s32);
extern void FUN_001f0830(s32, s32);

static inline void clear_menu_vector(u8 *cursor)
{
    s32 remaining = 0x10;
    if (cursor) {
        do {
            *cursor = 0;
            --remaining;
            ++cursor;
        } while (remaining != 0);
    }
}

void FUN_002fc800(s32 mode)
{
    f32 *coordinates;
    *(s32 *)(D_00470974 + 0x08) = queue_file_read_by_id(0x1083A, 0, 0);
    *(s32 *)(D_00470974 + 0x0C) = queue_file_read_by_id(0x1083B, 0, 0);
    *(s32 *)(D_00470974 + 0x14) = queue_file_read_by_id(0x10838, 0, 0);
    *(s32 *)(D_00470974 + 0x10) = queue_file_read_by_id(0x10839, 0, 0);
    FUN_00284960(0x3000, 2, 0x11402000, 0);
    *(s32 *)(D_00470974 + 0x4C) = mode;
    *(void **)(D_00470974 + 0x74) = 0;

    {
        s32 best_score;
        s32 i;
        u8 *entry;
        s32 total;
        if (*D_005CA030 == 1) goto finish;
        entry = D_00470974;
        if (*(s32 *)(entry + 0x4C) != 0) {
            s32 chosen = -1;
            s32 source = chosen;
            const MenuViewPosition *position;

            best_score = 0;
            total = (s32)(1u << (u32)*D_005D0082);
            i = 0;
            if (i < total) {
                do {
                    if (*(s16 *)(entry + 0x2F6) >= 0) {
                        s32 score = *(s8 *)(entry + 0x2F3);
                        if (best_score < score) {
                            chosen = *(s16 *)(entry + 0x2F4);
                            best_score = score;
                            source = D_0046B560[chosen];
                        }
                    }
                    ++i;
                    entry += 0x14;
                } while (i < total);
            }
            position = &D_00455920[chosen];
            { union {u8 bytes[16];f32 value[4];u128 packed;} vector={0};
            coordinates = vector.value;
            vector.value[0] = position->x;
            vector.value[1] = position->y;
            vector.value[2] = position->z;
            set_render_source_vector(coordinates);
            *(void **)(D_00470974 + 0x74) = FUN_0029e9b0(source, 0, 0, 4, D_004553A0[chosen], -1, 0xEDD);
            }
        }
    }
finish:
    FUN_001f0830(5, 0);
}
