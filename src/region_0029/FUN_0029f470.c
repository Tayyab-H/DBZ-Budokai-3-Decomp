/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/char_disp.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
extern void cleanup_audio_routes(s32);
extern s32 func_002A8F70();
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern s32 request_audio_resource_on_route(s32, s32, s32);
extern s32 audio_routes_all_report_state_0_or_5(s32);
extern f32 D_004E0610[];
extern f32 D_004E0614[];
typedef struct ATm { f32 a; f32 b; f32 c; f32 time; s32 st; } ATm;
void FUN_0029f470(u8 *s6) {
    s32 i;
    u8 *s4;
    ATm *s3;
    s32 s2;
    s32 s1;
    s32 k;

    k = *(s32 *)(s6 + 0x30);
    for (i = 0; i < *(s32 *)(s6 + 8); i++) {
        s4 = ((u8 **)*(s32 *)(s6 + 0x48))[k] + i * 0x20;
        s3 = (ATm *)(s4 + 4);
        switch (s3->st) {
        case 0:
            if (*(s32 *)s4 > 0) {
                cleanup_audio_routes(*(s32 *)s4);
            }
            s3->time = s3->time + *(f32 *)(s6 + 0x38);
            if (s3->time < s3->a) {
                break;
            }
            if (*(s32 *)s4 >= 0) {
                if (func_002A8F70() != 1 || *(s32 *)s4 != 0) {
                    s1 = *(s32 *)(*(s32 *)(s6 + 0x54) + i * 4);
                    s2 = *(s32 *)s4;
                    if (s1 > 0) {
                        if (s2 == 0 || s2 == 1) {
                            set_audio_route_gain(s2, D_004E0610[0]);
                        } else {
                            set_audio_route_gain(s2, D_004E0614[0]);
                        }
                        set_audio_route_state(s2, 0);
                        request_audio_resource_on_route(s2, s1, 0);
                    }
                    *(s32 *)(s4 + 0x18) = 1;
                }
            }
            s3->st++;
            break;
        case 1:
            s3->time = s3->time + *(f32 *)(s6 + 0x38);
            if (*(s32 *)s4 < 0) {
                s3->st++;
                break;
            }
            if (audio_routes_all_report_state_0_or_5(*(s32 *)s4) != 0) {
                *(s32 *)(s4 + 0x18) = 0;
                s3->st++;
                break;
            }
            if (s3->c < 0.0f) {
                break;
            }
            if (s3->time < s3->c - s3->a) {
                break;
            }
            cleanup_audio_routes(*(s32 *)s4);
            *(s32 *)(s4 + 0x18) = 0;
            s3->st++;
            break;
        case 2:
            s3->time = s3->time + *(f32 *)(s6 + 0x38);
            if (s3->time - s3->a - s3->c < s3->b) {
                break;
            }
            s3->st++;
            break;
        default:
            s3->st = 3;
            break;
        }
    }
}
