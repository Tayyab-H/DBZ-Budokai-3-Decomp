#include "m2c_prelude.h"

typedef struct FileRequest {
    u8 status, available;
    u8 reserved02[2];
    u16 entry_flags;
    char path[0x39];
    u8 reserved3F;
    s32 work_option;
    u8 reserved44[0x10];
    u32 word54;
    struct FileRequest *newer, *older;
    u32 last_word;
} FileRequest;
typedef struct FileWork {
    u8 status, available, operation;
    u8 reserved03[0x39];
    s32 identifier;
    u8 reserved40[0x10];
    u32 word50, word54, word58;
} FileWork;
typedef struct FileCategory {
    u32 word00;
    u8 reserved04[4];
    u8 status;
    u8 reserved09[0x39];
    char path[0x39];
    u8 reserved7B;
} FileCategory;

typedef char FileRequestSize[(sizeof(FileRequest) == 0x64) ? 1 : -1];
typedef char FileWorkSize[(sizeof(FileWork) == 0x5C) ? 1 : -1];
typedef char FileCategorySize[(sizeof(FileCategory) == 0x7C) ? 1 : -1];

extern FileRequest *D_00470768;
extern FileRequest **D_0047076C;
extern FileWork *D_00470780;
extern FileWork **D_00470784;
extern FileCategory *volatile D_00470794;
extern volatile s32 D_00470764, D_0047077C, D_00470790;
extern volatile u32 D_00470750, D_00470754, D_00470758, D_0047075C;
extern volatile s32 D_00470770;
extern volatile u32 D_00470788;
extern FileRequest *volatile D_00470774, *volatile D_00470778;

void initialize_file_request_pools(s32 reset_categories)
{
    FileRequest *request = D_00470768;
    FileRequest **request_slot = D_0047076C;
    FileWork *work;
    FileWork **work_slot;
    s32 i;

    for (i = 0; i < D_00470764; ++i) {
        request->status = 0;
        request->available = 1;
        request->path[0] = 0;
        request->work_option = 0;
        request->word54 = 0;
        request->entry_flags = 0;
        request->newer = 0;
        request->older = 0;
        *request_slot = request;
        ++request;
        ++request_slot;
    }

    work = D_00470780;
    work_slot = D_00470784;
    for (i = 0; i < D_0047077C; ++i) {
        work->status = 0;
        work->available = 1;
        work->operation = 0;
        work->identifier = -1;
        work->word50 = 0;
        work->word54 = 0;
        *work_slot = work;
        ++work;
        ++work_slot;
    }

    D_00470750 = 0;
    D_00470770 = 0;
    D_00470754 = 0;
    D_00470758 = 0;
    D_00470774 = 0;
    D_00470778 = 0;
    D_00470788 = 0;
    D_0047075C = 0;

    if (reset_categories != 0) {
        for (i = 0; i < D_00470790; ++i) {
            u32 offset = (u32)i * sizeof(FileCategory);
            FileCategory *base = D_00470794;
            ((FileCategory *)((u8 *)base + offset))->word00 = 0;
            {
                const u32 first_address = (u32)D_00470794;
                u32 selected = (u32)i * sizeof(FileCategory);
                selected += first_address;
                ((FileCategory *)selected)->status = 0;
            }
            {
                const u32 updated_address = (u32)D_00470794;
                u32 selected = (u32)i * sizeof(FileCategory);
                selected += updated_address;
                ((FileCategory *)selected)->path[0] = 0;
            }
        }
    }
}
