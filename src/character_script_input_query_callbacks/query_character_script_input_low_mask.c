#include "m2c_prelude.h"

typedef struct InputMaskArgs {
    s32 same;
    s32 field;
    s32 other;
    s32 mask;
} InputMaskArgs;
s32 select_character_script_input_mask(void *arg0, InputMaskArgs *args);
extern void *D_00470570;

s32 query_character_script_input_low_mask(void *arg0)
{
    InputMaskArgs args;
    if (*((s16 *)((s8 *)D_00470570 + 0x8944)) == 0 ||
        *((s16 *)((s8 *)arg0 + 0x1AD0)) == 0) {
        return 0;
    }
    if (*((s16 *)((s8 *)D_00470570 + 0x7E2)) == 3 &&
        *((s8 *)D_00470570 + 0x8977) != 3) {
        return 0;
    }
    args.field = *((s16 *)((s8 *)arg0 + 0x1AD2));
    args.other = *((s16 *)((s8 *)*(void **)((s8 *)arg0 + 0x1354) + 0x1ACE));
    args.same = *(s32 *)((s8 *)arg0 + 0x1350) == *(s16 *)((s8 *)D_00470570 + 0x894A);
    args.mask = 0xF;
    return select_character_script_input_mask(arg0, &args) & 0xF;
}
