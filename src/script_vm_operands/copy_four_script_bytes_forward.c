#include "m2c_prelude.h"

void copy_four_script_bytes_forward(void *arg0, void *arg1) {
    M2C_FIELD(arg0, s8 *, 0) = (s8) M2C_FIELD(arg1, s8 *, 0);
    M2C_FIELD(arg0, s8 *, 1) = (s8) M2C_FIELD(arg1, s8 *, 1);
    M2C_FIELD(arg0, s8 *, 2) = (s8) M2C_FIELD(arg1, s8 *, 2);
    M2C_FIELD(arg0, s8 *, 3) = (s8) M2C_FIELD(arg1, s8 *, 3);
}
