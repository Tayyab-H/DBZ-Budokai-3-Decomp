#include "m2c_prelude.h"

typedef struct {
    u8 reserved[0x30];
    u8 *render_state;
} RenderCallbackContext;

extern void FUN_002f8a40(u8 *state);

void FUN_002f91b0(RenderCallbackContext *context)
{
    FUN_002f8a40(context->render_state);
}
