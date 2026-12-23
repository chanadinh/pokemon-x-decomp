108c9b28  30002de9  stmdb sp!,{r4,r5}
108c9b2c  002090e5  ldr r2, [r0,#0x0]
108c9b30  58409fe5  ldr r4, [0x108c9b90]
108c9b34  0230a0e1  cpy r3, r2
108c9b38  012042e2  sub r2, r2, #0x1
108c9b3c  000052e3  cmp r2, #0x0
108c9b40  0420a0b1  cpylt r2, r4
108c9b44  020053e1  cmp r3, r2
108c9b48  0d00000a  beq 0x108c9b84
108c9b4c  82c180e0  add r12, r0, r2, lsl #0x3
108c9b50  b850dce1  ldrh r5, [r12,#0x8]
108c9b54  000055e3  cmp r5, #0x0
108c9b58  0900000a  beq 0x108c9b84
108c9b5c  0b50dce5  ldrb r5, [r12,#0xb]
108c9b60  000055e3  cmp r5, #0x0
108c9b64  f3ffff0a  beq 0x108c9b38
108c9b68  04c09ce5  ldr r12, [r12,#0x4]
108c9b6c  01005ce1  cmp r12, r1
108c9b70  f0ffff1a  bne 0x108c9b38
108c9b74  820180e0  add r0, r0, r2, lsl #0x3
108c9b78  b800d0e1  ldrh r0, [r0,#0x8]
108c9b7c  3000bde8  ldmia sp!,{r4,r5}
108c9b80  1eff2fe1  bx lr
108c9b84  3000bde8  ldmia sp!,{r4,r5}
108c9b88  0000a0e3  mov r0, #0x0
108c9b8c  1eff2fe1  bx lr
