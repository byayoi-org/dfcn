; Split, submit, participate, wait or run serially  [0x140dea6d0, 0x140dea82f)
   140dea6d0:	4c 89 4c 24 20                                  	mov    QWORD PTR [rsp+0x20],r9
   140dea6d5:	4c 89 44 24 18                                  	mov    QWORD PTR [rsp+0x18],r8
   140dea6da:	48 89 54 24 10                                  	mov    QWORD PTR [rsp+0x10],rdx
   140dea6df:	48 89 4c 24 08                                  	mov    QWORD PTR [rsp+0x8],rcx
   140dea6e4:	53                                              	push   rbx
   140dea6e5:	56                                              	push   rsi
   140dea6e6:	57                                              	push   rdi
   140dea6e7:	41 56                                           	push   r14
   140dea6e9:	48 83 ec 78                                     	sub    rsp,0x78
   140dea6ed:	49 8b f9                                        	mov    rdi,r9
   140dea6f0:	49 8b d8                                        	mov    rbx,r8
   140dea6f3:	48 8b f1                                        	mov    rsi,rcx
   140dea6f6:	ff 15 d4 ae 81 00                               	call   QWORD PTR [rip+0x81aed4]        # 0x1416055d0  ; __std_parallel_algorithms_hw_threads
   140dea6fc:	44 8b f0                                        	mov    r14d,eax
   140dea6ff:	49 83 fe 01                                     	cmp    r14,0x1
   140dea703:	0f 86 fc 00 00 00                               	jbe    0x140dea805
   140dea709:	4c 8b c7                                        	mov    r8,rdi
   140dea70c:	4c 2b c3                                        	sub    r8,rbx
   140dea70f:	49 c1 f8 03                                     	sar    r8,0x3
   140dea713:	4c 8b 8c 24 c0 00 00 00                         	mov    r9,QWORD PTR [rsp+0xc0]
   140dea71b:	4c 89 8c 24 a8 00 00 00                         	mov    QWORD PTR [rsp+0xa8],r9
   140dea723:	49 83 f8 02                                     	cmp    r8,0x2
   140dea727:	0f 8c d3 00 00 00                               	jl     0x140dea800
   140dea72d:	41 8b ce                                        	mov    ecx,r14d
   140dea730:	48 c1 e1 05                                     	shl    rcx,0x5
   140dea734:	4c 3b c1                                        	cmp    r8,rcx
   140dea737:	49 0f 42 c8                                     	cmovb  rcx,r8
   140dea73b:	48 c7 44 24 30 00 00 00 00                      	mov    QWORD PTR [rsp+0x30],0x0
   140dea744:	48 89 4c 24 38                                  	mov    QWORD PTR [rsp+0x38],rcx
   140dea749:	4c 89 44 24 40                                  	mov    QWORD PTR [rsp+0x40],r8
   140dea74e:	49 8b c0                                        	mov    rax,r8
   140dea751:	48 99                                           	cqo
   140dea753:	48 f7 f9                                        	idiv   rcx
   140dea756:	48 89 44 24 48                                  	mov    QWORD PTR [rsp+0x48],rax
   140dea75b:	48 89 54 24 50                                  	mov    QWORD PTR [rsp+0x50],rdx
   140dea760:	48 89 5c 24 58                                  	mov    QWORD PTR [rsp+0x58],rbx
   140dea765:	49 69 f8 80 06 00 00                            	imul   rdi,r8,0x680
   140dea76c:	49 03 f9                                        	add    rdi,r9
   140dea76f:	4c 89 4c 24 60                                  	mov    QWORD PTR [rsp+0x60],r9
   140dea774:	45 33 c0                                        	xor    r8d,r8d
   140dea777:	48 8d 54 24 30                                  	lea    rdx,[rsp+0x30]
   140dea77c:	48 8d 0d fd 03 00 00                            	lea    rcx,[rip+0x3fd]        # 0x140deab80
   140dea783:	ff 15 77 ae 81 00                               	call   QWORD PTR [rip+0x81ae77]        # 0x141605600  ; __std_create_threadpool_work
   140dea789:	48 8b d8                                        	mov    rbx,rax
   140dea78c:	48 89 44 24 20                                  	mov    QWORD PTR [rsp+0x20],rax
   140dea791:	48 85 c0                                        	test   rax,rax
   140dea794:	0f 84 8e 00 00 00                               	je     0x140dea828
   140dea79a:	4a 8d 14 b5 00 00 00 00                         	lea    rdx,[r14*4+0x0]
   140dea7a2:	48 39 54 24 38                                  	cmp    QWORD PTR [rsp+0x38],rdx
   140dea7a7:	48 0f 42 54 24 38                               	cmovb  rdx,QWORD PTR [rsp+0x38]
   140dea7ad:	48 8b cb                                        	mov    rcx,rbx
   140dea7b0:	ff 15 2a ae 81 00                               	call   QWORD PTR [rip+0x81ae2a]        # 0x1416055e0  ; __std_bulk_submit_threadpool_work
   140dea7b6:	48 8d 4c 24 30                                  	lea    rcx,[rsp+0x30]
   140dea7bb:	e8 40 03 00 00                                  	call   0x140deab00
   140dea7c0:	90                                              	nop
   140dea7c1:	ba 01 00 00 00                                  	mov    edx,0x1
   140dea7c6:	48 8b cb                                        	mov    rcx,rbx
   140dea7c9:	ff 15 09 ae 81 00                               	call   QWORD PTR [rip+0x81ae09]        # 0x1416055d8  ; __std_wait_for_threadpool_work_callbacks
   140dea7cf:	48 8b cb                                        	mov    rcx,rbx
   140dea7d2:	ff 15 30 ae 81 00                               	call   QWORD PTR [rip+0x81ae30]        # 0x141605608  ; __std_close_threadpool_work
   140dea7d8:	48 89 3e                                        	mov    QWORD PTR [rsi],rdi
   140dea7db:	48 8b c6                                        	mov    rax,rsi
   140dea7de:	eb 3e                                           	jmp    0x140dea81e
   140dea7e0:	48 8b bc 24 b8 00 00 00                         	mov    rdi,QWORD PTR [rsp+0xb8]
   140dea7e8:	48 8b 9c 24 b0 00 00 00                         	mov    rbx,QWORD PTR [rsp+0xb0]
   140dea7f0:	48 8b b4 24 a0 00 00 00                         	mov    rsi,QWORD PTR [rsp+0xa0]
   140dea7f8:	4c 8b 8c 24 a8 00 00 00                         	mov    r9,QWORD PTR [rsp+0xa8]
   140dea800:	4d 8b c1                                        	mov    r8,r9
   140dea803:	eb 08                                           	jmp    0x140dea80d
   140dea805:	4c 8b 84 24 c0 00 00 00                         	mov    r8,QWORD PTR [rsp+0xc0]
   140dea80d:	48 8b d7                                        	mov    rdx,rdi
   140dea810:	48 8b cb                                        	mov    rcx,rbx
   140dea813:	e8 58 00 00 00                                  	call   0x140dea870
   140dea818:	48 89 06                                        	mov    QWORD PTR [rsi],rax
   140dea81b:	48 8b c6                                        	mov    rax,rsi
   140dea81e:	48 83 c4 78                                     	add    rsp,0x78
   140dea822:	41 5e                                           	pop    r14
   140dea824:	5f                                              	pop    rdi
   140dea825:	5e                                              	pop    rsi
   140dea826:	5b                                              	pop    rbx
   140dea827:	c3                                              	ret
   140dea828:	e8 d3 b6 58 ff                                  	call   0x140375f00
   140dea82d:	cc                                              	int3
   140dea82e:	cc                                              	int3

