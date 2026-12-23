108c76b0  f84f2de9  stmdb sp!,{r3,r4,r5,r6,r7,r8,r9,r10,r11,lr}
108c76b4  0060a0e1  cpy r6, r0
108c76b8  0190a0e1  cpy r9, r1
108c76bc  0270a0e1  cpy r7, r2
108c76c0  100090e5  ldr r0, [r0,#0x10]
108c76c4  0000d0e5  ldrb r0, [r0,#0x0]
108c76c8  030050e3  cmp r0, #0x3
108c76cc  6300001a  bne 0x108c7860
108c76d0  19a0d9e5  ldrb r10, [r9,#0x19]
108c76d4  cc819fe5  ldr r8, [0x108c78a8]
108c76d8  00b0a0e3  mov r11, #0x0
108c76dc  0d40a0e1  cpy r4, sp
108c76e0  0b50a0e1  cpy r5, r11
108c76e4  00b0cde5  strb r11, [sp,#0x0]
108c76e8  0500d8e7  ldrb r0, [r8,r5]
108c76ec  00005ae1  cmp r10, r0
108c76f0  051080e2  add r1, r0, #0x5
108c76f4  ff0001e2  and r0, r1, #0xff
108c76f8  0a005021  cmpcs r0, r10
108c76fc  0800002a  bcs 0x108c7724
108c7700  010085e2  add r0, r5, #0x1
108c7704  ff5000e2  and r5, r0, #0xff
108c7708  040055e3  cmp r5, #0x4
108c770c  f5ffff3a  bcc 0x108c76e8
108c7710  0020a0e3  mov r2, #0x0
108c7714  0210a0e1  cpy r1, r2
108c7718  0200a0e1  cpy r0, r2
108c771c  1ce3fceb  bl 0x10800394
108c7720  0b50a0e1  cpy r5, r11
108c7724  00b0c4e5  strb r11, [r4,#0x0]
108c7728  0510d8e7  ldrb r1, [r8,r5]
108c772c  01105ae0  subs r1, r10, r1
108c7730  0400005a  bpl 0x108c7748
108c7734  0020a0e3  mov r2, #0x0
108c7738  0210a0e1  cpy r1, r2
108c773c  0200a0e1  cpy r0, r2
108c7740  13e3fceb  bl 0x10800394
108c7744  0010a0e3  mov r1, #0x0
108c7748  1508d6e5  ldrb r0, [r6,#0x815]
108c774c  0320a0e3  mov r2, #0x3
108c7750  000055e1  cmp r5, r0
108c7754  0400000a  beq 0x108c776c
108c7758  023080e2  add r3, r0, #0x2
108c775c  03c003e2  and r12, r3, #0x3
108c7760  05005ce1  cmp r12, r5
108c7764  0530a0e1  cpy r3, r5
108c7768  3d00001a  bne 0x108c7864
108c776c  050050e1  cmp r0, r5
108c7770  0180a0e3  mov r8, #0x1
108c7774  0000000a  beq 0x108c777c
108c7778  0020c4e5  strb r2, [r4,#0x0]
108c777c  0000d4e5  ldrb r0, [r4,#0x0]
108c7780  010080e0  add r0, r0, r1
108c7784  0000c4e5  strb r0, [r4,#0x0]
108c7788  ff0000e2  and r0, r0, #0xff
108c778c  060050e3  cmp r0, #0x6
108c7790  0500003a  bcc 0x108c77ac
108c7794  0020a0e3  mov r2, #0x0
108c7798  0210a0e1  cpy r1, r2
108c779c  0200a0e1  cpy r0, r2
108c77a0  fbe2fceb  bl 0x10800394
108c77a4  0500a0e3  mov r0, #0x5
108c77a8  0000c4e5  strb r0, [r4,#0x0]
108c77ac  0020dde5  ldrb r2, [sp,#0x0]
108c77b0  100096e5  ldr r0, [r6,#0x10]
108c77b4  000058e3  cmp r8, #0x0
108c77b8  bc10d9e1  ldrh r1, [r9,#0xc]
108c77bc  630f8012  addne r0, r0, #0x18c
108c77c0  022182e0  add r2, r2, r2, lsl #0x2
108c77c4  720f8002  addeq r0, r0, #0x1c8
108c77c8  822080e0  add r2, r0, r2, lsl #0x1
108c77cc  000057e3  cmp r7, #0x0
108c77d0  b010c2e1  strh r1, [r2,#0x0]
108c77d4  0020dde5  ldrb r2, [sp,#0x0]
108c77d8  5311d9e5  ldrb r1, [r9,#0x153]
108c77dc  022182e0  add r2, r2, r2, lsl #0x2
108c77e0  822080e0  add r2, r0, r2, lsl #0x1
108c77e4  b210c2e1  strh r1, [r2,#0x2]
108c77e8  2100000a  beq 0x108c7874
108c77ec  001097e5  ldr r1, [r7,#0x0]
108c77f0  1f005ae3  cmp r10, #0x1f
108c77f4  1920d1e5  ldrb r2, [r1,#0x19]
108c77f8  1f005213  cmpne r2, #0x1f
108c77fc  0700000a  beq 0x108c7820
108c7800  0c005ae3  cmp r10, #0xc
108c7804  0130a023  movcs r3, #0x1
108c7808  0030a033  movcc r3, #0x0
108c780c  0c0052e3  cmp r2, #0xc
108c7810  0120a023  movcs r2, #0x1
108c7814  0020a033  movcc r2, #0x0
108c7818  020053e1  cmp r3, r2
108c781c  1400000a  beq 0x108c7874
108c7820  0020dde5  ldrb r2, [sp,#0x0]
108c7824  bc10d1e1  ldrh r1, [r1,#0xc]
108c7828  022182e0  add r2, r2, r2, lsl #0x2
108c782c  822080e0  add r2, r0, r2, lsl #0x1
108c7830  b610c2e1  strh r1, [r2,#0x6]
108c7834  0020dde5  ldrb r2, [sp,#0x0]
108c7838  001097e5  ldr r1, [r7,#0x0]
108c783c  022182e0  add r2, r2, r2, lsl #0x2
108c7840  5311d1e5  ldrb r1, [r1,#0x153]
108c7844  822080e0  add r2, r0, r2, lsl #0x1
108c7848  b810c2e1  strh r1, [r2,#0x8]
108c784c  0020dde5  ldrb r2, [sp,#0x0]
108c7850  b410d7e1  ldrh r1, [r7,#0x4]
108c7854  022182e0  add r2, r2, r2, lsl #0x2
108c7858  820080e0  add r0, r0, r2, lsl #0x1
108c785c  b410c0e1  strh r1, [r0,#0x4]
108c7860  f88fbde8  ldmia sp!,{r3,r4,r5,r6,r7,r8,r9,r10,r11,pc}
108c7864  020053e3  cmp r3, #0x2
108c7868  0080a0e3  mov r8, #0x0
108c786c  c2ffff3a  bcc 0x108c777c
108c7870  c0ffffea  b 0x108c7778
108c7874  0010dde5  ldrb r1, [sp,#0x0]
108c7878  011181e0  add r1, r1, r1, lsl #0x2
108c787c  811080e0  add r1, r0, r1, lsl #0x1
108c7880  b6b0c1e1  strh r11, [r1,#0x6]
108c7884  0010dde5  ldrb r1, [sp,#0x0]
108c7888  011181e0  add r1, r1, r1, lsl #0x2
108c788c  811080e0  add r1, r0, r1, lsl #0x1
108c7890  b8b0c1e1  strh r11, [r1,#0x8]
108c7894  0010dde5  ldrb r1, [sp,#0x0]
108c7898  011181e0  add r1, r1, r1, lsl #0x2
108c789c  810080e0  add r0, r0, r1, lsl #0x1
108c78a0  b4b0c0e1  strh r11, [r0,#0x4]
108c78a4  f88fbde8  ldmia sp!,{r3,r4,r5,r6,r7,r8,r9,r10,r11,pc}
