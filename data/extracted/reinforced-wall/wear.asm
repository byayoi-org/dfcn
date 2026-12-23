; 《矮人要塞》加固城墙  |  冲车、武器直击与单件磨损
; Steam Windows x64  |  PE 基址 0x140000000  |  objdump -d -M intel --no-show-raw-insn
; 标题标注首条指令的 RVA，指令左侧为静态虚拟地址。中文注释由分析者添加。
; 仅摘录相关分支，说明见 ../../../docs/reinforced-wall.zh-CN.md

; RVA 0x1518a4d  冲车命中时遍历同格埋入物。0x30D40 为 200,000，0xF4240 为 1,000,000。r14b 非零时跳过拆墙。
141518a4d:  call   0x140a63010
141518a52:  test   rax,rax
141518a55:  je     0x141518a68
141518a57:  test   BYTE PTR [rax+0x10],0x4
141518a5b:  movzx  r12d,r12b
141518a5f:  mov    eax,0x1
141518a64:  cmovne r12d,eax
141518a68:  lea    rcx,[rip+0xef5859]        # 0x14240e2c8
141518a6f:  call   0x140070410
141518a74:  mov    rsi,rax
141518a77:  sub    esi,0x1
141518a7a:  js     0x141518b32
141518a80:  movsxd rdi,esi
141518a83:  movzx  r15d,WORD PTR [rsp+0x70]
141518a89:  nop    DWORD PTR [rax+0x0]
141518a90:  mov    rdx,rdi
141518a93:  lea    rcx,[rip+0xef582e]        # 0x14240e2c8
141518a9a:  call   0x1400707e0
141518a9f:  mov    rcx,QWORD PTR [rax]
141518aa2:  test   DWORD PTR [rcx+0x10],0x400
141518aa9:  je     0x141518b16
141518aab:  mov    rdx,rdi
141518aae:  lea    rcx,[rip+0xef5813]        # 0x14240e2c8
141518ab5:  call   0x1400707e0
141518aba:  mov    rbx,QWORD PTR [rax]
141518abd:  cmp    WORD PTR [rbx+0x8],r13w
141518ac2:  jne    0x141518b16
141518ac4:  cmp    WORD PTR [rbx+0xa],r15w
141518ac9:  jne    0x141518b16
141518acb:  movzx  eax,WORD PTR [rbp-0x80]
141518acf:  cmp    WORD PTR [rbx+0xc],ax
141518ad3:  jne    0x141518b16
141518ad5:  mov    rax,QWORD PTR [rbx]
141518ad8:  mov    rcx,rbx
141518adb:  call   QWORD PTR [rax+0x1d8]
141518ae1:  mov    rax,QWORD PTR [rbx]
141518ae4:  mov    r10,QWORD PTR [rax+0x3d8]
141518aeb:  mov    edx,0x30d40
141518af0:  test   r12b,r12b
141518af3:  mov    eax,0xf4240
141518af8:  cmove  edx,eax
141518afb:  xor    r9d,r9d
141518afe:  xor    r8d,r8d
141518b01:  mov    rcx,rbx
141518b04:  call   r10
141518b07:  movzx  r14d,r14b
141518b0b:  test   al,al
141518b0d:  mov    eax,0x1
141518b12:  cmove  r14d,eax
141518b16:  dec    rdi
141518b19:  sub    esi,0x1
141518b1c:  jns    0x141518a90
141518b22:  test   r14b,r14b
141518b25:  mov    r15,QWORD PTR [rbp+0xa30]
141518b2c:  jne    0x141518d94
141518b32:  mov    rax,QWORD PTR [rbp-0x68]
141518b36:  mov    ecx,0x400
141518b3b:  or     WORD PTR [rax+0x18],cx
141518b3f:  movzx  eax,WORD PTR [r15+0xac]
141518b47:  mov    WORD PTR [rsp+0x30],ax
141518b4c:  movzx  eax,WORD PTR [r15+0xaa]
141518b54:  mov    WORD PTR [rsp+0x28],ax
141518b59:  movzx  eax,WORD PTR [r15+0xa8]
141518b61:  mov    WORD PTR [rsp+0x20],ax
141518b66:  movzx  esi,WORD PTR [rbp-0x80]
141518b6a:  movzx  r9d,si
141518b6e:  movzx  r12d,WORD PTR [rsp+0x70]
141518b74:  movzx  r8d,r12w
141518b78:  movzx  edx,r13w
141518b7c:  lea    rcx,[rip+0xee17cd]        # 0x1423fa350
141518b83:  call   0x1414d2b80

