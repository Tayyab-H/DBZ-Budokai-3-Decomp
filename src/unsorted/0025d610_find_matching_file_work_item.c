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
    struct FileRequest *newer;
    struct FileRequest *older;
    u32 field60;
} FileRequest;
typedef struct FileWork {
    u8 flags[2];
    char path[0x3e];
    s32 entry_index;
    u8 pad44[0x18];
} FileWork;

extern FileWork *D_00470780;
extern s32 D_0047077C;
int strncmp_00127e88(const char *, const char *, int);

FileWork *find_matching_file_work_item(const FileRequest *request)
{
    s32 i, entry_index;
    FileWork *work;
    entry_index = (u16)request->file_id;
    i = 0;
    work = D_00470780;
    for (; i < D_0047077C; ++i, ++work) {
        if (work->entry_index == entry_index) {
            if (strncmp_00127e88(work->path, request->path, 0x39) == 0) {
                return work;
            }
        }
    }
    return 0;
}
