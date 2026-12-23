108c4e70  70402de9  stmdb sp!,{r4,r5,r6,lr}
108c4e74  050052e3  cmp r2, #0x5
108c4e78  14409de5  ldr r4, [sp,#0x14]
108c4e7c  10509de5  ldr r5, [sp,#0x10]
108c4e80  0900001a  bne 0x108c4eac
108c4e84  3b00d0e5  ldrb r0, [r0,#0x3b]
108c4e88  0410a0e1  cpy r1, r4
108c4e8c  c51dfeeb  bl 0x1084c5a8
108c4e90  000050e3  cmp r0, #0x0
108c4e94  0400001a  bne 0x108c4eac
108c4e98  0500a0e1  cpy r0, r5
108c4e9c  40eefceb  bl 0x108007a4
108c4ea0  000050e3  cmp r0, #0x0
108c4ea4  0100a013  movne r0, #0x1
108c4ea8  0000001a  bne 0x108c4eb0
108c4eac  0000a0e3  mov r0, #0x0
108c4eb0  7080bde8  ldmia sp!,{r4,r5,r6,pc}
