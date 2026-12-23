#include "m2c_prelude.h"


extern u32 D_004703DC;
extern s8 D_004703F8;
extern s8 D_00470404;
extern f32 D_0047040C;
extern f32 D_00470410;
extern s32 D_00470414;
extern s32 D_00470418;
extern f32 D_0047042C;
extern f32 D_00470430;
extern f32 D_00470434;
extern f32 D_00470438;
extern f32 D_0047043C;
extern f32 D_00470440;
extern f32 D_00470444;
extern f32 D_00470448;
extern s32 D_00470498;
extern s32 D_0047049C;
extern f32 D_004704A0;
extern f32 D_004704A4;
extern s8 D_004704A8;
extern f32 D_0047CA68[];
extern f32 D_0047CA6C[];
extern f32 D_0047CA80[];
extern f32 D_0047CA84[];

/* The viewport transform's VU rows. Retail reserves a whole 4x4 matrix (64 bytes, 16-aligned:
   the frame is 0x40) and fills only its first two rows, which go to vf20/vf21. */
typedef union {
    u128 alignment;
    f32 m[4][4];
} DisplayVuMatrix;

u32 update_gs_display_mode(u32 arg0) {
    DisplayVuMatrix vectors;
    f32 var_f0_3;
    f32 var_f3;
    u32 temp_a1;
    u32 temp_v0;

    temp_v0 = D_004703DC;
    D_004703DC = arg0;
    if (D_004704A8 != 0) {
        if ((temp_v0 ^ arg0) & 6) {
            u32 base_x = 16U;
            u32 temp_a2 = D_004703F8 != 0 ? 8U : 16U;
            if (D_00470404 != 0) {
                D_004704A0 = ((f32)base_x * D_0047040C) / D_0047042C;
                D_004704A4 = ((f32)temp_a2 * D_00470410) / D_00470430;
            } else {
                D_004704A0 = (f32)base_x;
                D_004704A4 = (f32)temp_a2;
            }
            if (arg0 & 6) {
                D_004704A0 *= 0.75f;
                D_0047043C = (4.0f * D_0047042C) / 3.0f;
                D_00470440 = D_00470430;
                temp_a1 = arg0 & 6;
                switch (temp_a1) {                  /* irregular */
                case 2:
                    D_00470498 = (s32)(0x8000U - (u32)D_00470414 * 6U);
                    {
                        u32 center = 0x8000U;
                        u32 scaled = (u32)D_00470418 * 8U;
                        D_0047049C = (s32)(center - scaled);
                    }
                    D_00470444 = -0.5f * (D_0047043C - D_0047042C);
                    D_00470448 = -0.5f * (D_00470440 - D_00470430);
                    break;
                case 4:
                    {
                        u32 center = 0x8000U;
                        u32 scaled = (u32)D_00470414 * 8U;
                        D_00470498 = (s32)(center - scaled);
                    }
                    {
                        u32 center = 0x8000U;
                        u32 scaled = (u32)D_00470418 * 8U;
                        D_0047049C = (s32)(center - scaled);
                    }
                    D_00470444 = 0.0f;
                    D_00470448 = -0.5f * (D_00470440 - D_00470430);
                    break;
                case 6:
                    {
                        u32 center = 0x8000U;
                        u32 scaled = (u32)D_00470414 * 4U;
                        D_00470498 = (s32)(center - scaled);
                    }
                    {
                        u32 center = 0x8000U;
                        u32 scaled = (u32)D_00470418 * 8U;
                        D_0047049C = (s32)(center - scaled);
                    }
                    D_00470444 = -1.0f * (D_0047043C - D_0047042C);
                    D_00470448 = -0.5f * (D_00470440 - D_00470430);
                    break;
                }
            } else {
                {
                    u32 center = 0x8000U;
                    u32 scaled = (u32)D_00470414 * 8U;
                    D_00470498 = (s32)(center - scaled);
                }
                {
                    u32 center = 0x8000U;
                    u32 scaled = (u32)D_00470418 * 8U;
                    D_0047049C = (s32)(center - scaled);
                }
                D_0047043C = D_0047042C;
                D_00470440 = D_00470430;
                D_00470444 = 0.0f;
                D_00470448 = 0.0f;
            }
            vectors.m[0][0] = D_004704A0;
            vectors.m[0][1] = D_004704A4;
            vectors.m[0][2] = D_0047CA80[0];
            vectors.m[0][3] = D_0047CA68[0];
            vectors.m[1][0] = (f32)D_00470498;
            vectors.m[1][1] = (f32)D_0047049C;
            vectors.m[1][2] = D_0047CA84[0];
            vectors.m[1][3] = D_0047CA6C[0];
            {
                DisplayVuMatrix *input = &vectors;
                /* VU0 macro code */
                asm {
                    lqc2 vf20, 0(input)
                    lqc2 vf21, 0x10(input)
                }
            }
        }
        if ((temp_v0 ^ arg0) & 1) {
            if (arg0 & 1) {
                var_f3 = (3.0f * D_0047042C) / 4.0f;
                D_00470434 = (3.0f * D_0047040C) / (4.0f * D_0047042C);
            } else {
                var_f3 = (3.0f * D_0047042C) / 4.0f;
                D_00470434 = D_0047040C / D_0047042C;
            }
            if (D_004703F8 == 0) {
                var_f0_3 = (f32) (u32) D_00470418;
                D_00470438 = var_f0_3 / var_f3;
                return temp_v0;
            }
            {
                f32 multiplier = 2.0f;
                f32 height = (f32)(u32)D_00470418;
                D_00470438 = (multiplier * height) / var_f3;
            }
        }
    }
    return temp_v0;
}
