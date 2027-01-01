; CombatSeekAmmo cooldown and nested PICK_UP_EQUIPMENT  [0x14152131a, 0x1415213b4)
   14152131a:	49 83 bd d8 04 00 00 00                         	cmp    QWORD PTR [r13+0x4d8],0x0
   141521322:	0f 85 8c 00 00 00                               	jne    0x1415213b4
   141521328:	ba 53 00 00 00                                  	mov    edx,0x53
   14152132d:	49 8b cd                                        	mov    rcx,r13
   141521330:	e8 3b 3a b5 fe                                  	call   0x140074d70
   141521335:	48 85 c0                                        	test   rax,rax
   141521338:	0f 85 76 00 00 00                               	jne    0x1415213b4
   14152133e:	ba 53 00 00 00                                  	mov    edx,0x53
   141521343:	41 b8 f4 01 00 00                               	mov    r8d,0x1f4
   141521349:	49 8b cd                                        	mov    rcx,r13
   14152134c:	e8 4f 3a b5 fe                                  	call   0x140074da0
   141521351:	49 8b cd                                        	mov    rcx,r13
   141521354:	e8 f7 7a ec ff                                  	call   0x1413e8e50
   141521359:	48 8b d0                                        	mov    rdx,rax
   14152135c:	41 83 8d 80 02 00 00 01                         	or     DWORD PTR [r13+0x280],0x1
   141521364:	48 8d 8d f0 00 00 00                            	lea    rcx,[rbp+0xf0]
   14152136b:	e8 d0 31 15 ff                                  	call   0x140674540
   141521370:	c7 44 24 28 64 00 00 00                         	mov    DWORD PTR [rsp+0x28],0x64
   141521378:	48 89 54 24 20                                  	mov    QWORD PTR [rsp+0x20],rdx
   14152137d:	41 b1 01                                        	mov    r9b,0x1
   141521380:	4c 8b 45 88                                     	mov    r8,QWORD PTR [rbp-0x78]
   141521384:	48 8d 95 f0 00 00 00                            	lea    rdx,[rbp+0xf0]
   14152138b:	49 8b cd                                        	mov    rcx,r13
   14152138e:	e8 4d 55 50 ff                                  	call   0x140a268e0
   141521393:	83 bd f0 00 00 00 24                            	cmp    DWORD PTR [rbp+0xf0],0x24
   14152139a:	75 18                                           	jne    0x1415213b4
   14152139c:	4c 8b 45 88                                     	mov    r8,QWORD PTR [rbp-0x78]
   1415213a0:	48 8d 95 f0 00 00 00                            	lea    rdx,[rbp+0xf0]
   1415213a7:	49 8b cd                                        	mov    rcx,r13
   1415213aa:	e8 e1 ff fe ff                                  	call   0x141511390
   1415213af:	e9 26 19 00 00                                  	jmp    0x141522cda

