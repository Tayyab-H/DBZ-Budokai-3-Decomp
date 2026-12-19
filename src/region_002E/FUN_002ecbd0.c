#include "m2c_prelude.h"

typedef struct Resource { u8 pad[0xA4]; void *context; } Resource;
typedef struct Entry { s32 unk; Resource *resource; u8 pad[0x1C]; } Entry;
typedef struct Descriptor { s32 unk; void *transform; } Descriptor;
typedef struct Object { u8 pad[0x10]; Descriptor *descriptor; } Object;

void FUN_0012f2c0(void);
void FUN_001f5a70(Descriptor *);
void exchange_render_packed_color_word(s32);
void process_transform_matrix_descriptor(void *);
void set_render_alpha_factor(f32);
void set_resource_translation_context(void *, s32);
void update_render_state_words(s32, s32, s32, s32, s32);
extern s32 D_00470238;
extern void *D_00470570;
extern Entry *D_0051CD14[];
extern s32 D_0051CD20[];

void FUN_002ecbd0(Object *arg0)
{
    void *resource;
    resource = (*D_0051CD14)[*D_0051CD20].resource->context;
    if (resource != 0) {
        D_00470238 = 1;
        set_resource_translation_context(resource, 0x02002000);
    }
    FUN_001f5a70(arg0->descriptor);
    if (!(*(f32 *)((u8 *)D_00470570 + 0x892C) <= 0.0f)) {
        exchange_render_packed_color_word(*(s32 *)((u8 *)D_00470570 + 0x8928));
        set_render_alpha_factor(*(f32 *)((u8 *)D_00470570 + 0x892C));
        update_render_state_words(0x8000, 0, 0, 0x8000, 0);
    }
    process_transform_matrix_descriptor(arg0->descriptor->transform);
    if (!(*(f32 *)((u8 *)D_00470570 + 0x892C) <= 0.0f)) {
        update_render_state_words(0, 0x8000, 0, 0, 0);
    }
    FUN_0012f2c0();
}
