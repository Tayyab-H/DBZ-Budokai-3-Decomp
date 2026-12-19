#include "m2c_prelude.h"

typedef struct PoolHeader PoolHeader;

typedef struct PoolBoundary {
    u8 padding[8];
    PoolHeader *volatile previous;
    PoolHeader *volatile next;
    u32 flags;
} PoolBoundary;

struct PoolHeader {
    volatile s32 size;
    char tag[0x10];
    PoolBoundary *volatile left;
    PoolBoundary *volatile right;
    u32 magic;
};

extern volatile s32 D_004702C0;
extern volatile s32 D_004702C4;
extern volatile s32 D_004702C8;

void release_pool_block(u8 *payload)
{
    PoolHeader *block;
    PoolBoundary *boundary;
    s32 merged_size;
    PoolBoundary *right;
    if (payload != 0) {
        block = (PoolHeader *)(payload - 0x20);
        --D_004702C0;
        right = block->right;
        if (!(right->flags & 1)) {
            --D_004702C4;
        }
        if (D_004702C0 < 0) {
            D_004702C0 = 0;
            return;
        }
        block->size = -block->size;
        D_004702C8 -= block->size;
        if (block->left != 0 && block->left->previous->size > 0) {
            merged_size = block->size + 0x40;
            boundary = block->left;
            boundary->previous->size = boundary->previous->size + merged_size;
            block->left->previous->right = block->right;
            block->right->previous = block->left->previous;
            block = block->left->previous;
            D_004702C8 -= 0x40;
        }
        if (block->right->next != 0 && block->right->next->size > 0) {
            merged_size = block->right->next->size + 0x40;
            block->size += merged_size;
            block->right = block->right->next->right;
            block->right->previous = block;
            D_004702C8 -= 0x40;
        }
    }
}
