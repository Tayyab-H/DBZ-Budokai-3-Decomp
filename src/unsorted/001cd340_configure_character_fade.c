#include "m2c_prelude.h"

typedef struct tcb_record tcb_record;

typedef struct {
    f32 duration;
    f32 red;
    f32 green;
    f32 blue;
    s32 controller;
} FadeArguments;
typedef struct {
    u8 prefix[0x2c];
    const FadeArguments *arguments;
} ScriptVmContext;
typedef struct {
    u8 prefix[0x10];
    s32 priority;
    s32 match_mask;
    s32 match_value;
} CharacterSlot;
typedef struct {
    void *character_state;
    u32 first_color;
    u32 second_color;
    f32 duration;
    u32 record_key;
} FadeTask;
typedef union {
    u32 word;
    u8 channel[4];
} Color;

extern u8 *D_00470570;
extern const char D_004692D0[];
extern void FUN_001cac10(tcb_record *);
extern tcb_record *register_tcb(void (*frame)(tcb_record *), void (*retire)(tcb_record *), u32 priority, u32 mask, u32 value, const char *name);
extern void retire_tcb_records_by_masks(u32 mask, u32 value, s32 mode);

s32 configure_character_fade(CharacterSlot **slot, ScriptVmContext *vm)
{
    const FadeArguments *args = vm->arguments;
    f32 duration = args->duration;
    f32 red = args->red;
    f32 green = args->green;
    f32 blue = args->blue;
    s32 controller = args->controller;
    void *state = ((void **)(D_00470570 + 0x8934))[controller];
    s32 mode_bit = controller == 0 ? 0x40u : 0x80u;

    if (!(duration <= 0.0f)) {
        const CharacterSlot *entry = *slot;
        FadeTask *task = (FadeTask *)((u8 *)register_tcb(FUN_001cac10, 0, entry->priority,
                entry->match_mask, entry->match_value | mode_bit, D_004692D0) + 0x30);
        Color color;

        color.channel[0] = (u8)(u32)(255.0f * blue);
        color.channel[1] = (u8)(u32)(255.0f * green);
        color.channel[2] = (u8)(u32)(255.0f * red);
        color.channel[3] = 0;
        task->character_state = state;
        task->first_color = color.word;
        task->second_color = color.word;
        task->duration = duration;
        task->record_key = 0x1000u;
    } else {
        const CharacterSlot *entry = *slot;
        retire_tcb_records_by_masks(entry->match_mask, entry->match_value | mode_bit, 1);
    }
    return 1;
}
