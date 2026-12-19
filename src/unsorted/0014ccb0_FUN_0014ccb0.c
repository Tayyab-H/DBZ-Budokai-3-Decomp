#include "m2c_prelude.h"

typedef struct ScriptOperandRange {
    u8 prefix[0x40];
    u32 span;
} ScriptOperandRange;
typedef struct ScriptOperandSource {
    const ScriptOperandRange *range;
} ScriptOperandSource;
typedef struct ScriptOperandCursor {
    u8 prefix[0x2C];
    const u32 *volatile next_word;
    u8 between[0x0C];
    u32 base_address;
} ScriptOperandCursor;

s32 FUN_0014ccb0(const ScriptOperandSource *source, ScriptOperandCursor *cursor, u32 *result)
{
    u32 next_address = (u32)cursor->next_word;
    const ScriptOperandRange *range = source->range;
    u32 base_address = cursor->base_address;
    s32 status;
    if (next_address >= base_address + range->span) {
        status = 2;
    } else {
        *result = *cursor->next_word;
        cursor->next_word += 1;
        status = 1;
    }
    return status;
}
