1084fe30  70402de9  stmdb sp!,{r4,r5,r6,lr}
1084fe34  0050a0e1  cpy r5, r0
1084fe38  e100d0e5  ldrb r0, [r0,#0xe1]
1084fe3c  0040a0e3  mov r4, #0x0
1084fe40  0a0050e3  cmp r0, #0xa
1084fe44  00f19f37  ldrcc pc, [pc,r0,lsl #0x2]
1084fe48  180000ea  b 0x1084feb0
1084fe74  0140a0e3  mov r4, #0x1
1084fe78  0c0000ea  b 0x1084feb0
1084fe7c  0240a0e3  mov r4, #0x2
1084fe80  0a0000ea  b 0x1084feb0
1084fe84  0340a0e3  mov r4, #0x3
1084fe88  080000ea  b 0x1084feb0
1084fe8c  0840a0e3  mov r4, #0x8
1084fe90  060000ea  b 0x1084feb0
1084fe94  0640a0e3  mov r4, #0x6
1084fe98  040000ea  b 0x1084feb0
1084fe9c  0740a0e3  mov r4, #0x7
1084fea0  020000ea  b 0x1084feb0
1084fea4  0440a0e3  mov r4, #0x4
1084fea8  000000ea  b 0x1084feb0
1084feac  0540a0e3  mov r4, #0x5
1084feb0  000195e5  ldr r0, [r5,#0x100]
1084feb4  ff1004e2  and r1, r4, #0xff
1084feb8  cbc5feeb  bl 0x108015ec
1084febc  000195e5  ldr r0, [r5,#0x100]
1084fec0  00f020e3  nop
1084fec4  cac5feeb  bl 0x108015f4
1084fec8  0100a0e3  mov r0, #0x1
1084fecc  00f020e3  nop
1084fed0  851a00eb  bl 0x108568ec
1084fed4  14109fe5  ldr r1, [0x1084fef0]
1084fed8  840084e0  add r0, r4, r4, lsl #0x1
1084fedc  801181e0  add r1, r1, r0, lsl #0x3
1084fee0  f40095e5  ldr r0, [r5,#0xf4]
1084fee4  081091e5  ldr r1, [r1,#0x8]
1084fee8  7040bde8  ldmia sp!,{r4,r5,r6,lr}
1084feec  8b0f00ea  b 0x10853d20
