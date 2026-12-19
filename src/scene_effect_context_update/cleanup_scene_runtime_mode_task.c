#include "m2c_prelude.h"

M2C_UNK release_file_request();
M2C_UNK retire_tcb_record();
extern s32 D_00470930;

void cleanup_scene_runtime_mode_task(void) {
    u8 *var_s1;
    s32 temp_a0;
    s32 var_s0;

    var_s0 = 0;
    var_s1 = (u8 *) (D_00470930 + 0x30);
    do {
        temp_a0 = *(s32 *) var_s1;
        if (temp_a0 != 0) {
            release_file_request(temp_a0, 0);
        }
        var_s0 += 1;
        var_s1 += 4;
    } while (var_s0 < 3);
    retire_tcb_record(D_00470930);
    D_00470930 = 0;
}
