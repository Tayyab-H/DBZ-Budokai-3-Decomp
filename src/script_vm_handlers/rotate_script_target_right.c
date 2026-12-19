#include "m2c_prelude.h"

s32 read_script_operand_word(s32, s32);
u8 *resolve_script_operand_token(s32, s32);
void copy_four_script_bytes_forward(void *, volatile s32 *);

s32 rotate_script_target_right(s32 arg0, s32 arg1, s32 arg2)
{
    volatile s32 sp4C;
    s32 var_s0;
    u8 *temp_v0;
    var_s0 = read_script_operand_word(arg1, arg2);
    temp_v0 = resolve_script_operand_token(arg1, arg2);
    sp4C = (temp_v0[3] << 24) | ((temp_v0[2] << 16) | (temp_v0[0] | (temp_v0[1] << 8)));
    if (var_s0 > 0) {
        while (var_s0 > 0) {
            if (sp4C & 1) {
                sp4C >>= 1;
                sp4C |= 0x80000000;
            } else {
                sp4C >>= 1;
                sp4C &= 0x7FFFFFFF;
            }
            var_s0--;
        }
    } else {
        while (var_s0 < 0) {
            if (sp4C & 0x80000000) {
                sp4C <<= 1;
                sp4C |= 1;
            } else {
                sp4C <<= 1;
            }
            var_s0++;
        }
    }
    copy_four_script_bytes_forward(temp_v0, &sp4C);
    return 1;
}
