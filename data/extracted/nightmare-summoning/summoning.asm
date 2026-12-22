; 《矮人要塞》召唤梦魇  |  标志解析、位置选择、自动施法与共用召唤函数
; Steam Windows x64  |  PE 基址 0x140000000  |  objdump -d -M intel --no-show-raw-insn
; 分段标题使用 RVA，范围含起点、不含终点。指令左侧为静态虚拟地址。
; 各段之间有省略，中文注释由分析者添加。说明见 ../../../docs/nightmare-summoning.zh-CN.md

; RVA 0xc6929d..0xc692be  识别 IE_CREATURE_CASTE_FLAG，字符串位于 0x141712ec8。
140c6929d:  cmp    rdi,0x16
140c692a1:  jne    0x140c694a6
140c692a7:  mov    r8,rdi
140c692aa:  lea    rdx,[rip+0xaa9c17]        # 0x141712ec8
140c692b1:  call   0x141558d84
140c692b6:  test   eax,eax
140c692b8:  jne    0x140c694a6

; RVA 0xc69460..0xc694a1  解析 caste 标志，写入效果对象 +0x130 处的列表。
140c69460:  test   r14,r14
140c69463:  je     0x140c694a1
140c69465:  lea    rcx,[rbp-0x79]
140c69469:  call   0x140c65dd0
140c6946e:  mov    DWORD PTR [rsp+0x48],eax
140c69472:  cmp    eax,0xffffffff
140c69475:  je     0x140c694a1
140c69477:  mov    rcx,QWORD PTR [rsp+0x68]
140c6947c:  add    rcx,0x130
140c69483:  mov    rdx,QWORD PTR [rcx+0x8]
140c69487:  cmp    rdx,QWORD PTR [rcx+0x10]
140c6948b:  je     0x140c69496
140c6948d:  mov    DWORD PTR [rdx],eax
140c6948f:  add    QWORD PTR [rcx+0x8],0x4
140c69494:  jmp    0x140c694a1
140c69496:  lea    r8,[rsp+0x48]
140c6949b:  call   0x1400723e0
140c694a0:  nop

; RVA 0xc681ad..0xc681e7  NIGHT_CREATURE_NIGHTMARE 字符串位于 0x1416a3b80，枚举值为 0xb0（176）。
140c681ad:  mov    rcx,rbx
140c681b0:  cmp    rsi,0xf
140c681b4:  jbe    0x140c681b9
140c681b6:  mov    rcx,QWORD PTR [rbx]
140c681b9:  cmp    rdi,0x18
140c681bd:  jne    0x140c681e7
140c681bf:  mov    r8,rdi
140c681c2:  lea    rdx,[rip+0xa3b9b7]        # 0x1416a3b80
140c681c9:  call   0x141558d84
140c681ce:  test   eax,eax
140c681d0:  jne    0x140c681e7
140c681d2:  mov    eax,0xb0
140c681d7:  mov    rbx,QWORD PTR [rsp+0x30]
140c681dc:  mov    rsi,QWORD PTR [rsp+0x38]
140c681e1:  add    rsp,0x20
140c681e5:  pop    rdi
140c681e6:  ret

; RVA 0xc69a3d..0xc69a51  识别 IE_TIME_RANGE，字符串位于 0x141712e40。
140c69a3d:  lea    rdx,[rip+0xaa93fc]        # 0x141712e40
140c69a44:  call   0x141558d84
140c69a49:  test   eax,eax
140c69a4b:  jne    0x140c69f29

