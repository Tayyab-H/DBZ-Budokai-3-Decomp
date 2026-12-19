#include "m2c_prelude.h"

typedef struct {
    s32 reserved;
    const s16 *list_c;
    const s16 *list_d;
    s8 count_c;
    s8 count_d;
} EntryLists;

typedef struct {
    const EntryLists *lists;
    u8 *scene;
} EntryGroup;

typedef struct {
    s32 context[2];
    const EntryGroup *group[2];
} EntryBank;

typedef struct {
    u8 *scene;
    s32 context;
    s16 index;
    s16 secondary;
} EntryResult;

s32 FUN_00253690(const EntryBank *bank, s32 key, EntryResult *out)
{
    const EntryGroup *group[2];
    const EntryLists *lists;
    s32 counts[2];

    if (key > 0) {
        group[0] = bank->group[0];
        lists = group[0]->lists;
        {
            s32 i = 0;
            counts[1] = lists->count_d;
            if (0 < counts[1]) {
                const s16 *ids = lists->list_d;
                do {
                    if (key == *ids) {
                        out->scene = group[0]->scene;
                        out->context = bank->context[0];
                        out->index = i * 2;
                        out->secondary = 0;
                        return 1;
                    }
                    i++;
                    ids++;
                } while (i < counts[1]);
            }
        }
        {
            s32 i = 0;
            counts[1] = lists->count_c;
            if (0 < counts[1]) {
                const s16 *ids = lists->list_c;
                do {
                    if (key == *ids) {
                        out->scene = group[0]->scene;
                        out->context = bank->context[0];
                        out->index = (lists->count_d + i) * 2;
                        out->secondary = 0;
                        return 1;
                    }
                    i++;
                    ids++;
                } while (i < counts[1]);
            }
        }
    }

    group[0] = bank->group[1];
    lists = group[0]->lists;
    {
        s32 i = 0;
        counts[1] = lists->count_c;
        if (0 < counts[1]) {
            const s16 *ids = lists->list_c;
            do {
                if (key == *ids) {
                    out->scene = group[0]->scene;
                    out->context = bank->context[1];
                    out->index = i + 2;
                    out->secondary = 1;
                    return 1;
                }
                i++;
                ids++;
            } while (i < counts[1]);
        }
    }

    out->scene = group[0]->scene;
    out->context = bank->context[1];
    out->index = 0;
    out->secondary = 1;
    return 0;
}
