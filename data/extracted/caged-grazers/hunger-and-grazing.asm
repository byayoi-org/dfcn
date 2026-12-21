; 《矮人要塞》要塞模式  |  关笼、饥饿和自行吃草
; Steam Windows x64  |  PE 基址 0x140000000  |  objdump -d -M intel --no-show-raw-insn
; 分段标题使用 RVA，范围含起点、不含终点。指令左侧为静态虚拟地址。
; 各段之间有省略，中文注释由分析者添加。说明见 ../../../docs/caged-grazers.zh-CN.md

; RVA 0xdc1a51..0xdc1b0c  flags1 第 25 位为 caged。关笼时调用生理更新，跳过后续的行动调度。
140dc1a51:  mov    rax,QWORD PTR [rip+0x164c4d0]        # 0x14240df28
140dc1a58:  mov    rbx,QWORD PTR [rax+rdi*8]
140dc1a5c:  mov    eax,DWORD PTR [rbx+0x110]
140dc1a62:  test   eax,0x10002
140dc1a67:  jne    0x140dc1b02
140dc1a6d:  test   DWORD PTR [rbx+0x118],0x200
140dc1a77:  jne    0x140dc1b02
140dc1a7d:  mov    rcx,rbx
140dc1a80:  bt     eax,0x19
140dc1a84:  jae    0x140dc1a8d
140dc1a86:  call   0x141370d90
140dc1a8b:  jmp    0x140dc1b02
140dc1a8d:  call   0x140dc1b20
140dc1a92:  test   al,al
140dc1a94:  jne    0x140dc1b02
140dc1a96:  mov    rcx,rbx
140dc1a99:  call   0x14136b9f0
140dc1a9e:  test   al,al
140dc1aa0:  jne    0x140dc1b02
140dc1aa2:  mov    rcx,rbx
140dc1aa5:  call   0x141370d90
140dc1aaa:  test   al,al
140dc1aac:  jne    0x140dc1b02
140dc1aae:  mov    rcx,rbx
140dc1ab1:  call   0x140de0970
140dc1ab6:  mov    QWORD PTR [rsp+0x30],rsi
140dc1abb:  mov    DWORD PTR [rsp+0x3c],esi
140dc1abf:  xorps  xmm0,xmm0
140dc1ac2:  movdqa XMMWORD PTR [rsp+0x40],xmm0
140dc1ac8:  mov    DWORD PTR [rbp+0x590],esi
140dc1ace:  mov    DWORD PTR [rsp+0x38],0xffffffff
140dc1ad6:  mov    QWORD PTR [rbp+0x598],rsi
140dc1add:  mov    QWORD PTR [rbp+0x5a0],0xffffffffffffffff
140dc1ae8:  lea    rdx,[rsp+0x30]
140dc1aed:  mov    rcx,rbx
140dc1af0:  call   0x141502590
140dc1af5:  lea    rdx,[rsp+0x30]
140dc1afa:  mov    rcx,rbx
140dc1afd:  call   0x140dc26b0
140dc1b02:  sub    rdi,0x1
140dc1b06:  jns    0x140dc1a51

; RVA 0xdc2784..0xdc27ba  普通行动选择经过 0x2282e0。
140dc2784:  mov    r8,rbx
140dc2787:  call   0x14150bb60
140dc278c:  cmp    DWORD PTR [rbp-0x19],0xffffffff
140dc2790:  jne    0x140dc27ba
140dc2792:  mov    rcx,rsi
140dc2795:  call   0x14150ce30
140dc279a:  mov    rdx,rbx
140dc279d:  mov    rcx,rsi
140dc27a0:  call   0x14150cf00
140dc27a5:  mov    r8,rbx
140dc27a8:  lea    rdx,[rbp-0x19]
140dc27ac:  mov    rcx,rsi
140dc27af:  call   0x1402282e0
140dc27b4:  cmp    DWORD PTR [rbp-0x19],0xffffffff
140dc27b8:  je     0x140dc27d6

; RVA 0x22cdb8..0x22cdd1  行动选择中的 0xa27ba0 调用点。
14022cdb8:  mov    r9d,0x28
14022cdbe:  mov    r8,rsi
14022cdc1:  mov    rdx,r13
14022cdc4:  mov    rcx,r14
14022cdc7:  call   0x140a27ba0
14022cdcc:  jmp    0x14022f3f1

