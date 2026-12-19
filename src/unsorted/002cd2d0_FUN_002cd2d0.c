#include "m2c_prelude.h"

typedef struct RenderRecordNode RenderRecordNode;
typedef void (*TaskCallback)(void *);

extern s32 FUN_0021c620(u32);
extern s32 FUN_0021c660(s32);
extern void FUN_002cc840(void *, void *, s32);
extern void FUN_002ccb70(void *, void *, s32, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern s32 find_character_animation_scale_key_index(s32);
extern void set_resource_translation_context(u8 *, s32);
extern void FUN_002cd1b0(void *);
extern s32 D_0046FDFC;
extern s32 D_00470238;
extern void *D_00470570;
extern s32 D_00470704;
extern s32 D_00470708;
extern s32 D_0047070C;
extern f32 D_00470710;
extern s32 D_00470920;

void FUN_002cd2d0(void *task_data)
{
    u8 *task = (u8 *)task_data;
    u8 *context = (u8 *)D_0046FDFC;
    s32 freeze;
    u8 *state;
    u8 *child;
    u8 *character;
    s32 scale;
    s32 root;
    s32 flags;
    TaskCallback callback;

    if (D_00470570 != 0) {
        freeze = *(s32 *)((u8 *)D_00470570 + 0x88EC);
    } else {
        freeze = 0;
    }
    if (freeze == 0) {
        state = task + 0x30;
        child = *(u8 **)(task + 0x30) + 0x30;
        character = (u8 *)FUN_0021c660(*(s32 *)(task + 0x3C));
        scale = find_character_animation_scale_key_index(*(s32 *)(state + 0xC));
        *(f32 *)(state + 8) += D_00470710;
        if (*(u32 *)FUN_0021c620(*(u32 *)(state + 0xC)) & 0x80) {
            if (D_00470920 == 0) {
                FUN_002ccb70(child, character, scale, 2);
                D_00470920 = 1;
            }
        } else {
            D_00470920 = 0;
        }

        FUN_002cc840(child, character, 2);
        root = *(s32 *)(context + 0xE84);
        D_00470704 = root;
        D_0047070C = 0x04010000;
        D_00470708 = 0;
        set_resource_translation_context((u8 *)root, 0x04010000);
        D_00470238 = 0;
        advance_render_animation_node(*(RenderRecordNode **)(child + 0x14), 1.0f);
        flags = *(s32 *)(character + 0xCC);
        if (flags & 0x20040000) {
            if (*(f32 *)(state + 8) < *(f32 *)(state + 4) || (flags & 0x20000000)) {
                return;
            }
            goto finish;
        }
        if (*(f32 *)(character + 0xE4) <= 0.0f) {
finish:
            *(f32 *)(state + 8) = 0.0f;
            FUN_002ccb70(child, character, scale, 1);
            callback = FUN_002cd1b0;
            *(TaskCallback *)(task + 0x1C) = (callback == 0) ? 0 : callback;
        }
    }
}
