; MULTITHREADING setting, bit 20  [0x1407a1368, 0x1407a13b0)
   1407a1368:	48 8d 15 29 eb f2 00                            	lea    rdx,[rip+0xf2eb29]        # 0x1416cfe98  ; MULTITHREADING
   1407a136f:	48 8d 8d d0 00 00 00                            	lea    rcx,[rbp+0xd0]
   1407a1376:	e8 c5 00 8d ff                                  	call   0x140071440
   1407a137b:	84 c0                                           	test   al,al
   1407a137d:	74 31                                           	je     0x1407a13b0
   1407a137f:	48 8d 15 d6 79 e9 00                            	lea    rdx,[rip+0xe979d6]        # 0x141638d5c  ; YES
   1407a1386:	48 8d 8d b0 00 00 00                            	lea    rcx,[rbp+0xb0]
   1407a138d:	e8 ae 00 8d ff                                  	call   0x140071440
   1407a1392:	ba 14 00 00 00                                  	mov    edx,0x14
   1407a1397:	48 8d 0d 4a 87 c1 01                            	lea    rcx,[rip+0x1c1874a]        # 0x1423b9ae8  ; settings flags
   1407a139e:	84 c0                                           	test   al,al
   1407a13a0:	0f 84 3d fe ff ff                               	je     0x1407a11e3
   1407a13a6:	e8 05 bc 95 ff                                  	call   0x1400fcfb0
   1407a13ab:	e9 39 fe ff ff                                  	jmp    0x1407a11e9

; Fortress mode string reference  [0x1408cf34c, 0x1408cf35c)
   1408cf34c:	48 8d 15 5d 6d d5 00                            	lea    rdx,[rip+0xd56d5d]        # 0x1416260b0  ; Fortress mode
   1408cf353:	48 8d 4d b0                                     	lea    rcx,[rbp-0x50]
   1408cf357:	e8 b4 a3 79 ff                                  	call   0x140069710

; Advance year tick modulo 403200  [0x1408d1d0d, 0x1408d1d37)
   1408d1d0d:	41 8d 48 01                                     	lea    ecx,[r8+0x1]
   1408d1d11:	b8 5d 33 9c 29                                  	mov    eax,0x299c335d
   1408d1d16:	f7 e9                                           	imul   ecx
   1408d1d18:	c1 fa 10                                        	sar    edx,0x10
   1408d1d1b:	8b c2                                           	mov    eax,edx
   1408d1d1d:	c1 e8 1f                                        	shr    eax,0x1f
   1408d1d20:	03 d0                                           	add    edx,eax
   1408d1d22:	69 c2 00 27 06 00                               	imul   eax,edx,0x62700
   1408d1d28:	2b c8                                           	sub    ecx,eax
   1408d1d2a:	89 0d 28 f0 ad 01                               	mov    DWORD PTR [rip+0x1adf028],ecx        # 0x1423b0d58  ; year tick
   1408d1d30:	83 3d fd 24 ff 00 04                            	cmp    DWORD PTR [rip+0xff24fd],0x4        # 0x1418c4234

; Job applications at tick % 100 == 35  [0x1408d2382, 0x1408d23be)
   1408d2382:	8b 0d d0 e9 ad 01                               	mov    ecx,DWORD PTR [rip+0x1ade9d0]        # 0x1423b0d58  ; year tick
   1408d2388:	b8 1f 85 eb 51                                  	mov    eax,0x51eb851f
   1408d238d:	f7 e9                                           	imul   ecx
   1408d238f:	c1 fa 05                                        	sar    edx,0x5
   1408d2392:	8b c2                                           	mov    eax,edx
   1408d2394:	c1 e8 1f                                        	shr    eax,0x1f
   1408d2397:	03 d0                                           	add    edx,eax
   1408d2399:	6b c2 64                                        	imul   eax,edx,0x64
   1408d239c:	8b d1                                           	mov    edx,ecx
   1408d239e:	2b d0                                           	sub    edx,eax
   1408d23a0:	75 0b                                           	jne    0x1408d23ad
   1408d23a2:	66 c7 05 3d 31 00 01 01 01                      	mov    WORD PTR [rip+0x100313d],0x101        # 0x1418d54e8
   1408d23ab:	eb 17                                           	jmp    0x1408d23c4
   1408d23ad:	83 fa 23                                        	cmp    edx,0x23
   1408d23b0:	75 12                                           	jne    0x1408d23c4
   1408d23b2:	48 8d 0d 97 7f b2 01                            	lea    rcx,[rip+0x1b27f97]        # 0x1423fa350  ; world
   1408d23b9:	e8 b2 62 45 00                                  	call   0x140d28670

