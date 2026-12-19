#include "m2c_prelude.h"

extern void *allocate_16byte_aligned_block_from_end(u32);
extern u32 *copy_render_resource_units(u32 *, const u32 *, u32);
extern void initialize_render_resource_context_storage(void *, void *);

void ensure_render_resource_storage(void *context, void *record)
{
    volatile u32 *fields = (volatile u32 *)record;
    s32 primary = 0;
    s32 aux = 0;
    s32 layout;
    s32 size;
    s32 mode;
    u32 start;

    if (fields[5] != 0 && fields[10] != 0) goto done;
    mode = *(const s8 *)context;
    switch (mode) {
    case 2: goto main_storage;
    case 1: goto context_storage;
    default: goto done;
    }
main_storage:
    layout = ((*(const s32 *)(fields[0] + 4u) >> 2) & 3);
    size = 0;

    if (fields[10] == 0 && *(const volatile s8 *)((const u8 *)fields + 0x23) != -1) {
        aux = -1;
        size += 0xa0;
    }
    if (fields[5] == 0) {
        primary = -1;
        size += 0x230 - ((3 - layout) * 0x70);
        start = (u32)allocate_16byte_aligned_block_from_end((u32)size) - (u32)((3 - layout) * 0x70);
    } else {
        if (size == 0) goto done;
        start = (u32)allocate_16byte_aligned_block_from_end((u32)size) - 0x230u;
    }

    if (aux < 0) {
        aux = (s32)(start + 0x230u);
        fields[10] = (u32)((u32)aux & 0x0fffffffu);
    }
    if (primary < 0) {
        primary = (s32)start;
        start += (u32)((3 - layout) * 0x70);
        fields[5] = (u32)(start & 0x0fffffffu);
        fields[6] = (u32)(((u32)primary + 0x1f0u) & 0x0fffffffu);
        {
            u32 shift = (u32)((3 - layout) * 0x70);
            u32 src = fields[2] + shift;
            copy_render_resource_units((u32 *)start, (const u32 *)src, (u32)(size >> 4));
        }
        goto done;
    }
    if (aux != 0) {
        u32 src = fields[2];
        u32 units = (u32)(size >> 4);
        start = (u32)aux;
        copy_render_resource_units((u32 *)start, (const u32 *)(src + 0x230u), units);
    }
    goto done;

context_storage:
    if (fields[2] == 0) {
        initialize_render_resource_context_storage(context, (void *)fields);
    }
done:
    return;
}
