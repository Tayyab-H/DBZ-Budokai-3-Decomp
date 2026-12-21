typedef signed char s8;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef union {
    u32 word[2];
    struct { u16 x : 12; u16 high : 4; } horizontal;
    struct { u32 low : 12; u32 y : 11; u32 high : 9; } vertical;
} DisplayPosition;
typedef struct {
    unsigned char before_first[0x18];
    DisplayPosition first;
    unsigned char between[0x20];
    DisplayPosition second;
} DisplayState;
extern DisplayState D_0047E540;
extern s8 D_004703F4, D_004703FC;
extern u32 D_00470420;
void adjust_gs_display_origin(s32 x, s32 y)
{
    DisplayState *state = &D_0047E540;
    DisplayPosition position;
    s32 offset;
    position.word[0] = state->first.word[0];
    position.word[1] = state->first.word[1];
    position.horizontal.x = (u32)x + 0x27C;
    switch (D_004703F4) {
    case 2: offset = 0x19; break;
    case 3: offset = 0x25; break;
    case 0x50: position.horizontal.x = 0x140; offset = 0x30; break;
    default: position.horizontal.x = 0x118; offset = 0x30; break;
    }
    if ((D_004703FC != 0 || D_00470420 >= 0x1C0u) &&
        (D_004703F4 == 2 || D_004703F4 == 3)) {
        position.vertical.y = ((u32)offset + (u32)y) << 1;
    } else {
        position.vertical.y = (u32)offset + (u32)y;
    }
    state->first.word[0] = position.word[0];
    state->first.word[1] = position.word[1];
    state->second.word[0] = position.word[0];
    state->second.word[1] = position.word[1];
}
