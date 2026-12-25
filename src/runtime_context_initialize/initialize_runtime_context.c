#include "m2c_prelude.h"

typedef struct { s16 codes[17]; } StartCodes;
typedef struct {
    u64 mask;
    u8 flags;
    u8 rest[31];
} CodeEntry;
extern const StartCodes D_0044A1F0 __attribute__((aligned(16)));
extern CodeEntry D_004E0660[];
extern void *memset_001258f8(void *, int, unsigned int);
extern void FUN_002e1bd0(u8 *);
extern void rebuild_input_state_from_snapshot(u8 *, u8 *);

void initialize_runtime_context(u8 *ctx)
{
    StartCodes defaults __attribute__((aligned(16))) = D_0044A1F0;
    s32 available;
    s16 *p;
    s16 *slot;
    s16 id;
    s16 other;
    s16 current;
    CodeEntry *e;
    s32 group;
    u64 bits;
    s32 count;
    s32 i;
    s32 bit;
    u8 *row;
    memset_001258f8(ctx, 0, 0x2bae0);
    memset_001258f8(ctx+0x2b242, 0xff, 0x214);
    FUN_002e1bd0(ctx);
    memset_001258f8(ctx+0xc0, 0, 0x2b180);
    i = 0;
    row = ctx;
    do {
        *(s32 *)(row+0x12e0) = 0x10000;
        *(s32 *)(row+0x12e4) = 0x10000;
        *(s32 *)(row+0x12e8) = 0x10000;
        *(s32 *)(row+0x12ec) = 0x10000;
        *(s32 *)(row+0x12f0) = 0x10000;
        *(s32 *)(row+0x12f4) = 0x10000;
        *(s32 *)(row+0x12f8) = 0x10000;
        *(s32 *)(row+0x12fc) = 0x10000;
        memset_001258f8(row+0x1330, 0xff, 14);
        ++i;
        row += 0x1210;
    } while (i < 38);
    memset_001258f8(ctx+0x2afd9, 0, 0x253);
    current = defaults.codes[0];
    p = defaults.codes;
    while (current != -1) {
        group = -1;
        ctx[0x2afd9+current] = 1;
        id = *p;
        e = &D_004E0660[id];
        bits = e->mask;
        bit = 0;
        while (bits != 0) {
            if (bits & 1) {
                if (group == -1) {
                    group = bit;
                } else {
                    group = -1;
                    break;
                }
            }
            bits >>= 1;
            ++bit;
        }
        if (group != -1) {
            count = 0;
            slot = (s16 *)(ctx+0x2b242+14*group);
            available = 7-(e->flags & 7);
            do {
                other = *slot;
                if (other == -1) {
                    *slot = id;
                    break;
                }
                available -= D_004E0660[other].flags & 7;
                if (available < 0) break;
                ++count;
                ++slot;
            } while (count < 7);
        }
        ++p;
        current = *p;
    }
    rebuild_input_state_from_snapshot(ctx, ctx+0x2afd9);
}
