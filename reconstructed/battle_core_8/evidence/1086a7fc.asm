1086a7fc  00c0a0e1  cpy r12, r0
1086a800  f0002de9  stmdb sp!,{r4,r5,r6,r7}
1086a804  016a8ce2  add r6, r12, #0x1000
1086a808  0200a0e1  cpy r0, r2
1086a80c  8c40d6e5  ldrb r4, [r6,#0x8c]
1086a810  0050e0e3  mvn r5, #0x0
1086a814  0530a0e1  cpy r3, r5
1086a818  000054e1  cmp r4, r0
1086a81c  090000da  ble 0x1086a848
1086a820  00728ce0  add r7, r12, r0, lsl #0x4
1086a824  017a87e2  add r7, r7, #0x1000
1086a828  bc7087e2  add r7, r7, #0xbc
1086a82c  010057e1  cmp r7, r1
1086a830  0100001a  bne 0x1086a83c
1086a834  0030a0e1  cpy r3, r0
1086a838  020000ea  b 0x1086a848
1086a83c  010080e2  add r0, r0, #0x1
1086a840  000054e1  cmp r4, r0
1086a844  f5ffffca  bgt 0x1086a820
1086a848  0200a0e1  cpy r0, r2
1086a84c  000054e1  cmp r4, r0
1086a850  070000da  ble 0x1086a874
1086a854  00228ce0  add r2, r12, r0, lsl #0x4
1086a858  012a82e2  add r2, r2, #0x1000
1086a85c  c920d2e5  ldrb r2, [r2,#0xc9]
1086a860  000052e3  cmp r2, #0x0
1086a864  2100000a  beq 0x1086a8f0
1086a868  010080e2  add r0, r0, #0x1
1086a86c  000054e1  cmp r4, r0
1086a870  f7ffffca  bgt 0x1086a854
1086a874  000053e3  cmp r3, #0x0
1086a878  000055a3  cmpge r5, #0x0
1086a87c  050053a1  cmpge r3, r5
1086a880  0000e0d3  mvnle r0, #0x0
1086a884  170000da  ble 0x1086a8e8
1086a888  040a91ec  vldmia r1, {s0,s1,s2,s3}
1086a88c  7f0f86e2  add r0, r6, #0x1fc
1086a890  052043e0  sub r2, r3, r5
1086a894  000052e3  cmp r2, #0x0
1086a898  040a80ec  vstmia r0, {s0,s1,s2,s3}
1086a89c  0000a0c3  movgt r0, #0x0
1086a8a0  090000da  ble 0x1086a8cc
1086a8a4  001083e0  add r1, r3, r0
1086a8a8  012052e2  subs r2, r2, #0x1
1086a8ac  01128ce0  add r1, r12, r1, lsl #0x4
1086a8b0  011a81e2  add r1, r1, #0x1000
1086a8b4  ac4081e2  add r4, r1, #0xac
1086a8b8  bc1081e2  add r1, r1, #0xbc
1086a8bc  040a94ec  vldmia r4, {s0,s1,s2,s3}
1086a8c0  010040e2  sub r0, r0, #0x1
1086a8c4  040a81ec  vstmia r1, {s0,s1,s2,s3}
1086a8c8  f5ffff1a  bne 0x1086a8a4
1086a8cc  7f6f86e2  add r6, r6, #0x1fc
1086a8d0  05c28ce0  add r12, r12, r5, lsl #0x4
1086a8d4  0f0096e8  ldmia r6,{r0,r1,r2,r3}
1086a8d8  01ca8ce2  add r12, r12, #0x1000
1086a8dc  bcc08ce2  add r12, r12, #0xbc
1086a8e0  0f008ce8  stmia r12,{r0,r1,r2,r3}
1086a8e4  0500a0e1  cpy r0, r5
1086a8e8  f000bde8  ldmia sp!,{r4,r5,r6,r7}
1086a8ec  1eff2fe1  bx lr
1086a8f0  0050a0e1  cpy r5, r0
1086a8f4  deffffea  b 0x1086a874
