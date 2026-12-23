108ccb84  10402de9  stmdb sp!,{r4,lr}
108ccb88  0040a0e1  cpy r4, r0
108ccb8c  340090e5  ldr r0, [r0,#0x34]
108ccb90  000050e3  cmp r0, #0x0
108ccb94  0200000a  beq 0x108ccba4
108ccb98  001090e5  ldr r1, [r0,#0x0]
108ccb9c  041091e5  ldr r1, [r1,#0x4]
108ccba0  31ff2fe1  blx r1
108ccba4  380094e5  ldr r0, [r4,#0x38]
108ccba8  000050e3  cmp r0, #0x0
108ccbac  0200000a  beq 0x108ccbbc
108ccbb0  001090e5  ldr r1, [r0,#0x0]
108ccbb4  041091e5  ldr r1, [r1,#0x4]
108ccbb8  31ff2fe1  blx r1
108ccbbc  3c0094e5  ldr r0, [r4,#0x3c]
108ccbc0  000050e3  cmp r0, #0x0
108ccbc4  0300000a  beq 0x108ccbd8
108ccbc8  001090e5  ldr r1, [r0,#0x0]
108ccbcc  041091e5  ldr r1, [r1,#0x4]
108ccbd0  1040bde8  ldmia sp!,{r4,lr}
108ccbd4  11ff2fe1  bx r1
108ccbd8  1080bde8  ldmia sp!,{r4,pc}
