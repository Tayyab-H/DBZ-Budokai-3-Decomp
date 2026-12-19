#include "m2c_prelude.h"

void *memset_001258f8(void *, s32, u32);
s32 strlen_00127ba0(const char *);
char *strncpy_00128040(char *, const char *, u32);
extern s32 D_0047062C;
typedef struct Record {
    char name[0x10];
    s32 field10;
    s32 field14;
    s32 field18;
    u32 priority;
    s32 field20;
    struct Record *next;
    struct Record *prev;
    char rest[0x84];
} Record;
extern Record D_00511770[];
extern Record *D_0051C770[];
extern u8 D_0051CB94[];
extern Record D_0051CC20;

Record *register_priority_ordered_record(u32 arg0, const char *arg1, s32 arg2, s32 arg3, s32 arg4)
{
    s32 index;
    Record *record;
    Record *cursor;
    index = D_0047062C;
    while (D_0051C770[index] != 0) {
        index += 1;
        if (index >= 0x100) {
            index = 0;
        }
    }
    record = &D_00511770[index];
    D_0051C770[index] = record;
    memset_001258f8(record, 0, 0xB0);
    cursor = *(Record **)D_0051CB94;
    if (cursor != &D_0051CC20) {
loop:
        if (arg0 >= cursor->priority) {
            cursor = cursor->next;
            if (cursor != &D_0051CC20) {
                goto loop;
            }
        }
    }
    D_0047062C += 1;
    cursor->prev->next = record;
    record->prev = cursor->prev;
    record->next = cursor;
    cursor->prev = record;
    strncpy_00128040(record->name, arg1, strlen_00127ba0(arg1));
    record->field10 = arg2;
    record->field14 = arg3;
    record->field18 = arg4;
    record->priority = arg0;
    return record;
}
