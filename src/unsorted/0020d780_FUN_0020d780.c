#include "m2c_prelude.h"

extern u8 *D_00470570;

void FUN_0020d780(void *output)
{
    u128 delta;
    const u8 *view = *(u8 **)(D_00470570 + 0x264);
    const u8 *second = view + 0x10;
    u128 *scratch = &delta;

    /* Original VU0 subtraction of the view record's two position vectors. */
    asm volatile {
        lqc2 vf1, 0(second)
        lqc2 vf2, 0(view)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(scratch)
    }
    {
        const u128 *source = &delta;
        /* Original VU0 output copy. */
        asm volatile {
            lqc2 vf1, 0(source)
            sqc2 vf1, 0(output)
        }
    }
}
