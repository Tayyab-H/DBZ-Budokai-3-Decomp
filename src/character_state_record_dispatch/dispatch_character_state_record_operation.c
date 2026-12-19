#include "m2c_prelude.h"
M2C_UNK update_character_state_record_for_selection();
extern u8 *D_00470570;
extern s8 D_004B4B59[];
void dispatch_character_state_record_operation(void) {
    u8 *p = D_00470570;
    u8 *s = p + 0x830;
    s32 index;
    switch (*(s16 *)(p + 0x7E2)) {
    case 0:
        if (*(s8 *)(s + 0x2015)) s = *(u8 **)(s + 0x1358);
        update_character_state_record_for_selection(s, p);
        (*(u8 **)(s + 0x1354))[0xCBD] = 1;
        (*(u8 **)(s + 0x1354))[0x1FF8] = 0;
        break;
    case 1:
        index = *(s32 *)(p + 0x8900);
        if (index < 0) {
            update_character_state_record_for_selection(*(u8 **)(p + 0x88DC), p);
            update_character_state_record_for_selection(*(u8 **)(D_00470570 + 0x88E0));
        } else {
            s += index * 0x2020;
            update_character_state_record_for_selection(s, p);
            (*(u8 **)(s + 0x1354))[0xCBD] = 1;
            (*(u8 **)(s + 0x1354))[0x1FF8] = 0;
        }
        break;
    case 2:
    case 5:
        index = *(s32 *)(p + 0x8900);
        if (index < 0) {
            update_character_state_record_for_selection(*(u8 **)(p + 0x88DC), p);
            update_character_state_record_for_selection(*(u8 **)(D_00470570 + 0x88E0));
        } else if (*(s32 *)(p + 0x8904) >= 0 ||
                   (*(s16 *)(p + 0x7E2) == 5 && *D_004B4B59 == 3)) {
            s += index * 0x2020;
            update_character_state_record_for_selection(s, p);
            (*(u8 **)(s + 0x1354))[0xCBD] = 1;
            (*(u8 **)(s + 0x1354))[0x1FF8] = 0;
        } else {
            s32 offset = index * 0x2020;
            offset += (s32)s;
            s = *(u8 **)(offset + 0x1354);
            update_character_state_record_for_selection(s, p);
            (*(u8 **)(s + 0x1354))[0xCBD] = 1;
            (*(u8 **)(s + 0x1354))[0x1FF8] = 0;
        }
        break;
    }
}
