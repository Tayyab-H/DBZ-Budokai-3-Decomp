#include "m2c_prelude.h"

typedef union { struct { s32 count; s32 values[7]; } view; s32 words[8]; } RenderList;
typedef struct RenderGraphSourceNode RenderGraphSourceNode;
void FUN_0027da00(void *, f32, f32);
void FUN_0027db20(void *);
u32 FUN_002b4ad0(s32);
void FUN_002b4d90(s32);
void FUN_002b4c40(s32);
void FUN_002b4af0(s32, s32, RenderList *);
void FUN_0026d520(s8);
s32 FUN_00143f20(s32, s32, f32);
s32 FUN_00143d60(s32, s32, s32, s32 *);
void build_and_dispatch_render_records_from_source_graph(const RenderGraphSourceNode *, s32, f32);
void load_default_render_state_record(const void *);
void pop_render_state_record(void);
void push_render_state_record(const void *);
void queue_zbuf_register_update(s32,s32);
void set_resource_translation_context(u8 *,s32);
extern s32 D_00470238;
extern f32 D_004703BC;
extern u8 *D_00470704; extern s32 D_00470708, D_0047070C;
extern u8 *D_004707F4;
extern u8 D_0058F680[];
extern u16 D_00492FCE[], D_00493086[];
extern f32 D_004E0614[];
extern void FUN_0026e780(u8 *);
extern void FUN_0026e640(u8 *);

void FUN_0026e950(u8 *arg0)
{
    RenderList list;
    s32 *state;
    u8 **slot;
    u8 *menu;
    u8 *saved;
    s16 *src;
    s32 *out;
    s32 i;
    u8 *context;
    void (*callback)(u8 *);

    context = *(u8 **)(D_004707F4 + 0x1C);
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
        (*(const RenderGraphSourceNode ***)(*(u8 **)(D_004707F4 + 0x18) + 0x14))[state[0]],
        1, (f32)state[2] * D_004703BC);
    state[2]++;
    pop_render_state_record();
    queue_zbuf_register_update(0, 0);
    menu = D_004707F4;
    slot = (u8 **)(*(u8 **)(menu + 0x14) + 0x30);

    if ((D_00492FCE[0] | D_00493086[0]) & 0x1000) {
        s32 index;
        s32 current;
        FUN_00143f20(0, 0, D_004E0614[0]);
        if (!(D_004E0614[0] <= 0.0f))
            FUN_00143d60(0, 0, 5, 0);
        menu = D_004707F4;
        index = *(s32 *)(menu + 0x20);
        saved = D_0058F680 + index * 0xD680;
        out = (s32 *)(menu + 0x24);
        current = *out;
        if (current != *(s16 *)(saved + 0x8A0)) {
            *(s16 *)(saved + 0x8A0) = (s16)current;
            FUN_0026d520(1);
        } else if (FUN_002b4ad0(0) != 0) {
            FUN_0026d520(1);
        }
        FUN_0027db20(*(void **)(D_004707F4 + 0x14));
        FUN_002b4d90(0);
        menu = D_004707F4;
        *(s32 *)(menu + 0x28) = 1;
        *(s32 *)(menu + 0x30) = 0;
        callback = FUN_0026e640 == 0 ? 0 : FUN_0026e640;
        *(void (**)(u8 *))(arg0 + 0x1C) = callback;
        return;
    }
    {
        i = 0;
        out = list.words;
        src = (s16 *)(D_0058F680 + *(s32 *)(menu + 0x20) * 0xD680
                      + *(s8 *)(*slot + 4) * 14 + 0x8A2);
        do {
            s32 value = *src;
            if (value == -1)
                break;
            out[1] = value;
            ++i;
            ++src;
            ++out;
        } while (i < 7);
        {
            list.view.count = i;
            if (i < 7) {
                out = list.words + i;
                do {
                    out[1] = -1;
                    ++i;
                    ++out;
                } while (i < 7);
            }
        }
        FUN_002b4af0(0, *(s8 *)(*slot + 4), &list);
        if (*(s8 *)(*slot) == 5) {
            FUN_00143f20(0, 0, D_004E0614[0]);
            if (!(D_004E0614[0] <= 0.0f))
                FUN_00143d60(0, 0, 3, 0);
            *(s32 *)(D_004707F4 + 0x24) = *(s8 *)(*slot + 4);
            FUN_002b4c40(0);
            FUN_0027da00(*(void **)(D_004707F4 + 0x14), 0.5f, 1.0f);
            callback = FUN_0026e780;
            if (FUN_0026e780 == 0) callback = 0;
            *(void (**)(u8 *))(arg0 + 0x1C) = callback;
            return;
        }
    }
}
