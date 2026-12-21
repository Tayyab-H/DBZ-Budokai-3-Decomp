#include "m2c_prelude.h"

typedef struct Request {
    s8 kind;
    s8 owns_buffer;
    u8 pad02[2];
    s16 state;
    u8 pad06[0x3A];
    s32 worker;
    s32 category;
    s32 bytes;
    u32 flags;
    s32 position;
    u8 *buffer;
} Request;

typedef struct Worker {
    u8 pad00;
    s8 owns_buffer;
    u8 pad02[0x42];
    s32 bytes;
    u32 flags;
    s32 position;
    u8 pad50[4];
    s32 state;
} Worker;

typedef struct Category {
    u32 flags;
    u8 pad04[4];
    char path[0x74];
} Category;

extern s32 D_00470798;
extern s32 D_00470758;
extern s32 D_00470754;
extern s32 D_00470790;
extern Request *D_00470774;
extern Category *D_00470794;
extern u32 D_0047078C;
extern u32 D_0058EAF0[64];
extern void *D_0058EBF0[64];
extern char D_0046B010[];

extern s32 ADXF_GetStatRead(u32);
extern void close_and_reset_file_handle_record(u32);
extern void release_pool_block(void *);
extern s32 sceCdStatus_00119988(void);
extern s32 sceCdDiskReady_00119420(s32);
extern void *queue_file_category_path(s32, char *, u32);
extern void process_next_file_request(void);
extern s32 read_service_state_byte_or_error(u32);
extern s32 ADXF_GetPtStatEx(s32);
extern void unlink_file_request(Request *);
extern void release_file_request(Request *, s32);
extern void adxf_read_nw(u32, s32, void *);
extern void ADXF_StopNw(u32);
extern void printf_00126b00(const char *, ...);
extern void release_file_work_reference(Worker *);

void poll_file_service(void)
{
    Request *request = D_00470774;
    s32 remaining = D_00470798;
    s32 i = 0;
    Worker *work;
    s32 worker;

    while (remaining > 0) {
        u32 handle = D_0058EAF0[i];
        if (handle != 0) {
            --remaining;
            if (ADXF_GetStatRead(handle) == 0) {
                close_and_reset_file_handle_record(handle);
                D_0058EAF0[i] = 0;
                if (D_0058EBF0[i] != 0) {
                    release_pool_block(D_0058EBF0[i]);
                    D_0058EBF0[i] = 0;
                }
                --D_00470798;
            }
        }
        i++;
    }

    switch (D_00470758) {
    case 0:
        break;
    case 1:
        if (sceCdStatus_00119988() == 1)
            D_00470758 = 2;
        return;
    case 2: {
        s32 status = sceCdStatus_00119988();
        if (status != 1 && status != -1 && status != 0x20)
            D_00470758 = 3;
        return;
    }
    case 3: {
        Category *category;
        if (sceCdStatus_00119988() == 1) {
            D_00470758 = 2;
            return;
        }
        if (sceCdDiskReady_00119420(1) != 2)
            return;
        D_00470758 = 0;
        category = D_00470794;
        i = 0;
        while (i < D_00470790) {
            if ((category->flags & 2u) != 0) {
                D_00470754 = 1;
                category->flags &= ~1u;
                queue_file_category_path(i, category->path, 1);
                D_00470754 = 0;
            }
            i++;
        }
        break;
    }
    default:
        break;
    }

    if (request == 0)
        return;
    if (request->state == 0) {
        process_next_file_request();
        return;
    }
    if (request->state >= 4)
        return;

    worker = request->worker;
    work = (Worker *)worker;
    switch (request->kind) {
    case 0:
        request->state = (s16)read_service_state_byte_or_error(D_0047078C);
        if (work != 0)
            work->state = request->state;
        break;
    case 1:
        request->state = (s16)ADXF_GetPtStatEx(request->category);
        break;
    default:
        break;
    }

    switch (request->state) {
    case 3:
        switch (request->kind) {
        case 0: {
            s32 bytes_left;
            s32 sectors;
            request->position += 0x80000;
            if (request->position >= request->bytes) {
                close_and_reset_file_handle_record(D_0047078C);
                unlink_file_request(request);
                if (work != 0) {
                    work->owns_buffer = request->owns_buffer;
                    request->owns_buffer = 0;
                    work->bytes = request->bytes;
                    work->flags = request->flags;
                    work->position = request->position;
                }
                process_next_file_request();
                return;
            }
            bytes_left = request->bytes - request->position;
            if (bytes_left > 0x80000)
                sectors = 0x100;
            else
                sectors = (bytes_left + 0x7FF) >> 11;
            adxf_read_nw(D_0047078C, sectors, request->buffer + request->position);
            request->state = 2;
            return;
        }
        case 1:
            D_00470794[request->category].flags &= ~2u;
            D_00470794[request->category].flags |= 1u;
            unlink_file_request(request);
            if (request->position != 0)
                release_file_request(request, 0);
            process_next_file_request();
            break;
        }
        break;
    case 1:
    case 2:
        break;
    case 4:
    default:
        if (request->kind == 0) {
            s32 slot;
            ADXF_StopNw(D_0047078C);
            if (D_00470798 >= 64) {
                printf_00126b00(D_0046B010);
                for (;;) {
                }
            }

            ++D_00470798;
            slot = 0;
            for (;;) {
                if (D_0058EAF0[slot] == 0) {
                    D_0058EAF0[slot] = D_0047078C;
                    if (request->owns_buffer != 0) {
                        D_0058EBF0[slot] = request->buffer;
                        request->buffer = 0;
                    }
                    break;
                }
                slot++;
            }
        }

        if (worker > 0) {
            release_file_work_reference(work);
            request->worker = -1;
        }
        if (request->owns_buffer != 0 && request->buffer != 0) {
            release_pool_block(request->buffer);
            request->buffer = 0;
        }
        request->state = 0;
        D_00470758 = 1;
        break;
    }
}
