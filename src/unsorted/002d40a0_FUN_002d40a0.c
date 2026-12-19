#include "render_node_graph.h"

typedef struct SceneNodeAssets {
    unsigned char unknown_00[0x1c];
    void **timelines;
} SceneNodeAssets;

typedef struct SceneNodeBindings {
    unsigned char unknown_00[8];
    SceneNodeAssets *assets;
    unsigned char unknown_0c[0x2d4];
    RenderRecordNode *nodes[16];
    unsigned char unknown_320[0xcc];
    int32_t *variant;
} SceneNodeBindings;

extern unsigned char *D_00470934;

#define ACQUIRE_BINDING(slot, track) \
    scene->nodes[(slot)] = acquire_render_record_node(scene->assets->timelines[(track)], 0.0f)

void FUN_002d40a0(void)
{
    SceneNodeBindings *scene = (SceneNodeBindings *)D_00470934;
    ACQUIRE_BINDING(0x0, 0x3a);
    ACQUIRE_BINDING(0xd, 0xcf);
    ACQUIRE_BINDING(0xe, 0x6e);
    ACQUIRE_BINDING(0xf, 0x6f);
    ACQUIRE_BINDING(0x1, 0x62);
    ACQUIRE_BINDING(0x2, 0x63);
    ACQUIRE_BINDING(0x3, 0x64);
    ACQUIRE_BINDING(0x4, 0x65);
    ACQUIRE_BINDING(0x5, 0x68);
    ACQUIRE_BINDING(0x6, 0x68);
    ACQUIRE_BINDING(0x7, 0x6d);
    ACQUIRE_BINDING(0x8, 0x6d);
    ACQUIRE_BINDING(0x9, 0x6c);
    ACQUIRE_BINDING(0xa, 0x6a - *scene->variant);
    ACQUIRE_BINDING(0xb, 0x66);
    ACQUIRE_BINDING(0xc, 0x68);
}