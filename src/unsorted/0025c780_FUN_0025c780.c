#include "m2c_prelude.h"

typedef struct FileRequest {
    u8 prefix[6];
    s8 occupied;
    u8 tail[0x5d];
} FileRequest;

extern FileRequest *D_00470768;
extern volatile s32 D_00470764;
extern void release_file_request(void *, s32);

void FUN_0025c780(s32 release_option)
{
    FileRequest *request = D_00470768;
    s32 i;
    for (i = 0; i < D_00470764; ++i, ++request) {
        if (request->occupied != 0)
            release_file_request(request, release_option);
    }
}
