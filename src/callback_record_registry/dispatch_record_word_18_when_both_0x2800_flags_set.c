typedef struct DispatchRecord DispatchRecord;
struct DispatchRecord {
    unsigned char pad[0x18];
    void (*callback)(DispatchRecord *);
    unsigned int word1c;
    unsigned int flags;
    DispatchRecord *next;
};
extern DispatchRecord *D_0051CB94[];
extern DispatchRecord D_0051CC20;
extern void queue_zbuf_register_update(unsigned int, unsigned int);

void dispatch_record_word_18_when_both_0x2800_flags_set(void)
{
    DispatchRecord *record = D_0051CB94[0];
    queue_zbuf_register_update(2, 0);
    while (record != &D_0051CC20) {
        if (record->callback && (record->flags & 0x2800) == 0x2800) {
            record->callback(record);
        }
        record = record->next;
    }
}
