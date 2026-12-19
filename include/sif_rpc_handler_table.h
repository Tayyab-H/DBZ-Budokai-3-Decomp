#ifndef SLUS_209_98_SIF_RPC_HANDLER_TABLE_H
#define SLUS_209_98_SIF_RPC_HANDLER_TABLE_H

#include <stdint.h>

/* The registry uses 12-byte records with these observed word offsets. */
typedef struct SifRpcHandlerRecord {
    uint32_t callback_address; /* +0x00 */
    uint32_t context_value;    /* +0x04 */
    uint32_t gp_value;         /* +0x08 */
} SifRpcHandlerRecord;

extern SifRpcHandlerRecord * volatile sif_rpc_user_handler_table; /* 0x004719AC */
extern volatile int32_t sif_rpc_user_handler_limit;              /* 0x004719B0 */

/* The table has sixteen 12-byte slots: command IDs 0 through 15. */
extern SifRpcHandlerRecord sif_rpc_user_handler_storage_0047e890[16];

SifRpcHandlerRecord *set_sif_rpc_user_handler_table(
    SifRpcHandlerRecord *table,
    int32_t entry_limit);
void configure_sif_rpc_user_handler_table(void);

#endif
