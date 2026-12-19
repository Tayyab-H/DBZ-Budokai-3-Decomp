#include "m2c_prelude.h"

M2C_UNK FUN_001f5b70();
M2C_UNK background_noop_hook_1f6e50();
void *get_context_record_by_index();
s32 get_resource_header_entry();
M2C_UNK register_bg_callback_records_for_later_context_range();
M2C_UNK register_dynamic_callback_records_for_active_context();
M2C_UNK register_ground_callback_records_for_active_context();
void *register_priority_ordered_record();
M2C_UNK register_static_callback_records_for_active_context_range();
void unregister_callback_record_for_context_index(u32 active_context_selector, u32 record_index);
extern u8 D_0046F6C8[];
extern s32 D_0051CD0C[];
extern s32 D_0051CD20[];
extern void FUN_002ecbd0();
extern void FUN_002ecba0();

void FUN_002ecce0(void)
{
    s32 temp_s1;
    void *temp_s2;
    void *temp_s0;
    void *temp_a1;
    s32 resource;
    register_ground_callback_records_for_active_context();
    register_static_callback_records_for_active_context_range();
    register_bg_callback_records_for_later_context_range();
    register_dynamic_callback_records_for_active_context();
    background_noop_hook_1f6e50();
    temp_s1 = D_0051CD0C[0];
    switch (D_0051CD20[0]) { default: goto done; case 0: {
        unregister_callback_record_for_context_index(3, 2);
        temp_s2 = get_context_record_by_index(3, 2);
        temp_s0 = register_priority_ordered_record(0x83000000, &D_0046F6C8, temp_s2, &FUN_002ecbd0, &FUN_002ecba0);
        resource = get_resource_header_entry(D_0051CD0C[0], 0x27F);
        temp_a1 = *(void **)((u8 *)temp_s2 + 0x10);
        *(s32 *)temp_a1 = resource;
        *(s16 *)((u8 *)*(void **)((u8 *)temp_s2 + 0x10) + 0xE) = 1;
        FUN_001f5b70(temp_s2, temp_a1);
        *(s32 *)((u8 *)temp_s0 + 0x20) &= ~0x800;
        *(s32 *)((u8 *)temp_s0 + 0x20) |= 0x800;
        temp_s0 = get_context_record_by_index(3, 3);
        resource = get_resource_header_entry(temp_s1, 0x27E);
        temp_a1 = *(void **)((u8 *)temp_s0 + 0x10);
        *(s32 *)temp_a1 = resource;
        *(s16 *)((u8 *)*(void **)((u8 *)temp_s0 + 0x10) + 0xE) = 2;
        FUN_001f5b70(temp_s0, temp_a1);
    }
}
done:;
}
