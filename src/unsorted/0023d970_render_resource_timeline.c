#include "m2c_prelude.h"
#include <stdint.h>
#include "render_record_queue.h"
#include "resource_translation_context.h"
#include "ordered_resource_record.h"
s32 FUN_0021c3d0(s32);
s32 FUN_0021c620(u32);
s32 FUN_0021c2a0(s32);
void advance_render_animation_node(RenderRecordNode *,f32);
void FUN_00208f70(OrderedResourceRecord *);
void set_record_word_0x38_to_minus_one(void *);
extern u8 *D_0046FDFC;
extern s32 D_00470238,D_00470708;
extern void *D_00470704;
extern u32 D_0047070C;
extern f32 D_00470710;
extern u8 D_0058BF70[];

typedef struct TimelineSlot {
    void *first;
    void *second;
    void *third;
    u8 pad[0x48];
    OrderedResourceRecord *n54;
    OrderedResourceRecord *n58;
    u32 reserved;
    RenderRecordNode *animation;
} TimelineSlot;

void FUN_0023d970(s32 index)
{
    s32 active = FUN_0021c3d0(index);
    u8 *scene = D_0046FDFC;
    TimelineSlot *slot = (TimelineSlot *)(D_0058BF70 + (u32)index * 100u + 0x210);
    u8 *clock = (u8 *)(uintptr_t)(u32)FUN_0021c620((u32)active);
    if (FUN_0021c2a0(1))
    {
        const void *resource = *(const void **)(scene + 0xe84);
        D_00470704 = (void *)resource;
        D_0047070C = 0x04010000u;
        D_00470708 = 0;
        set_resource_translation_context(resource, 0x04010000u);
        D_00470238 = 0;
        switch (*(u32 *)clock & 0x1c000u)
        {
            case 0x4000:
                break;
            case 0x8000:
            {
                const u8 *table_owner = *(const u8 **)(scene + 0xe88);
                const void *const *timeline = *(const void *const **)(table_owner + 0x1c);
                f32 frame = *(f32 *)(clock + 0x24);
                const void *const *group = timeline + 0x268 / 4;
                void *out_record = slot->second;
                build_render_record_from_timeline((void *)group[index], out_record, frame);
                break;
            }
            case 0x10000:
            {
                u32 slot_offset;
                if (!FUN_0021c2a0(1))
                    return;
                slot_offset = (u32)index * 4u;
                {
                    u8 *table_owner = *(u8 **)(scene + 0xe88);
                    void *third = slot->third;
                    uintptr_t base = (uintptr_t)*(u8 **)(table_owner + 0x1c);
                    build_render_record_from_timeline(*(void **)(slot_offset + base + 0x290), third, *(volatile f32 *)(clock + 0x24));
                }
                {
                    u8 *table_owner = *(u8 **)(scene + 0xe88);
                    void *first = slot->first;
                    uintptr_t base = (uintptr_t)*(u8 **)(table_owner + 0x1c);
                    build_render_record_from_timeline(*(void **)(slot_offset + base + 0x300), first, *(f32 *)(clock + 0x24));
                }
                advance_render_animation_node(slot->animation, 1.0f);
                if (slot->n54)
                {
                    FUN_00208f70(slot->n54);
                    if (*(s32 *)((u8 *)slot->n54 + 0x38) < 0)
                    {
                        set_record_word_0x38_to_minus_one(slot->n54);
                        slot->n54 = 0;
                    }
                }
                if (slot->n58)
                {
                    FUN_00208f70(slot->n58);
                    if (*(s32 *)((u8 *)slot->n58 + 0x38) < 0)
                    {
                        set_record_word_0x38_to_minus_one(slot->n58);
                        slot->n58 = 0;
                    }
                }
                break;
            }
        }
        *(f32 *)(clock + 0x24) += D_00470710;
    }
}
