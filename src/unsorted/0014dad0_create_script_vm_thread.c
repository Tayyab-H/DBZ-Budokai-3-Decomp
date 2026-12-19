#include "m2c_prelude.h"
#include "tcb_callback_slots.h"

typedef struct tcb_record tcb_record;
typedef struct {
    u8 scheduler_words[0x30];
    u32 slot_address;
    u32 context_address;
    s16 countdown;
    s16 context_index;
    u32 callback_3c;
    u32 callback_40;
    u32 callback_44;
} ScriptThreadHeader;

extern tcb_record *register_tcb(void (*)(tcb_record *), void (*)(tcb_record *), u32, u32, u32, const char *);
extern void run_script_vm_thread(tcb_record *);
extern void complete_script_vm_thread(tcb_record *);
extern void *memset_001258f8(void *, s32, u32);
extern const char D_0045F6F0[];

tcb_record *create_script_vm_thread(TcbCallbackSlot *slot, u8 *entry_pc, u32 priority_addend)
{
    tcb_record *record;
    ScriptThreadHeader *header;
    u32 count;
    s32 slot_index;
    volatile u32 *context;
    const volatile TcbCallbackSlot *live_slot = slot;

    {
        u32 priority = slot->slot_key + priority_addend;
        u32 mask = slot->retire_match_mask;
        u32 value = slot->retire_match_value;
        record = register_tcb(run_script_vm_thread, complete_script_vm_thread, priority, mask, value, D_0045F6F0);
    }
    header = (ScriptThreadHeader *)record;
    header->slot_address = (u32)slot;
    count = slot->active_thread_count;
    slot->active_thread_count = count + 1u;
    slot_index = *(const s8 *)(slot->payload_index_bytes + count);
    header->context_index = (s16)slot_index;
    context = (volatile u32 *)(slot->context_pool + ((u32)slot_index << 7));
    header->context_address = (u32)context;
    header->countdown = 0;
    header->callback_3c = 0;
    header->callback_40 = 0;
    header->callback_44 = 0;
    memset_001258f8((void *)context, 0, 0x80u);

    context[8] = live_slot->source_payload;
    context[12] = live_slot->buffer_24;
    context[13] = live_slot->buffer_28;
    context[14] = live_slot->buffer_2c + (u32)slot_index * live_slot->row_bytes_3c;
    context[15] = live_slot->buffer_30 + (u32)slot_index * live_slot->row_bytes_40;
    context[9] = (u32)entry_pc;
    context[10] = (u32)entry_pc;
    context[11] = context[15] + live_slot->row_bytes_40;
    {
        u32 length = live_slot->row_bytes_3c;
        void *work = (void *)context[14];
        memset_001258f8(work, 0, length);
    }

    return record;
}
