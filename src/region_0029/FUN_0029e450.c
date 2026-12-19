#include "m2c_prelude.h"

M2C_UNK release_character_resource_context();
M2C_UNK release_file_request();
M2C_UNK release_file_work_reference();
M2C_UNK release_pool_block();

void FUN_0029e450(u8 *arg0)
{
    u8 *q;
    s32 i;
    u8 *p;
    s32 request;
    if (arg0 != 0) {
        if (*(s32 *)(arg0 + 0x290)) {
            release_file_work_reference(*(s32 *)(arg0 + 0x29C));
            *(s32 *)(arg0 + 0x29C) = 0;
            *(s32 *)(arg0 + 0x290) = 0;
        } else {
            request = *(s32 *)(arg0 + 0x29C);
            if (request) {
                release_file_request(request, 0);
                *(s32 *)(arg0 + 0x29C) = 0;
            }
        }
        q = *(u8 **)(arg0 + 0x260);
        i = 0;
        p = arg0;
        do {
            if (*(s32 *)(p + 0x288)) {
                release_file_work_reference(*(s32 *)(p + 0x294));
                *(s32 *)(p + 0x294) = 0;
                *(s32 *)(p + 0x288) = 0;
                *(s32 *)(q + 0x498) = 0;
            } else {
                request = *(s32 *)(p + 0x294);
                if (request) {
                    release_file_request(request, 0);
                    *(s32 *)(p + 0x294) = 0;
                }
            }
            i++;
            p += 4;
            q += 4;
        } while (i < 2);
        if (*(s32 *)arg0 == 0) {
            if (*(u8 **)(arg0 + 0x2AC)) {
                if (*(u8 **)(arg0 + 0x260)) {
                    release_pool_block(*(u8 **)(arg0 + 0x260));
                    *(u8 **)(arg0 + 0x260) = 0;
                }
                release_pool_block(*(u8 **)(arg0 + 0x2AC));
                *(u8 **)(arg0 + 0x2AC) = 0;
            }
            if (*(s32 *)(arg0 + 0x2A4)) {
                release_file_work_reference(*(s32 *)(arg0 + 0x2B0));
                *(s32 *)(arg0 + 0x2B0) = 0;
                *(s32 *)(arg0 + 0x2A4) = 0;
            } else {
                request = *(s32 *)(arg0 + 0x2B0);
                if (request) {
                    release_file_request(request, 0);
                    *(s32 *)(arg0 + 0x2B0) = 0;
                }
            }
            if (*(s32 *)(arg0 + 0x2A8)) {
                release_file_work_reference(*(s32 *)(arg0 + 0x2B4));
                *(s32 *)(arg0 + 0x2B4) = 0;
                *(s32 *)(arg0 + 0x2A8) = 0;
            } else {
                request = *(s32 *)(arg0 + 0x2B4);
                if (request) {
                    release_file_request(request, 0);
                    *(s32 *)(arg0 + 0x2B4) = 0;
                }
            }
        }
        if (*(s8 *)(arg0 + 0x2B8)) {
            release_character_resource_context(*(s32 *)arg0);
            *(s32 *)arg0 = 0;
        }
        release_pool_block(arg0);
    }
}
