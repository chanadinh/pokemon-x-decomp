10887ac8  38402de9  stmdb sp!,{r3,r4,r5,lr}
10887acc  0140a0e1  cpy r4, r1
10887ad0  0120a0e3  mov r2, #0x1
10887ad4  0d10a0e1  cpy r1, sp
10887ad8  89e2fdeb  bl 0x10800504
10887adc  00009de5  ldr r0, [sp,#0x0]
10887ae0  060adfed  vldr.32 s1, [pc,#0x18]
10887ae4  7000ffe6  uxth r0, r0
10887ae8  100a00ee  vmov s0, r0
10887aec  ac0294e5  ldr r0, [r4,#0x2ac]
10887af0  400ab8ee  vcvt.f32.u32 s0, s0
10887af4  200a20ee  vmul.f32 s0, s0, s1
10887af8  7c0a80ed  vstr.32 s0, [r0,#0x1f0]
10887afc  3880bde8  ldmia sp!,{r3,r4,r5,pc}
