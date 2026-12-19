#ifndef DBZ3_MTA_RESOURCE_BLOCK_H
#define DBZ3_MTA_RESOURCE_BLOCK_H

/* Target 0x002D04B0; relocates observed MTA block pointers in place. */
void relocate_mta_resource_block(void *resource_block);

#endif
