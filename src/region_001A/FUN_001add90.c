#include "m2c_prelude.h"
M2C_UNK FUN_00226030();
M2C_UNK configure_pending_character_audio_route_fade();
M2C_UNK select_character_audio_variant_and_request();
typedef struct { s32 values[6]; } AudioTable;
extern AudioTable D_00431300;
extern AudioTable D_00431320;
extern u8 *D_00470570;

void FUN_001add90(void)
{
    AudioTable sp40;
    AudioTable sp20;
    s32 var_a1;
    s16 temp_v1_2;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_v1;
    u8 *temp_a2;
    u8 *temp_s0;
    u8 *temp_v0;
    temp_s0 = D_00470570;
    *(s32 *)(temp_s0 + 0x88F8) = 5;
    *(s32 *)(temp_s0 + 0x890C) = 0;
    *(s32 *)(temp_s0 + 0x8910) = 0;
    sp40 = D_00431300;
    FUN_00226030(sp40.values[*(s32 *)(temp_s0 + 0x88FC)], 0);
    sp20 = D_00431320;
    temp_a0 = sp20.values[*(s32 *)(temp_s0 + 0x88FC)];
    if (temp_a0 >= 0) {
        temp_v1 = *(s32 *)(temp_s0 + 0x8900);
        var_a1 = 0;
        if (temp_v1 >= 0) {
            temp_v0 = temp_s0 + temp_v1 * 0x2020;
            temp_v1_2 = *(s16 *)(temp_v0 + 0x1BD4);
            temp_a2 = *(u8 **)(temp_v0 + 0x1B84);
            if ((temp_v1_2 > (0 - 1)) && ((((((*(s16 *)(temp_a2 + 0x13A4)) + 1) + 1) - 1) - 1) <= (((0 + 1) - 1) - 1))) {
                var_a1 = 1;
            }
            if ((temp_v1_2 <= (0 - 1)) && ((((*(s16 *)(temp_a2 + 0x13A4)) + 1) - 1) > (0 - 1))) {
                var_a1 = 2;
            }
        }
        select_character_audio_variant_and_request(temp_a0, var_a1);
        temp_a0_2 = *(s32 *)(temp_s0 + 0x88FC);
        if (temp_a0_2 == 5) {
            configure_pending_character_audio_route_fade(temp_a0_2);
        }
    }
}
