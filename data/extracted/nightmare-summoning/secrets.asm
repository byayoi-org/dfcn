; 《矮人要塞》召唤梦魇  |  秘密来源、领域匹配与学习
; Steam Windows x64  |  PE 基址 0x140000000  |  objdump -d -M intel --no-show-raw-insn
; 分段标题使用 RVA，范围含起点、不含终点。指令左侧为静态虚拟地址。
; 各段之间有省略，中文注释由分析者添加。说明见 ../../../docs/nightmare-summoning.zh-CN.md

; RVA 0xfb6f47..0xfb6f5e  将历史人物标记为神祇（DEITY）。
140fb6f47:  mov    QWORD PTR [rbp-0x50],rax
140fb6f4b:  cmp    DWORD PTR [rax+0xd0],0x0
140fb6f52:  jle    0x140fb6f5e
140fb6f54:  mov    rcx,QWORD PTR [rax+0xc8]
140fb6f5b:  or     BYTE PTR [rcx],0x4

; RVA 0xfb700a..0xfb701c  写入领域后调用 0x140c27d00。
140fb700a:  mov    QWORD PTR [r15+0x130],rax
140fb7011:  mov    QWORD PTR [rax],r12
140fb7014:  mov    rcx,r15
140fb7017:  call   0x140c27d00

; RVA 0xfd112b..0xfd1186  特殊恶魔候选。查找 HAS_ANY_UNIQUE_DEMON（位 93）及 CAN_LEARN（位 58）。
140fd112b:  mov    rdi,QWORD PTR [rsi]
140fd112e:  cmp    DWORD PTR [rdi+0x1b0],0xb
140fd1135:  jle    0x140fd1212
140fd113b:  mov    rax,QWORD PTR [rdi+0x1a8]
140fd1142:  test   BYTE PTR [rax+0xb],0x20
140fd1146:  je     0x140fd1212
140fd114c:  mov    rbx,QWORD PTR [rdi+0x178]
140fd1153:  mov    rdi,QWORD PTR [rdi+0x180]
140fd115a:  mov    r15d,ecx
140fd115d:  nop    DWORD PTR [rax]
140fd1160:  cmp    rbx,rdi
140fd1163:  jae    0x140fd1210
140fd1169:  mov    rax,QWORD PTR [rbx]
140fd116c:  cmp    DWORD PTR [rax+0x6b0],0x7
140fd1173:  jle    0x140fd1204
140fd1179:  mov    rax,QWORD PTR [rax+0x6a8]
140fd1180:  test   BYTE PTR [rax+0x7],0x4
140fd1184:  je     0x140fd1204

; RVA 0xfd1465..0xfd1486  从候选生物的 +0x160 处读取领域列表。
140fd1465:  mov    r14,QWORD PTR [rcx+rdi*8]
140fd1469:  test   r14,r14
140fd146c:  je     0x140fd14a1
140fd146e:  lea    rcx,[r14+0x160]
140fd1475:  mov    rax,QWORD PTR [rcx+0x8]
140fd1479:  sub    rax,QWORD PTR [rcx]
140fd147c:  lea    r12,[rip+0x1549e15]        # 0x14251b298
140fd1483:  sar    rax,1

; RVA 0xfd1755..0xfd1765  复制领域后同样调用 0x140c27d00。
140fd1755:  sar    r8,1
140fd1758:  call   0x140071a80
140fd175d:  mov    rcx,rsi
140fd1760:  call   0x140c27d00

; RVA 0xc27dbb..0xc27e44  来源类型为 SECRET（1）时调用虚表 +0x38，匹配后加入已知秘密。
140c27dbb:  mov    rcx,QWORD PTR [rip+0x18f856e]        # 0x142520330
140c27dc2:  mov    rax,QWORD PTR [rip+0x18f855f]        # 0x142520328
140c27dc9:  mov    QWORD PTR [rsp+0x28],rcx
140c27dce:  mov    QWORD PTR [rsp+0x88],rax
140c27dd6:  cmp    rax,rcx
140c27dd9:  jae    0x140c27f43
140c27ddf:  mov    rsi,QWORD PTR [rax]
140c27de2:  mov    QWORD PTR [rsp+0x20],rsi
140c27de7:  mov    r13,QWORD PTR [rsi+0x58]
140c27deb:  mov    r12,QWORD PTR [rsi+0x50]
140c27def:  mov    QWORD PTR [rsp+0x98],r13
140c27df7:  cmp    r12,r13
140c27dfa:  jae    0x140c27f2d
140c27e00:  mov    rbx,QWORD PTR [r12]
140c27e04:  mov    rcx,rbx
140c27e07:  mov    rax,QWORD PTR [rbx]
140c27e0a:  call   QWORD PTR [rax]
140c27e0c:  cmp    ax,0x1
140c27e10:  jne    0x140c27f24
140c27e16:  mov    rdx,QWORD PTR [rdi+0x130]
140c27e1d:  mov    rcx,rbx
140c27e20:  mov    rax,QWORD PTR [rbx]
140c27e23:  mov    rdx,QWORD PTR [rdx]
140c27e26:  call   QWORD PTR [rax+0x38]
140c27e29:  test   al,al
140c27e2b:  je     0x140c27f24
140c27e31:  mov    rdx,QWORD PTR [rdi+0x130]
140c27e38:  mov    rcx,rsi
140c27e3b:  mov    rdx,QWORD PTR [rdx+0x40]
140c27e3f:  call   0x1400bbc90

