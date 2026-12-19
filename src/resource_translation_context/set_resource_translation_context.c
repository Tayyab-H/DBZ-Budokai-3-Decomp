#include "m2c_prelude.h"

extern u8 *D_00470390;
extern u8 *D_00470394;
extern s32 D_00470398;

void set_resource_translation_context(u8 *arg0, s32 arg1) {
    D_00470390 = arg0;
    D_00470398 = arg1;
    D_00470394 = arg0 + M2C_FIELD(arg0, s32 *, 0x14);
}