; RVA 0xc69e22..0xc69e93  将时间下限和上限分别写到 +0x168、+0x16c。
140c69e22:  cmp    QWORD PTR [rbp-0x61],0xf
140c69e27:  cmova  rcx,QWORD PTR [rbp-0x79]
140c69e2c:  call   QWORD PTR [rip+0x99baee]        # 0x141605920
140c69e32:  mov    rbx,QWORD PTR [rsp+0x68]
140c69e37:  mov    DWORD PTR [rbx+0x168],eax
140c69e3d:  lea    rcx,[rbp-0x59]
140c69e41:  cmp    QWORD PTR [rbp-0x41],0xf
140c69e46:  cmova  rcx,QWORD PTR [rbp-0x59]
140c69e4b:  call   QWORD PTR [rip+0x99bacf]        # 0x141605920
140c69e51:  mov    DWORD PTR [rbx+0x16c],eax
140c69e57:  mov    ecx,DWORD PTR [rbx+0x168]
140c69e5d:  cmp    ecx,0x1
140c69e60:  jge    0x140c69e71
140c69e62:  mov    DWORD PTR [rbx+0x168],0x1
140c69e6c:  mov    ecx,0x1
140c69e71:  cmp    eax,0x1
140c69e74:  jge    0x140c69e85
140c69e76:  mov    DWORD PTR [rbx+0x16c],0x1
140c69e80:  mov    eax,0x1
140c69e85:  cmp    ecx,eax
140c69e87:  mov    rcx,QWORD PTR [rbp-0x61]
140c69e8b:  jbe    0x140c69e99
140c69e8d:  mov    DWORD PTR [rbx+0x168],eax

; RVA 0x867d89..0x867e99  冒险模式的 SUMMON_UNIT 分支。位置模式 6 从 +0x78 取距离，调用 0x140a51720 搜索附近位置。
140867d89:  mov    rax,QWORD PTR [r15]
140867d8c:  mov    rcx,r15
140867d8f:  call   QWORD PTR [rax]
140867d91:  cmp    ax,0x8
140867d95:  jne    0x140868001
140867d9b:  mov    rcx,QWORD PTR [r15+0x28]
140867d9f:  mov    rax,QWORD PTR [r15+0x30]
140867da3:  sub    rax,rcx
140867da6:  sar    rax,0x2
140867daa:  cmp    rax,0x1
140867dae:  jb     0x140868001
140867db4:  xor    r13d,r13d
140867db7:  mov    edi,r13d
140867dba:  movsxd rcx,DWORD PTR [rcx]
140867dbd:  mov    rax,QWORD PTR [rsi+0x68]
140867dc1:  mov    rbx,QWORD PTR [rax+rcx*8]
140867dc5:  mov    rax,QWORD PTR [rbx]
140867dc8:  mov    rcx,rbx
140867dcb:  call   QWORD PTR [rax]
140867dcd:  cmp    ax,0x1
140867dd1:  jne    0x140867dfa
140867dd3:  cmp    DWORD PTR [rbx+0x50],0x1
140867dd7:  jne    0x140866c64
140867ddd:  lea    r9,[rbp+0x70]
140867de1:  lea    r8,[rbp+0x74]
140867de5:  lea    rdx,[rbp+0x78]
140867de9:  mov    rcx,QWORD PTR [rip+0x1ba6180]        # 0x14240df70
140867df0:  call   0x1413839e0
140867df5:  jmp    0x140867e99
140867dfa:  mov    rax,QWORD PTR [rbx]
140867dfd:  mov    rcx,rbx
140867e00:  call   QWORD PTR [rax]
140867e02:  cmp    ax,0x3
140867e06:  jne    0x140866c64
140867e0c:  mov    eax,DWORD PTR [rbx+0x50]
140867e0f:  cmp    eax,0x6
140867e12:  jne    0x140867e19
140867e14:  mov    edi,DWORD PTR [rbx+0x78]
140867e17:  jmp    0x140867e25
140867e19:  add    eax,0xfffffffc
140867e1c:  cmp    eax,0x1
140867e1f:  ja     0x140866c64
140867e25:  lea    r9,[rbp+0x70]
140867e29:  lea    r8,[rbp+0x74]
140867e2d:  lea    rdx,[rbp+0x78]
140867e31:  mov    rcx,QWORD PTR [rip+0x1ba6138]        # 0x14240df70
140867e38:  call   0x1413839e0
140867e3d:  test   edi,edi
140867e3f:  jle    0x140867e99
140867e41:  movzx  edx,di
140867e44:  mov    rcx,QWORD PTR [rip+0x1ba6125]        # 0x14240df70
140867e4b:  call   0x140a51720
140867e50:  mov    ecx,DWORD PTR [rip+0x18f2a2a]        # 0x14215a880
140867e56:  test   ecx,ecx
140867e58:  jle    0x140867e99
140867e5a:  call   0x1400734f0
140867e5f:  movsxd rcx,eax
140867e62:  lea    rax,[rcx+rcx*2]
140867e66:  lea    rcx,[rax*4+0x0]
140867e6e:  lea    rdx,[rip+0xffffffffff79818b]        # 0x140000000
140867e75:  movzx  eax,WORD PTR [rcx+rdx*1+0x1bdc480]
140867e7d:  mov    WORD PTR [rbp+0x78],ax
140867e81:  movzx  eax,WORD PTR [rcx+rdx*1+0x1bdc482]
140867e89:  mov    WORD PTR [rbp+0x74],ax
140867e8d:  movzx  eax,WORD PTR [rcx+rdx*1+0x1bdc484]
140867e95:  mov    WORD PTR [rbp+0x70],ax

