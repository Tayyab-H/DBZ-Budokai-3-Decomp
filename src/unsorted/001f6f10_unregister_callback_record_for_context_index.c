#include "m2c_prelude.h"

typedef struct ContextRecord { u8 data[0x20]; } ContextRecord;
typedef struct ContextDescriptor {
    u32 reserved_00[3];
    ContextRecord *records;
    u32 reserved_10[5];
} ContextDescriptor;
typedef struct Rec {
    char reserved_00[0x10];
    s32 word_10;
    char reserved_14[0x10];
    struct Rec *next;
    struct Rec *prev;
} Rec;

extern ContextDescriptor *D_0051CD14[];
extern ContextRecord *D_0051CD1C[];
extern s32 D_0051CD20[];
extern Rec D_0051CB70, D_0051CC20;
extern Rec *D_0051C770[];
extern s32 D_0047062C;

void unregister_callback_record_for_context_index(u32 active_context_selector,
                                                   u32 record_index)
{
    ContextDescriptor *descriptor = &D_0051CD14[0][D_0051CD20[0]];
    ContextRecord *context_record;
    Rec *record;

    switch (active_context_selector) {
        case 0:
            context_record = &D_0051CD1C[0][record_index];
            break;
        default:
            context_record = &descriptor->records[record_index];
            break;
    }

    for (record = &D_0051CB70; record != &D_0051CC20; record = record->next) {
        if (record->word_10 == (s32)(u32)context_record) {
            s32 i;
            Rec **slot = D_0051C770;
            for (i = 0; i < 0x100; ++i, ++slot) {
                if (*slot == record) {
                    record->prev->next = record->next;
                    record->next->prev = record->prev;
                    D_0051C770[i] = 0;
                    --D_0047062C;
                    return;
                }
            }
            return;
        }
    }
}
