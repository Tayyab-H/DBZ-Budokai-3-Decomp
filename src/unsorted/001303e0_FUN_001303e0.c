#include "m2c_prelude.h"

void FUN_0012f2c0(void);
struct RenderParams;
void FUN_00130d10(struct RenderParams *);
void FUN_00147650(void);
int FlushCache_0010a4e0(s32);
s32 allocate_16byte_aligned_block(s32);
int enqueue_dma_transfer(u32, u32, u32, u32, u32, u32, u32, u32);
s32 queue_gs_frame_state_packet(void);
extern s32 D_004703AC;
extern s32 D_004703B0;
extern s8 D_004703F8;
extern s8 D_00470408;
extern u32 D_00470414;
extern u32 D_00470418;
extern s8 D_0047044C;
extern s8 D_0047045C;
extern s32 D_00470474;
extern s32 D_00470484;
extern s32 D_00470490;

/* The optional colour is four read-only RGBA components. */
void FUN_001303e0(struct RenderParams *arg0, const f32 arg1[4]) {

    u32 var_s4;
    s32 temp_s3;
    s32 temp_s2;
    s32 var_s1;
    s32 temp_s0;
    s32 temp_s6;
    u8 *temp_v0;

    FUN_0012f2c0();
    FUN_00130d10(arg0);
    FUN_00147650();
    FlushCache_0010a4e0(0);
    if ((arg0 != 0) || (D_00470408 == 0)) {
        var_s4 = D_00470474;
    } else {
        var_s4 = (D_004703B0 != 0) ? D_00470484 : D_00470474;
    }
    var_s4 = ((u32) (s32) D_0047044C << 0x18) | (var_s4 | (((D_00470414 + 0x3Fu) >> 6) << 0x10));
    temp_s3 = (u32) D_00470490 | ((u32) (s32) D_0047045C << 0x18);
    temp_s2 = (0x800u - (D_00470414 >> 1)) << 4;
    var_s1 = (0x800u - (D_00470418 >> 1)) << 4;
    if ((D_004703F8 != 0) && (D_004703AC != 0)) {
        var_s1 += 8;
    }
    temp_s0 = (D_00470414 - 1) << 0x10;
    temp_s6 = (D_00470418 - 1) << 0x10;
    temp_v0 = (u8 *) (u32) allocate_16byte_aligned_block(0x130);
    M2C_FIELD(temp_v0, s128 *, 0x00) = 0x50000001000000000000000011000000ULL;
    M2C_FIELD(temp_v0, s128 *, 0x10) = 0x000000000000000E1000000000008000ULL;
    M2C_FIELD(temp_v0, s128 *, 0x20) = 0x50000010000000000000000013000000ULL;
    M2C_FIELD(temp_v0, s128 *, 0x30) = 0x000000000000000E100340000000800FULL;
    M2C_FIELD(temp_v0, u32 *, 0x40) = var_s4;
    M2C_FIELD(temp_v0, s32 *, 0x44) = 0;
    M2C_FIELD(temp_v0, s64 *, 0x48) = 0x4C;
    M2C_FIELD(temp_v0, s32 *, 0x50) = temp_s3;
    M2C_FIELD(temp_v0, s32 *, 0x54) = 0;
    M2C_FIELD(temp_v0, s64 *, 0x58) = 0x4E;
    M2C_FIELD(temp_v0, s32 *, 0x60) = temp_s2;
    M2C_FIELD(temp_v0, s32 *, 0x64) = var_s1;
    M2C_FIELD(temp_v0, s64 *, 0x68) = 0x18;
    M2C_FIELD(temp_v0, s32 *, 0x70) = temp_s0;
    M2C_FIELD(temp_v0, s32 *, 0x74) = temp_s6;
    M2C_FIELD(temp_v0, s64 *, 0x78) = 0x40;
    M2C_FIELD(temp_v0, u32 *, 0x80) = var_s4;
    M2C_FIELD(temp_v0, s32 *, 0x84) = 0;
    M2C_FIELD(temp_v0, s64 *, 0x88) = 0x4D;
    M2C_FIELD(temp_v0, s32 *, 0x90) = temp_s3;
    M2C_FIELD(temp_v0, s32 *, 0x94) = 0;
    M2C_FIELD(temp_v0, s64 *, 0x98) = 0x4F;
    M2C_FIELD(temp_v0, s32 *, 0xA0) = temp_s2;
    M2C_FIELD(temp_v0, s32 *, 0xA4) = var_s1;
    M2C_FIELD(temp_v0, s64 *, 0xA8) = 0x19;
    M2C_FIELD(temp_v0, s32 *, 0xB0) = temp_s0;
    M2C_FIELD(temp_v0, s32 *, 0xB4) = temp_s6;
    M2C_FIELD(temp_v0, s64 *, 0xB8) = 0x41;
    M2C_FIELD(temp_v0, s64 *, 0xC0) = 1;
    M2C_FIELD(temp_v0, s64 *, 0xC8) = 0x1A;
    M2C_FIELD(temp_v0, s64 *, 0xD0) = 1;
    M2C_FIELD(temp_v0, s64 *, 0xD8) = 0x46;
    M2C_FIELD(temp_v0, s64 *, 0xE0) = (s64) ((D_0047044C & 2) != 0);
    M2C_FIELD(temp_v0, s64 *, 0xE8) = 0x45;
    M2C_FIELD(temp_v0, s32 *, 0xF0) = 0x30002;
    M2C_FIELD(temp_v0, s64 *, 0xF8) = 0x47;
    M2C_FIELD(temp_v0, u16 *, 0x100) = (u16) ((0x800u - (D_00470414 >> 1)) << 4);
    M2C_FIELD(temp_v0, u16 *, 0x102) = (u16) ((0x800u - (D_00470418 >> 1)) << 4);
    M2C_FIELD(temp_v0, s32 *, 0x104) = 0;
    M2C_FIELD(temp_v0, s64 *, 0x108) = 5;
    if (arg1 != NULL) {
        M2C_FIELD(temp_v0, u8 *, 0x110) = (u8) (u32) (255.0f * arg1[0]);
        M2C_FIELD(temp_v0, u8 *, 0x111) = (u8) (u32) (255.0f * arg1[1]);
        M2C_FIELD(temp_v0, u8 *, 0x112) = (u8) (u32) (255.0f * arg1[2]);
        M2C_FIELD(temp_v0, u8 *, 0x113) = (u8) (u32) (128.0f * arg1[3]);
    } else {
        M2C_FIELD(temp_v0, u32 *, 0x110) = 0x80000000u;
    }
    M2C_FIELD(temp_v0, f32 *, 0x114) = 1.0f;
    M2C_FIELD(temp_v0, s64 *, 0x118) = 1;
    M2C_FIELD(temp_v0, u16 *, 0x120) = (u16) (((D_00470414 >> 1) + 0x800u) << 4);
    M2C_FIELD(temp_v0, u16 *, 0x122) = (u16) (((D_00470418 >> 1) + 0x800u) << 4);
    M2C_FIELD(temp_v0, s32 *, 0x124) = 0;
    if (arg1 != NULL) {
        M2C_FIELD(temp_v0, s64 *, 0x128) = 5;
    } else {
        M2C_FIELD(temp_v0, s64 *, 0x128) = 0xD;
    }
    enqueue_dma_transfer(0, 1, 1, 0, 0, ((u32) temp_v0 & 0x0FFFFFFFu), 0x13, 0);
    queue_gs_frame_state_packet();
}
