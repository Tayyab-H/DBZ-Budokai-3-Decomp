#include "m2c_prelude.h"

void render_record_negative_mode(void *);
void render_record_nonnegative_mode(void *);

void render_record_if_active(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 4) & 1) {
        if (M2C_FIELD(arg0, s16 *, 0x18) >= 0) {
            render_record_nonnegative_mode(arg0);
            return;
        }
        render_record_negative_mode(arg0);
    }
}
