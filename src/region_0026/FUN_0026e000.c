#include "m2c_prelude.h"
typedef struct { s32 words[8]; } ActionSelection;
typedef struct { u8 reserved[11]; u8 categories; u8 tail[28]; } ActionInfo;
extern const ActionInfo D_004E0660[];

void FUN_0026e000(ActionSelection *selection, s32 flags)
{
    s32 retained[7] = {-1, -1, -1, -1, -1, -1, -1};
    s32 count = 0;
    s32 i, j;
    s32 *entry;
    s32 mask;
    i = 0;
    entry = selection->words;
    do {
        s32 item = entry[1];
        if (item > 0) {
            retained[count] = item;
            ++count;
        }
        ++i;
        ++entry;
    } while (i < 7);
    for (i = 0; i < count; ++i)
        selection->words[i + 1] = retained[i];
    for (i = count; i < 7; ++i)
        selection->words[i + 1] = -1;
    selection->words[0] = count;
    for (i = 0; i < count; ++i)
        selection->words[i + 1] &= 0xFFF;
    flags &= 0xF0;
    if (flags != 0xF0) {
        for (i = 0; i < count; ++i) {
            if ((flags & D_004E0660[selection->words[i + 1]].categories) == 0) {
                selection->words[i + 1] = -1;
                --selection->words[0];
            }
        }
        for (i = 6; i >= 0; --i) {
            if (selection->words[i + 1] == -1) {
                for (j = i; j < 5; ++j)
                    selection->words[j + 1] = selection->words[j + 2];
                selection->words[7] = -1;
            }
        }
    }
}
