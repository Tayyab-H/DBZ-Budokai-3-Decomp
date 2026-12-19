#include "m2c_prelude.h"

typedef struct { s8 slot; u8 mode; s16 resource, parameter, next; } SelectCommand;
typedef struct { SelectCommand entries[5]; } SelectCommands;
typedef struct { s32 primary, optional, count; } MenuEntry;
typedef struct { u128 base, secondary; } MenuPosition;
typedef struct Tcb Tcb;
typedef struct RenderNode RenderNode;
extern const SelectCommands D_00456020;
extern const MenuPosition D_00456050[];
extern u8 *D_00470910;
extern void collect_render_node_graph(RenderNode *, s32);
extern void retire_tcb_record(Tcb *);
extern void FUN_0028ee90(void *, void *, void *, void *, const SelectCommands *, s32, s32, s32);
extern void FUN_0028ebf0(u8 *, s32, const void *);
extern void FUN_0028eb90(void *, f32, f32);

#define NODE_AT(n) (*(u8 **)(D_00470910 + 0x38 + (n) * 4))

void FUN_002b98d0(s32 first)
{
    MenuEntry *entry;
    SelectCommands commands;
    s32 i;
    s32 offset;
    RenderNode *node;
    Tcb *task;
    s32 slot0, res0, slot1;
    const MenuPosition *pos;
    s32 res1, slot2, res2, slot3, res3;
    u8 *menu;

    commands = D_00456020;
    i = 0;
    offset = 0;
    do {
        node = *(RenderNode **)(D_00470910 + offset + 0x1F8);
        if (node != 0) {
            collect_render_node_graph(node, 1);
            *(RenderNode **)(D_00470910 + offset + 0x1F8) = 0;
        }
        task = *(Tcb **)(D_00470910 + offset + 0xE4);
        if (task != 0) {
            retire_tcb_record(task);
            *(Tcb **)(D_00470910 + offset + 0xE4) = 0;
        }
        ++i;
        offset += 4;
    } while (i < 24);

    menu = D_00470910;
    offset = first * 12;
    entry = (MenuEntry *)(menu + offset + 0x424);
    slot0 = 0x2B;
    i = 0;
    res0 = 0x24;
    slot1 = 0x2C;
    res1 = 0x25;
    slot2 = 0x2E;
    res2 = 0x27;
    slot3 = 0x2D;
    res3 = 0x26;
    pos = D_00456050;

    do {
        if (first >= *(s32 *)(D_00470910 + 0x41C))
            break;
        commands.entries[0].slot = slot0;
        commands.entries[0].resource = res0;
        commands.entries[1].slot = slot1;
        commands.entries[1].resource = res1;
        commands.entries[1].parameter = (s16)entry->primary;
        commands.entries[2].slot = slot2;
        commands.entries[2].resource = res2;
        if (entry->optional >= 0) {
            commands.entries[0].parameter = -0x7FFF;
            commands.entries[3].slot = slot3;
            commands.entries[3].resource = res3;
        } else {
            commands.entries[0].parameter = -0x7FFE;
            commands.entries[3].slot = -1;
        }

        menu = D_00470910;
        FUN_0028ee90(menu + 0x38, menu + 0x14C, menu + 0x158, menu + 0x168, &commands,
                    *(s32 *)(menu + 0x274), *(s32 *)(menu + 0x278), 0x600000);
        FUN_0028ebf0(NODE_AT(commands.entries[0].slot), 1, &pos->base);
        FUN_0028ebf0(NODE_AT(commands.entries[1].slot), 0, &pos->secondary);
        FUN_0028ebf0(NODE_AT(commands.entries[2].slot), 1, &pos->base);
        FUN_0028eb90(NODE_AT(commands.entries[2].slot), (f32)entry->count, 0.0f);
        if (entry->optional >= 0) {
            FUN_0028ebf0(NODE_AT(commands.entries[3].slot), 1, &pos->base);
            FUN_0028eb90(NODE_AT(commands.entries[3].slot), (f32)entry->optional, 0.0f);
        }
        slot0 += 4;
        res0 += 4;
        slot1 += 4;
        res1 += 4;
        slot2 += 4;
        res2 += 4;
        slot3 += 4;
        ++pos;
        res3 += 4;
        ++i;
        ++first;
        ++entry;
    } while (i < 6);
}
