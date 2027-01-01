#include "m2c_prelude.h"

struct RenderResourceOwner;
struct RenderResourceContext;
typedef struct CachedRenderSlot {
    const void *descriptor;
    u32 image_address, backing_address;
    s16 tile_start, tile_length;
    u8 reserved_10[4];
    u32 mip_dma_address, cleanup_dma_address;
    s32 descriptor_flags;
    s16 extension_start;
    s8 extension_length, extension_index;
    u32 extension_address, extension_dma_address;
    u8 reserved_2c[0x14];
} CachedRenderSlot;
struct RenderResourceOwner {
    s8 mode;
    u8 reserved_01;
    s16 live_count, capacity;
    s16 tile_begin, tile_limit, tile_cursor;
    s16 extension_begin, extension_limit, extension_cursor;
    s16 oldest_slot;
    u16 next_slot;
    s16 mirrored_slot;
    u8 reserved_18[0xC];
    CachedRenderSlot *slots;
    u32 backing_base;
    u8 reserved_2c[0x14];
};
void initialize_render_resource_context_storage(void *, void *);
extern M2C_UNK D_0045F600[];
extern M2C_UNK D_0045F620[];
extern s32 D_00470390;
/* Native render descriptor, through the final two halfword fields. */
typedef struct RenderResourceDescriptor {
    u32 image_offset;
    s32 flags;
    s32 format;
    s16 field_c, field_e, width, height;
    s32 field_14, mip_bytes, has_extension, field_20;
    u32 extension_offset;
    s32 extension_bytes;
    s16 field_2c, field_2e;
} RenderResourceDescriptor;
typedef char size_check_render_resource_descriptor[(sizeof(RenderResourceDescriptor) == 0x30) ? 1 : -1];
extern s32 D_00470398;

static inline s32 read_backing_slot_index(const struct RenderResourceOwner *owner) {
    return (s16)owner->next_slot;
}

static inline s32 read_tile_begin(const struct RenderResourceOwner *owner) {
    return owner->tile_begin;
}

static inline s32 read_oldest_ring_slot(const struct RenderResourceOwner *owner) {
    return owner->oldest_slot;
}

