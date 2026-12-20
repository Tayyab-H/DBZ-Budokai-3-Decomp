#include "m2c_prelude.h"

typedef void (*MenuCallback)();

typedef struct {
    u8 pad[0x1C];
    MenuCallback callback;
} MenuTransitionObject;

typedef union {
    s64 packed;
    s8 state[8];
} MenuTransitionStates;

s32 FUN_00143f20(s32, s32, f32);
s32 FUN_00143d60(s32, s32, s32, s32);
void FUN_00288870(s32);
void FUN_0028a9e0(void);
void FUN_0028ddf0(void *);
void FUN_0028aaa0(MenuTransitionObject *);

extern MenuTransitionStates D_00470050;
extern s32 D_00470850, D_00470860, D_00470888;
extern MenuCallback D_00470894;
extern u16 D_00492FCE[], D_00493086[];
extern f32 D_004E0614[];

static inline void set_callback(MenuTransitionObject *object, MenuCallback callback)
{
    MenuCallback value = callback;
    object->callback = value == 0 ? 0 : value;
}

void FUN_0028aaa0(MenuTransitionObject *object)
{
    MenuTransitionStates order = D_00470050;
    s32 phase;
    s32 low;

    if (D_00470888 == 0x12 && D_00470860 == 0)
        set_callback(object, FUN_0028a9e0);

    if (((--D_00470850) == 0) ||
        (((*D_00492FCE) | (*D_00493086)) & 0x4000)) {
        D_00470850 = 0x78;
        FUN_00143f20(0, 0, *D_004E0614);
        if (!((*D_004E0614) <= 0.0f))
            FUN_00143d60(0, 0, 3, 0);

        switch (D_00470888) {
        case 0x12:
            phase = D_00470860;
            if (phase != 0) {
                low = (phase >> 1) & 1;
                if (low != 0 && ((phase >> 2) & 1)) {
                    FUN_00288870(0x27);
                    D_00470860 = 7;
                } else if ((phase >> 2) & 1) {
                    FUN_00288870(0x26);
                    D_00470860 = 3;
                } else if (low != 0) {
                    FUN_00288870(0x25);
                    D_00470860 = 1;
                }
            } else {
                set_callback(object, FUN_0028a9e0);
            }
            break;

        case 0x25:
        case 0x26:
        case 0x27:
        case 0x28:
        case 0x29:
        case 0x2A:
            phase = D_00470860;
            if (order.state[phase] >= 0) {
                D_00470860 = phase - 1;
                FUN_00288870(order.state[phase]);
                set_callback(object, FUN_0028ddf0);
                if (order.state[D_00470860] < 0)
                    D_00470894 = FUN_0028a9e0;
                else
                    D_00470894 = FUN_0028aaa0;
            } else {
                set_callback(object, FUN_0028a9e0);
            }
            break;

        default:
            set_callback(object, FUN_0028a9e0);
            break;
        }
    }
}
