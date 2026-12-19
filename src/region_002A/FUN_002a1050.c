#include "m2c_prelude.h"
typedef struct { u8 pad[0x14]; s32 table; s32 first; } Data;
typedef struct { Data *data; s32 other; } Entry;
typedef struct { u8 pad[0x44]; u8 **indices; u8 pad48[8]; Entry *entries; } Root;
extern Root *D_004708CC;
f32 FUN_002a1050(s32 arg0, s32 arg1, s32 arg2)
{
    Entry *entry;
    s32 *index;
    Data *data;
    s32 *table;
    u8 *value;
    index = (s32 *)(D_004708CC->indices[arg0] + arg1 * 0xE0);
    entry = &D_004708CC->entries[arg1];
    if (entry == 0 || (data = entry->data) == 0) return 0.0f;
    table = (s32 *)(data->table + (u32)data);
    value = (u8 *)data + table[*index - data->first];
    if (arg2 == 0) return (f32)*(s16 *)(value + 0x10);
    return (f32)*(s16 *)(value + 0x12);
}
