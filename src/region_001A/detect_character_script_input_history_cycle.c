#include "common.h"

typedef struct {
    u8 opaque00[0x434];
    s16 history[4];
    s8 cursor;
    s8 count;
} CharacterInputHistory;

s32 detect_character_script_input_history_cycle(void *input_context, s16 input_mask)
{
    CharacterInputHistory *context = input_context;
    s32 result = 0;
    s32 matched;
    s16 cursor;
    s16 expected;

    if (context->count < 4)
        return result;

    switch (input_mask) {
    case 0x100:
        cursor = context->cursor;
        matched = 0;
        expected = context->history[cursor];
        do {
            expected = (s16)((expected + 1) & 3);
            cursor = (s16)((cursor + 1) & 3);
            if (context->history[cursor] != expected)
                break;
            ++matched;
        } while (matched < 3);
        if (matched == 3)
            result = 0x200;
        break;

    case 0x200:
        cursor = context->cursor;
        matched = 0;
        expected = context->history[cursor];
        do {
            expected = (s16)((expected + 3) & 3);
            cursor = (s16)((cursor + 3) & 3);
            if (context->history[cursor] != expected)
                break;
            ++matched;
        } while (matched < 3);
        if (matched == 3)
            result = 0x100;
        break;
    }

    if (result != 0)
        context->count = 0;
    return result;
}
