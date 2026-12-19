#include "m2c_prelude.h"

extern s32 allocate_16byte_aligned_block(s32 size);
extern s32 D_004703B0;
extern s8 D_00470408;
extern u32 D_00470414, D_00470418;
extern s8 D_0047044C;
extern s32 D_00470474, D_00470484;
extern s8 D_004704A8;

u32 FUN_001308a0(u32 context, u32 write_mask, u32 append, const void *override_tag)
{
    u8 *packet = (u8 *)(u32)allocate_16byte_aligned_block(0x60);
    s32 log_width, log_height, value, base;

    log_width = -1;
    value = D_00470414;
    while (value != 0) {
        log_width++;
        value >>= 1;
    }
    if (D_00470414 != (1u << log_width))
        log_width++;

    log_height = -1;
    value = D_00470418;
    while (value != 0) {
        log_height++;
        value >>= 1;
    }
    if (D_00470418 != (1u << log_height))
        log_height++;

    base = D_00470474;
    if (D_004704A8 != 0 && D_00470408 == 1)
        base = D_004703B0 != 0 ? D_00470484 : D_00470474;

    *(u32 *)(packet + 0x00) = 0;
    *(u32 *)(packet + 0x04) = 0x11000000u;
    *(u32 *)(packet + 0x08) = 0x13000000u;
    *(u32 *)(packet + 0x0c) = 0x50000004u;
    *(u128 *)(packet + 0x10) = 0x000000000000000E1000000000008003ULL;
    *(u64 *)(packet + 0x28) = 0x3f;
    *(s64 *)(packet + 0x30) = (s32)((write_mask << 5) | 1u | (write_mask << 6));
    *(s64 *)(packet + 0x38) = (s32)(context + 0x14u);
    *(u32 *)(packet + 0x40) =
        ((((u32)base << 5) | ((((u32)D_00470414 + 0x3fu) >> 6) << 14)) |
         ((u32)D_0047044C << 20) | ((u32)log_width << 26)) |
         (((u32)log_height & 3u) << 30);
    *(u32 *)(packet + 0x44) =
        ((override_tag != 0 ? 0u : 4u) | (u32)(log_height >> 2)) | (append << 3);
    *(s64 *)(packet + 0x48) = (s32)(context + 6u);
    if (override_tag != 0)
        *(u64 *)(packet + 0x50) = *(const u64 *)override_tag;
    else
        *(u64 *)(packet + 0x50) = 0x8000000080ULL;
    *(u64 *)(packet + 0x58) = 0x3b;
    return (u32)packet;
}
