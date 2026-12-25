#include "m2c_prelude.h"

void process_next_file_request(void);
char *strncpy_00128040(char *, const char *, u32);
typedef struct { u8 bytes[0x64]; } FileRequestSlot;
FileRequestSlot *take_free_file_request(void);
extern s32 D_0047075C;
extern u8 *D_00470774;
extern u8 *D_00470778;
typedef struct { u8 reserved[0x42]; char path[0x39]; u8 padding; } FileCategory;
extern FileCategory *D_00470794;

u8 *queue_file_read_by_id(s32 arg0, s32 arg1, s32 arg2) {
    u8 *temp_v0;

    temp_v0 = (u8 *)take_free_file_request();
    if (temp_v0 == NULL) {
        return (u8 *)-1;
    }
    M2C_FIELD(temp_v0, s8 *, 0) = 0;
    M2C_FIELD(temp_v0, s8 *, 1) = (s8) (arg1 == 0);
    M2C_FIELD(temp_v0, s8 *, 2) = (s8) D_0047075C;
    M2C_FIELD(temp_v0, s16 *, 4) = 0;
    { FileCategory *cat = &D_00470794[arg0 >> 16]; char *dst = (char *)temp_v0 + 6; strncpy_00128040(dst, cat->path, 0x39); }
    { s32 work = -1; work = arg2 ? work : 0; M2C_FIELD(temp_v0, s32 *, 0x40) = work; }
    M2C_FIELD(temp_v0, s32 *, 0x44) = arg0;
    M2C_FIELD(temp_v0, s32 *, 0x50) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x4C) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x54) = arg1;
    M2C_FIELD(temp_v0, s32 *, 0x58) = 0;
    if (D_00470778 != NULL) {
        M2C_FIELD(temp_v0, u8 **, 0x5C) = (u8 *) D_00470778;
        M2C_FIELD(D_00470778, u8 **, 0x58) = temp_v0;
    } else {
        M2C_FIELD(temp_v0, u8 **, 0x5C) = NULL;
        D_00470774 = temp_v0;
    }
    D_00470778 = temp_v0;
    process_next_file_request();
    return temp_v0;
}
