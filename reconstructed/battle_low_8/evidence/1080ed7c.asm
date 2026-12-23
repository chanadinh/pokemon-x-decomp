1080ed7c  70402de9  stmdb sp!,{r4,r5,r6,lr}
1080ed80  0040a0e1  cpy r4, r0
1080ed84  0150a0e1  cpy r5, r1
1080ed88  001091e5  ldr r1, [r1,#0x0]
1080ed8c  000092e5  ldr r0, [r2,#0x0]
1080ed90  000051e3  cmp r1, #0x0
1080ed94  ff6000e2  and r6, r0, #0xff
1080ed98  0400000a  beq 0x1080edb0
1080ed9c  010051e3  cmp r1, #0x1
1080eda0  1600000a  beq 0x1080ee00
1080eda4  020051e3  cmp r1, #0x2
1080eda8  2900001a  bne 0x1080ee54
1080edac  210000ea  b 0x1080ee38
1080edb0  042092e5  ldr r2, [r2,#0x4]
1080edb4  401094e5  ldr r1, [r4,#0x40]
1080edb8  050056e3  cmp r6, #0x5
1080edbc  7220ffe6  uxth r2, r2
1080edc0  0100c1e5  strb r0, [r1,#0x1]
1080edc4  042081e5  str r2, [r1,#0x4]
1080edc8  0200002a  bcs 0x1080edd8
1080edcc  c80094e5  ldr r0, [r4,#0xc8]
1080edd0  0610a0e1  cpy r1, r6
1080edd4  3eb500eb  bl 0x1083c2d4
1080edd8  7c109fe5  ldr r1, [0x1080ee5c]
1080eddc  300094e5  ldr r0, [r4,#0x30]
1080ede0  010050e1  cmp r0, r1
1080ede4  34009405  ldreq r0, [r4,#0x34]
1080ede8  00005003  cmpeq r0, #0x0
1080edec  1600000a  beq 0x1080ee4c
1080edf0  000095e5  ldr r0, [r5,#0x0]
1080edf4  010080e2  add r0, r0, #0x1
1080edf8  000085e5  str r0, [r5,#0x0]
1080edfc  140000ea  b 0x1080ee54
1080ee00  c80094e5  ldr r0, [r4,#0xc8]
1080ee04  9acc00eb  bl 0x10842074
1080ee08  000050e3  cmp r0, #0x0
1080ee0c  00f020e3  nop
1080ee10  0f00000a  beq 0x1080ee54
1080ee14  44009fe5  ldr r0, [0x1080ee60]
1080ee18  0020a0e3  mov r2, #0x0
1080ee1c  060180e0  add r0, r0, r6, lsl #0x2
1080ee20  b010d0e1  ldrh r1, [r0,#0x0]
1080ee24  c80094e5  ldr r0, [r4,#0xc8]
1080ee28  628d01eb  bl 0x108723b8
1080ee2c  00f020e3  nop
1080ee30  00f020e3  nop
1080ee34  edffffea  b 0x1080edf0
1080ee38  c80094e5  ldr r0, [r4,#0xc8]
1080ee3c  709701eb  bl 0x10874c04
1080ee40  000050e3  cmp r0, #0x0
1080ee44  00f020e3  nop
1080ee48  0100000a  beq 0x1080ee54
1080ee4c  0100a0e3  mov r0, #0x1
1080ee50  7080bde8  ldmia sp!,{r4,r5,r6,pc}
1080ee54  0000a0e3  mov r0, #0x0
1080ee58  7080bde8  ldmia sp!,{r4,r5,r6,pc}
