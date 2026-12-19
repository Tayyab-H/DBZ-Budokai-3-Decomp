#include "m2c_prelude.h"
#include "render_node_graph.h"
#include "ordered_resource_record.h"

extern u8 D_0058BF70[0x640];
void set_record_word_0x38_to_minus_one(OrderedResourceRecord *);

void FUN_002401a0(void)
{
    u8 *front;
    u8 *back;
    s32 side;
    s32 i, j;
    u8 *a;
    u8 *b;
    side = 0;
    a = D_0058BF70;
    b = a;

    do {
        front = a + 0x210;
        back = b + 0x3A0;

#define ENQUEUE(base, off) do { \
    void *node = *(void **)((base) + (off)); \
    if (node != 0) enqueue_render_graph_record(node, 1); \
    *(void **)((base) + (off)) = 0; \
} while (0)
#define COLLECT(base, off) do { \
    RenderRecordNode *node = *(RenderRecordNode **)((base) + (off)); \
    if (node != 0) collect_render_node_graph(node, 1); \
    *(RenderRecordNode **)((base) + (off)) = 0; \
} while (0)
#define RETIRE(base, off) do { \
    OrderedResourceRecord *node = *(OrderedResourceRecord **)((base) + (off)); \
    if (node != 0) set_record_word_0x38_to_minus_one(node); \
    *(OrderedResourceRecord **)((base) + (off)) = 0; \
} while (0)

        ENQUEUE(front, 0x00);
        ENQUEUE(front, 0x04);
        ENQUEUE(front, 0x08);
        ENQUEUE(front, 0x10);
        ENQUEUE(front, 0x4C);
        COLLECT(front, 0x0C);
        {
            u8 *cursor;
            i = 0;
            cursor = back;
            do {
                COLLECT(cursor, 0x30);
                ++i;
                cursor += 4;
            } while (i < 8);
        }
        {
            j = 0;
            do {
                ENQUEUE(back, 0x50);
                ++j;
                back += 4;
            } while (j < 6);
        }
        COLLECT(a, 0x260);
        COLLECT(a, 0x26C);
        COLLECT(a, 0x270);
        RETIRE(front, 0x54);
        RETIRE(front, 0x58);

        ++side;
        a += 0x64;
        b += 0x70;
    } while (side < 4);
}
