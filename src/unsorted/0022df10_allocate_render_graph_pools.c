#include "m2c_prelude.h"

void *allocate_pool_block(s32 size, u32 mode, const char *name, s32 line);
void initialize_render_graph_pool_contents(void);
extern const char D_0046A6D8[];
extern s8 D_004703F4;
extern void *D_004706A8, *D_004706AC, *D_004706C0, *D_004706C4, *D_004706C8;
extern void *D_004706DC, *D_004706E0, *D_004706F0, *D_004706F4;
extern s32 D_004706B8, D_004706D4, D_004706D8, D_004706EC, D_00470700;
extern u32 D_00470710;
extern s32 D_00470714, D_00470718, D_0047071C;

void allocate_render_graph_pools(s32 nodes, s32 entries, s32 roots, s32 records)
{
    s32 record_indices;
    D_004706B8 = nodes;
    D_004706A8 = allocate_pool_block(nodes * 0x60, 0, D_0046A6D8, 0x195);
    D_004706AC = allocate_pool_block(nodes * 4, 0, D_0046A6D8, 0x196);
    D_004706C0 = allocate_pool_block(entries * 8, 0, D_0046A6D8, 0x199);
    D_004706D4 = roots;
    D_004706D8 = roots;
    D_004706C4 = allocate_pool_block(roots * 0x50, 0, D_0046A6D8, 0x19E);
    D_004706C8 = allocate_pool_block(roots * 4, 0, D_0046A6D8, 0x19F);
    D_004706EC = records;
    D_004706DC = allocate_pool_block(records * 0x40, 0, D_0046A6D8, 0x1A3);
    record_indices = records * 4;
    D_004706E0 = allocate_pool_block(record_indices, 0, D_0046A6D8, 0x1A4);
    D_00470700 = records;
    D_004706F0 = allocate_pool_block(records * 0x20, 0, D_0046A6D8, 0x1A8);
    D_004706F4 = allocate_pool_block(record_indices, 0, D_0046A6D8, 0x1A9);
    initialize_render_graph_pool_contents();
    if (D_004703F4 == 3) {
        D_00470710 = 0x3F99999Au;
    } else {
        D_00470710 = 0x3F800000u;
    }
    D_00470714 = 0;
    D_00470718 = 0;
    D_0047071C = 0;
}
