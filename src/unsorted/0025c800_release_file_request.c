#include "m2c_prelude.h"
typedef struct FileHandle FileHandle;
typedef struct FileRequest {
    s8 kind, owns_buffer;
    u8 pad02[2];
    s16 state;
    char path[0x3A];
    s32 work_option;
    u8 pad44[0x10];
    void *destination;
    struct FileRequest *newer, *older;
    u32 reserved60;
} FileRequest;
typedef char FileRequestSize[(sizeof(FileRequest) == 0x64) ? 1 : -1];
extern FileRequest *D_00470774;
extern s32 D_00470758;
extern s32 D_00470798;
extern FileHandle *volatile D_0047078C;
extern FileHandle *D_0058EAF0[64];
extern void *D_0058EBF0[64];
extern const char D_0046B010[];
extern void ADXF_StopNw(FileHandle *);
extern s32 ADXF_GetStatRead(FileHandle *);
extern s32 printf_00126b00(const char *, ...);
extern void close_and_reset_file_handle_record(FileHandle *);
extern void unlink_file_request(FileRequest *);
extern void release_file_work_reference(s32);
extern void return_file_request_to_pool(FileRequest *);

void release_file_request(FileRequest *request, s32 option)
{
    s32 i;
    if (D_00470774 == request && D_00470758 == 1)
        D_00470758 = 0;
    switch (request->state) {
    case 1:
    case 2:
        if (request->kind == 0) {
            ADXF_StopNw(D_0047078C);
            if (option == 0 && ADXF_GetStatRead(D_0047078C) != 0) {
                if (D_00470798 >= 64) {
                    printf_00126b00(D_0046B010);
                    for (;;) {
                    }
                }
                ++D_00470798;
                /* The cache count is checked before reserving the first empty slot. */
                for (i = 0;; ++i) {
                    if (D_0058EAF0[i] == 0) {
                        D_0058EAF0[i] = D_0047078C;
                        if (request->owns_buffer) {
                            D_0058EBF0[i] = request->destination;
                            request->destination = 0;
                        }
                        break;
                    }
                }
            } else {
                close_and_reset_file_handle_record(D_0047078C);
            }
        }
            /* Fall through to unlink canceled or completed requests. */
    case 0:
    case 4:
    case 5:
    case 6:
        unlink_file_request(request);
        break;
    case 3:
    default:
        break;
    }
    if (request->work_option > 0)
        release_file_work_reference(request->work_option);
    return_file_request_to_pool(request);
}
