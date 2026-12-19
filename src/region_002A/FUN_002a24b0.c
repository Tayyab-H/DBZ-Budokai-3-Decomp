#include "m2c_prelude.h"
void FUN_002aa050(s32, s32, void *, s32);
void FUN_002aa1b0(s32, s32, void *, s32);
void FUN_002aa340(s32, s32, void *, s32);
void release_file_request(void *, s32);
void thunk_FUN_002a9930(s32, s32, void *, s32);
void thunk_FUN_002a9ea0(s32, s32, void *, s32);
extern u8 D_005AB8A0[];
extern u8 D_005AB8A4[];
extern u8 D_005AB8A8[];
extern u8 D_005AB8AC[];
extern u8 D_005AB8B0[];

typedef struct Request { s32 pad; s16 status; u8 gap[0x3A]; void *data; } Request;
s32 FUN_002a24b0(void *arg0) {
    Request *temp_s4 = *(void **)D_005AB8A0;
    Request *temp_s3 = *(void **)D_005AB8A4;
    Request *temp_s2 = *(void **)D_005AB8A8;
    Request *temp_s1 = *(void **)D_005AB8AC;
    Request *temp_s0 = *(void **)D_005AB8B0;
    void *temp_a2;
    if (temp_s4->status != 3) return 3;
    if (temp_s3->status != 3) return 3;
    if (temp_s2->status != 3) return 3;
    if (temp_s1->status != 3) return 3;
    if (temp_s0->status != 3) return 3;
    temp_a2 = temp_s4->data;
    thunk_FUN_002a9ea0(**(s32 **)arg0, 0, temp_a2, *(s32 *)((u8 *)temp_a2 + 0x50));
    temp_a2 = temp_s3->data;
    FUN_002aa340(**(s32 **)arg0, 0, temp_a2, *(s32 *)((u8 *)temp_a2 + 0x50));
    temp_a2 = temp_s2->data;
    FUN_002aa1b0(**(s32 **)arg0, 0, temp_a2, *(s32 *)((u8 *)temp_a2 + 0x50));
    temp_a2 = temp_s1->data;
    thunk_FUN_002a9930(**(s32 **)arg0, 0, temp_a2, *(s32 *)((u8 *)temp_a2 + 0x50));
    temp_a2 = temp_s0->data;
    FUN_002aa050(**(s32 **)arg0, 0, temp_a2, *(s32 *)((u8 *)temp_a2 + 0x50));
    temp_s4->data = 0;
    temp_s3->data = 0;
    temp_s2->data = 0;
    temp_s1->data = 0;
    temp_s0->data = 0;
    release_file_request(temp_s4, 0);
    release_file_request(temp_s3, 0);
    release_file_request(temp_s2, 0);
    release_file_request(temp_s1, 0);
    release_file_request(temp_s0, 0);
    *(s32 *)((u8 *)arg0 + 0x10) = 0;
    return 1;
}
