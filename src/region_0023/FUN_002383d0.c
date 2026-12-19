#include "m2c_prelude.h"
typedef struct State {
    f32 time;
    f32 limit;
    s32 pad;
    s32 index;
    u8 *node;
} State;
s32 FUN_0022bf80(u8 *);
void advance_render_animation_node(u8 *, f32);
void load_default_render_state_record(s32);
void pop_render_state_record(void);
void push_render_state_record(s32);
void retire_tcb_record(s32);
void set_resource_translation_context(s32, s32);
extern s16 D_0046A982[];
extern void (*D_0046AAF0[])(State *);
extern u8 *D_0046FDFC;
extern s32 D_00470238;
extern u8 *D_00470570;
extern s32 D_00470704, D_00470708, D_0047070C;
extern f32 D_00470710;
extern s32 D_0047072C;
extern u8 D_0058BEB0[];
extern s32 D_0058BF10[], D_0058BF14[];
void FUN_002383d0(u8 *arg0) {
    State *s;
    u8 *base;
    void (*cb)(State *);
    s32 a, b;
    s32 index;
    s32 *slot;
    u8 *p;
    base = D_0046FDFC;
    s = (State *)(arg0 + 0x30);
    if (*(s32 *)(D_00470570 + 0x88EC) != 0) return;
    cb = D_0046AAF0[s->index];
    if (cb) { cb(s); return; }
    if (s->limit == -1.0f) return;
    s->time += D_00470710;
    if (s->node) {
        a = 0;
        b = 0;
        switch (D_0046A982[s->index * 6]) {
        case 0: a = *(s32 *)(base + 0xED0); b = 0x04030000; break;
        case 1: a = *(s32 *)(base + 0xE84); b = 0x04010000; break;
        }
        D_00470704 = a;
        D_0047070C = b;
        D_00470708 = 0;
        set_resource_translation_context(a,b);
        D_00470238 = 0;
        push_render_state_record(0);
        load_default_render_state_record(0);
        advance_render_animation_node(s->node, 1.0f);
        pop_render_state_record();
        if (s->index == 0x16 && *D_0058BF10) {
            p = *(u8 **)(s->node + 0x30);
            *(f32 *)(p + 0x24) += 28.0f;
        }
        if (s->index == 0x17 && *D_0058BF14) {
            p = *(u8 **)(s->node + 0x30);
            *(f32 *)(p + 0x24) += 28.0f;
        }
        if (FUN_0022bf80(s->node) == 0xFF && (index = s->index, D_0047072C)) {
            slot = (s32 *)(D_0058BEB0 + index * 4);
            if (*slot) { retire_tcb_record(*slot); *slot = 0; }
        }
    } else {
        if (!(s->time < s->limit) && (index = s->index, D_0047072C)) {
            slot = (s32 *)(D_0058BEB0 + index * 4);
            if (*slot) { retire_tcb_record(*slot); *slot = 0; }
        }
    }
}