; RVA 0x151bf91  直接拆墙收集候选，从中选一件。第五参数放在 [rsp+0x20]。加固标志使正磨损折半，最小值为 1，破损标志写入 bl。
14151bf91:  call   0x140a63010
14151bf96:  mov    ecx,0x1
14151bf9b:  test   rax,rax
14151bf9e:  je     0x14151bfae
14151bfa0:  test   BYTE PTR [rax+0x10],0x4
14151bfa4:  movzx  edi,dil
14151bfa8:  cmovne edi,ecx
14151bfab:  mov    DWORD PTR [rbp-0x18],edi
14151bfae:  lea    rcx,[rbp+0x358]
14151bfb5:  call   0x1400670c0
14151bfba:  nop
14151bfbb:  lea    rcx,[rip+0xef2306]        # 0x14240e2c8
14151bfc2:  call   0x140070410
14151bfc7:  mov    rdi,rax
14151bfca:  sub    edi,0x1
14151bfcd:  js     0x14151c049
14151bfcf:  movsxd rbx,edi
14151bfd2:  mov    r15d,0x400
14151bfd8:  nop    DWORD PTR [rax+rax*1+0x0]
14151bfe0:  mov    rdx,rbx
14151bfe3:  lea    rcx,[rip+0xef22de]        # 0x14240e2c8
14151bfea:  call   0x1400707e0
14151bfef:  mov    rcx,QWORD PTR [rax]
14151bff2:  test   DWORD PTR [rcx+0x10],r15d
14151bff6:  je     0x14151c038
14151bff8:  mov    rdx,rbx
14151bffb:  lea    rcx,[rip+0xef22c6]        # 0x14240e2c8
14151c002:  call   0x1400707e0
14151c007:  mov    rcx,QWORD PTR [rax]
14151c00a:  mov    QWORD PTR [rbp+0x300],rcx
14151c011:  cmp    WORD PTR [rcx+0x8],si
14151c015:  jne    0x14151c038
14151c017:  cmp    WORD PTR [rcx+0xa],r14w
14151c01c:  jne    0x14151c038
14151c01e:  cmp    WORD PTR [rcx+0xc],r12w
14151c023:  jne    0x14151c038
14151c025:  lea    rdx,[rbp+0x300]
14151c02c:  lea    rcx,[rbp+0x358]
14151c033:  call   0x1400baf40
14151c038:  dec    rbx
14151c03b:  sub    edi,0x1
14151c03e:  jns    0x14151bfe0
14151c040:  mov    r15,QWORD PTR [rbp+0xa30]
14151c047:  xor    bl,bl
14151c049:  lea    rcx,[rbp+0x358]
14151c050:  call   0x140070410
14151c055:  test   rax,rax
14151c058:  je     0x14151c2eb
14151c05e:  lea    rcx,[rbp+0x358]
14151c065:  call   0x140070410
14151c06a:  mov    rcx,rax
14151c06d:  call   0x1400734f0
14151c072:  movsxd rdx,eax
14151c075:  lea    rcx,[rbp+0x358]
14151c07c:  call   0x1400707e0
14151c081:  mov    rdi,QWORD PTR [rax]
14151c084:  mov    rax,QWORD PTR [rdi]
14151c087:  mov    rcx,rdi
14151c08a:  call   QWORD PTR [rax+0x1d8]
14151c090:  mov    WORD PTR [rsp+0x74],ax
14151c095:  mov    eax,0xffffffff
14151c09a:  mov    r8d,eax
14151c09d:  mov    ecx,DWORD PTR [rip+0xea6e79]        # 0x1423c2f1c
14151c0a3:  mov    DWORD PTR [rsp+0x20],ecx
14151c0a7:  mov    r9d,eax
14151c0aa:  mov    rdx,rdi
14151c0ad:  mov    rcx,r15
14151c0b0:  call   0x140ce5580
14151c0b5:  mov    edx,eax
14151c0b7:  test   eax,eax
14151c0b9:  jle    0x14151c150
14151c0bf:  cmp    BYTE PTR [rbp-0x18],0x0
14151c0c3:  je     0x14151c0d7
14151c0c5:  cdq
14151c0c6:  sub    eax,edx
14151c0c8:  sar    eax,1
14151c0ca:  mov    edx,eax
14151c0cc:  cmp    eax,0x1
14151c0cf:  mov    eax,0x1
14151c0d4:  cmovl  edx,eax
14151c0d7:  mov    rax,QWORD PTR [rdi]
14151c0da:  mov    r10,QWORD PTR [rax+0x3d8]
14151c0e1:  xor    r9d,r9d
14151c0e4:  xor    r8d,r8d
14151c0e7:  mov    rcx,rdi
14151c0ea:  call   r10
14151c0ed:  test   al,al
14151c0ef:  je     0x14151c0f9
14151c0f1:  mov    bl,0x1
14151c0f3:  mov    BYTE PTR [rsp+0x78],bl
14151c0f7:  jmp    0x14151c150

