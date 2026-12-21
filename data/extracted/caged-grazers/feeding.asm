; 《矮人要塞》要塞模式  |  笼中动物的送食请求、劳动分配和实际进食
; Steam Windows x64  |  PE 基址 0x140000000  |  objdump -d -M intel --no-show-raw-insn
; 分段标题使用 RVA，范围含起点、不含终点。指令左侧为静态虚拟地址。
; 各段之间有省略，中文注释由分析者添加。说明见 ../../../docs/caged-grazers.zh-CN.md

; RVA 0x8d2160..0x8d21e7  活动单位循环。caged 或 chained 时调用 0x138b140。
1408d2160:  lea    rcx,[rbp-0x80]
1408d2164:  call   0x1400703d0
1408d2169:  mov    rcx,QWORD PTR [rax]
1408d216c:  test   BYTE PTR [rcx+0x110],0x2
1408d2173:  jne    0x1408d21e7
1408d2175:  lea    rcx,[rbp-0x80]
1408d2179:  call   0x1400703d0
1408d217e:  mov    rcx,QWORD PTR [rax]
1408d2181:  test   DWORD PTR [rcx+0x110],0x2000000
1408d218b:  jne    0x1408d21a5
1408d218d:  lea    rcx,[rbp-0x80]
1408d2191:  call   0x1400703d0
1408d2196:  mov    rcx,QWORD PTR [rax]
1408d2199:  test   DWORD PTR [rcx+0x110],0x8000000
1408d21a3:  je     0x1408d21e7
1408d21a5:  cmp    ebx,0x50
1408d21a8:  jne    0x1408d21d6
1408d21aa:  lea    rcx,[rbp-0x50]
1408d21ae:  call   0x140073ad0
1408d21b3:  mov    DWORD PTR [rbp-0x50],0x81
1408d21ba:  mov    DWORD PTR [rbp-0x44],0x64
1408d21c1:  lea    rcx,[rbp-0x80]
1408d21c5:  call   0x1400703d0
1408d21ca:  lea    rdx,[rbp-0x50]
1408d21ce:  mov    rcx,QWORD PTR [rax]
1408d21d1:  call   0x14140cc00
1408d21d6:  lea    rcx,[rbp-0x80]
1408d21da:  call   0x1400703d0
1408d21df:  mov    rcx,QWORD PTR [rax]
1408d21e2:  call   0x14138b140

; RVA 0x138b27e..0x138b2ce  笼子虚表槽 +0x440 对应 0x68610，返回假后进入请求处理。
14138b27e:  cmp    WORD PTR [rsp+0x50],r14w
14138b284:  je     0x14138b2c6
14138b286:  mov    rax,QWORD PTR [rsi]
14138b289:  mov    rcx,rsi
14138b28c:  call   QWORD PTR [rax+0x440]
14138b292:  test   al,al
14138b294:  je     0x14138b2c6
14138b296:  mov    rcx,rbp
14138b299:  call   0x141383070
14138b29e:  movsx  r9d,WORD PTR [rsp+0x60]
14138b2a4:  mov    rcx,rbp
14138b2a7:  movsx  r8d,WORD PTR [rsp+0x58]
14138b2ad:  movsx  edx,WORD PTR [rsp+0x50]
14138b2b2:  call   0x141395fd0
14138b2b7:  mov    rsi,QWORD PTR [rsp+0x20]
14138b2bc:  add    rsp,0x28
14138b2c0:  pop    r14
14138b2c2:  pop    rdi
14138b2c3:  pop    rbp
14138b2c4:  pop    rbx
14138b2c5:  ret
14138b2c6:  mov    rcx,rbp
14138b2c9:  call   0x14138b880

; RVA 0x68610..0x68613  item_cagest 虚表 RVA 0x1714b48，槽 RVA 0x1714f88。
140068610:  xor    al,al
140068612:  ret