; Choose repositioning tile, update target and call route function  [0x1415217b0, 0x14152184d)
   1415217b0:	41 0f bf 95 aa 00 00 00                         	movsx  edx,WORD PTR [r13+0xaa]
   1415217b8:	8d 4a 01                                        	lea    ecx,[rdx+0x1]
   1415217bb:	44 3b c1                                        	cmp    r8d,ecx
   1415217be:	0f 8e 4e fe ff ff                               	jle    0x141521612
   1415217c4:	66 ff c7                                        	inc    di
   1415217c7:	66 89 7c 24 5c                                  	mov    WORD PTR [rsp+0x5c],di
   1415217cc:	41 0f bf 8d a8 00 00 00                         	movsx  ecx,WORD PTR [r13+0xa8]
   1415217d4:	ff c1                                           	inc    ecx
   1415217d6:	0f bf c7                                        	movsx  eax,di
   1415217d9:	3b c1                                           	cmp    eax,ecx
   1415217db:	0f 8e 0f fe ff ff                               	jle    0x1415215f0
   1415217e1:	45 33 f6                                        	xor    r14d,r14d
   1415217e4:	48 8b 8d 98 00 00 00                            	mov    rcx,QWORD PTR [rbp+0x98]
   1415217eb:	48 8b 9d 90 00 00 00                            	mov    rbx,QWORD PTR [rbp+0x90]
   1415217f2:	48 2b cb                                        	sub    rcx,rbx
   1415217f5:	48 d1 f9                                        	sar    rcx,1
   1415217f8:	0f 84 28 01 00 00                               	je     0x141521926
   1415217fe:	e8 ed 1c b5 fe                                  	call   0x1400734f0
   141521803:	48 63 c8                                        	movsxd rcx,eax
   141521806:	0f b7 1c 4b                                     	movzx  ebx,WORD PTR [rbx+rcx*2]
   14152180a:	48 8b 45 30                                     	mov    rax,QWORD PTR [rbp+0x30]
   14152180e:	0f b7 3c 48                                     	movzx  edi,WORD PTR [rax+rcx*2]
   141521812:	c7 44 24 20 d8 00 00 00                         	mov    DWORD PTR [rsp+0x20],0xd8
   14152181a:	45 0f b7 8d ac 00 00 00                         	movzx  r9d,WORD PTR [r13+0xac]
   141521822:	44 0f b7 c7                                     	movzx  r8d,di
   141521826:	0f b7 d3                                        	movzx  edx,bx
   141521829:	49 8b cd                                        	mov    rcx,r13
   14152182c:	e8 ff 35 b5 fe                                  	call   0x140074e30
   141521831:	41 b0 01                                        	mov    r8b,0x1
   141521834:	33 d2                                           	xor    edx,edx
   141521836:	49 8b cd                                        	mov    rcx,r13
   141521839:	e8 d2 2d e4 ff                                  	call   0x141364610
   14152183e:	41 89 85 60 0c 00 00                            	mov    DWORD PTR [r13+0xc60],eax
   141521845:	49 8b cd                                        	mov    rcx,r13
   141521848:	e8 03 3e eb ff                                  	call   0x1413d5650

; Bounded random choice  [0x1400734f0, 0x140073543)
   1400734f0:	40 53                                           	rex push rbx
   1400734f2:	48 83 ec 20                                     	sub    rsp,0x20
   1400734f6:	8b d9                                           	mov    ebx,ecx
   1400734f8:	83 f9 01                                        	cmp    ecx,0x1
   1400734fb:	77 08                                           	ja     0x140073505
   1400734fd:	33 c0                                           	xor    eax,eax
   1400734ff:	48 83 c4 20                                     	add    rsp,0x20
   140073503:	5b                                              	pop    rbx
   140073504:	c3                                              	ret
   140073505:	e8 26 e7 e5 00                                  	call   0x140ed1c30
   14007350a:	44 8b c0                                        	mov    r8d,eax
   14007350d:	b8 03 00 00 00                                  	mov    eax,0x3
   140073512:	41 f7 e0                                        	mul    r8d
   140073515:	41 8b c8                                        	mov    ecx,r8d
   140073518:	b8 ff ff ff 7f                                  	mov    eax,0x7fffffff
   14007351d:	2b ca                                           	sub    ecx,edx
   14007351f:	d1 e9                                           	shr    ecx,1
   140073521:	03 ca                                           	add    ecx,edx
   140073523:	33 d2                                           	xor    edx,edx
   140073525:	f7 f3                                           	div    ebx
   140073527:	c1 e9 1e                                        	shr    ecx,0x1e
   14007352a:	33 d2                                           	xor    edx,edx
   14007352c:	69 c9 ff ff ff 7f                               	imul   ecx,ecx,0x7fffffff
   140073532:	44 2b c1                                        	sub    r8d,ecx
   140073535:	8d 48 01                                        	lea    ecx,[rax+0x1]
   140073538:	41 8b c0                                        	mov    eax,r8d
   14007353b:	f7 f1                                           	div    ecx
   14007353d:	48 83 c4 20                                     	add    rsp,0x20
   140073541:	5b                                              	pop    rbx
   140073542:	c3                                              	ret

; Random stream cursor write  [0x140ed1e00, 0x140ed1e13)
   140ed1e00:	49 63 c3                                        	movsxd rax,r11d
   140ed1e03:	41 8d 4b 04                                     	lea    ecx,[r11+0x4]
   140ed1e07:	89 0b                                           	mov    DWORD PTR [rbx],ecx
   140ed1e09:	42 8b 04 10                                     	mov    eax,DWORD PTR [rax+r10*1]
   140ed1e0d:	48 83 c4 10                                     	add    rsp,0x10
   140ed1e11:	5b                                              	pop    rbx
   140ed1e12:	c3                                              	ret
