#include "m2c_prelude.h"

extern M2C_UNK D_004542A0[];

void set_shared_render_aux_vector(s32 arg0) {
    if (arg0 != 0) {
        {  /* VU0 macro code */
            u8 *vu_ptr0 = (u8 *)(&(*D_004542A0));
            asm {
            lqc2 vf1, 0(arg0)
                sqc2 vf1, 0(vu_ptr0)
            }
        }
        return;
    }
    {  /* VU0 macro code */
        u8 *vu_ptr0 = (u8 *)(&(*D_004542A0));
        asm {
            sqc2 vf0, 0(vu_ptr0)
        }
    }
}
