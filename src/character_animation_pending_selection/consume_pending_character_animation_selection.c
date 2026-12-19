#include "m2c_prelude.h"
typedef struct ConsumePendingCharacter ConsumePendingCharacter;

/* 0x2014 bytes; used by 1 functions; e.g. arg:001D8320:arg0 */
struct ConsumePendingCharacter {
    u8 pad_0[0xb70];
    s32 unk_B70; /* 0xb70 */
    u8 pad_B74[0x13e];
    u16 unk_CB2; /* 0xcb2 */
    s16 unk_CB4; /* 0xcb4 */
    s16 unk_CB6; /* 0xcb6 */
    u8 pad_CB8[0xbac];
    s32 unk_1864; /* 0x1864 */
    u8 pad_1868[0x40];
    s32 unk_18A8; /* 0x18a8 */
    u8 pad_18AC[0x20c];
    s16 unk_1AB8; /* 0x1ab8 */
    u8 pad_1ABA[0x53f];
    s8 unk_1FF9; /* 0x1ff9 */
    u8 pad_1FFA[0x19];
    s8 unk_2013; /* 0x2013 */
};
typedef char dbz_size_check_ConsumePendingCharacter[1 - 2 * (sizeof(ConsumePendingCharacter) != 0x2014)];


M2C_UNK dispatch_character_state_action();
M2C_UNK set_character_animation_transform();
extern u8 *D_00470570;

void consume_pending_character_animation_selection(ConsumePendingCharacter *arg0) {
    if ((M2C_FIELD(D_00470570, s16 *, 0x8944) == 0) && (arg0->unk_1AB8 > 0)) {
        if (arg0->unk_2013 == 3) {
            arg0->unk_18A8 = 0;
        }
        if (arg0->unk_CB2 & 3) {
            arg0->unk_CB6 = 2;
            arg0->unk_CB4 = 1;
            arg0->unk_1864 = 1;
            set_character_animation_transform(arg0);
            arg0->unk_B70 = (s32) arg0->unk_1AB8;
            if (arg0->unk_1FF9 != 0) {
                arg0->unk_B70 += 0x100;
            }
            dispatch_character_state_action(arg0, 0xF);
            arg0->unk_1AB8 = -1;
        }
    }
}
