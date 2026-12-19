#include "m2c_prelude.h"
typedef struct { s32 count; s32 values[7]; } RenderList;
void FUN_0027da00(void *, f32, f32);
s32 FUN_002b4c80(s32);
void FUN_002b4cc0(s32, RenderList *);
void build_and_dispatch_render_records_from_source_graph(s32, s32, f32);
void load_default_render_state_record(s32);
void pop_render_state_record(void);
void push_render_state_record(s32);
void queue_zbuf_register_update(s32,s32);
void set_resource_translation_context(s32,s32);
extern s32 D_00470238;
extern f32 D_004703BC;
extern s32 D_00470704, D_00470708, D_0047070C;
extern u8 *D_004707F4;
extern u8 D_0058F680[];
extern void FUN_0026e950(void);

void FUN_0026e780(u8 *arg0)
{
    RenderList list;
    s32 *state;
    u8 **slot;
    s16 *dst;
    s32 *src;
    s32 i;
    void (*callback)(void);
    s32 context;
    context = *(s32 *)(D_004707F4 + 0x1C);
    D_00470704 = context;
    D_0047070C = 0x11401100;
    D_00470708 = 0;
    set_resource_translation_context(context, 0x11401100);
    D_00470238 = 0;
    queue_zbuf_register_update(0, 1);
    push_render_state_record(0);
    load_default_render_state_record(0);
    state = (s32 *)(D_004707F4 + 0x28);
    build_and_dispatch_render_records_from_source_graph(
        (*(s32 **)(*(u8 **)(D_004707F4 + 0x18) + 0x14))[state[0]],
        1, (f32)state[2] * D_004703BC);
    state[2]++;
    pop_render_state_record();
    queue_zbuf_register_update(0, 0);
    slot = (u8 **)(*(u8 **)(D_004707F4 + 0x14) + 0x30);
    if (FUN_002b4c80(0) == 4) {
        FUN_002b4cc0(0, &list);
        dst = (s16 *)(D_0058F680 + *(s32 *)(D_004707F4 + 0x20) * 0xD680 + *(s8 *)(*slot + 4) * 14 + 0x8A2);
        i = 0;
        if (i < list.count) {
            s16 *out;
            src = (s32 *)&list;
            out = dst;
            do {
                s32 value = src[1];
                i++;
                *out = value;
                src++;
                out++;
            } while (i < list.count);
        }
        if (i < 7) {
            s16 *out = dst + i;
            do {
                i++;
                *out = -1;
                out++;
            } while (i < 7);
        }
        (*slot)[0xB] = 3;
        FUN_0027da00(*(void **)(D_004707F4 + 0x14), 1.0f, 1.0f);
        callback = FUN_0026e950;
        if (FUN_0026e950 == 0) callback = 0;
        *(void (**)(void))(arg0 + 0x1C) = callback;
        return;
    }
}
