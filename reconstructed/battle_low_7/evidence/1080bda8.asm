1080bda8  70402de9  stmdb sp!,{r4,r5,r6,lr}
1080bdac  0040a0e1  cpy r4, r0
1080bdb0  0150a0e1  cpy r5, r1
1080bdb4  300090e5  ldr r0, [r0,#0x30]
1080bdb8  84109fe5  ldr r1, [0x1080be44]
1080bdbc  010050e1  cmp r0, r1
1080bdc0  34009405  ldreq r0, [r4,#0x34]
1080bdc4  00005003  cmpeq r0, #0x0
1080bdc8  1900000a  beq 0x1080be34
1080bdcc  000095e5  ldr r0, [r5,#0x0]
1080bdd0  000050e3  cmp r0, #0x0
1080bdd4  0200000a  beq 0x1080bde4
1080bdd8  010050e3  cmp r0, #0x1
1080bddc  1600001a  bne 0x1080be3c
1080bde0  0e0000ea  b 0x1080be20
1080bde4  002092e5  ldr r2, [r2,#0x0]
1080bde8  000094e5  ldr r0, [r4,#0x0]
1080bdec  081094e5  ldr r1, [r4,#0x8]
1080bdf0  ff2002e2  and r2, r2, #0xff
1080bdf4  da9c01eb  bl 0x10873164
1080bdf8  c8c094e5  ldr r12, [r4,#0xc8]
1080bdfc  0130a0e3  mov r3, #0x1
1080be00  0020a0e1  cpy r2, r0
1080be04  0310a0e1  cpy r1, r3
1080be08  0c00a0e1  cpy r0, r12
1080be0c  20a301eb  bl 0x10874a94
1080be10  000095e5  ldr r0, [r5,#0x0]
1080be14  010080e2  add r0, r0, #0x1
1080be18  000085e5  str r0, [r5,#0x0]
1080be1c  060000ea  b 0x1080be3c
1080be20  c80094e5  ldr r0, [r4,#0xc8]
1080be24  12a301eb  bl 0x10874a74
1080be28  000050e3  cmp r0, #0x0
1080be2c  00f020e3  nop
1080be30  0100000a  beq 0x1080be3c
1080be34  0100a0e3  mov r0, #0x1
1080be38  7080bde8  ldmia sp!,{r4,r5,r6,pc}
1080be3c  0000a0e3  mov r0, #0x0
1080be40  7080bde8  ldmia sp!,{r4,r5,r6,pc}