; RVA 0x138b899..0x138b956  通过 CONTAINED_IN_ITEM 找到容器，读取位置并比较饥渴值。
14138b899:  mov    WORD PTR [rsp+0x70],bp
14138b89e:  test   DWORD PTR [rcx+0x110],0x2000000
14138b8a8:  je     0x14138b8fb
14138b8aa:  mov    rbx,QWORD PTR [rcx+0x1d8]
14138b8b1:  mov    rdi,QWORD PTR [rcx+0x1e0]
14138b8b8:  cmp    rbx,rdi
14138b8bb:  jae    0x14138b922
14138b8bd:  mov    rcx,QWORD PTR [rbx]
14138b8c0:  mov    rax,QWORD PTR [rcx]
14138b8c3:  call   QWORD PTR [rax+0x10]
14138b8c6:  cmp    eax,0xb
14138b8c9:  jne    0x14138b8d9
14138b8cb:  mov    rcx,QWORD PTR [rbx]
14138b8ce:  mov    rax,QWORD PTR [rcx]
14138b8d1:  call   QWORD PTR [rax+0x18]
14138b8d4:  test   rax,rax
14138b8d7:  jne    0x14138b8df
14138b8d9:  add    rbx,0x8
14138b8dd:  jmp    0x14138b8b8
14138b8df:  lea    r9,[rsp+0x80]
14138b8e7:  lea    r8,[rsp+0x78]
14138b8ec:  lea    rdx,[rsp+0x70]
14138b8f1:  mov    rcx,rax
14138b8f4:  call   0x140ca6c40
14138b8f9:  jmp    0x14138b922
14138b8fb:  movzx  eax,WORD PTR [rcx+0xa8]
14138b902:  mov    WORD PTR [rsp+0x70],ax
14138b907:  movzx  eax,WORD PTR [rcx+0xaa]
14138b90e:  mov    WORD PTR [rsp+0x78],ax
14138b913:  movzx  eax,WORD PTR [rcx+0xac]
14138b91a:  mov    WORD PTR [rsp+0x80],ax
14138b922:  cmp    WORD PTR [rsp+0x70],bp
14138b927:  je     0x14138bcee
14138b92d:  xor    r13b,r13b
14138b930:  xor    r12b,r12b
14138b933:  mov    ecx,DWORD PTR [rsi+0x98c]
14138b939:  cmp    ecx,0xc350
14138b93f:  jge    0x14138b956
14138b941:  mov    eax,DWORD PTR [rsi+0x988]
14138b947:  cmp    eax,0x124f8
14138b94c:  jge    0x14138b9a4
14138b94e:  cmp    ecx,0x61a8
14138b954:  jl     0x14138b999

; RVA 0x138b999..0x138b9d4  饥饿值至少 0xc350 时可以请求食物，检查请求冷却。
14138b999:  cmp    eax,0xc350
14138b99e:  jl     0x14138bcee
14138b9a4:  mov    r12b,0x1
14138b9a7:  lea    r15,[rsi+0x9a8]
14138b9ae:  mov    rax,QWORD PTR [r15]
14138b9b1:  lea    rbp,[r15+0x8]
14138b9b5:  mov    rcx,QWORD PTR [rbp+0x0]
14138b9b9:  nop    DWORD PTR [rax+0x0]
14138b9c0:  cmp    rax,rcx
14138b9c3:  jae    0x14138b9d4
14138b9c5:  mov    rdx,QWORD PTR [rax]
14138b9c8:  cmp    WORD PTR [rdx],0x1
14138b9cc:  je     0x14138b984
14138b9ce:  add    rax,0x8
14138b9d2:  jmp    0x14138b9c0

