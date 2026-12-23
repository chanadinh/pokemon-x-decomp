10843ac8  10109fe5  ldr r1, [0x10843ae0]
10843acc  10009fe5  ldr r0, [0x10843ae4]
10843ad0  6c2091e5  ldr r2, [r1,#0x6c]
10843ad4  000052e1  cmp r2, r0
10843ad8  6c008115  strne r0, [r1,#0x6c]
10843adc  1eff2fe1  bx lr