; RVA 0xa281e5..0xa28284  检查要塞归属、GRAZER（0x6a）和饥饿值 10000 等条件。
140a281e5:  mov    rcx,rbx
140a281e8:  call   0x1413ab2c0
140a281ed:  xor    edi,edi
140a281ef:  mov    esi,0xb7
140a281f4:  mov    r14d,0x28
140a281fa:  lea    r13,[rip+0xffffffffff5d7dff]        # 0x140000000
140a28201:  test   al,al
140a28203:  je     0x140a289cd
140a28209:  mov    r9d,0x6a
140a2820f:  movzx  r8d,WORD PTR [rbx+0x12c]
140a28217:  movzx  edx,WORD PTR [rbx+0xa4]
140a2821e:  lea    rcx,[rip+0x1aed683]        # 0x1425158a8
140a28225:  call   0x140073e10
140a2822a:  test   al,al
140a2822c:  je     0x140a289cd
140a28232:  mov    rcx,r12
140a28235:  call   0x140070930
140a2823a:  test   rax,rax
140a2823d:  jne    0x140a289cd
140a28243:  lea    rcx,[rbx+0x2d0]
140a2824a:  call   0x140070930
140a2824f:  test   rax,rax
140a28252:  jne    0x140a289cd
140a28258:  cmp    WORD PTR [rbx+0x814],0xffff
140a28260:  jne    0x140a289cd
140a28266:  cmp    WORD PTR [rbx+0x360],0xffff
140a2826e:  jne    0x140a289cd
140a28274:  cmp    DWORD PTR [rbx+0x988],0x2710
140a2827e:  jl     0x140a289cd

; RVA 0xa282a9..0xa282e1  读取单位当前格。
140a282a9:  movzx  r9d,WORD PTR [rbx+0xac]
140a282b1:  movzx  r8d,WORD PTR [rbx+0xaa]
140a282b9:  movzx  edx,WORD PTR [rbx+0xa8]
140a282c0:  lea    rcx,[rip+0x19d2089]        # 0x1423fa350
140a282c7:  call   0x140069540
140a282cc:  movzx  r15d,ax
140a282d0:  movzx  ecx,r15w
140a282d4:  call   0x140a01950
140a282d9:  test   al,al
140a282db:  je     0x140a284ea

; RVA 0xa2834e..0xa283ac  检查植物限制，扣减格上草量，再扣减单位饥饿值。
140a2834e:  cmp    BYTE PTR [rsi+0xc],0x0
140a28352:  jbe    0x140a283ee
140a28358:  test   r14,r14
140a2835b:  je     0x140a28382
140a2835d:  lea    rcx,[r14+0x41c0]
140a28364:  call   0x140070930
140a28369:  test   rax,rax
140a2836c:  je     0x140a28382
140a2836e:  lea    rdx,[r14+0x41c0]
140a28375:  mov    ecx,DWORD PTR [rdi+0x8]
140a28378:  call   0x1400bb530
140a2837d:  cmp    eax,0xffffffff
140a28380:  je     0x140a283ee
140a28382:  dec    BYTE PTR [rsi+0xc]
140a28385:  mov    r9d,0x16
140a2838b:  movzx  r8d,WORD PTR [rbx+0x12c]
140a28393:  movzx  edx,WORD PTR [rbx+0xa4]
140a2839a:  lea    rcx,[rip+0x1aed507]        # 0x1425158a8
140a283a1:  call   0x140674480
140a283a6:  sub    DWORD PTR [rbx+0x988],eax

; RVA 0xa283ee..0xa283ff  饥饿值最低为零。
140a283ee:  cmp    DWORD PTR [rbx+0x988],0x0
140a283f5:  jge    0x140a283ff
140a283f7:  xor    eax,eax
140a283f9:  mov    DWORD PTR [rbx+0x988],eax

; RVA 0x13ab35c..0x13ab3bf  归属判断后半段。tame 为第 26 位，未置位时还要考虑阵营等条件。
1413ab35c:  mov    eax,DWORD PTR [rcx+0x110]
1413ab362:  test   eax,0xa0010
1413ab367:  jne    0x1413ab338
1413ab369:  test   al,al
1413ab36b:  js     0x1413ab338
1413ab36d:  bt     eax,0xb
1413ab371:  jb     0x1413ab338
1413ab373:  test   al,0x40
1413ab375:  jne    0x1413ab338
1413ab377:  bt     eax,0x1a
1413ab37b:  jb     0x1413ab3bc
1413ab37d:  mov    eax,DWORD PTR [rcx+0x114]
1413ab383:  bt     eax,0x12
1413ab387:  jb     0x1413ab338
1413ab389:  bt     eax,0x13
1413ab38d:  jb     0x1413ab338
1413ab38f:  bt     eax,0x16
1413ab393:  jb     0x1413ab338
1413ab395:  test   DWORD PTR [rcx+0x11c],0x1000
1413ab39f:  jne    0x1413ab338
1413ab3a1:  bt     eax,0x17
1413ab3a5:  jb     0x1413ab338
1413ab3a7:  mov    eax,DWORD PTR [rcx+0x140]
1413ab3ad:  cmp    eax,0xffffffff
1413ab3b0:  je     0x1413ab338
1413ab3b2:  cmp    eax,DWORD PTR [rip+0x1011118]        # 0x1423bc4d0
1413ab3b8:  sete   al
1413ab3bb:  ret
1413ab3bc:  mov    al,0x1
1413ab3be:  ret