; RVA 0xc27ea5..0xc27efa  按 CE_CAN_DO_INTERACTION（0x16）指定的交互登记能力。
140c27ea5:  mov    rcx,QWORD PTR [rbx]
140c27ea8:  mov    rax,QWORD PTR [rcx]
140c27eab:  call   QWORD PTR [rax]
140c27ead:  cmp    ax,0x16
140c27eb1:  jne    0x140c27efa
140c27eb3:  mov    rdx,QWORD PTR [rbx]
140c27eb6:  lea    rcx,[rip+0x18f846b]        # 0x142520328
140c27ebd:  add    rdx,0x270
140c27ec4:  call   0x1406d4c40
140c27ec9:  mov    QWORD PTR [rsp+0x90],rax
140c27ed1:  test   rax,rax
140c27ed4:  je     0x140c27efa
140c27ed6:  mov    rcx,r13
140c27ed9:  call   0x140bdb470
140c27ede:  mov    rax,QWORD PTR [r13+0x130]
140c27ee5:  mov    rcx,QWORD PTR [rsp+0x90]
140c27eed:  mov    rdx,QWORD PTR [rax+0x48]
140c27ef1:  add    rdx,0x60
140c27ef5:  call   0x1400bbc90

; RVA 0xc777e0..0xc7782c  逐项匹配来源要求的全部领域。RCX 指向来源，RDX 指向待匹配的领域列表。
140c777e0:  mov    r8,QWORD PTR [rcx+0xd8]
140c777e7:  mov    r11,rdx
140c777ea:  mov    r9,QWORD PTR [rcx+0xe0]
140c777f1:  cmp    r8,r9
140c777f4:  jae    0x140c77829
140c777f6:  mov    rax,QWORD PTR [r11]
140c777f9:  movzx  r10d,WORD PTR [r8]
140c777fd:  mov    rdx,rax
140c77800:  mov    rcx,QWORD PTR [r11+0x8]
140c77804:  cmp    rax,rcx
140c77807:  jae    0x140c77826
140c77809:  cmp    WORD PTR [rax],r10w
140c7780d:  je     0x140c77815
140c7780f:  add    rax,0x2
140c77813:  jmp    0x140c77804
140c77815:  sub    rax,rdx
140c77818:  sar    rax,1
140c7781b:  cmp    eax,0xffffffff
140c7781e:  je     0x140c77826
140c77820:  add    r8,0x2
140c77824:  jmp    0x140c777f1
140c77826:  xor    al,al
140c77828:  ret
140c77829:  mov    al,0x1
140c7782b:  ret

; RVA 0xb6f70..0xb6fde  学习秘密时按交互 ID 查重。ECX 为 ID，RDX 为已有秘密列表，0xffffffff 表示未找到。
1400b6f70:  cmp    r15,r12
1400b6f73:  jae    0x1400b7455
1400b6f79:  movsxd rcx,DWORD PTR [r15]
1400b6f7c:  mov    rax,QWORD PTR [rip+0x24693a5]        # 0x142520328
1400b6f83:  mov    r13,QWORD PTR [rax+rcx*8]
1400b6f87:  mov    QWORD PTR [rsp+0x68],r13
1400b6f8c:  lea    r8,[rbx+0x1274]
1400b6f93:  mov    edx,DWORD PTR [rbx+0xc30]
1400b6f99:  lea    rcx,[rip+0x246bb78]        # 0x142522b18
1400b6fa0:  call   0x140b6de00
1400b6fa5:  mov    rdi,rax
1400b6fa8:  mov    QWORD PTR [rbp-0x28],rax
1400b6fac:  test   rax,rax
1400b6faf:  je     0x1400b7455
1400b6fb5:  mov    rbx,QWORD PTR [rax+0x130]
1400b6fbc:  test   rbx,rbx
1400b6fbf:  je     0x1400b6fde
1400b6fc1:  mov    rdx,QWORD PTR [rbx+0x40]
1400b6fc5:  test   rdx,rdx
1400b6fc8:  je     0x1400b702c
1400b6fca:  mov    ecx,DWORD PTR [r13+0x20]
1400b6fce:  call   0x1400bbbf0
1400b6fd3:  cmp    eax,0xffffffff
1400b6fd6:  jne    0x1400b7426
1400b6fdc:  jmp    0x1400b702c

; RVA 0xb70ae..0xb70ba  新秘密加入历史人物的已知秘密列表。
1400b70ae:  mov    rdx,QWORD PTR [rdx+0x40]
1400b70b2:  mov    rcx,r13
1400b70b5:  call   0x1400bbc90

; RVA 0xb7186..0xb71bc  记录学习事件，写入历史人物及秘密的 ID。
1400b7186:  call   0x14007ec90
1400b718b:  mov    ecx,DWORD PTR [rdi+0xe0]
1400b7191:  mov    DWORD PTR [rax+0x28],ecx
1400b7194:  mov    DWORD PTR [rax+0x30],esi
1400b7197:  mov    ecx,DWORD PTR [r13+0x20]
1400b719b:  mov    DWORD PTR [rax+0x34],ecx
1400b719e:  mov    ecx,DWORD PTR [rip+0x20b6fb0]        # 0x14216e154
1400b71a4:  mov    DWORD PTR [rax+0x8],ecx
1400b71a7:  mov    ecx,DWORD PTR [rip+0x22f9bab]        # 0x1423b0d58
1400b71ad:  mov    DWORD PTR [rax+0xc],ecx
1400b71b0:  mov    rdx,QWORD PTR [rax]
1400b71b3:  mov    rcx,rax
1400b71b6:  call   QWORD PTR [rdx+0x128]
