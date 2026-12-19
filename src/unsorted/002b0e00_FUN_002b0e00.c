#include "m2c_prelude.h"

typedef struct {
    u8 pad00[8];
    u8 flags;
    u8 pad09[0x1F];
} OptionEntry;

typedef struct {
    s32 slot[8]; /* count, then seven option IDs */
} OptionList;

typedef struct {
    union {
        struct { u8 pad00[0x20]; s32 position; u8 pad24[8]; s32 barred_ids[7]; u8 pad48[0x70]; } fields;
        s32 words[46];
    } header;
    OptionList options;
} OptionState;

typedef struct {
    u8 pad00[0x30];
    s32 status;
} OptionScene;

extern const OptionEntry D_004E0660[];
extern const u8 D_004E0668[];
extern OptionScene *D_00470900;
extern s32 FUN_002b0ca0(OptionState *, s32);

s32 FUN_002b0e00(OptionState *state)
{
    const s32 *selected;
    s32 initial_index;
    const s32 *ids;
    s32 weight;
    s32 i;
    s32 position;
    s32 initial_count;
    s32 id;
    s32 picked;

    initial_index = 0;
    initial_count = state->options.slot[0];
    selected = state->options.slot;
    if (initial_index < initial_count) {
        position = state->header.fields.position;
        do {
            ids = &state->options.slot[0];
            weight = 0;
            i = 0;
            for (; i < initial_count; ++i, ++ids) {
                if (i > initial_index)
                    break;
                id = ids[1];
                weight += D_004E0660[id].flags & 7;
            }
            if (position == weight) {
                picked = selected[initial_index + 1];
                goto candidate;
            }
        } while (++initial_index < initial_count);
    }
    picked = -1;
candidate:
    if (picked <= 0)
        return 0;
    {
        OptionList *items = &state->options;
        s32 i, clear;
        s32 outer;
        const s32 *ids;
        s32 weight;
        s32 j;
        s32 position;
        s32 lengths;
        s32 count;
        s32 id;
        const s32 *slots;
        i = 0;
        slots = state->header.words;
        for (; i < 7; ++i, ++slots) {
            s32 id = slots[11];
            if (id <= 0)
                break;
            if (id == picked) {
                clear = 0;
                goto checked;
            }
        }
        clear = 1;
checked:
        if (clear == 0) {
            D_00470900->status = 4;
            return 0;
        }
        count = items->slot[0];
        outer = 0;
        if (outer < count) {
            position = state->header.fields.position;
            lengths = (s32)*(const u32 *)&state->options.slot[0];
            do {
                ids = &state->options.slot[0];
                weight = 0;
                j = 0;
                for (; j < lengths; ++j, ++ids) {
                    if (j > outer)
                        break;
                    id = ids[1];
                    weight += D_004E0660[id].flags & 7;
                }
                if (position == weight) {
                    if (FUN_002b0ca0(state, outer) == 0)
                        goto no_item;
                    state->header.fields.position = 0;
                    {
                        s32 total_index = 0;
                        const s32 *cursor;
                        if (total_index <= outer) {
                            cursor = items->slot;
                            do {
                                s32 entry_id = cursor[1];
                                if (entry_id > 0)
                                    state->header.fields.position += D_004E0660[entry_id].flags & 7;
                                ++total_index;
                                ++cursor;
                            } while (total_index <= outer);
                        }
                    }
                    {
                        s32 next_index;
                        const s32 *cursor;
                        next_index = outer + 1;
                        ++state->header.fields.position;
                        if (next_index < 7) {
                            cursor = &items->slot[next_index];
next_entry:
                            if (cursor[1] > 0) {
                                u32 offset = (u32)next_index << 2;
                                const u8 *table = D_004E0668;
                                const s32 *selected = (const s32 *)(offset + (u32)items);
                                --state->header.fields.position;
                                state->header.fields.position += table[selected[1] * 0x28] & 7;
                                goto compact;
                            }
                            ++next_index;
                            ++cursor;
                            if (next_index < 7)
                                goto next_entry;
                        }
                    }
compact:
                    {
                        s32 write = 0;
                        s32 read = 0;
                        const s32 *src = &items->slot[0];
                        s32 *dst = &items->slot[0];
                        do {
                            if (src[1] > 0) {
                                dst[1] = src[1];
                                ++write;
                                ++dst;
                                if (write == items->slot[0]) {
                                    if (write < 7) {
                                        s32 *rest = &items->slot[write];
                                        do {
                                            ++write;
                                            rest[1] = -1;
                                            ++rest;
                                        } while (write < 7);
                                    }
                                    break;
                                }
                            }
                            ++src;
                        } while (++read < 7);
                    }
                    return 1;
                }
            } while (++outer < count);
        }
    }
no_item:
    return 0;
}