; RVA 0x151c150  把破损标志转入 edi，随后可能经过画面效果分支。
14151c150:  mov    rcx,r15
14151c153:  call   0x140662ee0
14151c158:  mov    DWORD PTR [rax],0xf
14151c15e:  mov    DWORD PTR [rax+0x8],0xa
14151c165:  movzx  edi,bl
14151c168:  cmp    BYTE PTR [rsp+0x78],0x0
14151c16d:  je     0x14151c2e0

; RVA 0x151c2e0  非空列表按破损标志分支。空列表从 0x14151C2EB 进入。0x14151C339 与冲车调用同一个拆墙函数。
14151c2e0:  test   dil,dil
14151c2e3:  je     0x14151c622
14151c2e9:  jmp    0x14151c300
14151c2eb:  mov    rcx,r15
14151c2ee:  call   0x140662ee0
14151c2f3:  mov    DWORD PTR [rax],0xf
14151c2f9:  mov    DWORD PTR [rax+0x8],0xa
14151c300:  movzx  eax,WORD PTR [r15+0xac]
14151c308:  mov    WORD PTR [rsp+0x30],ax
14151c30d:  movzx  eax,WORD PTR [r15+0xaa]
14151c315:  mov    WORD PTR [rsp+0x28],ax
14151c31a:  movzx  eax,WORD PTR [r15+0xa8]
14151c322:  mov    WORD PTR [rsp+0x20],ax
14151c327:  movzx  r9d,r12w
14151c32b:  movzx  r8d,r14w
14151c32f:  movzx  edx,si
14151c332:  lea    rcx,[rip+0xede017]        # 0x1423fa350
14151c339:  call   0x1414d2b80

; RVA 0x1396a70  磨损入口依次使用虚表 +0x3E0 和 +0x3E8，EDX 中的磨损点数直接传给第一步。
141396a70:  mov    QWORD PTR [rsp+0x8],rbx
141396a75:  mov    QWORD PTR [rsp+0x10],rsi
141396a7a:  push   rdi
141396a7b:  sub    rsp,0x20
141396a7f:  mov    rax,QWORD PTR [rcx]
141396a82:  movzx  edi,r9b
141396a86:  movzx  esi,r8b
141396a8a:  mov    rbx,rcx
141396a8d:  call   QWORD PTR [rax+0x3e0]
141396a93:  test   al,al
141396a95:  je     0x141396abb
141396a97:  mov    rax,QWORD PTR [rbx]
141396a9a:  movzx  r8d,dil
141396a9e:  movzx  edx,sil
141396aa2:  mov    rcx,rbx
141396aa5:  mov    rbx,QWORD PTR [rsp+0x30]
141396aaa:  mov    rsi,QWORD PTR [rsp+0x38]
141396aaf:  add    rsp,0x20
141396ab3:  pop    rdi
141396ab4:  rex.W jmp QWORD PTR [rax+0x3e8]
141396abb:  mov    rbx,QWORD PTR [rsp+0x30]
141396ac0:  xor    al,al
141396ac2:  mov    rsi,QWORD PTR [rsp+0x38]
141396ac7:  add    rsp,0x20
141396acb:  pop    rdi
141396acc:  ret

