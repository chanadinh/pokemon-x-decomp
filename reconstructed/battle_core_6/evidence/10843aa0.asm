10843aa0  18209fe5  ldr r2, [0x10843ac0]
10843aa4  18109fe5  ldr r1, [0x10843ac4]
10843aa8  6c3092e5  ldr r3, [r2,#0x6c]
10843aac  010053e1  cmp r3, r1
10843ab0  6c108215  strne r1, [r2,#0x6c]
10843ab4  900190e5  ldr r0, [r0,#0x190]
10843ab8  2402d0e5  ldrb r0, [r0,#0x224]
10843abc  1eff2fe1  bx lr