; RVA 0x138ba69..0x138bac9  已有 GiveFood 或 GiveFoodPet 任务时，按接收者去重。
14138ba69:  mov    rdi,QWORD PTR [r14]
14138ba6c:  movzx  eax,WORD PTR [rdi+0x14]
14138ba70:  cmp    ax,r9w
14138ba74:  je     0x14138ba7b
14138ba76:  cmp    ax,dx
14138ba79:  jne    0x14138bacf
14138ba7b:  test   r12b,r12b
14138ba7e:  je     0x14138bacf
14138ba80:  mov    rbx,QWORD PTR [rdi+0xb0]
14138ba87:  mov    rdi,QWORD PTR [rdi+0xb8]
14138ba8e:  xchg   ax,ax
14138ba90:  cmp    rbx,rdi
14138ba93:  jae    0x14138bab4
14138ba95:  mov    rcx,QWORD PTR [rbx]
14138ba98:  mov    rax,QWORD PTR [rcx]
14138ba9b:  call   QWORD PTR [rax+0x10]
14138ba9e:  cmp    eax,0x16
14138baa1:  je     0x14138baa9
14138baa3:  add    rbx,0x8
14138baa7:  jmp    0x14138ba90
14138baa9:  mov    rcx,QWORD PTR [rbx]
14138baac:  mov    rax,QWORD PTR [rcx]
14138baaf:  call   QWORD PTR [rax+0x20]
14138bab2:  jmp    0x14138bab8
14138bab4:  xor    ecx,ecx
14138bab6:  mov    eax,ecx
14138bab8:  cmp    rax,rsi
14138babb:  jne    0x14138bac9
14138babd:  xor    r12b,r12b
14138bac0:  test   r13b,r13b
14138bac3:  je     0x14138bcee

; RVA 0x138bc36..0x138bcee  通过额外条件后创建 GiveFood（0xb1），以 0x16 关联食物接收者。
14138bc36:  movzx  r9d,WORD PTR [rsi+0xac]
14138bc3e:  movzx  r8d,WORD PTR [rsi+0xaa]
14138bc46:  movzx  edx,WORD PTR [rsi+0xa8]
14138bc4d:  mov    rcx,rsi
14138bc50:  call   0x1413ce080
14138bc55:  test   al,al
14138bc57:  jne    0x14138bcee
14138bc5d:  test   r13b,r13b
14138bc60:  je     0x14138bc89
14138bc62:  mov    ecx,0x148
14138bc67:  call   0x141557600
14138bc6c:  mov    QWORD PTR [rsp+0x88],rax
14138bc74:  xor    edx,edx
14138bc76:  mov    rcx,rax
14138bc79:  call   0x140d1d260
14138bc7e:  mov    rbx,rax
14138bc81:  mov    WORD PTR [rax+0x14],0xb0
14138bc87:  jmp    0x14138bcb3
14138bc89:  test   r12b,r12b
14138bc8c:  je     0x14138bcee
14138bc8e:  mov    ecx,0x148
14138bc93:  call   0x141557600
14138bc98:  mov    QWORD PTR [rsp+0x88],rax
14138bca0:  xor    edx,edx
14138bca2:  mov    rcx,rax
14138bca5:  call   0x140d1d260
14138bcaa:  mov    rbx,rax
14138bcad:  mov    WORD PTR [rax+0x14],0xb1
14138bcb3:  mov    eax,0xffff8ad0
14138bcb8:  mov    DWORD PTR [rbx+0x1c],0x8ad08ad0
14138bcbf:  mov    WORD PTR [rbx+0x20],ax
14138bcc3:  mov    r8d,DWORD PTR [rdi]
14138bcc6:  mov    edx,0x16
14138bccb:  mov    rcx,rbx
14138bcce:  call   0x140d248f0
14138bcd3:  or     DWORD PTR [rbx+0x2c],0x10
14138bcd7:  mov    rcx,rbx
14138bcda:  call   0x140d24d10
14138bcdf:  mov    rdx,rbx
14138bce2:  lea    rcx,[rip+0x1083327]        # 0x14240f010
14138bce9:  call   0x140d285b0

