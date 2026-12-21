#include "m2c_prelude.h"

typedef struct RenderResourceOwner RenderResourceOwner;
typedef struct ResourceTableHeader {
    u8 reserved_00[0x18];
    u32 first_resource;
} ResourceTableHeader;
typedef struct RenderResourceDescriptor {
    u32 image_offset;
    u8 reserved_04[0x18];
    s32 has_extension;
    u8 reserved_20[8];
    u32 extension_stride;
    u8 reserved_2c[4];
} RenderResourceDescriptor;
typedef struct CachedRenderSlot {
    u8 reserved_00[0x1c];
    u32 flags;
    u8 reserved_20[3];
    s8 state;
    u32 extension_address;
    u32 extension_cache;
    u8 reserved_2c[0x14];
} CachedRenderSlot;

/* EE packet fields copied as the recorded doublewords and quadwords. */
typedef union ExtensionPacketRow {
    u32 word[4];
    s128 quad;
} ExtensionPacketRow;
typedef struct RenderExtensionPacket {
    s64 word_00, word_08;
    s128 row_10, row_20, row_30, row_40, row_50;
    ExtensionPacketRow row_60;
    s64 word_70, word_78;
    s128 row_80, row_90;
} RenderExtensionPacket;

typedef char validate_packet_bytes[(sizeof(RenderExtensionPacket) == 0xa0) ? 1 : -1];
typedef char validate_slot_bytes[(sizeof(CachedRenderSlot) == 0x40) ? 1 : -1];
typedef char validate_resource_row_bytes[(sizeof(RenderResourceDescriptor) == 0x30) ? 1 : -1];

extern u8 D_0047E4C0[];
extern s32 D_0047038C;
extern u8 *D_00470390;
extern u8 *D_00470394;
extern s32 D_00470398;

CachedRenderSlot *find_context_resource_record(RenderResourceOwner *, u32);
CachedRenderSlot *allocate_render_resource_record(RenderResourceOwner *, const RenderResourceDescriptor *, s32);
void ensure_render_resource_storage(RenderResourceOwner *, CachedRenderSlot *);

static inline void copy_render_extension(RenderExtensionPacket *destination,
                                         const RenderExtensionPacket *source) {
    destination->word_00 = source->word_00;
    destination->word_08 = source->word_08;
    destination->row_10 = source->row_10;
    destination->row_20 = source->row_20;
    destination->row_30 = source->row_30;
    destination->row_40 = source->row_40;
    destination->row_50 = source->row_50;
    destination->row_60.quad = source->row_60.quad;
    destination->word_70 = source->word_70;
    destination->word_78 = source->word_78;
    destination->row_80 = source->row_80;
    destination->row_90 = source->row_90;
}

static inline s32 extension_is_disabled(const CachedRenderSlot *record) {
    return record->state == -1;
}

s32 get_or_update_render_resource_state(u32 selector, s32 resource_index, s32 state, s32 operation,
                                        CachedRenderSlot **record_out, RenderExtensionPacket *data_out)
{
    RenderResourceOwner *owner;
    const RenderResourceDescriptor *descriptor;
    CachedRenderSlot *record;
    s32 previous_flags;
    u32 image_offset;
    RenderExtensionPacket *packet;

    selector &= (u32)D_0047038C;
    owner = (RenderResourceOwner *)(D_0047E4C0 + (selector << 6));
    resource_index = (s32)((u32)resource_index - ((const ResourceTableHeader *)D_00470390)->first_resource);
    descriptor = (const RenderResourceDescriptor *)((const u8 *)D_00470390 + ((const u32 *)D_00470394)[(u32)resource_index]);
    image_offset = descriptor->image_offset;
    record = find_context_resource_record(owner, image_offset + (u32)D_00470398);
    if (record == 0) {
        record = allocate_render_resource_record(owner, descriptor, state);
        ensure_render_resource_storage(owner, record);
        *record_out = record;
        if (descriptor->has_extension != 0) {
            switch (operation) {
                case 2:
                case 3: {
                    u32 window_address = record->extension_cache;
                    window_address |= 0x30000000u;
                    copy_render_extension(data_out, (const RenderExtensionPacket *)window_address);
                    break;
                }
            }
            return 3;
        }
        return 1;
    }

    previous_flags = record->flags;
    *record_out = record;
    record->flags &= ~0x3000u;
    if (extension_is_disabled(record)) {
        ensure_render_resource_storage(owner, record);
        return (previous_flags & 0x1000) >> 12;
    }
    if (record->state == state && !(previous_flags & 0x2000)) {
        switch (operation) {
            case 2:
            case 3: {
            u32 window_address = record->extension_cache;
            window_address |= 0x30000000u;
            copy_render_extension(data_out, (const RenderExtensionPacket *)window_address);
                break;
            }
        }
        ensure_render_resource_storage(owner, record);
        return (previous_flags & 0x1000) >> 12;
    }

    switch (operation) {
        case 0:
            break;
        case 1:
            record->state = state;
            packet = (RenderExtensionPacket *)(record->extension_cache | 0x20000000u);
            packet->row_60.word[1] = record->extension_address + (descriptor->extension_stride + 0x20u) * (u32)state;
            break;
        case 2:
            {
                u32 window_address = record->extension_cache;
                window_address |= 0x20000000u;
                copy_render_extension(data_out, (const RenderExtensionPacket *)window_address);
            }
            data_out->row_60.word[1] = record->extension_address + (descriptor->extension_stride + 0x20u) * (u32)state;
            break;
        case 3:
            record->state = state;
            packet = (RenderExtensionPacket *)(record->extension_cache | 0x20000000u);
            packet->row_60.word[1] = record->extension_address + (descriptor->extension_stride + 0x20u) * (u32)state;
            copy_render_extension(data_out, packet);
            break;
        default:
            break;
    }

    ensure_render_resource_storage(owner, record);
    return ((previous_flags & 0x1000) >> 12) | 2;
}
