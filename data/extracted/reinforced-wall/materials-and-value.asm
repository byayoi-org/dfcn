; 《矮人要塞》加固城墙  |  建筑记录、材料读取、体积与房间价值
; Steam Windows x64  |  PE 基址 0x140000000  |  objdump -d -M intel --no-show-raw-insn
; 标题标注首条指令的 RVA，指令左侧为静态虚拟地址。中文注释由分析者添加。
; 仅摘录相关分支，说明见 ../../../docs/reinforced-wall.zh-CN.md

; RVA 0x5943c3  只处理物品类型 0 且含金属标志的锭。+0x248 的值严格大于现有最大值才替换所选锭，随后跳过该物品。
1405943c3:  mov    rsi,QWORD PTR [rbp+r14*8-0x10]
1405943c8:  mov    rax,QWORD PTR [rsi]
1405943cb:  mov    rcx,rsi
1405943ce:  call   QWORD PTR [rax]
1405943d0:  test   ax,ax
1405943d3:  jne    0x140594449
1405943d5:  mov    rax,QWORD PTR [rsi]
1405943d8:  mov    rcx,rsi
1405943db:  call   QWORD PTR [rax+0x18]
1405943de:  mov    edi,eax
1405943e0:  mov    rdx,QWORD PTR [rsi]
1405943e3:  mov    rcx,rsi
1405943e6:  call   QWORD PTR [rdx+0x10]
1405943e9:  mov    r8d,edi
1405943ec:  movzx  edx,ax
1405943ef:  lea    rcx,[rip+0x1e65f5a]        # 0x1423fa350
1405943f6:  call   0x1414cb500
1405943fb:  test   rax,rax
1405943fe:  je     0x140594444
140594400:  cmp    DWORD PTR [rax+0x298],0x0
140594407:  jle    0x140594444
140594409:  mov    rcx,QWORD PTR [rax+0x290]
140594410:  test   BYTE PTR [rcx],0x40
140594413:  je     0x140594444
140594415:  mov    ecx,DWORD PTR [rax+0x248]
14059441b:  cmp    ecx,r12d
14059441e:  jle    0x140594444
140594420:  mov    r13,rsi
140594423:  mov    r12d,ecx
140594426:  mov    rax,QWORD PTR [rsi]
140594429:  mov    rcx,rsi
14059442c:  call   QWORD PTR [rax+0x10]
14059442f:  movzx  edi,ax
140594432:  mov    WORD PTR [rsp+0x40],ax
140594437:  mov    rax,QWORD PTR [rsi]
14059443a:  mov    rcx,rsi
14059443d:  call   QWORD PTR [rax+0x18]
140594440:  mov    ebx,eax
140594442:  jmp    0x140594449
140594444:  movzx  edi,WORD PTR [rsp+0x40]
140594449:  inc    r14
14059444c:  cmp    r14,r15
14059444f:  jl     0x1405943c3
140594455:  xor    r11d,r11d
140594458:  mov    eax,r11d
14059445b:  mov    WORD PTR [rsp+0x40],di
140594460:  mov    DWORD PTR [rsp+0x4c],ebx
140594464:  mov    rbx,QWORD PTR [rsp+0x68]
140594469:  nop    DWORD PTR [rax+0x0]
140594470:  mov    rdi,QWORD PTR [rbp+rax*8-0x10]
140594475:  cmp    rdi,r13
140594478:  jne    0x140594487
14059447a:  inc    rax
14059447d:  cmp    rax,r15
140594480:  jl     0x140594470
140594482:  xor    r13b,r13b
140594485:  jmp    0x1405944d1
140594487:  mov    rax,QWORD PTR [rdi]
14059448a:  mov    rcx,rdi
14059448d:  call   QWORD PTR [rax]
14059448f:  movzx  r15d,ax
140594493:  mov    rax,QWORD PTR [rdi]
140594496:  mov    rcx,rdi
140594499:  call   QWORD PTR [rax+0x8]
14059449c:  movzx  r12d,ax
1405944a0:  mov    rax,QWORD PTR [rdi]
1405944a3:  mov    rcx,rdi
1405944a6:  call   QWORD PTR [rax+0x10]
1405944a9:  movzx  esi,ax
1405944ac:  mov    WORD PTR [rsp+0x48],ax
1405944b1:  mov    rax,QWORD PTR [rdi]
1405944b4:  mov    rcx,rdi
1405944b7:  call   QWORD PTR [rax+0x18]
1405944ba:  mov    edi,eax
1405944bc:  mov    DWORD PTR [rsp+0x50],eax