; RVA 0xd28b86..0xd28bab  任务分派。索引表 0xd30670[0xb1] = 8，跳转表 0xd30640[8] = 0xd2bc7f。
140d28b86:  movsx  rdx,WORD PTR [r14+0x14]
140d28b8b:  cmp    edx,0xe3
140d28b91:  ja     0x140d2c9c9
140d28b97:  movzx  eax,BYTE PTR [rsi+rdx*1+0xd30670]
140d28b9f:  mov    ecx,DWORD PTR [rsi+rax*4+0xd30640]
140d28ba6:  add    rcx,rsi
140d28ba9:  jmp    rcx

; RVA 0xd2bc7f..0xd2bd2b  取得接收者和位置，检查可达性。普通动物使用 unit + 0xac9 的 ANIMALCARE。
140d2bc7f:  mov    edx,0x16
140d2bc84:  mov    rcx,r14
140d2bc87:  call   0x140d24c30
140d2bc8c:  mov    r15,rax
140d2bc8f:  test   rax,rax
140d2bc92:  jne    0x140d2bcad
140d2bc94:  mov    rdx,r14
140d2bc97:  lea    rcx,[rip+0x16e3372]        # 0x14240f010
140d2bc9e:  call   0x140d1e440
140d2bca3:  mov    r15,QWORD PTR [rsp+0x78]
140d2bca8:  jmp    0x140d28f64
140d2bcad:  lea    r9,[rbp-0x48]
140d2bcb1:  lea    r8,[rbp-0x24]
140d2bcb5:  lea    rdx,[rbp-0x20]
140d2bcb9:  mov    rcx,r15
140d2bcbc:  call   0x1413839e0
140d2bcc1:  xor    r14d,r14d
140d2bcc4:  test   r12,r12
140d2bcc7:  jle    0x140d2bca3
140d2bcc9:  xor    edi,edi
140d2bccb:  nop    DWORD PTR [rax+rax*1+0x0]
140d2bcd0:  mov    rbx,QWORD PTR [rbp+r14*8+0x3180]
140d2bcd8:  cmp    rbx,r15
140d2bcdb:  je     0x140d2bec6
140d2bce1:  mov    BYTE PTR [rsp+0x20],0x1
140d2bce6:  movzx  r9d,WORD PTR [rbp-0x48]
140d2bceb:  movzx  r8d,WORD PTR [rbp-0x24]
140d2bcf0:  movzx  edx,WORD PTR [rbp-0x20]
140d2bcf4:  mov    rcx,rbx
140d2bcf7:  call   0x1413c0eb0
140d2bcfc:  test   al,al
140d2bcfe:  je     0x140d2bec6
140d2bd04:  mov    edx,0x3a
140d2bd09:  mov    rcx,r15
140d2bd0c:  call   0x1400747f0
140d2bd11:  test   al,al
140d2bd13:  je     0x140d2bd1e
140d2bd15:  cmp    BYTE PTR [rbx+0xacf],0x0
140d2bd1c:  jmp    0x140d2bd25
140d2bd1e:  cmp    BYTE PTR [rbx+0xac9],0x0
140d2bd25:  je     0x140d2bec6

; RVA 0xd2bdb6..0xd2bdcc  接收者的主人 ID 与候选者 ID 相同时提高评分。
140d2bdb6:  mov    eax,DWORD PTR [r15+0x3bc]
140d2bdbd:  lea    ecx,[rsi+0x4e20]
140d2bdc3:  cmp    eax,DWORD PTR [rbx+0x130]
140d2bdc9:  cmovne ecx,esi

; RVA 0x1393349..0x139338e  有主宠物的另一条路径。0x124f8 为 75000。
141393349:  mov    rbp,QWORD PTR [rbx]
14139334c:  mov    ecx,DWORD PTR [rbp+0x110]
141393352:  test   cl,0x2
141393355:  jne    0x141393447
14139335b:  mov    eax,DWORD PTR [r13+0x130]
141393362:  cmp    DWORD PTR [rbp+0x3bc],eax
141393368:  jne    0x141393447
14139336e:  cmp    DWORD PTR [rbp+0x98c],0xc350
141393378:  jge    0x141393468
14139337e:  cmp    DWORD PTR [rbp+0x988],0x124f8
141393388:  jge    0x141393450

