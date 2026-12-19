#include "m2c_prelude.h"

void set_render_record_value(s32, s32, float);
extern s32 D_005C9F1C[];
extern s32 D_005C9F68[];

void FUN_002e9ba0(s32 arg0)
{
    *D_005C9F1C = arg0;
    if (arg0 == 0 && *D_005C9F68 != 0) {
        set_render_record_value(*D_005C9F68, 1, 0.0f);
    }
}