; RVA 0x1396840  神器位 0x40000 跳过累积。+0xA8 为余量，+0xA4 为等级。阈值 0xC4E00 等于 806,400。
141396840:  test   DWORD PTR [rcx+0x10],0x40000
141396847:  jne    0x14139685d
141396849:  add    DWORD PTR [rcx+0xa8],edx
14139684f:  cmp    DWORD PTR [rcx+0xa8],0xc4e00
141396859:  setge  al
14139685c:  ret
14139685d:  xor    al,al
14139685f:  ret
141396860:  rex push rbx
141396862:  push   rbp
141396863:  push   rsi
141396864:  sub    rsp,0x40
141396868:  cmp    DWORD PTR [rcx+0xa8],0xc4e00
141396872:  movzx  ebx,r8b
141396876:  movzx  ebp,dl
141396879:  mov    rsi,rcx
14139687c:  jl     0x1413968c1
14139687e:  xchg   ax,ax
141396880:  cmp    WORD PTR [rsi+0xa4],0x3
141396888:  jge    0x1413968cb
14139688a:  mov    rax,QWORD PTR [rsi]
14139688d:  mov    rcx,rsi
141396890:  call   QWORD PTR [rax+0x330]
141396896:  mov    rax,QWORD PTR [rsi]
141396899:  mov    dl,0x1
14139689b:  add    DWORD PTR [rsi+0xa8],0xfff3b200
1413968a5:  mov    rcx,rsi
1413968a8:  inc    WORD PTR [rsi+0xa4]
1413968af:  call   QWORD PTR [rax+0x328]
1413968b5:  cmp    DWORD PTR [rsi+0xa8],0xc4e00
1413968bf:  jge    0x141396880
1413968c1:  xor    al,al
1413968c3:  add    rsp,0x40
1413968c7:  pop    rsi
1413968c8:  pop    rbp
1413968c9:  pop    rbx
1413968ca:  ret

; RVA 0xce6305  调用接触计算并取剪切、冲击的磨损最大值。
140ce6305:  mov    BYTE PTR [rbp+0x1b1],0x0
140ce630c:  mov    BYTE PTR [rbp+0x1b3],0x0
140ce6313:  cmp    QWORD PTR [rbp+0x120],0x0
140ce631b:  je     0x140ce5998
140ce6321:  lea    rcx,[rbp+0x120]
140ce6328:  call   0x140d82a80
140ce632d:  mov    rcx,QWORD PTR [rbp+0x1d0]
140ce6334:  mov    r9,QWORD PTR [rbp+0x210]
140ce633b:  lea    rax,[rcx+r9*1]
140ce633f:  mov    rdx,QWORD PTR [rbp+0x200]
140ce6346:  add    rax,rdx
140ce6349:  mov    r8,QWORD PTR [rbp+0x1e0]
140ce6350:  add    rax,r8
140ce6353:  test   rax,rax
140ce6356:  jle    0x140ce5998
140ce635c:  test   r8,r8
140ce635f:  jle    0x140ce637c
140ce6361:  imul   eax,r8d,0x2710
140ce6368:  mov    r8d,0xc4e00
140ce636e:  cmp    eax,r8d
140ce6371:  cmovg  eax,r8d
140ce6375:  cmp    edi,eax
140ce6377:  cmovl  edi,eax
140ce637a:  jmp    0x140ce6382
140ce637c:  mov    r8d,0xc4e00
140ce6382:  test   rcx,rcx
140ce6385:  jle    0x140ce6399
140ce6387:  lea    eax,[rcx+rcx*4]
140ce638a:  shl    eax,0x3
140ce638d:  cmp    eax,r8d
140ce6390:  cmovg  eax,r8d
140ce6394:  cmp    edi,eax
140ce6396:  cmovl  edi,eax
140ce6399:  test   r9,r9
140ce639c:  jle    0x140ce63b1
140ce639e:  imul   eax,r9d,0x2710
140ce63a5:  cmp    eax,r8d
140ce63a8:  cmovg  eax,r8d
140ce63ac:  cmp    edi,eax
140ce63ae:  cmovl  edi,eax
140ce63b1:  test   rdx,rdx
140ce63b4:  jle    0x140ce5998
140ce63ba:  lea    eax,[rdx+rdx*4]
140ce63bd:  shl    eax,0x3
140ce63c0:  cmp    eax,r8d
140ce63c3:  cmovg  eax,r8d
140ce63c7:  cmp    edi,eax
140ce63c9:  cmovl  edi,eax
140ce63cc:  jmp    0x140ce5998
140ce63d1:  mov    edi,0x3e8
140ce63d6:  lea    rcx,[rbp+0xd8]
140ce63dd:  call   0x140070d10
140ce63e2:  lea    rcx,[rbp+0xc0]
140ce63e9:  call   0x140070d10
140ce63ee:  lea    rcx,[rbp+0xa8]
140ce63f5:  call   0x140070d70