; RVA 0x1393450..0x1393468  宠物送食行动 0x27。
141393450:  mov    DWORD PTR [r12],0x27
141393458:  mov    eax,DWORD PTR [rbp+0x130]
14139345e:  mov    DWORD PTR [r12+0x38],eax
141393463:  jmp    0x1413934fb

; RVA 0x15113d0..0x15113ef  行动跳转表 0x151d818[0x27] = 0x1515764。
1415113d0:  movsxd rax,DWORD PTR [rdx]
1415113d3:  cmp    eax,0x79
1415113d6:  ja     0x14151d7ec
1415113dc:  lea    rdi,[rip+0xfffffffffeaeec1d]        # 0x140000000
1415113e3:  mov    eax,DWORD PTR [rdi+rax*4+0x151d818]
1415113ea:  add    rax,rdi
1415113ed:  jmp    rax

; RVA 0x151573b..0x1515771  行动 0x27 在 0x1515764 创建 GiveFoodPet（0xb3），复用前面的接收者绑定。
14151573b:  call   0x1400fece0
141515740:  mov    WORD PTR [rax+0x14],0xb2
141515746:  mov    edx,0x16
14151574b:  mov    rbx,rax
14151574e:  mov    r8d,DWORD PTR [r12+0x38]
141515753:  mov    rcx,rax
141515756:  call   0x140d248f0
14151575b:  or     DWORD PTR [rbx+0x2c],0x10
14151575f:  jmp    0x141512cd5
141515764:  call   0x1400fece0
141515769:  mov    WORD PTR [rax+0x14],0xb3
14151576f:  jmp    0x141515746

; RVA 0xa07ff5..0xa08091  任务号减 5。对于 0xb1 和 0xb3，第一组表跳到 0xa08078，第二组表均取索引 0x34，转到 0xa16a0d。
140a07ff5:  mov    r10,QWORD PTR [rsp+0x68]
140a07ffa:  movsx  r8d,WORD PTR [r10+0x14]
140a07fff:  lea    r9d,[r8-0x5]
140a08003:  mov    r13d,0xffff8ad0
140a08009:  lea    r11,[rip+0xffffffffff5f7ff0]        # 0x140000000
140a08010:  cmp    r9d,0xc3
140a08017:  ja     0x140a0806b
140a08019:  movsxd rax,r9d
140a0801c:  movzx  eax,BYTE PTR [r11+rax*1+0xa1b004]
140a08025:  mov    edx,DWORD PTR [r11+rax*4+0xa1affc]
140a0802d:  add    rdx,r11
140a08030:  jmp    rdx
140a08032:  mov    rax,QWORD PTR [rsp+0x60]
140a08037:  cmp    WORD PTR [rax+0xc0],r13w
140a0803f:  jne    0x140a08078
140a08041:  mov    QWORD PTR [rsp+0x20],0x0
140a0804a:  xor    r9d,r9d
140a0804d:  xor    r8d,r8d
140a08050:  xor    edx,edx
140a08052:  mov    rcx,rax
140a08055:  call   0x1413415a0
140a0805a:  lea    rcx,[rip+0xce92ff]        # 0x1416f1360
140a08061:  call   0x140547e30
140a08066:  jmp    0x140a08216
140a0806b:  cmp    r9d,0xf2
140a08072:  ja     0x140a081ff
140a08078:  movsxd rax,r9d
140a0807b:  movzx  eax,BYTE PTR [r11+rax*1+0xa1b208]
140a08084:  mov    ecx,DWORD PTR [r11+rax*4+0xa1b0c8]
140a0808c:  add    rcx,r11
140a0808f:  jmp    rcx

