#ifndef DBZ_CHARACTER_ANIMATION_ACTION_ABI_H
#define DBZ_CHARACTER_ANIMATION_ACTION_ABI_H

#include "common.h"

/* The retail animation action table has 52 actor-pointer callbacks. */
typedef void (*CharacterAnimationAction)(u8 *actor);

/* The EE caller supplies the completion mode; this implementation ignores it. */
void FUN_001dd680(void *actor, s32 completion_mode);

#endif
