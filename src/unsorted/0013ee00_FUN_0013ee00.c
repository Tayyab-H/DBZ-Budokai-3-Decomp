void FUN_0013ee00(void)
{
    /* VU0 macro code */
    asm volatile {
        vadd.xyz vf4, vf1, vf1
        vmulax.xyzw ACC, vf28, vf2x
        vmadday.xyzw ACC, vf29, vf2y
        vmaddaz.xyzw ACC, vf30, vf2z
        vmulw.xyz vf5, vf4, vf1w
        vmul.xyz vf6, vf4, vf1
        vmulx.yz vf7, vf4, vf1x
        vmuly.z vf8, vf4, vf1y
        vmaddw.xyzw vf31, vf31, vf0w
        vsuby.w vf10, vf0, vf6y
        vaddz.y vf11, vf7, vf5z
        vsuby.z vf12, vf7, vf5y
        vsubx.w vf13, vf0, vf6x
        vsubz.w vf10, vf10, vf6z
        vmulay.xyzw ACC, vf29, vf11y
        vmaddaz.xyzw ACC, vf30, vf12z
        vsubz.w vf13, vf13, vf6z
        vmaddw.xyzw vf20, vf28, vf10w
        vsubz.y vf14, vf7, vf5z
        vaddx.z vf15, vf8, vf5x
        vmulaw.xyzw ACC, vf29, vf13w
        vsubx.w vf16, vf0, vf6x
        vmadday.xyzw ACC, vf28, vf14y
        vmaddz.xyzw vf21, vf30, vf15z
        vaddz.y vf17, vf5, vf7z
        vsuby.w vf16, vf16, vf6y
        vsubx.z vf18, vf8, vf5x
        vmulay.xyzw ACC, vf28, vf17y
        vmaddaw.xyzw ACC, vf30, vf16w
        vmaddz.xyzw vf22, vf29, vf18z
        vmove.xyzw vf28, vf20
        vmove.xyzw vf29, vf21
    }
    /* VU0 macro code */
    asm {
        vmove.xyzw vf30, vf22
    }
}
