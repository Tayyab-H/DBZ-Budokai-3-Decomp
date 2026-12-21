#include <stdint.h>

extern uint8_t D_00493074[];

void update_indexed_flag_mask(int32_t port, int32_t mask, int32_t mode)
{
    switch (mode) {
    case 0:
        *(uint32_t *)(D_00493074 + (uint32_t)port * 0xB8u) &= ~(uint32_t)mask;
        break;
    case 1:
        *(uint32_t *)(D_00493074 + (uint32_t)port * 0xB8u) |= (uint32_t)mask;
        break;
    }
}
