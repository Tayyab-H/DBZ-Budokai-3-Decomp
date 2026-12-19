#include "m2c_prelude.h"

extern f32 normalize_vector3_in_place(f32 [4]);

void character_light_update_mode_1(u8 *arg0)
{
    u8 *out;
    float *in;
    u8 *other;
    float *dst;
    float temp[4] __attribute__((aligned(16)));
    u8 *src = M2C_FIELD(arg0, u8 **, 0x10);
    if (src != 0) {
        other = M2C_FIELD(arg0, u8 **, 0x14);
        if (other != 0) {
            dst = temp;
            /* VU0 macro code */
            asm volatile {
                lqc2 vf1, 0(other)
                lqc2 vf2, 0(src)
                vsub.xyz vf1, vf1, vf2
                sqc2 vf1, 0(dst)
            }
            normalize_vector3_in_place(temp);
            {
                out = M2C_FIELD(arg0, u8 **, 0);
                in = temp;
                out += 0x10;
                /* VU0 macro code */
                asm volatile {
                    lqc2 vf1, 0(in)
                    sqc2 vf1, 0(out)
                }
            }
        }
    }
}
