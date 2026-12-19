#include "character_operation_callback_dispatch.h"

#include <stdint.h>

#ifndef DBZ3_ADDR_CHARACTER_OPERATION_CALLBACK_TABLE
#define DBZ3_ADDR_CHARACTER_OPERATION_CALLBACK_TABLE 0x00468450u
#endif

typedef void (*CharacterOperationCallback)(void *callback_argument);

extern CharacterOperationCallback D_00468450[];

/* Target 0x001C8020. Dispatch directly through the indexed callback table;
 * the target performs no range check and forwards argument 2 unchanged. */
void dispatch_character_operation_callback(int32_t callback_index, void *callback_argument)
{
  CharacterOperationCallback callback = D_00468450[callback_index];
  callback(callback_argument);
}

