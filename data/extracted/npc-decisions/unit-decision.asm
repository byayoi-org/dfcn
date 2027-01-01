; Append scoped record under the shared mutex  [0x140287830, 0x1402878f6)
   140287830:	48 89 5c 24 08                                  	mov    QWORD PTR [rsp+0x8],rbx
   140287835:	48 89 6c 24 10                                  	mov    QWORD PTR [rsp+0x10],rbp
   14028783a:	48 89 74 24 18                                  	mov    QWORD PTR [rsp+0x18],rsi
   14028783f:	57                                              	push   rdi
   140287840:	48 83 ec 40                                     	sub    rsp,0x40
   140287844:	49 8b d8                                        	mov    rbx,r8
   140287847:	0f b6 fa                                        	movzx  edi,dl
   14028784a:	48 8b f1                                        	mov    rsi,rcx
   14028784d:	48 8d 2d 4c d2 63 01                            	lea    rbp,[rip+0x163d24c]        # 0x1418c4aa0  ; scoped records mutex
   140287854:	48 89 6c 24 30                                  	mov    QWORD PTR [rsp+0x30],rbp
   140287859:	c6 44 24 38 00                                  	mov    BYTE PTR [rsp+0x38],0x0
   14028785e:	48 8b cd                                        	mov    rcx,rbp
   140287861:	ff 15 a1 dc 37 01                               	call   QWORD PTR [rip+0x137dca1]        # 0x141605508  ; _Mtx_lock
   140287867:	85 c0                                           	test   eax,eax
   140287869:	74 0c                                           	je     0x140287877
   14028786b:	b9 05 00 00 00                                  	mov    ecx,0x5
   140287870:	ff 15 8a dc 37 01                               	call   QWORD PTR [rip+0x137dc8a]        # 0x141605500  ; ?_Throw_Cpp_error@std@@YAXH@Z
   140287876:	cc                                              	int3
   140287877:	81 3d 6b d2 63 01 ff ff ff 7f                   	cmp    DWORD PTR [rip+0x163d26b],0x7fffffff        # 0x1418c4aec
   140287881:	75 16                                           	jne    0x140287899
   140287883:	c7 05 5f d2 63 01 fe ff ff 7f                   	mov    DWORD PTR [rip+0x163d25f],0x7ffffffe        # 0x1418c4aec
   14028788d:	b9 06 00 00 00                                  	mov    ecx,0x6
   140287892:	ff 15 68 dc 37 01                               	call   QWORD PTR [rip+0x137dc68]        # 0x141605500  ; ?_Throw_Cpp_error@std@@YAXH@Z
   140287898:	cc                                              	int3
   140287899:	c6 44 24 38 01                                  	mov    BYTE PTR [rsp+0x38],0x1
   14028789e:	40 88 7c 24 20                                  	mov    BYTE PTR [rsp+0x20],dil
   1402878a3:	48 89 5c 24 28                                  	mov    QWORD PTR [rsp+0x28],rbx
   1402878a8:	48 8b 15 49 d1 43 02                            	mov    rdx,QWORD PTR [rip+0x243d149]        # 0x1426c49f8  ; scoped records end
   1402878af:	48 3b 15 4a d1 43 02                            	cmp    rdx,QWORD PTR [rip+0x243d14a]        # 0x1426c4a00
   1402878b6:	74 12                                           	je     0x1402878ca
   1402878b8:	0f 10 44 24 20                                  	movups xmm0,XMMWORD PTR [rsp+0x20]
   1402878bd:	0f 11 02                                        	movups XMMWORD PTR [rdx],xmm0
   1402878c0:	48 83 05 30 d1 43 02 10                         	add    QWORD PTR [rip+0x243d130],0x10        # 0x1426c49f8  ; scoped records end
   1402878c8:	eb 0b                                           	jmp    0x1402878d5
   1402878ca:	4c 8d 44 24 20                                  	lea    r8,[rsp+0x20]
   1402878cf:	e8 4c 36 00 00                                  	call   0x14028af20
   1402878d4:	90                                              	nop
   1402878d5:	48 8b cd                                        	mov    rcx,rbp
   1402878d8:	ff 15 32 dc 37 01                               	call   QWORD PTR [rip+0x137dc32]        # 0x141605510  ; _Mtx_unlock
   1402878de:	48 8b c6                                        	mov    rax,rsi
   1402878e1:	48 8b 5c 24 50                                  	mov    rbx,QWORD PTR [rsp+0x50]
   1402878e6:	48 8b 6c 24 58                                  	mov    rbp,QWORD PTR [rsp+0x58]
   1402878eb:	48 8b 74 24 60                                  	mov    rsi,QWORD PTR [rsp+0x60]
   1402878f0:	48 83 c4 40                                     	add    rsp,0x40
   1402878f4:	5f                                              	pop    rdi
   1402878f5:	c3                                              	ret

