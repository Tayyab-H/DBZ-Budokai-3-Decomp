#include "shot_resource_dispatch.h"

/* Target 0x0021AB60; slot 7 in the dispatch table at 0x0046A3E0. */
void configure_shot_resource_creation_request(
    ShotResourceDispatchRecordPrefix *request)
{
    request->selector_16 = 10;
    request->selector_14 = 0;
    g_shot_resource_create_callback_0046a414(request);
}
