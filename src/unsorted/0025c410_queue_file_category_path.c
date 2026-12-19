#include "m2c_prelude.h"

typedef struct FileRequest {
    u8 active, state;
    u8 reserved[2];
    u16 retry;
    char path[0x39];
    u8 padding;
    u32 work, category, unk48, offset, destination, size;
    struct FileRequest *next, *previous;
} FileRequest;

typedef struct FileCategory {
    u8 reserved[0x42];
    char path[0x39];
    u8 padding;
} FileCategory;

typedef struct { u8 bytes[0x64]; } FileRequestSlot;
FileRequestSlot *take_free_file_request(void);
void process_next_file_request(void);
char *strncpy_00128040(char *, const char *, u32);
extern s32 D_00470754;
extern FileRequest * volatile D_00470774, * volatile D_00470778;
extern FileCategory *D_00470794;

FileRequest *queue_file_category_path(s32 category, const char *path, u32 destination)
{
    FileRequest *request = (FileRequest *)take_free_file_request();
    if (request == 0)
        return (FileRequest *)-1;
    request->active = 1;
    request->state = 0;
    strncpy_00128040(request->path, path, 0x39);
    strncpy_00128040(D_00470794[category].path, path, 0x39);
    request->work = 0;
    request->category = category;
    request->destination = destination;
    request->offset = 0;
    request->size = 0;
    request->retry = 0;
    if (D_00470754 == 0) {
        request->next = 0;
        if (D_00470778 != 0) {
            request->previous = D_00470778;
            D_00470778->next = request;
        } else {
            request->previous = 0;
            D_00470774 = request;
        }
        D_00470778 = request;
    } else {
        request->previous = 0;
        request->next = D_00470774;
        if (D_00470774 != 0)
            D_00470774->previous = request;
        else
            D_00470778 = request;
        D_00470774 = request;
    }
    process_next_file_request();
    return request;
}