; RVA 0x5956fd  写入墙格主材、加固位与加固材。
1405956fd:  mov    WORD PTR [rdi+0x8],r12w
140595702:  movzx  eax,WORD PTR [rsp+0x48]
140595707:  mov    WORD PTR [rdi+0xa],ax
14059570b:  mov    ecx,DWORD PTR [rsp+0x50]
14059570f:  mov    DWORD PTR [rdi+0xc],ecx
140595712:  mov    WORD PTR [rdi+0x12],r14w
140595717:  mov    rax,QWORD PTR [rbx]
14059571a:  mov    rcx,rbx
14059571d:  call   QWORD PTR [rax+0xd8]
140595723:  cmp    ax,0x25
140595727:  jne    0x14059573d
140595729:  or     BYTE PTR [rdi+0x10],0x4
14059572d:  movzx  eax,WORD PTR [rsp+0x40]
140595732:  mov    WORD PTR [rdi+0x14],ax
140595736:  mov    eax,DWORD PTR [rsp+0x4c]
14059573a:  mov    DWORD PTR [rdi+0x18],eax

; RVA 0xd7bd0e  0x14173ACF8 对应 BENDING_ELASTICITY，0x14173ACB8 对应 BENDING_STRAIN_AT_YIELD。
140d7bd0e:  lea    rdx,[rip+0x9befe3]        # 0x14173acf8
140d7bd15:  mov    rcx,rbx
140d7bd18:  call   0x140071440
140d7bd1d:  test   al,al
140d7bd1f:  jne    0x140d7ce58
140d7bd25:  lea    rdx,[rip+0x9bef8c]        # 0x14173acb8
140d7bd2c:  mov    rcx,rbx
140d7bd2f:  call   0x140071440
140d7bd34:  test   al,al
140d7bd36:  jne    0x140d7ce58

; RVA 0xd7ce58  上述两个字段共用写入 +0x26C 的分支。
140d7ce58:  lea    rcx,[rbp-0x30]
140d7ce5c:  call   0x140070c50
140d7ce61:  nop
140d7ce62:  mov    r9b,0x3a
140d7ce65:  mov    r8,r12
140d7ce68:  mov    rdx,r14
140d7ce6b:  lea    rcx,[rbp-0x30]
140d7ce6f:  call   0x140548ac0
140d7ce74:  test   al,al
140d7ce76:  je     0x140d7ce87
140d7ce78:  lea    rcx,[rbp-0x30]
140d7ce7c:  call   0x140780f60
140d7ce81:  mov    DWORD PTR [rsi+0x26c],eax
140d7ce87:  jmp    0x140d7cf85

; RVA 0xd7bda7  材料价值倍率写入 +0x288。
140d7bda7:  lea    rdx,[rip+0x9bef82]        # 0x14173ad30
140d7bdae:  mov    rcx,rbx
140d7bdb1:  call   0x140071440
140d7bdb6:  test   al,al
140d7bdb8:  je     0x140d7bdf6
140d7bdba:  lea    rcx,[rsp+0x70]
140d7bdbf:  call   0x140070c50
140d7bdc4:  nop
140d7bdc5:  mov    r9b,0x3a
140d7bdc8:  mov    r8,r12
140d7bdcb:  mov    rdx,r14
140d7bdce:  lea    rcx,[rsp+0x70]
140d7bdd3:  call   0x140548ac0
140d7bdd8:  test   al,al
140d7bdda:  je     0x140d7bdec
140d7bddc:  lea    rcx,[rsp+0x70]
140d7bde1:  call   0x1405480a0
140d7bde6:  mov    DWORD PTR [rsi+0x288],eax
140d7bdec:  lea    rcx,[rsp+0x70]
140d7bdf1:  jmp    0x140d7cf89

; RVA 0xfd550  四类物品的虚表 +0x2C0 均转到 0x1400FD4E0。
1400fd550:  jmp    0x1400fd4e0

