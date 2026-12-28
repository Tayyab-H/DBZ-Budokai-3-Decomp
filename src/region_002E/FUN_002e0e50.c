#include "m2c_prelude.h"
#include "render_node_graph.h"

typedef struct SceneTask SceneTask;

extern u8 *D_00470934;
extern void release_pool_block(u8 *);
extern void retire_tcb_record(SceneTask *);
extern void FUN_002c04b0(void *);
extern void FUN_002b5ef0(void);
extern void FUN_002e3ef0(void);

/* Each slot is cleared only after its graph has been collected. */
#define COLLECT(base, offset) do { \
    RenderRecordNode *node = *(RenderRecordNode **)((base) + (offset)); \
    if (node != 0) { \
        collect_render_node_graph(node, 1); \
        *(RenderRecordNode **)((base) + (offset)) = 0; \
    } \
} while (0)

void FUN_002e0e50(void)
{
    u8 *root = D_00470934;
    u8 *block;
    SceneTask *task;

    COLLECT(root, 0x10);
    COLLECT(root, 0x34);
    COLLECT(root, 0x264);
    COLLECT(root, 0x38);
    COLLECT(root, 0x3C);
    COLLECT(root, 0x40);
    COLLECT(root, 0x44);
    COLLECT(root, 0x48);
    COLLECT(root, 0x4C);
    COLLECT(root, 0x50);
    COLLECT(root, 0x54);
    COLLECT(root, 0x58);
    COLLECT(root, 0x5C);
    COLLECT(root, 0x60);
    COLLECT(root, 0x64);
    COLLECT(root, 0x68);
    COLLECT(root, 0x14);
    COLLECT(root, 0x268);
    {
        s32 count = 0;
        u8 *cursor = root;
        do {
            COLLECT(cursor, 0x18);
            ++count;
            cursor += 4;
        } while (count < 6);
    }
    COLLECT(root, 0x30);
    COLLECT(root, 0x6C);
    COLLECT(root, 0x70);
    COLLECT(root, 0x90);
    COLLECT(root, 0x94);
    COLLECT(root, 0x98);
    COLLECT(root, 0x74);
    COLLECT(root, 0x78);
    COLLECT(root, 0x7C);
    COLLECT(root, 0x80);
    COLLECT(root, 0x84);
    COLLECT(root, 0x88);
    COLLECT(root, 0x8C);
    COLLECT(root, 0x9C);
    COLLECT(root, 0xA8);
    COLLECT(root, 0xA0);
    COLLECT(root, 0xA4);
    COLLECT(root, 0xAC);
    COLLECT(root, 0xB0);
    COLLECT(root, 0xB4);
    COLLECT(root, 0xB8);
    COLLECT(root, 0xBC);
    COLLECT(root, 0xC0);
    {
        s32 count = 0;
        u8 *cursor = root;
        do {
            COLLECT(cursor, 0xC4);
            ++count;
            cursor += 4;
        } while (count < 4);
    }
    {
        u8 *cursor;
        s32 count;
        count = 0;
        cursor = root;
        do {
            COLLECT(cursor, 0xD4);
            ++count;
            cursor += 4;
        } while (count < 8);
    }
    {
        u8 *cursor;
        s32 count;
        count = 0;
        cursor = root;
        do {
            COLLECT(cursor, 0xF4);
            COLLECT(cursor, 0x108);
            ++count;
            cursor += 4;
        } while (count < 2);
    }
    {
        u8 *cursor;
        s32 count;
        count = 0;
        cursor = root;
        do {
            COLLECT(cursor, 0xFC);
            ++count;
            cursor += 4;
        } while (count < 3);
    }

    {
        s32 row;
        s32 column_offset;
        u8 *cursor;
        s32 column;
        column = 0;
        column_offset = 0;
        do {
            row = 0;
            cursor = root + column_offset;
            do {
                COLLECT(cursor, 0x110);
                ++row;
                cursor += 0x28;
            } while (row < 8);
            ++column;
            column_offset += 4;
        } while (column < 10);
    }

    {
        u8 *cursor;
        s32 count;
        count = 0;
        cursor = root;
        do {
            COLLECT(cursor, 0x250);
            ++count;
            cursor += 4;
        } while (count < 3);
    }
    {
        u8 *cursor;
        s32 count;
        count = 0;
        cursor = root;
        do {
            COLLECT(cursor, 0x26C);
            COLLECT(cursor, 0x25C);
            ++count;
            cursor += 4;
        } while (count < 2);
    }
    COLLECT(root, 0x274);
    COLLECT(root, 0x288);
    COLLECT(root, 0x28C);
    COLLECT(root, 0x290);
    COLLECT(root, 0x294);
    COLLECT(root, 0x298);
    COLLECT(root, 0x29C);
    COLLECT(root, 0x2A0);
    COLLECT(root, 0x2A4);
    COLLECT(root, 0x2A8);
    COLLECT(root, 0x2AC);
    COLLECT(root, 0x2B0);
    COLLECT(root, 0x2B4);
    COLLECT(root, 0x2B8);
    COLLECT(root, 0x2BC);
    COLLECT(root, 0x2C0);
    COLLECT(root, 0x2C4);
    COLLECT(root, 0x2C8);
    COLLECT(root, 0x2CC);
    {
        u8 *cursor;
        s32 count;
        count = 0;
        cursor = root;
        do {
            COLLECT(cursor, 0x2D0);
            ++count;
            cursor += 4;
        } while (count < 4);
    }
    COLLECT(root, 0x278);
    {
        u8 *cursor;
        s32 count;
        count = 0;
        cursor = root;
        do {
            COLLECT(cursor, 0x27C);
            ++count;
            cursor += 4;
        } while (count < 3);
    }
    COLLECT(root, 0x2E0);
    COLLECT(root, 0x314);
    COLLECT(root, 0x318);
    COLLECT(root, 0x31C);
    COLLECT(root, 0x2E4);
    COLLECT(root, 0x2E8);
    COLLECT(root, 0x2EC);
    COLLECT(root, 0x2F0);
    COLLECT(root, 0x2F4);
    COLLECT(root, 0x2F8);
    COLLECT(root, 0x2FC);
    COLLECT(root, 0x300);
    COLLECT(root, 0x304);
    COLLECT(root, 0x308);
    COLLECT(root, 0x30C);
    COLLECT(root, 0x310);

    block = *(u8 **)(root + 8);
    if (block != 0) {
        release_pool_block(block);
        *(u8 **)(root + 8) = 0;
    }
    block = *(u8 **)(root + 0xC);
    if (block != 0) {
        release_pool_block(block);
        *(u8 **)(root + 0xC) = 0;
    }
    task = *(SceneTask **)(root + 0x320);
    if (task != 0) {
        retire_tcb_record(task);
        *(SceneTask **)(root + 0x320) = 0;
    }
    FUN_002c04b0(*(void **)(root + 0x33C));
    FUN_002c04b0(*(void **)(root + 0x340));
    FUN_002b5ef0();
    FUN_002e3ef0();

    block = D_00470934;
    if (block != 0) {
        release_pool_block(block);
        D_00470934 = 0;
    }
}
