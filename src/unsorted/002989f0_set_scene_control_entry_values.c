#include "m2c_prelude.h"
#include <stddef.h>

typedef struct {
    s32 key;
    u8 reserved04[0x30];
    s32 first, second;
    u8 reserved3C[4];
} SceneControlEntry;
typedef char SceneControlEntryLayout[(sizeof(SceneControlEntry) == 0x40 &&
    offsetof(SceneControlEntry, first) == 0x34 &&
    offsetof(SceneControlEntry, second) == 0x38) ? 1 : -1];
extern u8 *D_005AA604[];
static inline SceneControlEntry *find_scene_control_entry(s32 key)
{
    SceneControlEntry *entry = (SceneControlEntry *)(D_005AA604[0] + 0x80);
    s32 i;
    for (i = 0; i < 64; ++i, ++entry) {
        if (entry->key == key)
            return entry;
    }
    return 0;
}

void set_scene_control_entry_values(s32 key, s32 first, s32 second)
{
    SceneControlEntry *entry = find_scene_control_entry(key);
    if (entry != 0) {
        entry->first = first;
        entry->second = second;
    }
}