; Consume perception and select an action  [0x140dc26b0, 0x140dc27e1)
   140dc26b0:	48 89 5c 24 10                                  	mov    QWORD PTR [rsp+0x10],rbx
   140dc26b5:	48 89 74 24 18                                  	mov    QWORD PTR [rsp+0x18],rsi
   140dc26ba:	48 89 7c 24 20                                  	mov    QWORD PTR [rsp+0x20],rdi
   140dc26bf:	55                                              	push   rbp
   140dc26c0:	48 8d 6c 24 a9                                  	lea    rbp,[rsp-0x57]
   140dc26c5:	48 81 ec 90 00 00 00                            	sub    rsp,0x90
   140dc26cc:	48 8b da                                        	mov    rbx,rdx
   140dc26cf:	48 8b f1                                        	mov    rsi,rcx
   140dc26d2:	4c 8b c1                                        	mov    r8,rcx
   140dc26d5:	b2 04                                           	mov    dl,0x4
   140dc26d7:	48 8d 4d 67                                     	lea    rcx,[rbp+0x67]
   140dc26db:	e8 50 51 4c ff                                  	call   0x140287830
   140dc26e0:	90                                              	nop
   140dc26e1:	48 8b d3                                        	mov    rdx,rbx
   140dc26e4:	48 8b ce                                        	mov    rcx,rsi
   140dc26e7:	e8 14 35 74 00                                  	call   0x141505c00
   140dc26ec:	66 83 be 00 08 00 00 00                         	cmp    WORD PTR [rsi+0x800],0x0
   140dc26f4:	7f 18                                           	jg     0x140dc270e
   140dc26f6:	66 83 be 04 08 00 00 0a                         	cmp    WORD PTR [rsi+0x804],0xa
   140dc26fe:	7d 0e                                           	jge    0x140dc270e
   140dc2700:	83 be 78 09 00 00 64                            	cmp    DWORD PTR [rsi+0x978],0x64
   140dc2707:	7d 05                                           	jge    0x140dc270e
   140dc2709:	40 32 ff                                        	xor    dil,dil
   140dc270c:	eb 03                                           	jmp    0x140dc2711
   140dc270e:	40 b7 01                                        	mov    dil,0x1
   140dc2711:	c7 45 e7 ff ff ff ff                            	mov    DWORD PTR [rbp-0x19],0xffffffff
   140dc2718:	0f 57 c0                                        	xorps  xmm0,xmm0
   140dc271b:	0f 57 c9                                        	xorps  xmm1,xmm1
   140dc271e:	33 c0                                           	xor    eax,eax
   140dc2720:	48 c7 45 ff ff ff ff ff                         	mov    QWORD PTR [rbp-0x1],0xffffffffffffffff
   140dc2728:	48 8d 55 e7                                     	lea    rdx,[rbp-0x19]
   140dc272c:	48 8b ce                                        	mov    rcx,rsi
   140dc272f:	66 0f 7f 45 07                                  	movdqa XMMWORD PTR [rbp+0x7],xmm0
   140dc2734:	66 0f 7f 4d 27                                  	movdqa XMMWORD PTR [rbp+0x27],xmm1
   140dc2739:	48 89 45 ef                                     	mov    QWORD PTR [rbp-0x11],rax
   140dc273d:	48 89 45 3f                                     	mov    QWORD PTR [rbp+0x3f],rax
   140dc2741:	48 89 45 f7                                     	mov    QWORD PTR [rbp-0x9],rax
   140dc2745:	48 89 45 47                                     	mov    QWORD PTR [rbp+0x47],rax
   140dc2749:	89 45 eb                                        	mov    DWORD PTR [rbp-0x15],eax
   140dc274c:	89 45 3b                                        	mov    DWORD PTR [rbp+0x3b],eax
   140dc274f:	88 45 39                                        	mov    BYTE PTR [rbp+0x39],al
   140dc2752:	48 89 45 4f                                     	mov    QWORD PTR [rbp+0x4f],rax
   140dc2756:	40 84 ff                                        	test   dil,dil
   140dc2759:	74 29                                           	je     0x140dc2784
   140dc275b:	e8 50 21 61 00                                  	call   0x1413d48b0
   140dc2760:	83 7d e7 ff                                     	cmp    DWORD PTR [rbp-0x19],0xffffffff
   140dc2764:	74 7b                                           	je     0x140dc27e1
   140dc2766:	4c 8b c3                                        	mov    r8,rbx
   140dc2769:	48 8d 55 e7                                     	lea    rdx,[rbp-0x19]
   140dc276d:	48 8b ce                                        	mov    rcx,rsi
   140dc2770:	e8 1b ec 74 00                                  	call   0x141511390
   140dc2775:	f6 86 10 01 00 00 02                            	test   BYTE PTR [rsi+0x110],0x2
   140dc277c:	0f 85 55 05 00 00                               	jne    0x140dc2cd7
   140dc2782:	eb 5d                                           	jmp    0x140dc27e1
   140dc2784:	4c 8b c3                                        	mov    r8,rbx
   140dc2787:	e8 d4 93 74 00                                  	call   0x14150bb60
   140dc278c:	83 7d e7 ff                                     	cmp    DWORD PTR [rbp-0x19],0xffffffff
   140dc2790:	75 28                                           	jne    0x140dc27ba
   140dc2792:	48 8b ce                                        	mov    rcx,rsi
   140dc2795:	e8 96 a6 74 00                                  	call   0x14150ce30
   140dc279a:	48 8b d3                                        	mov    rdx,rbx
   140dc279d:	48 8b ce                                        	mov    rcx,rsi
   140dc27a0:	e8 5b a7 74 00                                  	call   0x14150cf00
   140dc27a5:	4c 8b c3                                        	mov    r8,rbx
   140dc27a8:	48 8d 55 e7                                     	lea    rdx,[rbp-0x19]
   140dc27ac:	48 8b ce                                        	mov    rcx,rsi
   140dc27af:	e8 2c 5b 46 ff                                  	call   0x1402282e0
   140dc27b4:	83 7d e7 ff                                     	cmp    DWORD PTR [rbp-0x19],0xffffffff
   140dc27b8:	74 1c                                           	je     0x140dc27d6
   140dc27ba:	4c 8b c3                                        	mov    r8,rbx
   140dc27bd:	48 8d 55 e7                                     	lea    rdx,[rbp-0x19]
   140dc27c1:	48 8b ce                                        	mov    rcx,rsi
   140dc27c4:	e8 c7 eb 74 00                                  	call   0x141511390
   140dc27c9:	f6 86 10 01 00 00 02                            	test   BYTE PTR [rsi+0x110],0x2
   140dc27d0:	0f 85 01 05 00 00                               	jne    0x140dc2cd7
   140dc27d6:	48 8b d3                                        	mov    rdx,rbx
   140dc27d9:	48 8b ce                                        	mov    rcx,rsi
   140dc27dc:	e8 ff ec 8e ff                                  	call   0x1406b14e0

