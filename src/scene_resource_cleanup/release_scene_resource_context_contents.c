#include "m2c_prelude.h"
extern void release_file_request(void *, s32);
extern void release_pool_block(void *);
typedef struct ResourceEntry {
    u32 flags;
    u8 *buffer;
    u8 **data;
    u8 **secondary;
    u8 *extra;
    u8 reserved[12];
} ResourceEntry;
typedef struct ResourceGroup {
    u32 pad[2];
    s32 count;
    ResourceEntry *entries;
    u8 reserved[20];
} ResourceGroup;
typedef struct ResourceHeader {u32 pad; s32 group_count;} ResourceHeader;
typedef struct SceneResources {
    u32 pad;
    void *request[4];
    u8 reserved[8];
    u8 *combined;
    ResourceHeader *header;
    u8 *block24,*block28,*block2C,*block30;
    ResourceGroup *groups;
    s32 entry_count;
    ResourceEntry *entries;
} SceneResources;
static inline void release_resource_entry(ResourceEntry *e)
{
    if (e->data) {
        release_pool_block(*e->data);
        if (e->data) release_pool_block(e->data);
    }
    if (e->secondary) {
        if (*e->secondary) release_pool_block(*e->secondary);
        if (e->secondary) release_pool_block(e->secondary);
    }
    if (e->extra) {
        if (e->extra) release_pool_block(e->extra);
    }
    if (e->buffer) release_pool_block(e->buffer);
}
void release_scene_resource_context_contents(SceneResources *ctx)
{
    s32 i;
    s32 j;
    if (ctx->groups) {
        for (i = 0; i < ctx->header->group_count; i++) {
            for (j = 0; j < ctx->groups[i].count; j++) {
                release_resource_entry(&ctx->groups[i].entries[j]);
            }
            if (ctx->groups[i].entries) release_pool_block(ctx->groups[i].entries);
        }
        if (ctx->groups) release_pool_block(ctx->groups);
        ctx->groups = 0;
    }
    if (ctx->entries) {
        for (i = 0; i < ctx->entry_count; i++) {
            release_resource_entry(&ctx->entries[i]);
        }
        if (ctx->entries) release_pool_block(ctx->entries);
        ctx->entries = 0;
    }
    if (ctx->request[0]) { release_file_request(ctx->request[0], 0); ctx->request[0] = 0; }
    if (ctx->request[1]) { release_file_request(ctx->request[1], 0); ctx->request[1] = 0; }
    if (ctx->request[2]) { release_file_request(ctx->request[2], 0); ctx->request[2] = 0; }
    if (ctx->request[3]) { release_file_request(ctx->request[3], 0); ctx->request[3] = 0; }
    if (ctx->combined) {
        if (ctx->combined) release_pool_block(ctx->combined);
    } else {
        if (ctx->header) release_pool_block(ctx->header);
        if (ctx->block24) release_pool_block(ctx->block24);
        if (ctx->block28) release_pool_block(ctx->block28);
        if (ctx->block2C) release_pool_block(ctx->block2C);
        if (ctx->block30) release_pool_block(ctx->block30);
    }
}