; RVA 0x867fa8..0x868001  冒险者传递 x、y、z 至栈上的 +0x20、+0x28、+0x30，调用 0x140633090。
140867fa8:  mov    QWORD PTR [rbp+0x210],r13
140867faf:  mov    eax,0xffffffff
140867fb4:  mov    DWORD PTR [rbp+0x218],eax
140867fba:  mov    DWORD PTR [rbp+0x208],0x2
140867fc4:  movzx  eax,WORD PTR [rbp+0x70]
140867fc8:  mov    WORD PTR [rsp+0x30],ax
140867fcd:  movzx  eax,WORD PTR [rbp+0x74]
140867fd1:  mov    WORD PTR [rsp+0x28],ax
140867fd6:  movzx  eax,WORD PTR [rbp+0x78]
140867fda:  mov    WORD PTR [rsp+0x20],ax
140867fdf:  lea    r9,[rbp+0x208]
140867fe6:  mov    r8,r15
140867fe9:  mov    rdx,QWORD PTR [rip+0x1ba5f80]        # 0x14240df70
140867ff0:  lea    rcx,[rip+0x1b92359]        # 0x1423fa350
140867ff7:  call   0x140633090
140867ffc:  mov    BYTE PTR [rsp+0x71],0x1

; RVA 0x13fbdea..0x13fbe15  能力未给出使用提示时，按交互场景筛选。
1413fbdea:  mov    r8,QWORD PTR [rbp+0x50]
1413fbdee:  mov    rbx,QWORD PTR [r13+0x200]
1413fbdf5:  mov    r9d,0x1
1413fbdfb:  mov    rax,QWORD PTR [r13+0x208]
1413fbe02:  movsxd rcx,DWORD PTR [r8]
1413fbe05:  sub    rax,rbx
1413fbe08:  sar    rax,0x2
1413fbe0c:  test   rax,rax
1413fbe0f:  je     0x1413fc182

; RVA 0x13fc182..0x13fc1af  场景筛选的后续分支，结合反编译文件第 9 节阅读。
1413fc182:  test   ecx,ecx
1413fc184:  je     0x1413fc02d
1413fc18a:  sub    ecx,0x2
1413fc18d:  je     0x1413fc02d
1413fc193:  sub    ecx,r9d
1413fc196:  je     0x1413fc02d
1413fc19c:  cmp    ecx,0x2
1413fc19f:  je     0x1413fc02d
1413fc1a5:  mov    eax,0x4
1413fc1aa:  jmp    0x1413fc26d

