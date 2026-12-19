#include "m2c_prelude.h"

typedef struct FileRequest {
    u8 kind;
    s8 uses_allocated_buffer;
    u8 device;
    u8 pad03;
    u16 field04;
    char path[0x3a];
    s32 work_option;
    s32 file_id;
    u32 field48;
    u32 field4c;
    u32 field50;
    void *destination;
    struct FileRequest *volatile newer;
    struct FileRequest *volatile older;
    u32 field60;
} FileRequest;
extern FileRequest *D_00470774;
extern FileRequest *D_00470778;

void unlink_file_request(FileRequest *request)
{
    FileRequest *neighbor;
    if (request->newer != 0) {
        neighbor = request->older;
        request->newer->older = neighbor;
    } else {
        D_00470778 = request->older;
    }
    if (request->older != 0) {
        neighbor = request->newer;
        request->older->newer = neighbor;
    } else {
        D_00470774 = request->newer;
    }
    request->older = 0;
    request->newer = 0;
}
