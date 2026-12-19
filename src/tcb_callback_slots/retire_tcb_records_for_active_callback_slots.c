#include "tcb_callback_slots.h"
#include "tcb_scheduler.h"

#define GLOBAL_AT(type, address) (*(type *)(uintptr_t)(address))
#define SLOT_COUNT GLOBAL_AT(int32_t, DBZ3_ADDR_TCB_CALLBACK_SLOT_COUNT)
#define SLOT_POOL_MODE GLOBAL_AT(int32_t, DBZ3_ADDR_TCB_CALLBACK_SLOT_POOL_MODE)
#define BUFFER_0 GLOBAL_AT(uint32_t, DBZ3_ADDR_TCB_CALLBACK_BUFFER_0)
#define BUFFER_1 GLOBAL_AT(uint32_t, DBZ3_ADDR_TCB_CALLBACK_BUFFER_1)
#define BUFFER_2 GLOBAL_AT(uint32_t, DBZ3_ADDR_TCB_CALLBACK_BUFFER_2)
#define BUFFER_3 GLOBAL_AT(uint32_t, DBZ3_ADDR_TCB_CALLBACK_BUFFER_3)
#define BUFFER_4 GLOBAL_AT(uint32_t, DBZ3_ADDR_TCB_CALLBACK_BUFFER_4)
#define SLOT_TABLE GLOBAL_AT(uint32_t, DBZ3_ADDR_TCB_CALLBACK_SLOT_TABLE)
#define SLOT_AT(index) \
    ((TcbCallbackSlot *)(uintptr_t)(SLOT_TABLE + \
        (uint32_t)(index) * (uint32_t)sizeof(TcbCallbackSlot)))
#define ROUND_UP_TO_FOUR(bytes) (((uint32_t)(bytes) + 3u) & ~3u)

extern void *allocate_aligned_heap_block(uint32_t alignment, uint32_t bytes);
extern void *allocate_pool_block(uint32_t bytes, int32_t flags,
                                 const char *source_file, uint32_t source_line);
extern void free_heap_chunk_locked(void *allocation);
extern void release_pool_block(void *allocation);
/* Target entry: 0x00149e50. */
void initialize_tcb_callback_slot_pool(int32_t slot_count,
                                       uint32_t payload_byte_count,
                                       uint32_t buffer_0_bytes,
                                       uint32_t buffer_1_row_bytes,
                                       uint32_t buffer_2_row_bytes,
                                       uint32_t buffer_3_row_bytes,
                                       int32_t use_pool_allocator);


/* Target entry: 0x0014a240. */
extern int32_t D_004704B8;
extern uint32_t D_004704D4;

void retire_tcb_records_for_active_callback_slots(void)
{
  int32_t i;
  TcbCallbackSlot *slot;
  if (D_004704B8 <= 0)
  {
    return;
  }
  for (i = 0, slot = (TcbCallbackSlot *) ((uintptr_t) D_004704D4); i < D_004704B8; ++i, ++slot)
  {
    if (slot->active != 0)
    {
      retire_tcb_records_by_masks(slot->retire_match_mask, slot->retire_match_value, 1);
    }
  }
}






/* Target entry: 0x0014a2c0. */
void destroy_tcb_callback_slot_pool(void);


/* Target entry: 0x0014a470. */
int32_t claim_tcb_callback_slot(int32_t slot_key,
                                uint32_t retire_match_mask,
                                uint32_t retire_match_value);


/* Target entry: 0x0014a570. */
void retire_tcb_records_for_callback_slot(int32_t slot_index);


/* Target entry: 0x0014a5d0. */
void set_tcb_callback_slot_source(int32_t slot_index, const void *source);


/* Target entry: 0x0014a610. */
void set_tcb_callback_slot_word_44(int32_t slot_index, uint32_t value);


/* Target entry: 0x0014a640. */
void set_tcb_callback_slot_word_48(int32_t slot_index, uint32_t value);


/* Target entry: 0x0014a670. */
void set_tcb_callback_slot_word_4c(int32_t slot_index, uint32_t value);


/* Target entry: 0x0014a6a0. */
void set_tcb_callback_slot_word_50(int32_t slot_index, uint32_t value);


/* Target entry: 0x0014a6d0. */
void set_tcb_callback_slot_word_54(int32_t slot_index, uint32_t value);


#undef SLOT_AT
#undef ROUND_UP_TO_FOUR
#undef SLOT_TABLE
#undef BUFFER_4
#undef BUFFER_3
#undef BUFFER_2
#undef BUFFER_1
#undef BUFFER_0
#undef SLOT_POOL_MODE
#undef SLOT_COUNT
#undef GLOBAL_AT
