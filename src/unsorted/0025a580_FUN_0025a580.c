#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;
typedef struct TaskRecord TaskRecord;
typedef struct RenderNode RenderNode;
typedef struct RenderSource RenderSource;
typedef struct {
    tcb_record *drawer;
    u8 reserved04[0xc];
    f32 duration;
    f32 hold_time;
    u8 reserved18[0x1c];
    s16 characters[2];
} ResultPairState;
typedef struct {
    ResultPairState *parent;
    RenderNode *primary;
    RenderNode *extra;
    RenderNode *labels[2];
    RenderNode *frames[2];
    RenderNode *intermediate[2];
    RenderNode *portraits[2];
    u8 reserved2c[8];
} ResultPairDraw;
typedef struct {
    u8 reserved00[0x14];
    RenderSource **sources;
} ResultPairBank;
typedef struct {
    u8 reserved00[0xe60];
    u8 *translation_base;
    u32 reserved_e64;
    ResultPairBank *bank;
} ResultPairAssets;

extern tcb_record *volatile D_0058D4F0[];
extern ResultPairAssets *D_0046FDFC;
extern u8 *D_00470704;
extern s32 D_00470708, D_0047070C, D_00470238;
extern const char D_0046AEC0[], D_0046AED0[];
extern void FUN_00257860(tcb_record *), FUN_00256f80(tcb_record *), FUN_00256eb0(tcb_record *);
extern tcb_record *register_tcb(void (*)(tcb_record *), void (*)(tcb_record *),
                                u32, u32, u32, const char *);
extern void retire_tcb_record(TaskRecord *);
extern void *memset_001258f8(void *, int, u32);
extern void set_resource_translation_context(u8 *, s32);
extern RenderNode *build_render_node_from_source(const void *, f32);
extern s32 find_character_animation_scale_key_index(s32);
extern s32 FUN_0021c460(s32);

s32 FUN_0025a580(s32 first_character, s32 second_character)
{
    ResultPairAssets *assets = D_0046FDFC;
    u32 slot = (u32)D_0058D4F0;
    ResultPairState *parent;
    ResultPairDraw *draw;
    tcb_record *task;
    u8 *header;
    u8 *character_cursor;
    u8 *node_cursor;
    s32 side;
    s32 variant;
    s32 source_index;
    s32 scale;
    s32 group_offset;
    s32 parity;

    if (*(tcb_record *volatile *)slot) {
        return 0;
    }
    *(tcb_record *volatile *)slot = register_tcb(FUN_00257860, FUN_00256f80, 0x5410, 0x1000, 0x02000000, D_0046AEC0);
    task = *(tcb_record *volatile *)slot;
    if (!task) {
        return 0;
    }
    parent = (ResultPairState *)((u8 *)task + 0x30);
    memset_001258f8(parent, 0, 0x38);
    parent->characters[0] = first_character;
    parent->characters[1] = second_character;
    parent->duration = 30.0f;
    parent->hold_time = 180.0f;
    *(tcb_record *volatile *)&parent->drawer = register_tcb(FUN_00256eb0, 0, 0x3a30, 0x1000, 0x02000008, D_0046AED0);
    task = *(tcb_record *volatile *)&parent->drawer;
    if (!task) {
        retire_tcb_record((TaskRecord *)*(tcb_record *volatile *)slot);
        *(tcb_record *volatile *)slot = 0;
        return 0;
    }
    draw = (ResultPairDraw *)((u8 *)task + 0x30);
    memset_001258f8(draw, 0, 0x34);
    draw->parent = parent;

    header = assets->translation_base;
    D_00470704 = header;
    D_0047070C = 0x04000000;
    D_00470708 = 0;
    set_resource_translation_context(header, 0x04000000);
    D_00470238 = 0;
    draw->primary = build_render_node_from_source(assets->bank->sources[0x67], 0.0f);
    character_cursor = (u8 *)parent;
    node_cursor = (u8 *)draw;
    side = 0;
    group_offset = 0;
    do {
        scale = find_character_animation_scale_key_index(*(s16 *)(character_cursor + 0x34));
        parity = scale & 1;

        *(RenderNode **)(node_cursor + 0x0c) = build_render_node_from_source(assets->bank->sources[0x12 + parity], 0.0f);
        *(RenderNode **)(node_cursor + 0x14) = build_render_node_from_source(assets->bank->sources[0x7c + parity * 3], 0.0f);
        variant = FUN_0021c460(*(s16 *)(character_cursor + 0x34));
        if (variant == -1) {
            variant = 2;
        }
        source_index = (variant + 0x1a) + 3 * scale;
        *(RenderNode **)(node_cursor + 0x24) = build_render_node_from_source(assets->bank->sources[source_index + group_offset], 0.0f);
        side++;
        character_cursor += 2;
        node_cursor += 4;
        group_offset += 6;
    } while (side < 2);
    return 1;
}
