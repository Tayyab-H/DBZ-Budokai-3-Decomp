#include "m2c_prelude.h"
#include "character_component_state.h"
#include "resource_translation_context.h"
#include "scene_effect_template_init.h"

typedef struct MotionEffectState {
    u8 unknown_00[8];
    const void *motion;
    u8 unknown_0c[0x10];
    u32 template_block;
} MotionEffectState;

extern s32 D_00470238;
extern void *D_0051CD00[];
extern void FUN_001f3df0(u8 *);
extern void FUN_001f3d80(void *);

void FUN_00247f70(void *record)
{
    MotionEffectState *effect = (MotionEffectState *)((u8 *)record + 0x30);
    const void *header = *(const void **)((u8 *)D_0051CD00[0] + 0x1c);
    if (header != 0) {
        D_00470238 = 0;
        set_resource_translation_context(header, 0x02001000);
    }
    store_effect_template_block_index(effect->template_block);
    copy_masked_effect_rows_from_block(0);
    store_effect_template_block_index(0);
    FUN_001f3df0((u8 *)record);
    process_resource_transform_object(effect->motion);
    FUN_001f3d80(record);
}