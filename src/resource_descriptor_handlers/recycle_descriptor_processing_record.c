#include "m2c_prelude.h"

extern s32 D_00470664;
extern s32 D_0047066C;
extern s32 D_00526040[];
extern s32 D_00526440[];

void recycle_descriptor_processing_record(u8 *arg0) {
    M2C_UNK *var_a3;
    s32 temp_a2;
    u8 *temp_a2_2;

    temp_a2 = M2C_FIELD(arg0, s32 *, 0x20);
    if (temp_a2 != 0) {
        D_00526440[D_0047066C] = temp_a2;
        D_0047066C += 1;
        if (D_0047066C >= 0x800) {
            D_0047066C = 0;
        }
    }
    if ((M2C_FIELD(M2C_FIELD(arg0, u8 **, 0x14), s32 *, 4) & 0xFFFF0000) == 0x20000) {
        var_a3 = M2C_FIELD(arg0, M2C_UNK **, 0x3C);
        temp_a2_2 = arg0 + 0x44;
        if (var_a3 != temp_a2_2) {
            do {
                D_00526440[D_0047066C] = (int) (var_a3);
                D_0047066C += 1;
                if (D_0047066C >= 0x800) {
                    D_0047066C = 0;
                }
                var_a3 = (int *) (*var_a3);
            } while (var_a3 != temp_a2_2);
        }
    }
    D_00526040[D_00470664] = (int) (arg0);
    D_00470664 += 1;
    if (D_00470664 >= 0x100) {
        D_00470664 = 0;
    }
}
