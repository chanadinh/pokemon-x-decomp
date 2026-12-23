108c758c  811161e0  rsb r1, r1, r1, lsl #0x3
108c7590  810180e0  add r0, r0, r1, lsl #0x3
108c7594  380890e5  ldr r0, [r0,#0x838]
108c7598  000050e3  cmp r0, #0x0
108c759c  0100a003  moveq r0, #0x1
108c75a0  0000a013  movne r0, #0x0
108c75a4  1eff2fe1  bx lr
