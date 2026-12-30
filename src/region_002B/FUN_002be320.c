#include "m2c_prelude.h"

extern u8 *FUN_00240f40(s32, s32);
extern u8 *FUN_00243dc0(s32);
extern void FUN_00243600(s32);
extern void FUN_002be0b0(u8 *);
extern s32 create_ordered_resource_record_for_descriptor(u8 *, u32, s32);
extern s32 create_ordered_resource_record_with_children(s32, u32, s32);
extern s32 find_motion_factory_entry(s32, const char *);
extern u8 *D_0046FE44;
extern u8 *D_0046FE48;
extern u8 *D_0047011C;
extern s32 D_0058CA08[];
extern char D_0046EEA0[];

void FUN_002be320(u8 *scene)
{
    s32 alternate = 0; /* never set here; retail keeps it in $s6 and tests it below */
    u8 *records = D_0046FE44;
    u8 *state = D_0046FE48;
    u8 *first = FUN_00240f40(0, 0);
    u8 *second = FUN_00240f40(0, 1);
    u8 *third = FUN_00240f40(0, 2);
    u8 *fourth = FUN_00240f40(0, 3);
    u8 *bank;

    *(s32 *)(first + 0x24) = 0;
    *(s32 *)(second + 0x24) = 0;
    *(s32 *)(fourth + 0x24) = 0;
    *(s32 *)(third + 0x24) = 0;
    bank = FUN_00243dc0(0);
    *(s32 *)(state + 0x194) = ((s32 *)(bank + 0x14))[*(s32 *)(bank + 0xC)];
    bank = FUN_00243dc0(0);
    *(s32 *)(state + 0x198) = ((s32 *)(bank + 0xFC))[*(s32 *)(bank + 0xC)];
    *(s32 *)(state + 0x19C) = 0x3006000;
    FUN_00243600(0);
    {
        u8 *out = D_0047011C;
        /* VU0 macro code */
        asm volatile {
            sqc2 vf0, 0(out)
        }
    }
    FUN_002be0b0(scene);
    *(s32 *)(records + 0x40) = create_ordered_resource_record_for_descriptor(first, 0x400008, 0);
    *(s32 *)(records + 0x44) = create_ordered_resource_record_for_descriptor(second, 0x400008, 0);
    *(s32 *)(records + 0x48) = create_ordered_resource_record_for_descriptor(third, 0x400008, 0);
    if (*(s32 *)(scene + 0xC) == 14) {
        *(s32 *)(records + 0x78) = find_motion_factory_entry(*(s32 *)(*(u8 **)(*(u8 **)scene + 0x4C) + 4), D_0046EEA0);
        *(s32 *)(state + 0x1A0) = D_0058CA08[0];
        *(s32 *)(records + 0x70) = create_ordered_resource_record_with_children(D_0058CA08[alternate ? 13 : 12], 0x400040, 0);
    }
}
