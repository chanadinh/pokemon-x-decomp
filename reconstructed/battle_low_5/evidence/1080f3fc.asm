1080f3fc  10402de9  stmdb sp!,{r4,lr}
1080f400  041092e5  ldr r1, [r2,#0x4]
1080f404  003092e5  ldr r3, [r2,#0x0]
1080f408  400090e5  ldr r0, [r0,#0x40]
1080f40c  ff2001e2  and r2, r1, #0xff
1080f410  ff1003e2  and r1, r3, #0xff
1080f414  178101eb  bl 0x1086f878
1080f418  0100a0e3  mov r0, #0x1
1080f41c  1080bde8  ldmia sp!,{r4,pc}
