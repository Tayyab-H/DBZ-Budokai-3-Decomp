#include "character_action_dispatch.h"

#include <stdint.h>

#define CHARACTER_ACTION_CALLBACK_TABLE 0x0046A740u

/* Target 0x00237000. The target indexes the table directly, performs no
 * bounds check, moves argument 2 into argument 1, and tail-dispatches. Entries
 * 8-13 include the six recovered character-light initialization callbacks. */
extern void (*D_0046A740[])(void *);

void dispatch_character_action_callback(int32_t selector, void *callback_argument)
{
  D_0046A740[selector](callback_argument);
}

