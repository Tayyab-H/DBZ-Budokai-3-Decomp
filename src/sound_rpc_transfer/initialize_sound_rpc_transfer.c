#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of initialize_sound_rpc_transfer (.L001433C0). */

M2C_UNK FUN_00117c10();
M2C_UNK printf_00126b00();
s32 sceSifBindRpc();
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern M2C_UNK D_0045F580[];
extern M2C_UNK D_0045F5A0[];
extern s32 D_00470320;
extern s32 D_00470328;
extern M2C_UNK D_0047E1C0[];
extern M2C_UNK D_0047E3C0[];
extern s32 D_0047E3E4[];

void initialize_sound_rpc_transfer(void) {
    if (sceSifBindRpc(&(*D_0047E3C0), 0x11, 0) < 0) {
        printf_00126b00(&(*D_0045F580));
loop_2:
        goto loop_2;
    }
    if ((*D_0047E3E4) == 0) {
        printf_00126b00(&(*D_0045F580));
loop_6:
        goto loop_6;
    }
    if (sceSifCallRpc(&(*D_0047E3C0), 1, 0, 0, 0, 0, 0, 0, 0) < 0) {
        printf_00126b00(&(*D_0045F5A0));
loop_10:
        goto loop_10;
    }
    FUN_00117c10();
    D_00470328 = 0;
    D_00470320 = (s32) &(*D_0047E1C0) | 0x20000000;
}
