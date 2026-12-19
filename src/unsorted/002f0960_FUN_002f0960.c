#include "m2c_prelude.h"

typedef struct {
    u8 prefix[0x18];
    s16 active;
    u8 reserved1A[6];
    f32 x, y;
    u8 reserved28[8];
    f32 min_x, min_y, max_x, max_y;
    f32 left, top, right, bottom;
} RenderQuad;
typedef struct {
    u8 prefix[0x94];
    RenderQuad *quad;
    u8 reserved[0x124 - 0x94 - 4];
    u16 index;
} MenuBadge;
extern void append_render_queue_record(u8 *);

void FUN_002f0960(MenuBadge *badge)
{
    RenderQuad *quad = badge->quad;
    register s32 index = badge->index;
    f32 min_x, max_x, left, right, top, bottom;

    if (index == 0xFFFF) return;

    if (index & 0x100) {
        left = 397.0f;
        right = 473.0f;
        top = 5.0f + 30.0f * (f32)(s16)(index & 0xFF);
        bottom = 30.0f + top;
        min_x = -38.0f;
        max_x = 38.0f;
    } else {
        left = 5.0f + 30.0f * (f32)(s16)(index % 13);
        right = 30.0f + left;
        top = 5.0f + 30.0f * (f32)(s16)(index / 13);
        bottom = 30.0f + top;
        min_x = -15.0f;
        max_x = 15.0f;
    }

    quad->active = 1;
    quad->x = 60.0f + (left + ((right - left) / 2.0f));
    quad->y = 49.0f + (top + ((bottom - top) / 2.0f));
    quad->min_y = -15.0f;
    quad->max_y = 15.0f;
    quad->min_x = min_x;
    quad->max_x = max_x;
    quad->top = top;
    quad->left = left;
    quad->right = right;
    quad->bottom = bottom;
    append_render_queue_record((u8 *)quad);
}
