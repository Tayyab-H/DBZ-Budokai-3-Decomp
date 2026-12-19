#include "character_component_update.h"

#include "character_cloth_component.h"
#include "render_scalar_state.h"

#include <stdint.h>

extern void FUN_001d3e10(void *component);
extern void FUN_001d3d10(void *component, int32_t mode);

#define SIGNED_LIST_COUNT(set, offset) \
    (*(const volatile int8_t *)((set) + (offset)))

/* Target 0x001D2710 is a called no-op hook in this build. */
void noop_character_cloth_update_hook(void *cloth_component)
{
    (void)cloth_component;
}

/* Target 0x001D4210. Applies the current positive frame step, visits both
 * component lists, then runs fifteen refinement passes before restoring it. */
void update_character_component_set(void *component_set);


/* Target 0x001D43F0. A pending byte requests the full update; otherwise the
 * function performs one mode-0 update on each base component and cloth entry. */
void advance_character_component_set(void *component_set);

