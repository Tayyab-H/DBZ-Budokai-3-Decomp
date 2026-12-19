#include "character_cloth_render.h"
#include "character_cloth_component.h"
#include "render_state_helpers.h"
#include "vu_matrix_state.h"
#include <stdint.h>

extern unsigned char D_003F0800[];
extern void FUN_00137fc0(int32_t enabled);
extern void FUN_00134690(int32_t a0, uint32_t a1, int32_t a2,
                         uint32_t a3, uint64_t a4, int32_t a5);
extern void FUN_00137d20(int32_t continuation);
extern void FUN_00136310(const void *upper_vertex, const void *lower_vertex);
extern void FUN_00137ee0(void);

typedef struct ClothGridLayout {
    uint8_t pad00[0x54];
    const uint8_t *vertex_records;
    uint8_t pad58[0x14];
    int16_t vertex_columns;
    int16_t vertex_rows;
} ClothGridLayout;

void draw_character_cloth_grid(const CharacterClothRenderData *input)
{
    const ClothGridLayout *cloth = (const ClothGridLayout *)input;
    int32_t width, rows, column, row;
    if (cloth == 0) return;
    push_vu_register_state(D_003F0800);
    width = cloth->vertex_columns;
    rows = cloth->vertex_rows;
    FUN_00137fc0(1);
    for (row = 0; row < rows - 1; ++row) {
        if (row != 0) {
            FUN_00137d20(-1);
        } else {
            FUN_00134690(1, 0x00800200, 0, -1, 0, 0);
        }
        for (column = 0; column < width; ++column) {
            FUN_00136310(
                cloth->vertex_records + ((column + cloth->vertex_columns * row) << 7),
                cloth->vertex_records + ((column + cloth->vertex_columns * (row + 1)) << 7));
        }
    }
    FUN_00137ee0();
    FUN_00137fc0(0);
    pop_vu_register_states(1u);
}