; RVA 0x1376427..0x137642d  下文的 r13d 为 1。
141376427:  mov    r13d,0x1

; RVA 0x1376544..0x1376575  初始化跳过标记，普通要塞路径首先判断单位归属。
141376544:  xor    sil,sil
141376547:  xor    r14b,r14b
14137654a:  movzx  r15d,BYTE PTR [rsp+0x7c]
141376550:  test   r15b,r15b
141376553:  jne    0x14137673e
141376559:  mov    rcx,rbx
14137655c:  call   0x1413ab2c0
141376561:  test   al,al
141376563:  jne    0x1413766d7
141376569:  mov    r14b,0x1
14137656c:  movzx  esi,r14b
141376570:  jmp    0x141376716

; RVA 0x13766d7..0x1376785  检查 CAN_LEARN（0x3a）、GRAZER（0x6a）及其他状态。sil 非零时跳过饥饿累积。
1413766d7:  mov    edx,0x3a
1413766dc:  mov    rcx,rbx
1413766df:  call   0x1400747f0
1413766e4:  test   al,al
1413766e6:  jne    0x141376716
1413766e8:  mov    r14b,0x1
1413766eb:  mov    r9d,0x6a
1413766f1:  movzx  r8d,WORD PTR [rbx+0x12c]
1413766f9:  movzx  edx,WORD PTR [rbx+0xa4]
141376700:  lea    rcx,[rip+0x119f1a1]        # 0x1425158a8
141376707:  call   0x140073e10
14137670c:  movzx  esi,sil
141376710:  test   al,al
141376712:  cmove  esi,r13d
141376716:  movzx  ecx,WORD PTR [rbx+0x360]
14137671d:  cmp    cx,0x6
141376721:  je     0x141376736
141376723:  lea    eax,[rcx-0x5]
141376726:  mov    edx,0xfff9
14137672b:  test   dx,ax
14137672e:  jne    0x14137674e
141376730:  cmp    cx,0xb
141376734:  je     0x14137674e
141376736:  xor    r14b,r14b
141376739:  xor    sil,sil
14137673c:  jmp    0x14137674e
14137673e:  cmp    QWORD PTR [rip+0x109782b],rbx        # 0x14240df70
141376745:  je     0x14137674e
141376747:  mov    r14b,0x1
14137674a:  movzx  esi,r14b
14137674e:  movsx  ecx,WORD PTR [rbx+0x360]
141376755:  test   ecx,ecx
141376757:  je     0x14137676d
141376759:  sub    ecx,0x1
14137675c:  je     0x14137676d
14137675e:  sub    ecx,0x1
141376761:  je     0x14137676d
141376763:  sub    ecx,0x1
141376766:  je     0x14137676d
141376768:  cmp    ecx,0x1
14137676b:  jne    0x141376774
14137676d:  mov    r14b,0x1
141376770:  movzx  esi,r14b
141376774:  cmp    WORD PTR [rbx+0x814],0x0
14137677c:  jne    0x141376785
14137677e:  mov    r14b,0x1
141376781:  movzx  esi,r14b

; RVA 0x1377032..0x1377045  无需进食的单位清零饥饿值。
141377032:  mov    rcx,rbx
141377035:  call   0x140e51380
14137703a:  test   al,al
14137703c:  jne    0x141377045
14137703e:  mov    DWORD PTR [rbx+0x988],r12d

; RVA 0x13770c4..0x13770da  sil 控制饥饿累积路径。
1413770c4:  test   sil,sil
1413770c7:  jne    0x14137726e
1413770cd:  cmp    DWORD PTR [rbx+0x9a0],0x0
1413770d4:  jle    0x14137716f