; One range of units and perception output slots  [0x140dea870, 0x140dea92c)
   140dea870:	48 89 5c 24 10                                  	mov    QWORD PTR [rsp+0x10],rbx
   140dea875:	48 89 74 24 18                                  	mov    QWORD PTR [rsp+0x18],rsi
   140dea87a:	57                                              	push   rdi
   140dea87b:	48 81 ec a0 06 00 00                            	sub    rsp,0x6a0
   140dea882:	49 8b d8                                        	mov    rbx,r8
   140dea885:	48 8b f2                                        	mov    rsi,rdx
   140dea888:	48 8b f9                                        	mov    rdi,rcx
   140dea88b:	48 3b ca                                        	cmp    rcx,rdx
   140dea88e:	0f 84 80 00 00 00                               	je     0x140dea914
   140dea894:	48 89 ac 24 b0 06 00 00                         	mov    QWORD PTR [rsp+0x6b0],rbp
   140dea89c:	33 ed                                           	xor    ebp,ebp
   140dea89e:	66 90                                           	xchg   ax,ax
   140dea8a0:	48 8b 0f                                        	mov    rcx,QWORD PTR [rdi]
   140dea8a3:	48 8d 54 24 20                                  	lea    rdx,[rsp+0x20]
   140dea8a8:	0f 57 c0                                        	xorps  xmm0,xmm0
   140dea8ab:	48 89 6c 24 20                                  	mov    QWORD PTR [rsp+0x20],rbp
   140dea8b0:	66 0f 7f 44 24 30                               	movdqa XMMWORD PTR [rsp+0x30],xmm0
   140dea8b6:	89 6c 24 2c                                     	mov    DWORD PTR [rsp+0x2c],ebp
   140dea8ba:	89 ac 24 80 06 00 00                            	mov    DWORD PTR [rsp+0x680],ebp
   140dea8c1:	c7 44 24 28 ff ff ff ff                         	mov    DWORD PTR [rsp+0x28],0xffffffff
   140dea8c9:	48 89 ac 24 88 06 00 00                         	mov    QWORD PTR [rsp+0x688],rbp
   140dea8d1:	48 c7 84 24 90 06 00 00 ff ff ff ff             	mov    QWORD PTR [rsp+0x690],0xffffffffffffffff
   140dea8dd:	e8 ae 7c 71 00                                  	call   0x141502590
   140dea8e2:	48 8b 0f                                        	mov    rcx,QWORD PTR [rdi]
   140dea8e5:	48 8d 54 24 20                                  	lea    rdx,[rsp+0x20]
   140dea8ea:	48 89 0b                                        	mov    QWORD PTR [rbx],rcx
   140dea8ed:	41 b8 78 06 00 00                               	mov    r8d,0x678
   140dea8f3:	48 8d 4b 08                                     	lea    rcx,[rbx+0x8]
   140dea8f7:	e8 72 e1 76 00                                  	call   0x141558a6e
   140dea8fc:	48 81 c3 80 06 00 00                            	add    rbx,0x680
   140dea903:	48 83 c7 08                                     	add    rdi,0x8
   140dea907:	48 3b fe                                        	cmp    rdi,rsi
   140dea90a:	75 94                                           	jne    0x140dea8a0
   140dea90c:	48 8b ac 24 b0 06 00 00                         	mov    rbp,QWORD PTR [rsp+0x6b0]
   140dea914:	4c 8d 9c 24 a0 06 00 00                         	lea    r11,[rsp+0x6a0]
   140dea91c:	48 8b c3                                        	mov    rax,rbx
   140dea91f:	49 8b 5b 18                                     	mov    rbx,QWORD PTR [r11+0x18]
   140dea923:	49 8b 73 20                                     	mov    rsi,QWORD PTR [r11+0x20]
   140dea927:	49 8b e3                                        	mov    rsp,r11
   140dea92a:	5f                                              	pop    rdi
   140dea92b:	c3                                              	ret

