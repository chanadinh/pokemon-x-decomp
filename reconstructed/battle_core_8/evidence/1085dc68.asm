1085dc68  10402de9  stmdb sp!,{r4,lr}
1085dc6c  000051e3  cmp r1, #0x0
1085dc70  0040a0e1  cpy r4, r0
1085dc74  c300d005  ldrbeq r0, [r0,#0xc3]
1085dc78  0a00000a  beq 0x1085dca8
1085dc7c  010051e3  cmp r1, #0x1
1085dc80  c200d005  ldrbeq r0, [r0,#0xc2]
1085dc84  0700000a  beq 0x1085dca8
1085dc88  020051e3  cmp r1, #0x2
1085dc8c  03005113  cmpne r1, #0x3
1085dc90  0500000a  beq 0x1085dcac
1085dc94  0020a0e3  mov r2, #0x0
1085dc98  0210a0e1  cpy r1, r2
1085dc9c  0200a0e1  cpy r0, r2
1085dca0  bb89feeb  bl 0x10800394
1085dca4  c200d4e5  ldrb r0, [r4,#0xc2]
1085dca8  1080bde8  ldmia sp!,{r4,pc}
1085dcac  1800d4e5  ldrb r0, [r4,#0x18]
1085dcb0  030051e3  cmp r1, #0x3
1085dcb4  c210d405  ldrbeq r1, [r4,#0xc2]
1085dcb8  c310d415  ldrbne r1, [r4,#0xc3]
1085dcbc  010050e3  cmp r0, #0x1
1085dcc0  02005013  cmpne r0, #0x2
1085dcc4  0200000a  beq 0x1085dcd4
1085dcc8  040050e3  cmp r0, #0x4
1085dccc  0100a011  cpyne r0, r1
1085dcd0  f4ffff1a  bne 0x1085dca8
1085dcd4  000094e5  ldr r0, [r4,#0x0]
1085dcd8  1040bde8  ldmia sp!,{r4,lr}
1085dcdc  0120a0e3  mov r2, #0x1
1085dce0  0000a0e1  cpy r0, r0