; Advance action queue, invalidate actions or release scoped record  [0x140dc2cc6, 0x140dc2d5c)
   140dc2cc6:	48 8b ce                                        	mov    rcx,rsi
   140dc2cc9:	e8 c2 34 77 00                                  	call   0x141536190
   140dc2cce:	48 8b ce                                        	mov    rcx,rsi
   140dc2cd1:	e8 7a 04 76 00                                  	call   0x141523150
   140dc2cd6:	90                                              	nop
   140dc2cd7:	48 8d 0d c2 1d b0 00                            	lea    rcx,[rip+0xb01dc2]        # 0x1418c4aa0  ; scoped records mutex
   140dc2cde:	ff 15 24 28 84 00                               	call   QWORD PTR [rip+0x842824]        # 0x141605508  ; _Mtx_lock
   140dc2ce4:	85 c0                                           	test   eax,eax
   140dc2ce6:	74 3c                                           	je     0x140dc2d24
   140dc2ce8:	b9 05 00 00 00                                  	mov    ecx,0x5
   140dc2ced:	ff 15 0d 28 84 00                               	call   QWORD PTR [rip+0x84280d]        # 0x141605500  ; ?_Throw_Cpp_error@std@@YAXH@Z
   140dc2cf3:	90                                              	nop
   140dc2cf4:	48 8b ce                                        	mov    rcx,rsi
   140dc2cf7:	e8 24 23 2b ff                                  	call   0x140075020
   140dc2cfc:	40 84 ff                                        	test   dil,dil
   140dc2cff:	74 cd                                           	je     0x140dc2cce
   140dc2d01:	48 8b 86 d0 07 00 00                            	mov    rax,QWORD PTR [rsi+0x7d0]
   140dc2d08:	48 8b 8e d8 07 00 00                            	mov    rcx,QWORD PTR [rsi+0x7d8]
   140dc2d0f:	90                                              	nop
   140dc2d10:	48 3b c1                                        	cmp    rax,rcx
   140dc2d13:	73 b9                                           	jae    0x140dc2cce
   140dc2d15:	48 8b 10                                        	mov    rdx,QWORD PTR [rax]
   140dc2d18:	c7 02 ff ff ff ff                               	mov    DWORD PTR [rdx],0xffffffff
   140dc2d1e:	48 83 c0 08                                     	add    rax,0x8
   140dc2d22:	eb ec                                           	jmp    0x140dc2d10
   140dc2d24:	81 3d be 1d b0 00 ff ff ff 7f                   	cmp    DWORD PTR [rip+0xb01dbe],0x7fffffff        # 0x1418c4aec
   140dc2d2e:	75 16                                           	jne    0x140dc2d46
   140dc2d30:	c7 05 b2 1d b0 00 fe ff ff 7f                   	mov    DWORD PTR [rip+0xb01db2],0x7ffffffe        # 0x1418c4aec
   140dc2d3a:	b9 06 00 00 00                                  	mov    ecx,0x6
   140dc2d3f:	ff 15 bb 27 84 00                               	call   QWORD PTR [rip+0x8427bb]        # 0x141605500  ; ?_Throw_Cpp_error@std@@YAXH@Z
   140dc2d45:	cc                                              	int3
   140dc2d46:	48 83 2d aa 1c 90 01 10                         	sub    QWORD PTR [rip+0x1901caa],0x10        # 0x1426c49f8  ; scoped records end
   140dc2d4e:	48 8d 0d 4b 1d b0 00                            	lea    rcx,[rip+0xb01d4b]        # 0x1418c4aa0  ; scoped records mutex
   140dc2d55:	ff 15 b5 27 84 00                               	call   QWORD PTR [rip+0x8427b5]        # 0x141605510  ; _Mtx_unlock
   140dc2d5b:	90                                              	nop

