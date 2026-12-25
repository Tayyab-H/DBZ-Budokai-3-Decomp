#include "m2c_prelude.h"
#define S8_AT(p, n) (*(s8 *)((p) + (n)))
#define S32_AT(p, n) (*(s32 *)((p) + (n)))
#define F32_AT(p, n) (*(f32 *)((p) + (n)))
extern u8 *D_00470570;
extern void FUN_001d5b30(u8 *);
extern s32 FUN_0021c660(s32);
extern void FUN_001e9b00(s32, s32, u32, void *, f32, f32);
extern void FUN_00246e20(void *);

void FUN_001e2290(u8 *actor)
{
    u8 *battle = D_00470570;
    u8 *partner;
    f32 step;
    if (S32_AT(actor, 0x1A4C) == 0)
        goto done;
    FUN_001d5b30(actor);
    if (S8_AT(battle, 0x8AAD) != 0 || S32_AT(battle, 0x88F8) != 4 || S8_AT(actor, 0x1FF8) != 2)
        goto done;
    if (F32_AT(actor, 0x1A50) <= 0.0f)
        goto done;
    step = F32_AT(battle, 0x88F0);
    F32_AT(actor, 0x1A54) = F32_AT(actor, 0x1A50);
    F32_AT(actor, 0x1A50) -= step;
    F32_AT(actor, 0x1A50) = (F32_AT(actor, 0x1A50) > 0.0f) ? F32_AT(actor, 0x1A50) : 0.0f;
    { u8 *timer_state = (u8 *)(u32)FUN_0021c660(S32_AT(actor, 0x1350));
      F32_AT(timer_state, 0xF4) = F32_AT(actor, 0x1A50); }
    if ((s32)F32_AT(actor, 0x1A54) / 60 > (s32)F32_AT(actor, 0x1A50) / 60)
        FUN_001e9b00(S32_AT(actor, 0x1350) + 2, 0x34, 0, 0, 0.0f, 1.0f);
    if (F32_AT(actor, 0x1A50) <= 0.0f) {
        {
            u8 *state = D_00470570;
            s32 i;
            u8 *entry;
            if (S32_AT(state, 0x88F8) == 4) {
                i = 0;
                if (i < S32_AT(state, 0x88D8)) {
                    entry = state; do {
                if (S8_AT(entry, 0x2828) != -1)
                    S8_AT(entry, 0x2828) = 2;
                entry += 0x2020;
                    } while (++i < S32_AT(state, 0x88D8));
                }
            }
        }
        S8_AT(actor, 0x183F) = -1;
        S32_AT(actor, 0x1840) = 0;
        partner = *(u8 **)(actor + 0x1354);
        {
            u8 *state = D_00470570;
            s32 i;
            u8 *entry;
            if (S32_AT(state, 0x88F8) == 4) {
                i = 0;
                if (i < S32_AT(state, 0x88D8)) {
                    entry = state; do {
                if (S8_AT(entry, 0x2828) != -1)
                    S8_AT(entry, 0x2828) = 2;
                entry += 0x2020;
                    } while (++i < S32_AT(state, 0x88D8));
                }
            }
        }
        S8_AT(partner, 0x183F) = -1;
        S32_AT(partner, 0x1840) = 0;
        FUN_00246e20(actor);
        S8_AT(actor, 0x1FF8) = 0;
        S32_AT(actor, 0xC9C) = 0;
        S8_AT(actor, 0x2004) = 0;
        S8_AT(actor, 0xCBD) = 1;
    }
done:
    return;
}
