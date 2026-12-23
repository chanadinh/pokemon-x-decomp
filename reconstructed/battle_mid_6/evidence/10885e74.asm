10885e74  f0432de9  stmdb sp!,{r4,r5,r6,r7,r8,r9,lr}
10885e78  0050a0e1  cpy r5, r0
10885e7c  24d04de2  sub sp, sp, #0x24
10885e80  0170a0e1  cpy r7, r1
10885e84  0430b2e5  ldr r3, [r2,#0x4]!
10885e88  042082e2  add r2, r2, #0x4
10885e8c  04108de2  add r1, sp, #0x4
10885e90  110092e8  ldmia r2,{r0,r4}
10885e94  0120a0e3  mov r2, #0x1
10885e98  038040e0  sub r8, r0, r3
10885e9c  0500a0e1  cpy r0, r5
10885ea0  97e9fdeb  bl 0x10800504
10885ea4  0120a0e3  mov r2, #0x1
10885ea8  08108de2  add r1, sp, #0x8
10885eac  0500a0e1  cpy r0, r5
10885eb0  ffeefdeb  bl 0x10801ab4
10885eb4  046187e0  add r6, r7, r4, lsl #0x2
10885eb8  0040a0e3  mov r4, #0x0
10885ebc  245396e5  ldr r5, [r6,#0x324]
10885ec0  000055e3  cmp r5, #0x0
10885ec4  14908dc2  addgt r9, sp, #0x14
10885ec8  0f0000da  ble 0x10885f0c
10885ecc  4c1396e5  ldr r1, [r6,#0x34c]
10885ed0  08c08de2  add r12, sp, #0x8
10885ed4  0d009ce8  ldmia r12,{r0,r2,r3}
10885ed8  14c08de2  add r12, sp, #0x14
10885edc  041191e7  ldr r1, [r1,r4,lsl #0x2]
10885ee0  0d008ce8  stmia r12,{r0,r2,r3}
10885ee4  000051e3  cmp r1, #0x0
10885ee8  0400000a  beq 0x10885f00
10885eec  04309de5  ldr r3, [sp,#0x4]
10885ef0  0820a0e1  cpy r2, r8
10885ef4  0700a0e1  cpy r0, r7
10885ef8  00908de5  str r9, [sp,#0x0]
10885efc  a638ffeb  bl 0x1085419c
10885f00  014084e2  add r4, r4, #0x1
10885f04  050054e1  cmp r4, r5
10885f08  efffffba  blt 0x10885ecc
10885f0c  24d08de2  add sp, sp, #0x24
10885f10  f083bde8  ldmia sp!,{r4,r5,r6,r7,r8,r9,pc}