; RVA 0xfd4e0  体积计算读取单件体积等数据，包含堆叠数量。
1400fd4e0:  mov    QWORD PTR [rsp+0x8],rbx
1400fd4e5:  mov    QWORD PTR [rsp+0x10],rsi
1400fd4ea:  push   rdi
1400fd4eb:  sub    rsp,0x20
1400fd4ef:  mov    rax,QWORD PTR [rcx]
1400fd4f2:  mov    rbx,rcx
1400fd4f5:  call   QWORD PTR [rax+0x620]
1400fd4fb:  mov    edi,eax
1400fd4fd:  mov    rcx,rbx
1400fd500:  mov    rax,QWORD PTR [rbx]
1400fd503:  call   QWORD PTR [rax+0x628]
1400fd509:  mov    rdx,QWORD PTR [rbx]
1400fd50c:  mov    rcx,rbx
1400fd50f:  mov    esi,eax
1400fd511:  call   QWORD PTR [rdx+0x478]
1400fd517:  imul   edi,eax
1400fd51a:  test   esi,esi
1400fd51c:  jle    0x1400fd532
1400fd51e:  mov    edx,edi
1400fd520:  mov    ecx,esi
1400fd522:  sar    edi,cl
1400fd524:  test   edx,edx
1400fd526:  jle    0x1400fd532
1400fd528:  test   edi,edi
1400fd52a:  mov    eax,0x1
1400fd52f:  cmovle edi,eax
1400fd532:  mov    rbx,QWORD PTR [rsp+0x30]
1400fd537:  mov    eax,edi
1400fd539:  mov    rsi,QWORD PTR [rsp+0x38]
1400fd53e:  add    rsp,0x20
1400fd542:  pop    rdi
1400fd543:  ret

; RVA 0xfd7e0  锭与块的虚表 +0x620，单件 600。
1400fd7e0:  mov    eax,0x258
1400fd7e5:  ret

; RVA 0xa01db0  巨石的虚表 +0x620，单件 10,000。
140a01db0:  mov    eax,0x2710
140a01db5:  ret

; RVA 0x7faf20  原木的虚表 +0x620，单件 5,000。
1407faf20:  mov    eax,0x1388
1407faf25:  ret

; RVA 0x672f0  墙形 0x1EB 至 0x1FE 减 0x130 后查 0x14006744C 起的表。0x140067507 至 0x14006751A 均为 1，表项 0x140067448 指向 RVA 0x67377，返回 0。
1400672f0:  movzx  eax,cx
1400672f3:  cmp    eax,0x12f
1400672f8:  ja     0x140067323
1400672fa:  je     0x140067374
1400672fc:  sub    eax,0x2b
1400672ff:  cmp    eax,0xbe
140067304:  ja     0x140067377
140067306:  lea    rdx,[rip+0xfffffffffff98cf3]        # 0x140000000
14006730d:  cdqe
14006730f:  movzx  eax,BYTE PTR [rdx+rax*1+0x67384]
140067317:  mov    ecx,DWORD PTR [rdx+rax*4+0x6737c]
14006731e:  add    rcx,rdx
140067321:  jmp    rcx
140067323:  cmp    eax,0x25d
140067328:  ja     0x140067355
14006732a:  je     0x140067374
14006732c:  sub    eax,0x130
140067331:  cmp    eax,0xe1
140067336:  ja     0x140067377
140067338:  lea    rdx,[rip+0xfffffffffff98cc1]        # 0x140000000
14006733f:  cdqe
140067341:  movzx  eax,BYTE PTR [rdx+rax*1+0x6744c]
140067349:  mov    ecx,DWORD PTR [rdx+rax*4+0x67444]
140067350:  add    rcx,rdx
140067353:  jmp    rcx
140067355:  sub    eax,0x25e
14006735a:  cmp    eax,0xd
14006735d:  ja     0x140067377
14006735f:  cdqe
140067361:  lea    rdx,[rip+0xfffffffffff98c98]        # 0x140000000
140067368:  mov    eax,DWORD PTR [rdx+rax*4+0x67530]
14006736f:  add    rax,rdx
140067372:  jmp    rax
140067374:  mov    al,0x1
140067376:  ret
140067377:  xor    al,al
140067379:  ret

