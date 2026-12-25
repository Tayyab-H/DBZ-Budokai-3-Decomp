#include "m2c_prelude.h"
#include <stdint.h>

typedef struct FileWork {
    s8 kind, reserved01;
    char path[0x3a];
    s32 references;
    u32 entry, size, sectors, field4c;
    void *destination;
    s32 state;
    u32 field58;
} FileWork;

typedef struct FileRequest {
    s8 kind, owns_buffer, pool, reserved03;
    s16 state;
    char path[0x3a];
    FileWork *work;
    s32 file_id;
    u32 size;
    s32 sectors;
    u32 field50;
    void *destination;
    struct FileRequest *newer, *older;
    u32 reserved60;
} FileRequest;

typedef struct FilePartition {
    u32 flags;
    u8 *table;
    char path[0x74];
} FilePartition;

typedef struct FileHandle FileHandle;

extern s32 sceCdSync_00118c08(s32);
extern s32 sceCdDiskReady_00119420(s32);
extern s32 strncmp_00127e88(const char *, const char *, s32);
extern char *strncpy_00128040(char *, const char *, u32);
extern s32 ADXF_LoadPartitionNw_00154710(s32, u8 *, u8 *, u8 *);
extern void *ADXF_Open(const char *, void *);
extern void *FUN_00155290(s32, s32);
extern s32 FUN_00155c58(FileHandle *);
extern s32 adxf_read_nw(void *, s32, void *);
extern u8 *allocate_pool_block(s32, u32, const char *, s32);
extern void close_and_reset_file_handle_record(void *);
extern void release_file_request(FileRequest *, s32);
extern void release_file_work_reference(FileWork *);
extern void unlink_file_request(FileRequest *);
extern FileWork *find_matching_file_work_item(const FileRequest *);
extern FileWork *take_free_file_work_item(void);
extern FileRequest *D_00470774;
extern s32 D_00470758, D_00470760;
extern FilePartition *D_00470794;
extern FileHandle *D_0047078C;
extern const char D_0046B050[];

void process_next_file_request(void)
{
    FileRequest *request = D_00470774;
    FileWork *work;
    s32 sectors;
    if (D_00470758 != 0)
        goto done;
    if (request == 0)
        goto done;
    if (request->state != 0)
        goto done;
    if (D_00470760 & 6) {
        if (sceCdSync_00118c08(1) == 1)
            goto done;
        if (sceCdDiskReady_00119420(1) == 6)
            goto done;
    }
    switch (request->kind) {
    case 1:
        {
            FilePartition *partition = &D_00470794[request->file_id];
            if (!(partition->flags & 1U) ||
                strncmp_00127e88(partition->path, request->path, 0x39) != 0) {
                ADXF_LoadPartitionNw_00154710(request->file_id, (u8 *)request->path, 0, partition->table);
                strncpy_00128040(partition->path, request->path, 0x39);
                partition->flags &= ~1U;
                partition->flags |= 2U;
                request->state = 2;
            } else {
                request->state = 3;
                unlink_file_request(request);
                if (request->field50 != 0)
                    release_file_request(request, 0);
                process_next_file_request();
            }
            break;
        }
    case 0:
        if (request->work != 0) {
            work = find_matching_file_work_item(request);
            if (work != 0) {
                ++work->references;
                request->work = work;
                request->owns_buffer = 0;
                request->size = work->size;
                request->sectors = work->sectors;
                request->field50 = work->field4c;
                request->destination = work->destination;
                request->state = work->state;
                unlink_file_request(request);
                process_next_file_request();
                goto done;
            }
            work = take_free_file_work_item();
            request->work = work;
            work->kind = request->kind;
            work->reserved01 = 0;
            strncpy_00128040(work->path, request->path, 0x39);
            work->references = 1;
            work->entry = (u16)request->file_id;
            work->destination = request->destination;
            work->state = request->state;
        }
        if (request->file_id == -1)
            D_0047078C = ADXF_Open(request->path, 0);
        else
            D_0047078C = FUN_00155290(request->file_id >> 16, (u16)request->file_id);
        if (D_0047078C == 0) {
            if (request->work != 0) {
                release_file_work_reference(request->work);
                request->work = (FileWork *)(intptr_t)-1;
            }
            D_00470758 = 1;
            goto done;
        }
        request->sectors = FUN_00155c58(D_0047078C);
        request->size = (u32)request->sectors << 11;
        if (request->destination == 0) {
            request->destination = allocate_pool_block((s32)((u32)request->sectors << 11), (u32)(s32)request->pool,
                                                       D_0046B050, 0x358);
            if (request->destination == 0) {
                close_and_reset_file_handle_record(D_0047078C);
                if (request->work != 0) {
                    release_file_work_reference(request->work);
                    request->work = (FileWork *)(intptr_t)-1;
                }
                return;
            }
        }
        sectors = request->sectors;
        if (sectors > 0x100)
            sectors = 0x100;
        adxf_read_nw(D_0047078C, sectors, request->destination);
        request->state = 2;
        work = request->work;
        if (request->work != 0) {
            work->destination = request->destination;
            work->state = request->state;
        }
        break;
    }
done:
    return;
}
