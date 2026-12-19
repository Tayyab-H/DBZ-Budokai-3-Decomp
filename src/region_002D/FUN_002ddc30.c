#include "m2c_prelude.h"

extern s8 D_004703F4;
extern void *D_00470934;
void FUN_002dd8a0(void);

void FUN_002ddc30(void)
{
    void *menu = D_00470934;
    f32 increment;
    s8 *new_var;
    f32 value;

    if (D_004703F4 != 3) {
        increment = 1.0f;
    } else {
        increment = 1.2f;
    }
    value = (*(f32 *)((u8 *)menu + 0x388) =
        *(f32 *)((u8 *)menu + 0x388) + increment);
    if (!(value <= 35.0f)) {
        *((f32 *) ((new_var = (s8 *) menu) + 0x388)) = 0.0f;
        FUN_002dd8a0();
    }
}
