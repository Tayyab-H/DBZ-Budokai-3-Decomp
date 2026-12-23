#include "m2c_prelude.h"
#include <stddef.h>

typedef struct {
    s32 key;
    u8 unknown04[0x1C];
    f32 size_x, size_y;
    u8 unknown28[8];
    s32 flags;
    u8 unknown34[0x2C];
    u32 state60, state64;
    u8 unknown68[0x48];
    u32 stateB0, stateB4;
    u8 unknownB8[0x28];
} ConversionCell;

typedef struct {
    void *resource;
    s32 auxiliary;
} ConversionColumn;

typedef struct {
    s32 row_count, column_count;
    u8 unknown08[0x3C];
    ConversionCell **rows;
    u8 unknown48[8];
    ConversionColumn *columns;
} ConversionState;

typedef char cell_size[(sizeof(ConversionCell)==0xE0) ? 1 : -1];
typedef char state_rows[(offsetof(ConversionState,rows)==0x44) ? 1 : -1];
typedef char state_columns[(offsetof(ConversionState,columns)==0x50 && sizeof(ConversionColumn)==8) ? 1 : -1];

extern u8 *allocate_pool_block(s32, u32, const char *, s32);
extern void *memset_001258f8(void *, s32, s32);
extern const char D_0046EA58[];
extern ConversionState *D_004708CC;

void FUN_002a02b0(void)
{
    ConversionState *state = D_004708CC;
    s32 rows = state->row_count;
    s32 columns = state->column_count;
    s32 i, j;
    if (rows != 0 && columns != 0) {
    state->rows = (ConversionCell **)allocate_pool_block(rows * sizeof(ConversionCell *), 0, D_0046EA58, 0x4DF);
    i = 0;
    if (0 < rows) {
        u32 row_offset = 0;
        s32 row_bytes = columns * (s32)sizeof(ConversionCell);
        do {
            *(ConversionCell **)((u8 *)state->rows + row_offset) = (ConversionCell *)allocate_pool_block(row_bytes, 0, D_0046EA58, 0x4E1);
            memset_001258f8(*(ConversionCell **)((u8 *)state->rows + row_offset), 0, row_bytes);
            for (j = 0; j < columns; ++j)
                (*(ConversionCell **)(row_offset + (u32)state->rows))[j].key = -1;
            ++i;
            row_offset += sizeof(ConversionCell *);
        } while (i < rows);
    }
    {
        const s32 column_bytes = (s32)((u32)columns * sizeof(ConversionColumn));
        state->columns = (ConversionColumn *)allocate_pool_block(column_bytes, 0, D_0046EA58, 0x4E8);
        memset_001258f8(state->columns, 0, column_bytes);
    }
    } else {
        state->rows = NULL;
        return;
    }

    {
    s32 row, column;
    for (row = 0; row < rows; ++row) {
        for (column = 0; column < columns; ++column) {
            ConversionCell *cell = &state->rows[row][column];
            cell->flags = 0x44;
            cell->state60 = 0x3F800000;
            cell->state64 = 0x3F800000;
            cell->stateB0 = 0x3F800000;
            cell->stateB4 = 0x3F800000;
            cell->size_x = 300.0f;
            cell->size_y = 300.0f;
        }
    }
    }
}
