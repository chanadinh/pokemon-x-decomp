108a08f0  f04f2de9  stmdb sp!,{r4,r5,r6,r7,r8,r9,r10,r11,lr}
108a08f4  0cd04de2  sub sp, sp, #0xc
108a08f8  0040a0e1  cpy r4, r0
108a08fc  0150a0e1  cpy r5, r1
108a0900  d8f4feeb  bl 0x1085dc68
108a0904  082094e5  ldr r2, [r4,#0x8]
108a0908  0010a0e1  cpy r1, r0
108a090c  0200a0e1  cpy r0, r2
108a0910  af3fffeb  bl 0x108707d4
108a0914  010055e3  cmp r5, #0x1
108a0918  03005513  cmpne r5, #0x3
108a091c  0040a0e1  cpy r4, r0
108a0920  1110a0e3  mov r1, #0x11
108a0924  0b00000a  beq 0x108a0958
108a0928  bc4effeb  bl 0x10874420
108a092c  ff9000e2  and r9, r0, #0xff
108a0930  170059e3  cmp r9, #0x17
108a0934  2a005913  cmpne r9, #0x2a
108a0938  47005913  cmpne r9, #0x47
108a093c  2500000a  beq 0x108a09d8
108a0940  1900d4e5  ldrb r0, [r4,#0x19]
108a0944  98109fe5  ldr r1, [0x108a09e4]
108a0948  0000d1e7  ldrb r0, [r1,r0]
108a094c  000050e3  cmp r0, #0x0
108a0950  0500000a  beq 0x108a096c
108a0954  1f0000ea  b 0x108a09d8
108a0958  00f020e3  nop
108a095c  af4effeb  bl 0x10874420
108a0960  0cd08de2  add sp, sp, #0xc
108a0964  ff0000e2  and r0, r0, #0xff
108a0968  f08fbde8  ldmia sp!,{r4,r5,r6,r7,r8,r9,r10,r11,pc}
108a096c  74009fe5  ldr r0, [0x108a09e8]
108a0970  0050a0e3  mov r5, #0x0
108a0974  0db0a0e1  cpy r11, sp
108a0978  04a08de2  add r10, sp, #0x4
108a097c  000090e5  ldr r0, [r0,#0x0]
108a0980  00008de5  str r0, [sp,#0x0]
108a0984  bc60d4e1  ldrh r6, [r4,#0xc]
108a0988  5371d4e5  ldrb r7, [r4,#0x153]
108a098c  0540a0e1  cpy r4, r5
108a0990  0480dbe7  ldrb r8, [r11,r4]
108a0994  7600ffe6  uxth r0, r6
108a0998  ff1007e2  and r1, r7, #0xff
108a099c  7e80fdeb  bl 0x10800b9c
108a09a0  0800a0e1  cpy r0, r8
108a09a4  00f020e3  nop
108a09a8  7d80fdeb  bl 0x10800ba4
108a09ac  ff0010e2  ands r0, r0, #0xff
108a09b0  0500ca17  strbne r0, [r10,r5]
108a09b4  01508512  addne r5, r5, #0x1
108a09b8  014084e2  add r4, r4, #0x1
108a09bc  030054e3  cmp r4, #0x3
108a09c0  f2ffff3a  bcc 0x108a0990
108a09c4  000055e3  cmp r5, #0x0
108a09c8  0200000a  beq 0x108a09d8
108a09cc  0500a0e1  cpy r0, r5
108a09d0  ab7efdeb  bl 0x10800484
108a09d4  0090dae7  ldrb r9, [r10,r0]
108a09d8  0cd08de2  add sp, sp, #0xc
108a09dc  0900a0e1  cpy r0, r9
108a09e0  f08fbde8  ldmia sp!,{r4,r5,r6,r7,r8,r9,r10,r11,pc}
