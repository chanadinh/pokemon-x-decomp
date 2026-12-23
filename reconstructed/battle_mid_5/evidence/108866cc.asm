108866cc  f0402de9  stmdb sp!,{r4,r5,r6,r7,lr}
108866d0  1cd04de2  sub sp, sp, #0x1c
108866d4  0070a0e1  cpy r7, r0
108866d8  0430b2e5  ldr r3, [r2,#0x4]!
108866dc  042082e2  add r2, r2, #0x4
108866e0  0140a0e1  cpy r4, r1
108866e4  210092e8  ldmia r2,{r0,r5}
108866e8  0120a0e3  mov r2, #0x1
108866ec  0c108de2  add r1, sp, #0xc
108866f0  036040e0  sub r6, r0, r3
108866f4  0700a0e1  cpy r0, r7
108866f8  81e7fdeb  bl 0x10800504
108866fc  0120a0e3  mov r2, #0x1
10886700  10108de2  add r1, sp, #0x10
10886704  0700a0e1  cpy r0, r7
10886708  e9ecfdeb  bl 0x10801ab4
1088670c  051184e0  add r1, r4, r5, lsl #0x2
10886710  10008de2  add r0, sp, #0x10
10886714  701491e5  ldr r1, [r1,#0x470]
10886718  00008de5  str r0, [sp,#0x0]
1088671c  0c309de5  ldr r3, [sp,#0xc]
10886720  0620a0e1  cpy r2, r6
10886724  0400a0e1  cpy r0, r4
10886728  9b36ffeb  bl 0x1085419c
1088672c  1cd08de2  add sp, sp, #0x1c
10886730  f080bde8  ldmia sp!,{r4,r5,r6,r7,pc}
