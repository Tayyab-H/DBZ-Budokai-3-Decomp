#include "m2c_prelude.h"
#include "render_record_queue.h"
#include "resource_translation_context.h"

typedef struct GalleryOpeningState {
    u8 unknown_00[0x54];
    void *motion;
    u8 unknown_58[6];
    u8 selection, available, unknown_60, state;
    u8 unknown_62[6];
    f32 timer;
} GalleryOpeningState;

typedef void (*GalleryOpeningCallback)(void *);
typedef struct GalleryOpeningTask {
    u8 unknown_00[0x1c];
    GalleryOpeningCallback update;
    u8 unknown_20[0x10];
    GalleryOpeningState *gallery;
} GalleryOpeningTask;

extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern f32 D_004703BC;
extern u8 *D_0047090C;
extern void FUN_002b7690(u8 *);
extern void FUN_002b7800(u8 *);
extern void FUN_002c0490(void *, s64);
extern void FUN_002b91f0(void *);

void FUN_002b8410(void *task_pointer)
{
    GalleryOpeningTask *task = task_pointer;
    GalleryOpeningState *gallery = task->gallery;
    const void *header = *(const void **)(D_0047090C + 0xc);
    f32 remaining;
    D_00470704 = (s32)(uintptr_t)header;
    D_0047070C = 0x1000;
    D_00470708 = 0;
    set_resource_translation_context(header, 0x1000);
    D_00470238 = 0;
    FUN_002b7690((u8 *)gallery);
    flush_render_queue_records();
    remaining = gallery->timer - D_004703BC;
    gallery->timer = remaining;
    if (remaining <= 0.0f) {
        GalleryOpeningCallback next;
        gallery->state = 2;
        gallery->selection = 1;
        gallery->available = 2;
        gallery->timer = 15.0f;
        FUN_002b7800((u8 *)gallery);
        FUN_002c0490(gallery->motion, (s16)(gallery->selection + 1));
        next = FUN_002b91f0;
        if (next == 0) next = 0;
        task->update = next;
    }
}