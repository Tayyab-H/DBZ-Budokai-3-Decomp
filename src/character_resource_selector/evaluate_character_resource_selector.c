#include "m2c_prelude.h"

typedef struct {
    u8 before_flags[0xB];
    u8 flags;
    u8 before_category[9];
    u8 category;
    u8 before_selector_mode[8];
    s16 selector_mode;
    s16 selector_alias;
    u8 trailing[6];
} ResourceSelectorMetadata;

extern u8 *D_00470570;
extern const ResourceSelectorMetadata D_004E0660[];

s32 evaluate_character_resource_selector(u8 *character, s32 selector)
{
    s32 result = 0;
    const ResourceSelectorMetadata *metadata;
    const u8 *runtime;
    s32 i;
    const u8 *cursor;
    const u8 *list;
    s32 length;
    u8 category;
    s32 mode;

    if (selector <= 0) {
        return result;
    }

    metadata = D_004E0660 + selector;
    runtime = D_00470570;
    switch (*(const s16 *) (runtime + 0x7E2)) {
        case 0:
            if ((metadata->flags & 0x40) == 0) {
                return result;
            }
            break;
        case 2:
            if (*(const s8 *) (runtime + 0x8ABA) == 0 &&
                    (metadata->flags & 0x10) == 0) {
                return result;
            }
            break;
    }
    mode = metadata->selector_mode;
    if (mode == 5) {
        selector = metadata->selector_alias;
    }
    list = *(const u8 **) (character + 0x1CF4);
    length = *(const s16 *)(list + 0x34);
    cursor = list;
    for (i = 0; i < length; ++i) {
        if (*(const s16 *)(cursor + 0x36) == selector) {
            ++result;
        }
        cursor += sizeof(s16);
    }
    if (*(const s8 *) (character + 0x1FDB) > 0) {
        category = metadata->category;
        if (category == 0 || category == 6 || category == 11 || category == 7) {
            return (metadata->flags & 8) ? 3 : 1;
        }
    }
    if (mode == 1 && metadata->selector_alias == *(const s32 *) (character + 0xB9C)) {
        result = 1;
    }
    return result;
}
