#include "m2c_prelude.h"
#include <stdint.h>
typedef void (*TaskCallback)(u8 *);
extern void FUN_002c3b40(u8 *);
extern void FUN_002c1860(u8 *);
extern s32 acquire_render_record_node(s32, f32);
extern void begin_fade_decrement_with_callbacks(s32, s32, s32);
extern void dispatch_registered_resource_format(s32);
extern void release_file_request(void *, s32);
extern void relocate_resource_graph(s32);
extern void set_resource_translation_context(s32, s32);
extern s32 D_00470238, D_00470704, D_00470708, D_0047070C;
extern u8 *D_00470914;
void FUN_002c3d20(u8 *task)
{
    u8 *state = *(u8 **)(task + 0x30);
    u8 **requests = (u8 **)D_00470914;
    if (*(s16 *)(requests[1] + 4) == 3) {
        s32 context;
        *(s32 *)(state + 0) = *(s32 *)(requests[0] + 0x54);
        *(s32 *)(requests[0] + 0x54) = 0;
        release_file_request(requests[0], 0);
        *(s32 *)(state + 4) = *(s32 *)(requests[1] + 0x54);
        *(s32 *)(requests[1] + 0x54) = 0;
        release_file_request(requests[1], 0);
        relocate_resource_graph(*(s32 *)(state + 0));
        dispatch_registered_resource_format(*(s32 *)(state + 4));
        begin_fade_decrement_with_callbacks(-1, 0, 0);
        context = *(s32 *)(state + 4);
        D_00470704 = context;
        D_0047070C = 0x2000;
        D_00470708 = 0;
        set_resource_translation_context(context, 0x2000);
        D_00470238 = 0;
        *(s32 *)(state + 8) = acquire_render_record_node(**(s32 **)((u8 *)(uintptr_t)*(s32 *)(state + 0) + 0x1C), 0.0f);
        FUN_002c1860(state);
        *(f32 *)(state + 0xC4) = 30.0f;
        *(TaskCallback *)(task + 0x1C) =
            FUN_002c3b40 == 0 ? (TaskCallback)0 : FUN_002c3b40;
    }
}
