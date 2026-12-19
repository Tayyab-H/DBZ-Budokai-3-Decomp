typedef unsigned int u32;
typedef signed short s16;
typedef unsigned char u8;
typedef struct Slot Slot;
struct Slot {
    u8 pad0[0xc];
    u32 active;
    u8 pad10[0x10];
    u32 count;
    u8 pad24[0x28];
    void (* volatile final_hook)(Slot *, u32);
    u32 pad50;
    void (*completion)(void);
    u8 *indices;
};
typedef struct Thread {
    Slot * volatile slot;
    u8 pad4[6];
    s16 index;
} Thread;
typedef struct Record {
    u8 pad[0x30];
    Thread thread;
} Record;
void complete_script_vm_thread(Record *record)
{
    Thread *thread;
    Slot *slot;
    void (*completion)(void);
    void (*final_hook)(Slot *, u32);
    thread = &record->thread;
    slot = record->thread.slot;
    completion = record->thread.slot->completion;
    if (completion != 0)
        completion();
    slot->indices[--slot->count] = thread->index;
    if (slot->active != 4 && slot->count == 0) {
        if (slot->final_hook != 0) {
            final_hook = slot->final_hook;
            final_hook(slot, 0);
        }
        slot->active = 0;
    }
}