; RVA 0x1400227..0x14002c2  自动施法的 SUMMON_UNIT 分支。效果类型 8，位置目标 3，附近随机位置 6。
141400227:  mov    rax,QWORD PTR [r13+0x0]
14140022b:  mov    rcx,r13
14140022e:  call   QWORD PTR [rax]
141400230:  cmp    ax,0x8
141400234:  jne    0x1414003fb
14140023a:  mov    rcx,QWORD PTR [r13+0x28]
14140023e:  mov    rax,QWORD PTR [r13+0x30]
141400242:  sub    rax,rcx
141400245:  sar    rax,0x2
141400249:  cmp    rax,0x1
14140024d:  jb     0x1414003fb
141400253:  xor    esi,esi
141400255:  movsxd rcx,DWORD PTR [rcx]
141400258:  mov    r14,QWORD PTR [rbp+0x30]
14140025c:  mov    rax,QWORD PTR [r14+0x68]
141400260:  mov    rbx,QWORD PTR [rax+rcx*8]
141400264:  mov    rax,QWORD PTR [rbx]
141400267:  mov    rcx,rbx
14140026a:  call   QWORD PTR [rax]
14140026c:  cmp    ax,0x1
141400270:  jne    0x14140027e
141400272:  cmp    DWORD PTR [rbx+0x50],0x1
141400276:  jne    0x141401e89
14140027c:  jmp    0x1414002a9
14140027e:  mov    rax,QWORD PTR [rbx]
141400281:  mov    rcx,rbx
141400284:  call   QWORD PTR [rax]
141400286:  cmp    ax,0x3
14140028a:  jne    0x141401e89
141400290:  mov    eax,DWORD PTR [rbx+0x50]
141400293:  cmp    eax,0x6
141400296:  jne    0x14140029d
141400298:  mov    esi,DWORD PTR [rbx+0x78]
14140029b:  jmp    0x1414002a9
14140029d:  add    eax,0xfffffffc
1414002a0:  cmp    eax,0x1
1414002a3:  ja     0x141401e89
1414002a9:  mov    eax,0xffff8ad0
1414002ae:  mov    WORD PTR [rbp+0x44],ax
1414002b2:  mov    rdi,QWORD PTR [rbp-0x40]
1414002b6:  test   DWORD PTR [rdi+0x110],0x2000000
1414002c0:  je     0x141400311

; RVA 0x1400311..0x140038a  取得施法者位置，搜索附近位置并选取候选坐标。
141400311:  movzx  eax,WORD PTR [rdi+0xa8]
141400318:  mov    WORD PTR [rbp+0x44],ax
14140031c:  movzx  eax,WORD PTR [rdi+0xaa]
141400323:  mov    WORD PTR [rbp+0x58],ax
141400327:  movzx  eax,WORD PTR [rdi+0xac]
14140032e:  mov    WORD PTR [rbp+0x5c],ax
141400332:  test   esi,esi
141400334:  jle    0x14140038a
141400336:  movzx  edx,si
141400339:  mov    rcx,rdi
14140033c:  call   0x140a51720
141400341:  mov    ecx,DWORD PTR [rip+0xd5a539]        # 0x14215a880
141400347:  test   ecx,ecx
141400349:  jle    0x14140038a
14140034b:  call   0x1400734f0
141400350:  movsxd rcx,eax
141400353:  lea    rax,[rcx+rcx*2]
141400357:  lea    rcx,[rax*4+0x0]
14140035f:  lea    rdx,[rip+0xfffffffffebffc9a]        # 0x140000000
141400366:  movzx  eax,WORD PTR [rcx+rdx*1+0x1bdc480]
14140036e:  mov    WORD PTR [rbp+0x44],ax
141400372:  movzx  eax,WORD PTR [rcx+rdx*1+0x1bdc482]
14140037a:  mov    WORD PTR [rbp+0x58],ax
14140037e:  movzx  eax,WORD PTR [rcx+rdx*1+0x1bdc484]
141400386:  mov    WORD PTR [rbp+0x5c],ax