; Current job to PERFORM_JOB, strength 85  [0x14022a4f0, 0x14022a50f)
   14022a4f0:	49 83 be d8 04 00 00 00                         	cmp    QWORD PTR [r14+0x4d8],0x0
   14022a4f8:	74 47                                           	je     0x14022a541
   14022a4fa:	41 c7 45 00 0c 00 00 00                         	mov    DWORD PTR [r13+0x0],0xc
   14022a502:	41 c7 45 04 55 00 00 00                         	mov    DWORD PTR [r13+0x4],0x55
   14022a50a:	e9 e2 4e 00 00                                  	jmp    0x14022f3f1

; Current job to PERFORM_JOB, strength 40  [0x14022ced6, 0x14022cef5)
   14022ced6:	49 83 be d8 04 00 00 00                         	cmp    QWORD PTR [r14+0x4d8],0x0
   14022cede:	74 15                                           	je     0x14022cef5
   14022cee0:	41 c7 45 00 0c 00 00 00                         	mov    DWORD PTR [r13+0x0],0xc
   14022cee8:	41 c7 45 04 28 00 00 00                         	mov    DWORD PTR [r13+0x4],0x28
   14022cef0:	e9 fc 24 00 00                                  	jmp    0x14022f3f1

; Action dispatch using an image-relative table  [0x141511390, 0x1415113ef)
   141511390:	48 89 5c 24 20                                  	mov    QWORD PTR [rsp+0x20],rbx
   141511395:	55                                              	push   rbp
   141511396:	56                                              	push   rsi
   141511397:	57                                              	push   rdi
   141511398:	41 54                                           	push   r12
   14151139a:	41 55                                           	push   r13
   14151139c:	41 56                                           	push   r14
   14151139e:	41 57                                           	push   r15
   1415113a0:	48 8d ac 24 70 f5 ff ff                         	lea    rbp,[rsp-0xa90]
   1415113a8:	48 81 ec 90 0b 00 00                            	sub    rsp,0xb90
   1415113af:	48 8b 05 8a 2c 3b 00                            	mov    rax,QWORD PTR [rip+0x3b2c8a]        # 0x1418c4040
   1415113b6:	48 33 c4                                        	xor    rax,rsp
   1415113b9:	48 89 85 88 0a 00 00                            	mov    QWORD PTR [rbp+0xa88],rax
   1415113c0:	49 8b d8                                        	mov    rbx,r8
   1415113c3:	4c 8b e2                                        	mov    r12,rdx
   1415113c6:	4c 8b f9                                        	mov    r15,rcx
   1415113c9:	48 89 8d 30 0a 00 00                            	mov    QWORD PTR [rbp+0xa30],rcx
   1415113d0:	48 63 02                                        	movsxd rax,DWORD PTR [rdx]
   1415113d3:	83 f8 79                                        	cmp    eax,0x79
   1415113d6:	0f 87 10 c4 00 00                               	ja     0x14151d7ec
   1415113dc:	48 8d 3d 1d ec ae fe                            	lea    rdi,[rip+0xfffffffffeaeec1d]        # 0x140000000
   1415113e3:	8b 84 87 18 d8 51 01                            	mov    eax,DWORD PTR [rdi+rax*4+0x151d818]
   1415113ea:	48 03 c7                                        	add    rax,rdi
   1415113ed:	ff e0                                           	jmp    rax

