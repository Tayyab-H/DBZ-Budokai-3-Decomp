#include "m2c_prelude.h"

typedef struct Record {
    u8 field00[0xC];
    volatile u32 field0c;
    u8 field10[0xC];
    volatile u32 field1c;
    u8 field20[0x28];
    struct Record *volatile previous;
    struct Record *next;
} Record;

extern void *memset_001258f8(void *, s32, u32);
extern volatile s32 D_004702A8;
extern Record *D_004702AC;
extern Record *volatile D_004702B0;
extern Record *D_0047D4E0[];

Record *allocate_transform_record(void)
{
    Record *record = D_0047D4E0[D_004702A8];
    ++D_004702A8;
    memset_001258f8(record, 0, 0x50);
    record->field0c = 0x3F800000u;
    record->field1c = 0x3F800000u;
    record->next = 0;
    record->previous = D_004702B0;
    if (D_004702B0 != 0) {
        D_004702B0->next = record;
    }
    D_004702B0 = record;
    if (record->previous == 0) {
        D_004702AC = record;
    }
    return record;
}
