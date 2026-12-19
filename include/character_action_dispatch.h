#ifndef DBZB3_CHARACTER_ACTION_DISPATCH_H
#define DBZB3_CHARACTER_ACTION_DISPATCH_H

#include <stdint.h>

/* Forward the second argument through the callback table at 0x0046A740. */
void dispatch_character_action_callback(int32_t selector,
                                        void *callback_argument);

#endif