; RVA 0xa16a0d..0xa16a24  查询 UNIT_FOODRECEIVER。
140a16a0d:  mov    ebx,0x16
140a16a12:  mov    edx,ebx
140a16a14:  mov    rcx,r10
140a16a17:  call   0x140d24c30
140a16a1c:  mov    rdi,rax
140a16a1f:  test   rax,rax
140a16a22:  jne    0x140a16a6d

; RVA 0xa16a6d..0xa16a85  关笼或拴系的接收者直接转到 0xa16ace。
140a16a6d:  test   DWORD PTR [rax+0x110],0xa000000
140a16a77:  jne    0x140a16ace
140a16a79:  mov    rcx,rdi
140a16a7c:  call   0x1413ab2c0
140a16a81:  test   al,al
140a16a83:  jne    0x140a16ace

; RVA 0xa16ace..0xa16b6d  从接收者位置判断可达性，尚未选定食物时调用 0x1393640。
140a16ace:  lea    r9,[rbp+0x164]
140a16ad5:  lea    r8,[rbp+0xc4]
140a16adc:  lea    rdx,[rbp+0xa0]
140a16ae3:  mov    rcx,rdi
140a16ae6:  call   0x1413839e0
140a16aeb:  movzx  edx,WORD PTR [rbp+0xa0]
140a16af2:  cmp    dx,r13w
140a16af6:  mov    r13,QWORD PTR [rsp+0x60]
140a16afb:  je     0x140a16e93
140a16b01:  mov    BYTE PTR [rsp+0x20],0x1
140a16b06:  movzx  r9d,WORD PTR [rbp+0x164]
140a16b0e:  movzx  r8d,WORD PTR [rbp+0xc4]
140a16b16:  mov    rcx,r13
140a16b19:  call   0x1413c0eb0
140a16b1e:  test   al,al
140a16b20:  je     0x140a16e93
140a16b26:  mov    rcx,QWORD PTR [rsp+0x68]
140a16b2b:  sub    rcx,0xffffffffffffff80
140a16b2f:  call   0x140070410
140a16b34:  mov    r15d,0xffffffff
140a16b3a:  test   rax,rax
140a16b3d:  jne    0x140a16b82
140a16b3f:  mov    QWORD PTR [rsp+0x20],rdi
140a16b44:  xor    r9d,r9d
140a16b47:  lea    r8,[rbp+0x538]
140a16b4e:  lea    rdx,[rbp+0x680]
140a16b55:  mov    rcx,r13
140a16b58:  call   0x141393640
140a16b5d:  mov    rdx,QWORD PTR [rbp+0x538]
140a16b64:  test   rdx,rdx
140a16b67:  je     0x140a16cd9

; RVA 0xa16d24..0xa16d6f  检查照料者和接收者在同一高度且距离足够近。
140a16d24:  movzx  edx,WORD PTR [r13+0xaa]
140a16d2c:  sub    dx,WORD PTR [rbp+0xc4]
140a16d33:  movzx  ecx,WORD PTR [r13+0xa8]
140a16d3b:  sub    cx,WORD PTR [rbp+0xa0]
140a16d42:  call   0x140073730
140a16d47:  movzx  r9d,WORD PTR [rbp+0x164]
140a16d4f:  cmp    ax,0x1
140a16d53:  jg     0x140a16e49
140a16d59:  cmp    WORD PTR [r13+0xac],r9w
140a16d61:  jne    0x140a16e49
140a16d67:  mov    rcx,r13
140a16d6a:  call   0x141388090

; RVA 0xa16dda..0xa16de5  把接收者和食物传给进食函数。
140a16dda:  mov    rdx,rbx
140a16ddd:  mov    rcx,rdi
140a16de0:  call   0x14135dad0

