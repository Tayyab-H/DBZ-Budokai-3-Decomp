#include "sif_rpc_handler_table.h"

extern uint32_t FUN_0010d0c0(void);
extern int disable_interrupts(void);
extern int enable_interrupts(void);

/* 0x00147600: initialize SIF DMA, then install the 16-entry user RPC table. */
void configure_sif_rpc_user_handler_table(void)
{
    (void)FUN_0010d0c0();
    (void)disable_interrupts();
    (void)set_sif_rpc_user_handler_table(
        sif_rpc_user_handler_storage_0047e890,
        16);
    (void)enable_interrupts();
}