; RVA 0x575a22  房间计算读取墙形、主材和 +0x288 的价值倍率。
140575a22:  je     0x140575ad7
140575a28:  sub    ecx,0x1
140575a2b:  je     0x140575ad7
140575a31:  sub    ecx,0x1
140575a34:  je     0x140575ad7
140575a3a:  sub    ecx,0x1
140575a3d:  je     0x140575ad7
140575a43:  cmp    ecx,0x1
140575a46:  je     0x140575ad7
140575a4c:  mov    r15d,DWORD PTR [rbp+0x7f]
140575a50:  lea    rax,[rbp+0x7f]
140575a54:  mov    QWORD PTR [rsp+0x40],rax
140575a59:  lea    rax,[rbp-0x41]
140575a5d:  mov    QWORD PTR [rsp+0x38],rax
140575a62:  lea    rax,[rbp+0x77]
140575a66:  mov    QWORD PTR [rsp+0x30],rax
140575a6b:  lea    rax,[rbp-0x3d]
140575a6f:  mov    QWORD PTR [rsp+0x28],rax
140575a74:  lea    rax,[rbp-0x39]
140575a78:  mov    QWORD PTR [rsp+0x20],rax
140575a7d:  movzx  r9d,si
140575a81:  movzx  r8d,di
140575a85:  movzx  edx,bx
140575a88:  lea    rcx,[rip+0x1e848c1]        # 0x1423fa350
140575a8f:  call   0x1414ee400
140575a94:  mov    r8d,DWORD PTR [rbp-0x41]
140575a98:  movzx  edx,WORD PTR [rbp+0x77]
140575a9c:  lea    rcx,[rip+0x1e848ad]        # 0x1423fa350
140575aa3:  call   0x1414cb500
140575aa8:  test   rax,rax
140575aab:  je     0x140575b80
140575ab1:  mov    eax,DWORD PTR [rax+0x288]
140575ab7:  jmp    0x140575b85

; RVA 0x575b80  材料倍率与格分相乘。有符合条件的材料偏好时额外加一次。
140575b80:  mov    eax,0x1
140575b85:  imul   r15d,eax
140575b89:  mov    r12,QWORD PTR [rbp+0x6f]
140575b8d:  xor    r13d,r13d
140575b90:  test   r12,r12
140575b93:  je     0x140575c68
140575b99:  movsxd rsi,DWORD PTR [rbp-0x41]
140575b9d:  movzx  r11d,WORD PTR [rbp+0x77]
140575ba2:  mov    rax,QWORD PTR [r12+0xa98]
140575baa:  test   rax,rax
140575bad:  je     0x140575c68
140575bb3:  mov    r9d,r13d
140575bb6:  mov    rcx,QWORD PTR [rax+0x238]
140575bbd:  sub    rcx,QWORD PTR [rax+0x230]
140575bc4:  sar    rcx,0x3
140575bc8:  test   rcx,rcx
140575bcb:  je     0x140575c68
140575bd1:  mov    r8d,r13d
140575bd4:  nop    DWORD PTR [rax+0x0]
140575bd8:  nop    DWORD PTR [rax+rax*1+0x0]
140575be0:  mov    r10,rax
140575be3:  mov    rcx,QWORD PTR [rax+0x230]
140575bea:  mov    rdx,QWORD PTR [r8+rcx*1]
140575bee:  cmp    WORD PTR [rdx],r13w
140575bf2:  jne    0x140575c43
140575bf4:  mov    ecx,DWORD PTR [rdx+0x10]
140575bf7:  movzx  eax,WORD PTR [rdx+0xc]
140575bfb:  cmp    ax,r11w
140575bff:  je     0x140575c0e
140575c01:  cmp    ax,0xffff
140575c05:  je     0x140575c0e
140575c07:  cmp    r11w,0xffff
140575c0c:  jne    0x140575c1d
140575c0e:  cmp    ecx,esi
140575c10:  je     0x140575c22
140575c12:  cmp    ecx,0xffffffff
140575c15:  je     0x140575c22
140575c17:  cmp    rsi,0xffffffffffffffff
140575c1b:  je     0x140575c22
140575c1d:  mov    rax,r10
140575c20:  jmp    0x140575c43
140575c22:  or     BYTE PTR [rdx+0x16],0x1
140575c26:  mov    rax,QWORD PTR [r12+0xa98]
140575c2e:  mov    rcx,QWORD PTR [rax+0x230]
140575c35:  mov    rdx,QWORD PTR [rcx+r8*1]
140575c39:  test   BYTE PTR [rdx+0x16],0x1
140575c3d:  jne    0x140575da6
140575c43:  inc    r9d
140575c46:  add    r8,0x8
140575c4a:  mov    rdx,QWORD PTR [rax+0x238]
140575c51:  sub    rdx,QWORD PTR [rax+0x230]
140575c58:  sar    rdx,0x3
140575c5c:  movsxd rcx,r9d
140575c5f:  cmp    rcx,rdx
140575c62:  jb     0x140575be0
140575c68:  mov    eax,DWORD PTR [rbp-0x49]
140575c6b:  add    eax,r15d
140575c6e:  mov    DWORD PTR [rbp-0x49],eax
