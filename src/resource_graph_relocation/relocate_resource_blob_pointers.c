/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_22E0B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
void relocate_resource_blob_pointers(s8 *a0)
{
    u32 *p;
    u32 *r;
    s32 k;
    u32 *t;
    s32 n;
    s32 m;
    s32 i;
    u32 *w;
    u32 *q;
    if ((a0[0] == 0x21))
    {
        return;
    }
    a0[0] = 0x21;
    w = ((u32 *)a0);
    w[2] = (((s32)a0) + *((s32 *)((a0 + 8))));
    n = ((s32)1[w]);
    t = ((u32 *)w[2]);
    i = 0;
    if ((0 < n))
    {
        do
        {
            *t += ((u32)a0);
            r = ((u32 *)*t);
            if ((((s32)r[3]) < ((s32)a0)))
            {
                *((s32 *)((((u8 *)r) + 12))) = (((s32)a0) + *((u32 *)((((u8 *)r) + 12))));
                p = ((u32 *)r[3]);
                if ((*((u8 *)p) != 0))
                {
                    do
                    {
                        if ((((s32)p[1]) < ((s32)a0)))
                        {
                            *((s32 *)((((u8 *)p) + 4))) = (((s32)a0) + *((s32 *)((((s32)((u8 *)p)) + ((s32)4)))));
                        }
                        p += 2;
                    }
                    while ((*((u8 *)p) != 0));
                }
            }
            i++;
            t++;
        }
        while ((i < ((s32)w[1])));
    }
    w[4] = (((s32)a0) + *((s32 *)((16 + a0))));
    n = ((s32)w[3]);
    p = ((u32 *)w[4]);
    k = 0;
    if ((0 < n))
    {
        do
        {
            p[0] += ((u32)a0);
            k++;
            p++;
        }
        while ((k < ((s32)w[3])));
    }
    q = &w[5];
    m = 0;
    do
    {
        q[0] += ((u32)a0);
        q[1] += ((u32)a0);
        q[2] += ((u32)a0);
        q[3] += ((u32)a0);
        q[4] += ((u32)a0);
        q[5] += ((u32)a0);
        m += 6;
        q += 6;
    }
    while ((m < 13));
    q[0] += ((u32)a0);
}
