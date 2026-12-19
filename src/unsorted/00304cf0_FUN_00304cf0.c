#include "m2c_prelude.h"
typedef void (*TaskCallback)(u8 *);
extern u8 *volatile D_00470974;
extern void FUN_00304970(u8 *);
extern void call_sif_rpc_operation_0x14(s32);
extern void call_sif_rpc_operation_0x21(s32);
extern void cleanup_audio_routes(s32);
extern void dispatch_registered_resource_format(s32);
extern void set_global_flag_004705F8(void);
void FUN_00304cf0(u8 *task)
{
    s32 i = 0;
    u8 **slot = (u8 **)D_00470974;
    u8 *state;
    do {
        u8 *request = *slot;
        if (request != 0 && *(s16 *)(request + 4) != 3)
            return;
        ++i;
        ++slot;
    } while (i < 9);
    /* Scene setup queues the two required requests before this task starts. */
    state = D_00470974;
    *(s32 *)(state + 0x30) = *(s32 *)(*(u8 **)(state + 0) + 0x54);
    dispatch_registered_resource_format(*(s32 *)(D_00470974 + 0x30));
    state = D_00470974;
    *(s32 *)(state + 0x24) = *(s32 *)(*(u8 **)(state + 4) + 0x54);
    dispatch_registered_resource_format(*(s32 *)(D_00470974 + 0x24));
    set_global_flag_004705F8();
    call_sif_rpc_operation_0x21(-1);
    call_sif_rpc_operation_0x14(0);
    cleanup_audio_routes(-1);
    *(s32 *)(task + 0x30) = 0;
    *(TaskCallback *)(task + 0x1C) =
        FUN_00304970 == 0 ? (TaskCallback)0 : FUN_00304970;
}