; RVA 0xce649d  体表面积乘 100，与武器入射动量乘 100 比较。
140ce649d:  movsxd rcx,DWORD PTR [r15+0x6b4]
140ce64a4:  imul   r11,rcx,0x64
140ce64a8:  mov    rcx,QWORD PTR [rbp-0x60]
140ce64ac:  test   rcx,rcx
140ce64af:  jle    0x140ce64b8
140ce64b1:  cmp    rcx,r11
140ce64b4:  cmovg  r11,rcx
140ce64b8:  lea    r10,[rax+0x26c]
140ce64bf:  mov    r14d,0x5f5e100
140ce64c5:  mov    r15d,0xc4e00
140ce64cb:  nop    DWORD PTR [rax+rax*1+0x0]
140ce64d0:  lea    eax,[r12-0x1]
140ce64d5:  test   eax,0xfffffffd
140ce64da:  je     0x140ce6572
140ce64e0:  movsxd rax,DWORD PTR [r10-0x30]
140ce64e4:  mov    rcx,rax
140ce64e7:  cmp    r11,rax
140ce64ea:  jl     0x140ce6565
140ce64ec:  movsxd rsi,DWORD PTR [r10-0x18]

; RVA 0xce66a7  限制为 1,000 到 100,000，乘伤害系数后除以 100，倒地再除以 10，最终值由 EAX 返回。
140ce66a7:  mov    ecx,0x186a0
140ce66ac:  cmp    edi,ecx
140ce66ae:  jg     0x140ce66bc
140ce66b0:  mov    ecx,edi
140ce66b2:  mov    eax,0x3e8
140ce66b7:  cmp    edi,eax
140ce66b9:  cmovl  ecx,eax
140ce66bc:  imul   ecx,DWORD PTR [rbp+0x2c0]
140ce66c3:  mov    eax,0x51eb851f
140ce66c8:  imul   ecx
140ce66ca:  mov    r8d,edx
140ce66cd:  sar    r8d,0x5
140ce66d1:  mov    eax,r8d
140ce66d4:  shr    eax,0x1f
140ce66d7:  add    r8d,eax
140ce66da:  test   DWORD PTR [r15+0x110],0x8000
140ce66e5:  je     0x140ce66ff
140ce66e7:  mov    eax,0x66666667
140ce66ec:  imul   r8d
140ce66ef:  mov    r8d,edx
140ce66f2:  sar    r8d,0x2
140ce66f6:  mov    ecx,r8d
140ce66f9:  shr    ecx,0x1f
140ce66fc:  add    r8d,ecx
140ce66ff:  cmp    r8d,0x1