; RVA 0x135db11..0x135dc25  根据食物计算饱腹量，扣减饥饿并设置零下限，随后查找笼子。
14135db11:  mov    ebx,0xc350
14135db16:  mov    rax,QWORD PTR [rsi]
14135db19:  mov    rcx,rsi
14135db1c:  call   QWORD PTR [rax]
14135db1e:  mov    r15d,0x1
14135db24:  test   ax,ax
14135db27:  je     0x14135db47
14135db29:  mov    rax,QWORD PTR [rsi]
14135db2c:  mov    rcx,rsi
14135db2f:  call   QWORD PTR [rax]
14135db31:  cmp    ax,0x4b
14135db35:  je     0x14135db47
14135db37:  mov    rax,QWORD PTR [rsi]
14135db3a:  mov    rcx,rsi
14135db3d:  call   QWORD PTR [rax+0x2a8]
14135db43:  test   al,al
14135db45:  je     0x14135db7a
14135db47:  mov    rax,QWORD PTR [rsi]
14135db4a:  mov    rcx,rsi
14135db4d:  call   QWORD PTR [rax+0x70]
14135db50:  cmp    eax,r15d
14135db53:  jne    0x14135db5a
14135db55:  mov    ebx,r15d
14135db58:  jmp    0x14135db7a
14135db5a:  cmp    eax,0x96
14135db5f:  jge    0x14135db7a
14135db61:  imul   ecx,eax,0xc350
14135db67:  mov    eax,0x1b4e81b5
14135db6c:  imul   ecx
14135db6e:  mov    ebx,edx
14135db70:  sar    ebx,0x4
14135db73:  mov    eax,ebx
14135db75:  shr    eax,0x1f
14135db78:  add    ebx,eax
14135db7a:  sub    DWORD PTR [r13+0x988],ebx
14135db81:  mov    ecx,DWORD PTR [r13+0x994]
14135db88:  add    ecx,ebx
14135db8a:  mov    DWORD PTR [r13+0x994],ecx
14135db91:  cmp    ecx,0x493e0
14135db97:  jle    0x14135dba4
14135db99:  mov    DWORD PTR [r13+0x994],0x493e0
14135dba4:  mov    rax,QWORD PTR [rsi]
14135dba7:  mov    rcx,rsi
14135dbaa:  call   QWORD PTR [rax+0x38]
14135dbad:  cmp    ax,0x6
14135dbb1:  je     0x14135dbba
14135dbb3:  add    DWORD PTR [r13+0x998],ebx
14135dbba:  cmp    DWORD PTR [r13+0x988],0x0
14135dbc2:  jge    0x14135dbcf
14135dbc4:  mov    DWORD PTR [r13+0x988],0x0
14135dbcf:  mov    r8d,0x64
14135dbd5:  mov    rdx,rsi
14135dbd8:  mov    rcx,r13
14135dbdb:  call   0x1413fac20
14135dbe0:  xor    r12d,r12d
14135dbe3:  test   DWORD PTR [r13+0x110],0x2000000
14135dbee:  je     0x14135dc25
14135dbf0:  mov    rbx,QWORD PTR [r13+0x1d8]
14135dbf7:  mov    rdi,QWORD PTR [r13+0x1e0]
14135dbfe:  xchg   ax,ax
14135dc00:  cmp    rbx,rdi
14135dc03:  jae    0x14135dc25
14135dc05:  mov    rcx,QWORD PTR [rbx]
14135dc08:  mov    rax,QWORD PTR [rcx]
14135dc0b:  call   QWORD PTR [rax+0x10]
14135dc0e:  cmp    eax,0xb
14135dc11:  je     0x14135dc19
14135dc13:  add    rbx,0x8
14135dc17:  jmp    0x14135dc00
14135dc19:  mov    rcx,QWORD PTR [rbx]
14135dc1c:  mov    rax,QWORD PTR [rcx]
14135dc1f:  call   QWORD PTR [rax+0x18]
14135dc22:  mov    r12,rax
