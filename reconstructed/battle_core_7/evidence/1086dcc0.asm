1086dcc0  4a30d1e5  ldrb r3, [r1,#0x4a]
1086dcc4  0020a0e3  mov r2, #0x0
1086dcc8  1538c0e5  strb r3, [r0,#0x815]
1086dccc  02c080e0  add r12, r0, r2
1086dcd0  ecc7dce5  ldrb r12, [r12,#0x7ec]
1086dcd4  03005ce1  cmp r12, r3
1086dcd8  0400000a  beq 0x1086dcf0
1086dcdc  012082e2  add r2, r2, #0x1
1086dce0  ff2002e2  and r2, r2, #0xff
1086dce4  0a0052e3  cmp r2, #0xa
1086dce8  f7ffff3a  bcc 0x1086dccc
1086dcec  0a20a0e3  mov r2, #0xa
1086dcf0  1628c0e5  strb r2, [r0,#0x816]
1086dcf4  0000a0e1  cpy r0, r0
