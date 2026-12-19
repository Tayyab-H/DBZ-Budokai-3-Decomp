#include "m2c_prelude.h"

typedef struct TransformLink TransformLink;
struct TransformLink {
    TransformLink *next;
    u32 reserved;
    u8 *record;
};

void FUN_00209a90(u8 *resource, const void *offset)
{
    TransformLink *link;
    u8 *record;
    u32 excluded_flag;

    {
        u8 *position = resource + 0x10;
        /* Original VU0 translation of the root transform. */
        asm {
            lqc2 vf1, 0(position)
            lqc2 vf2, 0(offset)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(position)
        }
    }
    link = *(TransformLink **)(resource + 0x30);
    excluded_flag = 0x04000000;
    goto check_link;

next_link:
    record = link->record;
    if ((*(u32 *)(record + 8) & 0x2000) == 0)
        goto advance_link;
    if ((*(u32 *)(*(u8 **)(record + 0x14) + 8) & excluded_flag) != 0)
        goto advance_link;

    if (*(u8 *volatile *)(record + 0x20) != 0) {
        u8 *position = *(u8 *volatile *)(record + 0x20) + 0x10;
        /* Original VU0 translation of the attached transform. */
        asm {
            lqc2 vf1, 0(position)
            lqc2 vf2, 0(offset)
            vadd.xyz vf1, vf1, vf2
            sqc2 vf1, 0(position)
        }
    }
    if (*(s32 *)(record + 0x4C) != 0) {
        u8 *child = *(u8 **)(record + 0x3C);
        u8 *end = record + 0x44;
        goto check_child;

    next_child:
        {
            u8 *position = child + 0x10;
            /* Original VU0 translation of a child transform. */
            asm {
                lqc2 vf1, 0(position)
                lqc2 vf2, 0(offset)
                vadd.xyz vf1, vf1, vf2
                sqc2 vf1, 0(position)
            }
        }
        child = *(u8 **)child;
    check_child:
        if (child != end)
            goto next_child;
    }

advance_link:
    link = link->next;
check_link:
    if (link != 0)
        goto next_link;
}
