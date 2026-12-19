#include "m2c_prelude.h"
typedef struct Scene Scene;

/* 0x160 bytes; used by 3 functions; e.g. arg:001EA080:arg0, arg:001FA3C0:arg0, arg:0021D170:arg0 */
struct Scene {
    u8 pad_0[0x152];
    s16 unk_152; /* 0x152 */
    s16 unk_154; /* 0x154 */
    u8 pad_156[0x4];
    s16 unk_15A; /* 0x15a */
    s32 unk_15C; /* 0x15c */
};
typedef char dbz_size_check_Scene[1 - 2 * (sizeof(Scene) != 0x160)];


M2C_UNK memset_001258f8();
s32 queue_file_read_by_id();
extern M2C_UNK D_0044AE60[];
extern s32 D_0051CCE0[];
extern s32 D_0051CCF4[];
extern s32 D_0051CCF8[];

s32 queue_scene_resource_request_for_owner(Scene *arg0) {
    memset_001258f8(&(*D_0051CCE0), 0, 0xC0);
    (*D_0051CCF4) = queue_file_read_by_id(*(&(*D_0044AE60) + ((arg0->unk_154 * 3) * 8 - arg0->unk_154)), 0, 0);
    (*D_0051CCF8) = (*D_0051CCF4);
    (*D_0051CCE0) = (s32) arg0->unk_154;
    return (*D_0051CCF8);
}
