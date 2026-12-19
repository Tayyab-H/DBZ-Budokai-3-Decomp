#include "vu_matrix_state.h"
#include <stdint.h>
#include "motion_object.h"

void copy_character_motion_adjustment_node_vectors(void *render_record)
{
    uint8_t *node = *(uint8_t **)((uint8_t *)render_record + 0xAC0);
    goto test;
loop: {
        uint8_t *dst = node + 0x10;
        /* VU0 macro code */
        asm {
            lqc2 vf1, 0(node)
            sqc2 vf1, 0(dst)
        }
        node = *(uint8_t **)(node + 0x2C);
    }
test:
    if (node != 0) goto loop;
}

void update_character_motion_adjustment_nodes(void *render_record);
