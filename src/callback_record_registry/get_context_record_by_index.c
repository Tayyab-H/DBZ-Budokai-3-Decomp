typedef unsigned int u32;
typedef struct ContextRecord {
    unsigned char data[32];
} ContextRecord;
typedef struct ContextDescriptor {
    u32 unk0, unk4, unk8;
    ContextRecord *records;
    u32 unk10, unk14, unk18, unk1c, unk20;
} ContextDescriptor;
extern ContextDescriptor *D_0051CD14[];
extern ContextRecord *D_0051CD1C[];
extern int D_0051CD20[];

void *get_context_record_by_index(u32 active_context_selector, u32 record_index)
{
    ContextDescriptor *context = &D_0051CD14[0][D_0051CD20[0]];
    ContextRecord *result;
    switch (active_context_selector) {
    case 0: result = &D_0051CD1C[0][record_index]; break;
    default: result = &context->records[record_index]; break;
    }
    return result;
}
