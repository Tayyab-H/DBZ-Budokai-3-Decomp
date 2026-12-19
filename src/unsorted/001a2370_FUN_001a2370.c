#include "m2c_prelude.h"

typedef struct {
    s16 first[4], second[4];
    u32 extent;
    u16 flags, auxiliary;
    u32 word18, word1c;
    s8 tail[32];
} CardReadMetadata;

extern s16 D_00492E00[], D_00492E08[];
extern u8 D_00492E10[], D_00492E14[], D_00492E16[], D_00492E18[], D_00492E1C[];
extern s8 D_00492E20[];
extern char D_00492D50[];
extern void *volatile D_0047054C;
extern u32 D_00470550;
extern s32 D_00470548, D_004704E8, D_004704EC, D_004704F8;
extern void (*D_00470560)(s32, s32);
extern s32 FUN_001a2150(s32, s32, const char *, void *, s32);
extern void FUN_001a2f20(s32, s32);
extern void release_pool_block(void *);
extern char *strcpy_00127a88(char *, const char *);

s32 FUN_001a2370(s32 port, s32 slot, char *name, void *buffer,
                 const CardReadMetadata *metadata, u32 buffer_extent)
{
    s32 result;
    if (metadata == 0) {
        result = FUN_001a2150(port, slot, name, D_00492E00, 1);
        if (result != 0)
            return result;
    } else {
        s16 a, b, c, d;
        volatile s16 *target = D_00492E00;
        const s8 *in;
        s8 *out;
        s32 n;

        a = metadata->first[0]; b = metadata->first[1];
        c = metadata->first[2]; d = metadata->first[3];
        target[0] = a; target[1] = b;
        target[2] = c; target[3] = d;

        target = D_00492E08;
        a = metadata->second[0]; b = metadata->second[1];
        c = metadata->second[2]; d = metadata->second[3];
        target[0] = a; target[1] = b;
        target[2] = c; target[3] = d;

        *(u32 *)(void *)D_00492E10 = metadata->extent;
        *(u16 *)(void *)D_00492E14 = metadata->flags;
        *(u16 *)(void *)D_00492E16 = metadata->auxiliary;
        *(u32 *)(void *)D_00492E18 = metadata->word18;
        *(u32 *)(void *)D_00492E1C = metadata->word1c;
        in = metadata->tail;
        out = D_00492E20;
        n = 16;
        do {
            s8 x = in[0], y = in[1];
            in += 2;
            n--;
            out[0] = x;
            out[1] = y;
            out += 2;
        } while (n > 0);
    }

    strcpy_00127a88(D_00492D50, name);
    if (D_0047054C != 0 && D_00470548 != 0) {
        release_pool_block(D_0047054C);
    }
    D_0047054C = buffer;
    D_00470550 = buffer_extent;
    if (buffer) {
        D_00470548 = 0;
    } else {
        D_00470548 = 1;
    }

    D_00470560 = FUN_001a2f20;
    if (metadata != 0) {
        D_004704E8 = port;
        D_004704EC = slot;
        FUN_001a2f20(0, 0);
        if (D_004704F8 == 3) {
            result = -1;
        } else {
            result = 0;
        }
    }
    return result;
}
