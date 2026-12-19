#include "async_read_manager.h"
#include "render_data_context.h"

#include "tcb_scheduler.h"

#include <string.h>

extern void *FUN_00215320(int16_t character_id, int16_t manager_type);
extern AsyncReadDispatchFunction
    g_async_read_dispatch_table_0046fdd8[];
extern AsyncReadDispatchFunction
    g_async_read_cleanup_dispatch_table_0046fde0[2];
extern AsyncReadDispatchFunction
    g_async_read_tcb_dispatch_table_0046fdf0[2];
extern const char g_async_read_draw_task_name_0046a418[];

/* Target 0x0021AA50. */
void dispatch_async_read_request_through_manager(AsyncReadRequest *request);


/* Target 0x0021A930. The manager's cleanup callback dispatches by mode. */
void dispatch_async_read_cleanup_callback_mode(void *manager)
{
    AsyncReadRequest *request = (AsyncReadRequest *)(void *)
        ((uint8_t *)manager + 0x20u);
    g_async_read_cleanup_dispatch_table_0046fde0[
        request->optional_mode_52](request);
}

/* Target 0x0021A950. The registered task reads its request from TCB +0x30. */
void dispatch_async_read_tcb_frame_callback(void *task)
{
    AsyncReadRequest *request = (AsyncReadRequest *)(uintptr_t)
        *(uint32_t *)(void *)((uint8_t *)task + 0x30u);
    g_async_read_tcb_dispatch_table_0046fdf0[
        request->optional_mode_52](request);
}

/* Target 0x0021A970. The render-context field names remain unresolved. */
void async_read_manager_update_callback(void *manager);

