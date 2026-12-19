#include "m2c_prelude.h"

typedef struct { s32 x; s32 y; f32 z; } Constants;
s32 enqueue_render_graph_source_by_key();
M2C_UNK mark_render_active_entry();
M2C_UNK set_resource_translation_context();
extern Constants D_004529B8;
extern u8 *D_0046FDFC;
extern s32 D_00470238;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern u8 *D_0058D4D0[];

s32 FUN_00259d90(s32 arg0, s32 arg1)
{
    u8 *context = D_0046FDFC;
    Constants sp50 = D_004529B8;
    u8 *entry = D_0058D4D0[arg0];
    u8 *state;
    s32 temp_a0;
    if (entry == 0) return 0;
    state = entry + 0x30;
    if (*(s32 *)(state + 4) == arg1) return 1;
    mark_render_active_entry(*(s32 *)(state + 0x18), 1);
    temp_a0 = *(s32 *)(context + 0xE84);
    D_00470704 = temp_a0;
    D_0047070C = 0x04010000;
    D_00470708 = 0;
    set_resource_translation_context(temp_a0, 0x04010000);
    D_00470238 = 0;
    *(s32 *)(state + 0x18) = enqueue_render_graph_source_by_key(
        (*(s32 **)(*(u8 **)(context + 0xE88) + 0x14))[((s32 *)&sp50)[arg1] + (arg0 & 1)],
        0x1000, 0x02000008, 0x3A30);
    *(s32 *)(state + 4) = arg1;
    *(s32 *)(state + 8) = 0;
    return 1;
}