; RVA 0x137716f..0x13771e6  饥饿计时器在 unit + 0x988。另有周期性调整。
14137716f:  cmp    BYTE PTR [rip+0x588b98],0x0        # 0x1418ffd0e
141377176:  jne    0x14137726e
14137717c:  mov    rcx,rbx
14137717f:  call   0x140e51380
141377184:  test   al,al
141377186:  je     0x14137726e
14137718c:  mov    edi,DWORD PTR [rbx+0x988]
141377192:  lea    r8d,[rdi+0x1]
141377196:  mov    DWORD PTR [rbx+0x988],r8d
14137719d:  mov    ecx,DWORD PTR [rip+0xde371d]        # 0x14215a8c0
1413771a3:  mov    eax,0xb60b60b7
1413771a8:  imul   ecx
1413771aa:  add    edx,ecx
1413771ac:  sar    edx,0xa
1413771af:  mov    eax,edx
1413771b1:  shr    eax,0x1f
1413771b4:  add    edx,eax
1413771b6:  imul   eax,edx,0x5a0
1413771bc:  cmp    ecx,eax
1413771be:  jne    0x1413771d9
1413771c0:  mov    rcx,rbx
1413771c3:  call   0x141396e80
1413771c8:  mov    r8d,DWORD PTR [rbx+0x988]
1413771cf:  add    r8d,eax
1413771d2:  mov    DWORD PTR [rbx+0x988],r8d
1413771d9:  cmp    DWORD PTR [rip+0x54d058],0x0        # 0x1418c4238
1413771e0:  jne    0x14137726e

; RVA 0x1377433..0x137749b  要塞分支的饥饿值阈值为 0x186a0。脂肪尚有剩余时传入 -10。
141377433:  cmp    DWORD PTR [rip+0x54cdfe],0x0        # 0x1418c4238
14137743a:  jne    0x14137744a
14137743c:  cmp    DWORD PTR [rbx+0x988],0x186a0
141377446:  jge    0x141377463
141377448:  jmp    0x141377486
14137744a:  cmp    DWORD PTR [rip+0x54cde7],0x1        # 0x1418c4238
141377451:  jne    0x141377479
141377453:  cmp    DWORD PTR [rbx+0x988],0x4f1a00
14137745d:  jl     0x141377562
141377463:  cmp    DWORD PTR [rbx+0x9a0],0x0
14137746a:  jle    0x14137749b
14137746c:  mov    edx,0xfffffff6
141377471:  mov    rcx,rbx
141377474:  call   0x1413d6ce0
141377479:  cmp    DWORD PTR [rip+0x54cdb8],0x0        # 0x1418c4238
141377480:  jne    0x141377555
141377486:  cmp    DWORD PTR [rbx+0x98c],0x124f8
141377490:  jge    0x141377572
141377496:  jmp    0x141377621

; RVA 0x137749b..0x1377555  储脂耗尽后的饥饿死亡路径。死因 1 为 HUNGER。
14137749b:  lea    rcx,[rip+0x1096a86]        # 0x14240df28
1413774a2:  call   0x140070410
1413774a7:  test   rax,rax
1413774aa:  je     0x141378c17
1413774b0:  mov    rdi,r12
1413774b3:  nop    DWORD PTR [rax+0x0]
1413774b7:  nop    WORD PTR [rax+rax*1+0x0]
1413774c0:  mov    rdx,rdi
1413774c3:  lea    rcx,[rip+0x1096a5e]        # 0x14240df28
1413774ca:  call   0x1400707e0
1413774cf:  cmp    QWORD PTR [rax],rbx
1413774d2:  je     0x1413774f2
1413774d4:  inc    r12d
1413774d7:  movsxd rdi,r12d
1413774da:  lea    rcx,[rip+0x1096a47]        # 0x14240df28
1413774e1:  call   0x140070410
1413774e6:  cmp    rdi,rax
1413774e9:  jb     0x1413774c0
1413774eb:  mov    al,0x1
1413774ed:  jmp    0x14137a9d7
1413774f2:  mov    eax,DWORD PTR [rbx+0x110]
1413774f8:  bt     eax,0x10
1413774fc:  jae    0x14137752c
1413774fe:  test   al,0x2
141377500:  jne    0x141378c17
141377506:  movsxd rbx,r12d
141377509:  mov    rdx,rbx
14137750c:  lea    rcx,[rip+0x1096a15]        # 0x14240df28
141377513:  call   0x1400707e0
141377518:  mov    rcx,QWORD PTR [rax]
14137751b:  mov    WORD PTR [rcx+0x7f4],0x1
141377524:  mov    rdx,rbx
141377527:  jmp    0x141378be2
14137752c:  movsxd rdx,r12d
14137752f:  lea    rcx,[rip+0x10969f2]        # 0x14240df28
141377536:  call   0x1400707e0
14137753b:  mov    r8d,0x1
141377541:  xor    r9d,r9d
141377544:  xor    edx,edx
141377546:  mov    rcx,QWORD PTR [rax]
141377549:  call   0x140aa7fe0
14137754e:  mov    al,0x1
141377550:  jmp    0x14137a9d7
