#include "m2c_prelude.h"

typedef struct SofdecSlot {
    u8 ** volatile object;
    u8 pad[0x104];
} SofdecSlot;
extern SofdecSlot D_0047E0A0[];

void stop_sofdec_playback_slot(s32 arg0)
{
    s32 i;
    SofdecSlot *slot;
    if (arg0 != -1) {
        slot = &D_0047E0A0[arg0];
        if (slot->object != 0) {
            (*(M2C_UNK (**)(u8 **))((s8 *)*slot->object + 0x1C))(slot->object);
        }
    } else {
        i = 0;
        slot = D_0047E0A0;
        while (i <= 0) {
            if (slot->object != 0) {
                (*(M2C_UNK (**)(u8 **))((s8 *)*slot->object + 0x1C))(slot->object);
            }
            i++;
            slot++;
        }
    }
}
