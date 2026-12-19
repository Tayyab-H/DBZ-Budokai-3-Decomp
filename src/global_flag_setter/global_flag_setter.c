#include <stdint.h>

/* Shared word at 0x004705F8; its subsystem meaning remains unresolved. */
extern volatile uint32_t global_flag_004705F8;

/* Address 0x001F07D0. */
void set_global_flag_004705F8(void)
{
    global_flag_004705F8 = 1;
}