; RVA 0x14003c2..0x14003fb  将三个坐标传到栈上，调用与冒险模式相同的 0x140633090。
1414003c2:  movzx  eax,WORD PTR [rbp+0x5c]
1414003c6:  mov    WORD PTR [rsp+0x30],ax
1414003cb:  movzx  eax,WORD PTR [rbp+0x58]
1414003cf:  mov    WORD PTR [rsp+0x28],ax
1414003d4:  movzx  eax,WORD PTR [rbp+0x44]
1414003d8:  mov    WORD PTR [rsp+0x20],ax
1414003dd:  mov    r9,QWORD PTR [rbp+0xf8]
1414003e4:  mov    r8,r13
1414003e7:  mov    rdx,rdi
1414003ea:  lea    rcx,[rip+0xff9f5f]        # 0x1423fa350
1414003f1:  call   0x140633090
1414003f6:  mov    BYTE PTR [rsp+0x71],0x1

; RVA 0x633233..0x6332a5  遍历效果所需的 caste 标志，在 +0x6a8 指向的位数组中逐个判断。
140633233:  cmp    rbx,rdi
140633236:  jae    0x140633547
14063323c:  mov    r15b,0x1
14063323f:  mov    rax,QWORD PTR [r13+0x130]
140633246:  mov    rdx,QWORD PTR [r13+0x138]
14063324d:  nop    DWORD PTR [rax]
140633250:  cmp    rax,rdx
140633253:  jae    0x1406332a5
140633255:  mov    r9,QWORD PTR [rbx]
140633258:  mov    ecx,DWORD PTR [rax]
14063325a:  test   ecx,ecx
14063325c:  js     0x14063351c
140633262:  mov    r8d,ecx
140633265:  sar    r8d,0x3
140633269:  test   r8d,r8d
14063326c:  js     0x14063351c
140633272:  cmp    r8d,DWORD PTR [r9+0x6b0]
140633279:  jge    0x14063351c
14063327f:  and    ecx,0x7
140633282:  mov    r10d,0x1
140633288:  shl    r10d,cl
14063328b:  movsxd r8,r8d
14063328e:  mov    rcx,QWORD PTR [r9+0x6a8]
140633295:  test   BYTE PTR [r8+rcx*1],r10b
140633299:  je     0x14063351c
14063329f:  add    rax,0x4
1406332a3:  jmp    0x140633250

; RVA 0x633b8d..0x633c09  用上限减下限再加一确定随机范围，写入新单位 +0x34c。
140633b8d:  mov    eax,DWORD PTR [r13+0x168]
140633b94:  cmp    eax,0xffffffff
140633b97:  je     0x140633beb
140633b99:  mov    edi,DWORD PTR [r13+0x16c]
140633ba0:  sub    edi,eax
140633ba2:  inc    edi
140633ba4:  cmp    edi,0x1
140633ba7:  jbe    0x140633be4
140633ba9:  call   0x140ed1c30
140633bae:  mov    r8d,eax
140633bb1:  mov    eax,0x3
140633bb6:  mul    r8d
140633bb9:  mov    eax,r8d
140633bbc:  sub    eax,edx
140633bbe:  shr    eax,1
140633bc0:  add    eax,edx
140633bc2:  shr    eax,0x1e
140633bc5:  imul   eax,eax,0x80000001
140633bcb:  add    r8d,eax
140633bce:  xor    edx,edx
140633bd0:  mov    eax,0x7fffffff
140633bd5:  div    edi
140633bd7:  lea    ecx,[rax+0x1]
140633bda:  xor    edx,edx
140633bdc:  mov    eax,r8d
140633bdf:  div    ecx
140633be1:  mov    r14d,eax
140633be4:  add    r14d,DWORD PTR [r13+0x168]
140633beb:  mov    DWORD PTR [rbx+0x34c],r14d
140633bf2:  test   r15,r15
140633bf5:  je     0x140633efc
140633bfb:  test   BYTE PTR [r13+0x88],0x1
140633c03:  je     0x140633efc