; PERFORM_JOB branch  [0x141515839, 0x141515884)
   141515839:	ba 0f 00 00 00                                  	mov    edx,0xf
   14151583e:	e8 3d ef b5 fe                                  	call   0x140074780
   141515843:	84 c0                                           	test   al,al
   141515845:	0f 85 a1 7f 00 00                               	jne    0x14151d7ec
   14151584b:	49 8b 87 d8 04 00 00                            	mov    rax,QWORD PTR [r15+0x4d8]
   141515852:	66 83 78 14 33                                  	cmp    WORD PTR [rax+0x14],0x33
   141515857:	74 10                                           	je     0x141515869
   141515859:	49 8b cf                                        	mov    rcx,r15
   14151585c:	e8 3f 31 ed ff                                  	call   0x1413e89a0
   141515861:	49 8b cf                                        	mov    rcx,r15
   141515864:	e8 57 30 ed ff                                  	call   0x1413e88c0
   141515869:	48 8b d3                                        	mov    rdx,rbx
   14151586c:	49 8b cf                                        	mov    rcx,r15
   14151586f:	e8 2c 27 4f ff                                  	call   0x140a07fa0
   141515874:	49 8b 87 d8 04 00 00                            	mov    rax,QWORD PTR [r15+0x4d8]
   14151587b:	48 85 c0                                        	test   rax,rax
   14151587e:	0f 84 68 7f 00 00                               	je     0x14151d7ec