u8 *allocate_render_resource_record(struct RenderResourceOwner *arg0, const RenderResourceDescriptor *arg1, s8 arg2) {
    CachedRenderSlot *var_t2;
    s32 var_t1;
    s32 var_t0;
    s32 var_a3;
    s32 temp_v1;
    s32 var_t5;
    s32 var_v0_4;
    s32 var_v0;
    CachedRenderSlot *temp_s0;

    var_a3 = (((const RenderResourceDescriptor *)arg1)->flags >> 2) & 3;
    temp_s0 = &arg0->slots[(s16)arg0->next_slot];
    if (arg0->mode == 1) {
        goto no_record_backing;
    }
    ((CachedRenderSlot *)temp_s0)->backing_address = arg0->backing_base + (u32)(read_backing_slot_index(arg0) * 0x2D0);
    goto record_backing_ready;
no_record_backing:
    ((CachedRenderSlot *)temp_s0)->backing_address = 0;
record_backing_ready:
    temp_v1 = arg0->capacity - 1;
    arg0->next_slot = ((s32)(s16)arg0->next_slot + 1) & temp_v1;
    arg0->live_count = (s16) (M2C_FIELD(arg0, s16 *, 2) + 1);
    ((CachedRenderSlot *)temp_s0)->descriptor = arg1;
    ((CachedRenderSlot *)temp_s0)->descriptor_flags = arg1->flags;
    {
        u32 image_offset = arg1->image_offset;
        temp_s0->image_address = image_offset + (u32)D_00470398;
    }
    if (var_a3 != 0) {
        var_v0 = arg1->mip_bytes;
        if (arg1->format == 1) {
            var_v0 = (s32)((u32)var_v0 << 2) / 3;
        }
        var_v0 = (s32)(((u32)var_v0 + 0xFFu) & ~0xFFu);
        var_t0 = (s32)((u32)var_v0 + 0xFFu) >> 8;
        var_v0 >>= 2;
        while (var_a3 > 0) {
            var_t0 += (s32)(var_v0 + 0xFF) >> 8;
            var_v0 >>= 2;
            --var_a3;
        }
        var_t0 = (var_t0 + 0x1F) & ~0x1F;
    } else {
        if ((arg1->format & 7) < 3) {
            var_v0 = (arg1->width + 0x3F) >> 6;
        } else {
            var_v0 = (arg1->width + 0x7F) >> 7;
        }
        var_t0 = D_0045F600[M2C_FIELD(arg1, u32 *, 8) & 7u];
        var_t1 = arg1->height + var_t0 - 1;
        var_t0 = var_t1 >> D_0045F620[((const RenderResourceDescriptor *)arg1)->format & 7];
        var_t0 = (s32)((u32)(var_v0 * var_t0) << 5);
    }
    M2C_FIELD(temp_s0, s16 *, 0xE) = var_t0;
    var_t1 = M2C_FIELD(arg0, s16 *, 0xA);
    var_a3 = var_t1 + var_t0;
    var_t2 = &arg0->slots[arg0->oldest_slot];
    if(1<arg0->live_count) {
        if (M2C_FIELD(arg0, s16 *, 8) < var_a3) {
            var_t1 = M2C_FIELD(arg0, s16 *, 6);
            var_a3 = var_t1 + var_t0;
            var_t5 = arg0->oldest_slot;
            var_v0_4 = M2C_FIELD(arg0, s16 *, 2);
            while (M2C_FIELD(var_t2, s16 *, 0xC) != var_t1) {
                var_t5 = (var_t5 + 1) & temp_v1;
                ++var_t2;
                if (var_t5 == 0) {
                    var_t2 = M2C_FIELD(arg0, CachedRenderSlot **, 0x24);
                }
                --var_v0_4;
                if (var_v0_4 == 1) {
                    var_t5 = temp_v1 & (temp_v1 + M2C_FIELD(arg0, s16 *, 0x14));
                    var_t1 = read_tile_begin(arg0);
                    var_a3 = var_t1 + var_t0;
                    arg0->live_count = var_v0_4;
                    arg0->oldest_slot = var_t5;
                    arg0->mirrored_slot = var_t5;
                    goto finish_tile_interval;
                }
            }
            goto loop_30;
        } else {
            const CachedRenderSlot *slot = var_t2;
            if (M2C_FIELD(var_t2, s16 *, 0xC) >= var_a3) {
                goto finish_tile_interval;
            }
            if (var_t1 >= slot->tile_start + slot->tile_length) {
                goto finish_tile_interval;
            }
            var_t5 = read_oldest_ring_slot(arg0);
            var_v0_4 = M2C_FIELD(arg0, s16 *, 2);
loop_30:
            do {
                var_t5 = (var_t5 + 1) & temp_v1;
                ++var_t2;
                if (var_t5 == 0) {
                    var_t2 = M2C_FIELD(arg0, CachedRenderSlot **, 0x24);
                }
                --var_v0_4;
                if (var_v0_4 == 1) {
                    var_t5 = temp_v1 & (temp_v1 + M2C_FIELD(arg0, s16 *, 0x14));
                    var_t1 = M2C_FIELD(arg0, s16 *, 6);
                    var_a3 = var_t1 + var_t0;
                    break;
                }
                if (M2C_FIELD(var_t2, s16 *, 0xC) >= var_a3) {
                    break;
                }
                {
                    const CachedRenderSlot *slot = var_t2;
                    s32 cached_end = slot->tile_start + slot->tile_length;
                    if (var_t1 >= cached_end) {
                        break;
                    }
                }
            } while (1);
            arg0->live_count = var_v0_4;
            arg0->oldest_slot = var_t5;
            arg0->mirrored_slot = var_t5;
        }
    }
finish_tile_interval:
    M2C_FIELD(arg0, s16 *, 0xA) = var_a3;
    M2C_FIELD(temp_s0, s16 *, 0xC) = var_t1;
    if (M2C_FIELD(arg1, s32 *, 0x1C) != 0) {
        M2C_FIELD(temp_s0, s8 *, 0x23) = arg2;
        M2C_FIELD(temp_s0, s8 *, 0x22) = (s8)((s32)(M2C_FIELD(arg1, u32 *, 0x28) + 0xFFu) >> 8);
        M2C_FIELD(temp_s0, s32 *, 0x24) = (s32)((u32)D_00470390 + M2C_FIELD(arg1, u32 *, 0x24));
        if (arg0->extension_cursor + ((const CachedRenderSlot *)temp_s0)->extension_length > arg0->extension_limit) {
            M2C_FIELD(arg0, s16 *, 0x10) = (s16) M2C_FIELD(arg0, s16 *, 0xC);
        }
        M2C_FIELD(temp_s0, s16 *, 0x20) = (s16) M2C_FIELD(arg0, s16 *, 0x10);
        arg0->extension_cursor += ((CachedRenderSlot *)temp_s0)->extension_length;
        if (M2C_FIELD(arg0, s16 *, 0x10) >= M2C_FIELD(arg0, s16 *, 0xE)) {
            arg0->extension_cursor = arg0->extension_begin;
        }
    } else {
        M2C_FIELD(temp_s0, s8 *, 0x23) = -1;
        M2C_FIELD(temp_s0, s8 *, 0x22) = 0;
        M2C_FIELD(temp_s0, s32 *, 0x24) = 0;
        M2C_FIELD(temp_s0, s16 *, 0x20) = 0;
    }
    initialize_render_resource_context_storage(arg0, temp_s0);
    return (u8 *)temp_s0;
}