; Atomic chunk allocation and output offset  [0x140deab00, 0x140deab72)
   140deab00:	40 53                                           	rex push rbx
   140deab02:	48 83 ec 20                                     	sub    rsp,0x20
   140deab06:	48 8b d9                                        	mov    rbx,rcx
   140deab09:	0f 1f 80 00 00 00 00                            	nop    DWORD PTR [rax+0x0]
   140deab10:	41 b9 01 00 00 00                               	mov    r9d,0x1
   140deab16:	f0 4c 0f c1 0b                                  	lock xadd QWORD PTR [rbx],r9
   140deab1b:	4c 3b 4b 08                                     	cmp    r9,QWORD PTR [rbx+0x8]
   140deab1f:	73 4b                                           	jae    0x140deab6c
   140deab21:	48 8b 53 20                                     	mov    rdx,QWORD PTR [rbx+0x20]
   140deab25:	4d 8b d9                                        	mov    r11,r9
   140deab28:	4c 8b 43 18                                     	mov    r8,QWORD PTR [rbx+0x18]
   140deab2c:	4c 3b ca                                        	cmp    r9,rdx
   140deab2f:	49 8b c0                                        	mov    rax,r8
   140deab32:	4c 0f 4d da                                     	cmovge r11,rdx
   140deab36:	49 0f af c1                                     	imul   rax,r9
   140deab3a:	4d 8d 50 01                                     	lea    r10,[r8+0x1]
   140deab3e:	4c 03 d8                                        	add    r11,rax
   140deab41:	4c 3b ca                                        	cmp    r9,rdx
   140deab44:	4d 0f 4d d0                                     	cmovge r10,r8
   140deab48:	49 83 f9 ff                                     	cmp    r9,0xffffffffffffffff
   140deab4c:	74 1e                                           	je     0x140deab6c
   140deab4e:	48 8b 43 28                                     	mov    rax,QWORD PTR [rbx+0x28]
   140deab52:	4d 69 c3 80 06 00 00                            	imul   r8,r11,0x680
   140deab59:	4a 8d 0c d8                                     	lea    rcx,[rax+r11*8]
   140deab5d:	4c 03 43 30                                     	add    r8,QWORD PTR [rbx+0x30]
   140deab61:	4a 8d 14 d1                                     	lea    rdx,[rcx+r10*8]
   140deab65:	e8 06 fd ff ff                                  	call   0x140dea870
   140deab6a:	eb a4                                           	jmp    0x140deab10
   140deab6c:	48 83 c4 20                                     	add    rsp,0x20
   140deab70:	5b                                              	pop    rbx
   140deab71:	c3                                              	ret

; Thread pool callback  [0x140deab80, 0x140deab92)
   140deab80:	48 83 ec 28                                     	sub    rsp,0x28
   140deab84:	48 8b ca                                        	mov    rcx,rdx
   140deab87:	e8 74 ff ff ff                                  	call   0x140deab00
   140deab8c:	90                                              	nop
   140deab8d:	48 83 c4 28                                     	add    rsp,0x28
   140deab91:	c3                                              	ret