; Conflict action branch  [0x141515b74, 0x141515ba2)
   141515b74:	8b 81 18 01 00 00                               	mov    eax,DWORD PTR [rcx+0x118]
   141515b7a:	0f ba e0 16                                     	bt     eax,0x16
   141515b7e:	73 0f                                           	jae    0x141515b8f
   141515b80:	0f ba f0 16                                     	btr    eax,0x16
   141515b84:	89 81 18 01 00 00                               	mov    DWORD PTR [rcx+0x118],eax
   141515b8a:	e8 41 a1 14 ff                                  	call   0x14065fcd0
   141515b8f:	4c 8b c3                                        	mov    r8,rbx
   141515b92:	49 8b d4                                        	mov    rdx,r12
   141515b95:	49 8b cf                                        	mov    rcx,r15
   141515b98:	e8 73 a3 00 00                                  	call   0x14151ff10
   141515b9d:	e9 4a 7c 00 00                                  	jmp    0x14151d7ec

; Queued unit actions, type dispatch and timer  [0x141523198, 0x141523225)
   141523198:	49 8b 86 d8 07 00 00                            	mov    rax,QWORD PTR [r14+0x7d8]
   14152319f:	49 2b 86 d0 07 00 00                            	sub    rax,QWORD PTR [r14+0x7d0]
   1415231a6:	48 c1 f8 03                                     	sar    rax,0x3
   1415231aa:	be 06 00 00 00                                  	mov    esi,0x6
   1415231af:	85 c0                                           	test   eax,eax
   1415231b1:	0f 8e 40 49 00 00                               	jle    0x141527af7
   1415231b7:	45 33 ff                                        	xor    r15d,r15d
   1415231ba:	41 8b d7                                        	mov    edx,r15d
   1415231bd:	48 89 54 24 50                                  	mov    QWORD PTR [rsp+0x50],rdx
   1415231c2:	48 98                                           	cdqe
   1415231c4:	48 89 85 40 01 00 00                            	mov    QWORD PTR [rbp+0x140],rax
   1415231cb:	bf d0 8a ff ff                                  	mov    edi,0xffff8ad0
   1415231d0:	41 bc ff ff ff ff                               	mov    r12d,0xffffffff
   1415231d6:	bb d0 07 00 00                                  	mov    ebx,0x7d0
   1415231db:	4c 8d 05 1e ce ad fe                            	lea    r8,[rip+0xfffffffffeadce1e]        # 0x140000000
   1415231e2:	49 8b 86 d0 07 00 00                            	mov    rax,QWORD PTR [r14+0x7d0]
   1415231e9:	4c 8b 2c d0                                     	mov    r13,QWORD PTR [rax+rdx*8]
   1415231ed:	4c 89 6c 24 68                                  	mov    QWORD PTR [rsp+0x68],r13
   1415231f2:	49 63 45 00                                     	movsxd rax,DWORD PTR [r13+0x0]
   1415231f6:	83 f8 1b                                        	cmp    eax,0x1b
   1415231f9:	0f 87 bc 48 00 00                               	ja     0x141527abb
   1415231ff:	41 8b 8c 80 84 7b 52 01                         	mov    ecx,DWORD PTR [r8+rax*4+0x1527b84]
   141523207:	49 03 c8                                        	add    rcx,r8
   14152320a:	ff e1                                           	jmp    rcx
   14152320c:	41 8b 45 48                                     	mov    eax,DWORD PTR [r13+0x48]
   141523210:	85 c0                                           	test   eax,eax
   141523212:	0f 8e f2 00 00 00                               	jle    0x14152330a
   141523218:	83 e8 01                                        	sub    eax,0x1
   14152321b:	41 89 45 48                                     	mov    DWORD PTR [r13+0x48],eax
   14152321f:	0f 85 96 48 00 00                               	jne    0x141527abb
