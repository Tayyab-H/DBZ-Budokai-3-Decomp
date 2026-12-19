#include "m2c_prelude.h"

#include "tcb_scheduler.h"

void FUN_00300610(void *arg0) {
    f32 temp_f1;
    void *temp_a2;
    void *temp_v1;
    void *temp_v1_2;

    temp_a2 = (u8 *)arg0 + 0x30;
    temp_v1 = M2C_FIELD(arg0, void **, 0x48);
    M2C_FIELD(temp_v1, f32 *, 0x10) = (f32) (M2C_FIELD(temp_v1, f32 *, 0x10) + M2C_FIELD(arg0, f32 *, 0x40));
    temp_v1_2 = M2C_FIELD(arg0, void **, 0x48);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x3C);
    {
        f32 *value = (f32 *)((u8 *)temp_v1_2 + 0x10);
        if (*value < temp_f1) {
            s8 completed = 1;
            u8 *owner;
            *value = temp_f1;
            owner = *(u8 **)((u8 *)temp_a2 + 0x18);
            owner[4] = completed;
            retire_tcb_record(arg0);
        }
    }
}