; Fortress unit batch with world  [0x1408d2adf, 0x1408d2aeb)
   1408d2adf:	48 8d 0d 6a 78 b2 01                            	lea    rcx,[rip+0x1b2786a]        # 0x1423fa350  ; world
   1408d2ae6:	e8 a5 e8 4e 00                                  	call   0x140dc1390

; Adventure mode string reference  [0x14080b832, 0x14080b839)
   14080b832:	48 8d 15 4f 7c e2 00                            	lea    rdx,[rip+0xe27c4f]        # 0x141633488  ; Adventure mode

; Adventure unit batch  [0x14080f721, 0x14080f726)
   14080f721:	e8 4a 28 cf 00                                  	call   0x141501f70

; Adventure perception and ordered consumption  [0x141502284, 0x1415022c9)
   141502284:	48 89 7c 24 20                                  	mov    QWORD PTR [rsp+0x20],rdi
   141502289:	4c 8b 0d 70 2b 1c 01                            	mov    r9,QWORD PTR [rip+0x11c2b70]        # 0x1426c4e00
   141502290:	4c 8b 05 61 2b 1c 01                            	mov    r8,QWORD PTR [rip+0x11c2b61]        # 0x1426c4df8
   141502297:	48 8d 8c 24 10 07 00 00                         	lea    rcx,[rsp+0x710]
   14150229f:	e8 2c 84 8e ff                                  	call   0x140dea6d0
   1415022a4:	48 8b df                                        	mov    rbx,rdi
   1415022a7:	48 8b 74 24 38                                  	mov    rsi,QWORD PTR [rsp+0x38]
   1415022ac:	48 3b fe                                        	cmp    rdi,rsi
   1415022af:	74 18                                           	je     0x1415022c9
   1415022b1:	48 8d 53 08                                     	lea    rdx,[rbx+0x8]
   1415022b5:	48 8b 0b                                        	mov    rcx,QWORD PTR [rbx]
   1415022b8:	e8 53 0b 02 00                                  	call   0x141522e10
   1415022bd:	48 81 c3 80 06 00 00                            	add    rbx,0x680
   1415022c4:	48 3b de                                        	cmp    rbx,rsi
   1415022c7:	75 e8                                           	jne    0x1415022b1

; Adventure serial path  [0x1415024c6, 0x1415024f4)
   1415024c6:	48 8d 54 24 50                                  	lea    rdx,[rsp+0x50]
   1415024cb:	48 8b cb                                        	mov    rcx,rbx
   1415024ce:	e8 bd 00 00 00                                  	call   0x141502590
   1415024d3:	48 8d 54 24 50                                  	lea    rdx,[rsp+0x50]
   1415024d8:	48 8b cb                                        	mov    rcx,rbx
   1415024db:	e8 30 09 02 00                                  	call   0x141522e10
   1415024e0:	eb 08                                           	jmp    0x1415024ea
   1415024e2:	48 8b cb                                        	mov    rcx,rbx
   1415024e5:	e8 56 26 00 00                                  	call   0x141504b40
   1415024ea:	48 83 ef 01                                     	sub    rdi,0x1
   1415024ee:	0f 89 6e fe ff ff                               	jns    0x141502362
