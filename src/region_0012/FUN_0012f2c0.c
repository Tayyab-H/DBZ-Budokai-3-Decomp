#include "m2c_prelude.h"
#include <stddef.h>

typedef struct TransformResource TransformResource;
typedef struct QuadBlock {
    s128 row[4];
} QuadBlock;
typedef struct { f32 x,y; } RenderPair;
typedef struct { f32 x,y,z; } RenderTriple;
typedef struct RenderQueuedItem {
    u32 reserved_00;
    u8 *resource_header;
    s32 resource_selector;
    TransformResource *body;
    u32 reserved_10;
    u32 flag_mask;
    u32 flag_insert;
    u32 mode;
    f32 depth;
    f32 render_scalars[5];
    s32 render_words[3];
    u8 reserved_44[8];
    s32 format_words[2];
    u32 reserved_54;
    s64 format_table[2];
    u8 reserved_68[8];
    s128 color;
    RenderPair vector_xy;
    s64 vector_zw;
    QuadBlock blocks[7];
    s32 extra_mode;
    RenderTriple extra_vector;
} RenderQueuedItem;
typedef struct RenderQueuedEntry {
    s32 order;
    RenderQueuedItem *item;
} RenderQueuedEntry;
typedef union {
    u32 words[4];
    s128 quad;
} DmaTag;

typedef char check_queue_entry[(sizeof(RenderQueuedEntry) == 8) ? 1 : -1];
typedef char check_item_blocks[(offsetof(RenderQueuedItem, blocks) == 0x90 &&
                               offsetof(RenderQueuedItem, extra_mode) == 0x250 &&
                               sizeof(RenderQueuedItem) == 0x260) ? 1 : -1];

extern void set_resource_translation_context(u8 *, s32);
extern void queue_zbuf_register_update(u32, u32);
extern s32 build_transform_resource_packets(TransformResource *, u32, u32);
extern s32 enqueue_dma_transfer(u32, u32, u32, u32, u32, u32, u32, u32);

/* Native fallback ignores its incoming item; shared one-GPR callback ABI. */
extern void FUN_0012fba0(RenderQueuedItem *);
extern void (*D_0047CAB0[])(void), (*D_0047CAB4[])(void);
extern void (*D_0047CABC[])(RenderQueuedItem *);

extern u8 *D_00470390, *D_00470228;
extern s32 D_00470398, D_00470230;
extern RenderQueuedEntry *D_00470234;
extern s32 D_00470238, D_00470248, D_0047025C, D_00470260, D_00470264, D_00470268;
extern u32 D_00470254;
extern f32 D_0046FD24, D_0046FD28, D_0046FD2C, D_0046FD30, D_00470258;
extern s32 D_0046FD18, D_0046FD1C;
extern s64 D_003F01C0[];
extern s64 D_003F01C8[];
extern s64 D_00459208[];
extern s128 D_003F01E0;
typedef union {
    f32 components[2];
    RenderPair pair;
    s64 packed;
} RenderVectorHead;
extern RenderVectorHead D_00459200[];
extern QuadBlock D_00459210, D_00459250, D_00459290, D_004592D0;
extern QuadBlock D_00459310, D_00459350, D_00459390;
extern s32 D_004593D0[];
extern RenderTriple D_004593D4[];
extern const u8 D_00459EE0[];

