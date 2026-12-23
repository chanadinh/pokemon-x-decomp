1080c074  10402de9  stmdb sp!,{r4,lr}
1080c078  000090e5  ldr r0, [r0,#0x0]
1080c07c  0120a0e3  mov r2, #0x1
1080c080  101090e5  ldr r1, [r0,#0x10]
1080c084  401091e5  ldr r1, [r1,#0x40]
1080c088  d827c0e5  strb r2, [r0,#0x7d8]
1080c08c  d927c0e5  strb r2, [r0,#0x7d9]
1080c090  e01780e5  str r1, [r0,#0x7e0]
1080c094  0a00a0e3  mov r0, #0xa
1080c098  f3d0ffeb  bl 0x1080046c
1080c09c  0100a0e3  mov r0, #0x1
1080c0a0  1080bde8  ldmia sp!,{r4,pc}
