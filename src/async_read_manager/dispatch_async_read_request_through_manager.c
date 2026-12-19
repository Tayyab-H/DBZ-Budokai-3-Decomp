#include "m2c_prelude.h"
u8 *FUN_00215320();
M2C_UNK memcpy_00125740();
u8 *register_tcb();
extern M2C_UNK D_0046FDD8;
extern u8 D_0046A418[];
extern void async_read_manager_update_callback();
extern void dispatch_async_read_cleanup_callback_mode();
extern void dispatch_async_read_tcb_frame_callback();
void dispatch_async_read_request_through_manager(u8 *arg0)
{
    u8 *temp_s0;
    u8 *temp_v0;
    M2C_UNK *update;
    M2C_UNK *cleanup;
    temp_v0 = FUN_00215320(*(s16 *)(*(u8 **)(arg0 + 0x30) + 0x1350), 1);
    if (temp_v0 != 0) {
        update = &async_read_manager_update_callback;
        cleanup = &dispatch_async_read_cleanup_callback_mode;
        *(M2C_UNK **)(temp_v0 + 8) = update;

        *(M2C_UNK **)(temp_v0 + 0xC) = cleanup;
        *(s32 *)(temp_v0 + 0x18) = 0xBF800000;
        temp_s0 = temp_v0 + 0x20;
        memcpy_00125740(temp_s0, arg0, 0x60);
        {
            u8 *vu_ptr1;
            u8 *vu_ptr0;
            /* VU0 macro code */
asm {
lqc2 vf1, 0(arg0)
sqc2 vf1, 0(temp_s0)
}
            vu_ptr0 = arg0 + 0x10;
            vu_ptr1 = temp_s0 + 0x10;
            /* VU0 macro code */
asm {
lqc2 vf1, 0(vu_ptr0)
sqc2 vf1, 0(vu_ptr1)
}
        }
        *(u8 **)(temp_s0 + 0x44) = register_tcb(&dispatch_async_read_tcb_frame_callback, 0, 0x3700, 0x400, 0x20000, D_0046A418);
        *(u8 **)(*(u8 **)(temp_s0 + 0x44) + 0x30) = temp_s0;
        ((M2C_UNK (*)())(*(s32 *)((u8 *)&D_0046FDD8 + *(s16 *)(temp_s0 + 0x52) * 4)))(temp_s0);
    }
}
