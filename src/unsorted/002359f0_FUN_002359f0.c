#include "m2c_prelude.h"
#include "animation_hyper_mask_lookup.h"
#include "resource_action_selection.h"
extern u8 D_0058BBB0[];
s32 FUN_002359f0(u8 *actor)
{
    u32 slot = *(u32 *)(actor + 0x1350);
    const u8 *entry = D_0058BBB0 + slot * 0xc0u;
    if (*(const s8 *)(entry + 0x42) == -1)
        return try_enter_character_resource_action_mode_6(actor);
    if (lookup_animation_hyper_mode_mask() & 0x80u)
        return 0;
    if (*(const f32 *)(entry + 0x48) <= 0.0f)
        goto active;
    return 0;
active:
    return 1;
}