void FUN_0012f2c0(void)
{
    RenderQueuedEntry *entry;
    RenderQueuedItem *item;
    u32 first_packet;
    DmaTag *last_link;
    s32 remaining;
    void (*update_item)(RenderQueuedItem *);
    first_packet = 0;
    remaining = D_00470230;

    if (remaining != 0) {
        u8 *saved_header;
        s32 saved_selector;
        u32 saved_depth;
        s32 saved_mode, saved_word5c, saved_context, saved_word60, saved_word64;
        s32 saved_format0, saved_format1;
        f32 saved_scalar0, saved_scalar1, saved_scalar2, saved_scalar3, saved_scalar4;
        s64 saved_table0, saved_table1;
        struct {
            s128 color;
            RenderVectorHead vector_xy;
            s64 vector_zw;
            QuadBlock blocks[7];
            s32 mode;
            RenderTriple vector;
        } saved;


        {
            s32 sort_remaining;
            s32 count;
            s32 original_order;
            s32 best_order;
            s32 key;
            RenderQueuedEntry *sort_entry;
            RenderQueuedEntry *best;
            RenderQueuedItem *original_item;
            RenderQueuedEntry *probe;
            sort_remaining = remaining - 1;
            sort_entry = D_00470234;
            while (sort_remaining != 0) {
                original_order = sort_entry->order;
                original_item = sort_entry->item;
                best = sort_entry;
                best_order = original_order;
                probe = sort_entry + 1;
                count = sort_remaining;
                --sort_remaining;
                do {
                    --count;
                    key = probe->order;
                    if (best_order < key) {
                        best = probe;
                        best_order = key;
                    }
                    ++probe;
                } while (count != 0);
                sort_entry->order = best_order;
                sort_entry->item = best->item;
                best->order = original_order;
                best->item = original_item;
                ++sort_entry;
            }
        }

        saved_header = D_00470390;
        saved_selector = D_00470398;
        saved_mode = D_00470268;
        saved_context = D_00470238;
        saved_depth = D_00470254;
        saved_scalar0 = D_0046FD24;
        saved_scalar1 = D_0046FD28;
        saved_scalar2 = D_0046FD2C;
        saved_scalar3 = D_00470258;
        saved_scalar4 = D_0046FD30;
        saved_word5c = D_0047025C;
        saved_word60 = D_00470260;
        saved_word64 = D_00470264;
        saved_format0 = D_0046FD18;
        saved_format1 = D_0046FD1C;
        {
            const s128 *active_color = &D_003F01E0;
            s128 *backup_color = &saved.color;
            *backup_color = *active_color;
        }
        saved_table0 = D_003F01C0[0];
        saved_table1 = D_003F01C8[0];
        saved.vector_xy = D_00459200[0];
        saved.vector_zw = D_00459208[0];
        saved.blocks[0] = D_00459210;
        saved.blocks[1] = D_00459250;
        saved.blocks[2] = D_00459290;
        saved.blocks[3] = D_004592D0;
        saved.blocks[4] = D_00459310;
        saved.blocks[5] = D_00459350;
        saved.blocks[6] = D_00459390;
        saved.mode = D_004593D0[0];
        saved.vector = D_004593D4[0];

        {
            void (*start)(void) = D_0047CAB0[0];
            if (start != 0) start();
        }
        queue_zbuf_register_update(2, 1);
        update_item = D_0047CABC[0];
        if (update_item == 0) update_item = FUN_0012fba0;
        entry = D_00470234;

        do {
            item = entry->item;
            ++entry;
            if (item->resource_header != 0) {
                set_resource_translation_context(item->resource_header, item->resource_selector);
            }
            D_00470268 = item->mode & 1;
            D_00470238 = (item->mode >> 1) & 1;
            D_00470254 = (u32)item->depth;
            D_0046FD24 = item->render_scalars[0];
            D_0046FD28 = item->render_scalars[1];
            D_0046FD2C = item->render_scalars[2];
            D_00470258 = item->render_scalars[3];
            D_0046FD30 = item->render_scalars[4];
            D_0047025C = item->render_words[0];
            D_00470260 = item->render_words[1];
            D_00470264 = item->render_words[2];
            D_0046FD18 = item->format_words[0];
            D_0046FD1C = item->format_words[1];
            {
                s128 *active_color = &D_003F01E0;
                *active_color = item->color;
            }
            D_003F01C0[0] = item->format_table[0];
            D_003F01C8[0] = item->format_table[1];
            D_00459200[0].pair = item->vector_xy;
            D_00459208[0] = item->vector_zw;
            D_00459210 = item->blocks[0];
            D_00459250 = item->blocks[1];
            D_00459290 = item->blocks[2];
            D_004592D0 = item->blocks[3];
            D_00459310 = item->blocks[4];
            D_00459350 = item->blocks[5];
            D_00459390 = item->blocks[6];
            D_004593D0[0] = item->extra_mode;
            D_004593D4[0] = item->extra_vector;
            D_00470248 = -1;

            update_item(item);

            --remaining;
            if (first_packet != 0) {
                last_link->words[1] = (u32)build_transform_resource_packets(
                    item->body, item->flag_mask, item->flag_insert);
            } else {
                first_packet = (u32)build_transform_resource_packets(
                    item->body, item->flag_mask, item->flag_insert);
            }
            last_link = (DmaTag *)(D_00470228 - 0x10);
        } while (remaining != 0);

        last_link->words[0] = 0x60000000u;
        enqueue_dma_transfer(0, 1, 1, 1, first_packet & 0x0FFFFFFFu, 0, 0, 0);
        queue_zbuf_register_update(2, 0);

        set_resource_translation_context(saved_header, saved_selector);
        D_00470268 = saved_mode;
        D_00470238 = saved_context;
        D_00470254 = saved_depth;
        D_0046FD24 = saved_scalar0;
        D_0046FD28 = saved_scalar1;
        D_0046FD2C = saved_scalar2;
        D_00470258 = saved_scalar3;
        D_0046FD30 = saved_scalar4;
        D_0047025C = saved_word5c;
        D_00470260 = saved_word60;
        D_00470264 = saved_word64;
        D_0046FD18 = saved_format0;
        D_0046FD1C = saved_format1;
        {
            const s128 *backup_color = &saved.color;
            s128 *active_color = &D_003F01E0;
            *active_color = *backup_color;
        }
        D_003F01C0[0] = saved_table0;
        D_003F01C8[0] = saved_table1;
        D_00459200[0] = saved.vector_xy;
        D_00459208[0] = saved.vector_zw;
        D_00459210 = saved.blocks[0];
        D_00459250 = saved.blocks[1];
        D_00459290 = saved.blocks[2];
        D_004592D0 = saved.blocks[3];
        D_00459310 = saved.blocks[4];
        D_00459350 = saved.blocks[5];
        D_00459390 = saved.blocks[6];
        D_004593D0[0] = saved.mode;
        D_004593D4[0] = saved.vector;
        {
            void (*finish)(void) = D_0047CAB4[0];
            if (finish != 0) finish();
        }
        D_00470230 = 0;
    }
    { u32 queue=0, channel=1, direction=1, mode=1; const u8 *tag=D_00459EE0; enqueue_dma_transfer(queue,channel,direction,mode,(u32)tag,0,0,0); }
}

