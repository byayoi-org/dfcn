/*
 * 《矮人要塞》加固城墙的建材、磨损与价值
 * Steam Windows x64　映像基址 0x140000000　Ghidra 静态反编译摘录
 * 说明见 ../../../docs/reinforced-wall.zh-CN.md
 *
 * 各节标题列出函数入口，中文注释由分析者添加。片段之间省略无关路径。
 * Ghidra 推断的变量名、类型和调用参数存在局限，寄存器、返回值及虚表调用见同目录汇编。
 * 提取时手工命名的函数统一写为 FUN_ 加静态虚拟地址。仅供阅读。
 */

/* 1. 0x140acac80　加固墙的两组需求。首组为两件建材，次组为一根符合金属筛选的锭。 */
  case 0x22:
    if (*(short *)(param_1 + 0x3c) == 0x25) {
      puStackX_8 = (undefined2 *)FUN_141557600(0x178);
      puStackX_8 = (undefined2 *)FUN_140a862f0(puStackX_8);
      *(undefined8 *)(puStackX_8 + 8) = 0x14240e2c8;
      *(uint *)(puStackX_8 + 0xe) = *(uint *)(puStackX_8 + 0xe) | 0x2840;
      *(undefined1 *)(puStackX_8 + 0x10) = 1;
      puStackX_8[0xb8] = 2;
      plVar3 = *(longlong **)(param_1 + 0x10);
      if (plVar3 == *(longlong **)(param_1 + 0x18)) {
        FUN_140072190(param_1 + 8,plVar3,&puStackX_8);
      }
      else {
        *plVar3 = (longlong)puStackX_8;
        *(longlong *)(param_1 + 0x10) = *(longlong *)(param_1 + 0x10) + 8;
      }
      puStackX_8 = (undefined2 *)FUN_141557600(0x178);
      puStackX_8 = (undefined2 *)FUN_140a862f0(puStackX_8);
      *puStackX_8 = 0;
      *(undefined8 *)(puStackX_8 + 8) = 0x14240e628;
      *(uint *)(puStackX_8 + 0xe) = *(uint *)(puStackX_8 + 0xe) | 0x2000;
      *(uint *)(puStackX_8 + 0x12) = *(uint *)(puStackX_8 + 0x12) | 0x100;
      *(undefined1 *)(puStackX_8 + 0x10) = 1;
      *(undefined1 *)(puStackX_8 + 0x14) = 1;
      puStackX_8[0xb8] = 1;
      goto LAB_140acc12b;
    }

/* 2. 0x140acc4e0　建造多格时，按格数分别设置两组需求数量。 */
    if (*(int *)(param_1 + 7) == 0x22) {
      plVar3 = (longlong *)param_1[1];
      lVar13 = param_1[2] - (longlong)plVar3 >> 3;
      if (lVar13 != 0) {
        if (*(short *)((longlong)param_1 + 0x3c) == 0x25) {
          if (lVar13 == 2) {
            *(short *)(*plVar3 + 0x170) = *(short *)((longlong)param_1 + 0x104c) * 2;
            *(undefined2 *)(*(longlong *)(param_1[1] + 8) + 0x170) =
                 *(undefined2 *)((longlong)param_1 + 0x104c);
          }
        }

/* 3. 0x1408f2de0　逐个分配已勾选的物品。uVar33 为组号，uVar25 为该组已取件数。 */
            lVar19 = *(longlong *)(param_1 + 8);
            uVar33 = uVar30;
            if (*(longlong *)(param_1 + 0x10) - lVar19 >> 3 != 0) {
              do {
                uVar27 = 0;
                lVar29 = *(longlong *)(lVar19 + uVar33 * 8);
                uVar32 = uVar27;
                uVar26 = uVar27;
                iVar38 = (int)uVar30;
                if (*(longlong *)(lVar29 + 0x118) - *(longlong *)(lVar29 + 0x110) >> 3 != 0) {
                  do {
                    lVar19 = *(longlong *)(lVar19 + uVar33 * 8);
                    if (*(char *)(uVar32 + *(longlong *)(lVar19 + 0x128)) != '\0') {
                      uVar25 = (int)uVar27 + 1;
                      uVar27 = (ulonglong)uVar25;
                      uVar34 = 2;
                      FUN_140d1da80(puVar20,*(undefined8 *)
                                             (*(longlong *)(lVar19 + 0x110) + uVar32 * 8),2,
                                    0xffffffff,0xffffffff);
                      if (*(short *)(puVar20 + 6) == -1) {
                        uVar10 = (**(code **)(**(longlong **)
                                                (*(longlong *)
                                                  (*(longlong *)
                                                    (*(longlong *)(param_1 + 8) + uVar33 * 8) +
                                                  0x110) + uVar32 * 8) + 0x10))();
                        *(undefined2 *)(puVar20 + 6) = uVar10;
                      }
                      if (*(int *)((longlong)puVar20 + 0x34) == -1) {
                        uVar17 = (**(code **)(**(longlong **)
                                                (*(longlong *)
                                                  (*(longlong *)
                                                    (*(longlong *)(param_1 + 8) + uVar33 * 8) +
                                                  0x110) + uVar32 * 8) + 0x18))();
                        *(undefined4 *)((longlong)puVar20 + 0x34) = uVar17;
                      }
                      if ((short)plVar18[5] == -1) {
                        *(undefined2 *)(plVar18 + 5) = *(undefined2 *)(puVar20 + 6);
                      }
                      if (*(int *)((longlong)plVar18 + 0x2c) == -1) {
                        *(undefined4 *)((longlong)plVar18 + 0x2c) =
                             *(undefined4 *)((longlong)puVar20 + 0x34);
                      }
                      iVar38 = (**(code **)(*plVar18 + 0xd0))(plVar18);
                      if (iVar38 == 0x22) {
                        *(undefined1 *)
                         (uVar32 + *(longlong *)
                                    (*(longlong *)(*(longlong *)(param_1 + 8) + uVar33 * 8) + 0x128)
                         ) = 0;
                        sVar12 = (**(code **)(*plVar18 + 0xd8))(plVar18);
                        if (sVar12 != 0x25) break;
                        if (uVar33 != 0) {
                          if (uVar33 != 1) goto LAB_1408f5155;
                          uVar34 = 1;
                        }
                        if (uVar25 == uVar34) break;
                      }
                    }
LAB_1408f5155:
                    uVar34 = (int)uVar26 + 1;
                    lVar19 = *(longlong *)(param_1 + 8);
                    lVar29 = *(longlong *)(lVar19 + uVar33 * 8);
                    uVar32 = uVar32 + 1;
                    uVar26 = (ulonglong)uVar34;
                  } while ((ulonglong)(longlong)(int)uVar34 <
                           (ulonglong)
                           (*(longlong *)(lVar29 + 0x118) - *(longlong *)(lVar29 + 0x110) >> 3));
                  iVar38 = (int)puStack_70;
                }
                uVar34 = iVar38 + 1;
                uVar30 = (ulonglong)uVar34;
                puStack_70 = (undefined8 *)CONCAT44(puStack_70._4_4_,uVar34);
                lVar19 = *(longlong *)(param_1 + 8);
                uVar33 = uVar33 + 1;
              } while ((ulonglong)(longlong)(int)uVar34 <
                       (ulonglong)(*(longlong *)(param_1 + 0x10) - lVar19 >> 3));
            }

/* 4. 0x140592fe0　竣工时逆序遍历，给每件建材设置 0x400。金属锭按冲击屈服值严格择大，排除选中锭后取首件为主材。 */
  iVar18 = (**(code **)(*param_1 + 0xd0))(param_1);
  if (iVar18 != 0x22) goto LAB_1405957e2;
  iVar18 = 0;
  iVar22 = (int)(param_1[0x26] - param_1[0x25] >> 3) + -1;
  lVar25 = (longlong)iVar22;
  if (iVar22 < 0) {
    sStack_fe = sStack_104;
    sStack_100 = sStack_104;
    uStack_f8 = uStack_fc;
    sStack_108 = sStack_104;
    uVar19 = uStack_fc;
  }
  else {
    lVar39 = 0;
    lVar49 = lVar25 * 8;
    do {
      plVar28 = (longlong *)**(longlong **)(lVar49 + param_1[0x25]);
      *(undefined2 *)(*(longlong *)(param_1[0x25] + lVar25 * 8) + 8) = 0;
      FUN_140c7e690(**(undefined8 **)(param_1[0x25] + lVar25 * 8),2);
      sVar13 = (**(code **)(*param_1 + 0xd8))(param_1);
      if ((sVar13 == 0x25) && (lVar39 < 3)) {
        alStack_58[lVar39] = (longlong)plVar28;
        iVar18 = iVar18 + 1;
        lVar39 = lVar39 + 1;
      }
      sStack_fe = (**(code **)*plVar28)(plVar28);
      sStack_104 = (**(code **)(*plVar28 + 8))(plVar28);
      sStack_100 = (**(code **)(*plVar28 + 0x10))(plVar28);
      uStack_f8 = (**(code **)(*plVar28 + 0x18))(plVar28);
      sStack_108 = (**(code **)(*plVar28 + 0x10))(plVar28);
      uVar19 = (**(code **)(*plVar28 + 0x18))(plVar28);
      *(uint *)(plVar28 + 2) = *(uint *)(plVar28 + 2) | 0x400;
      lVar25 = lVar25 + -1;
      lVar49 = lVar49 + -8;
      uStack_fc = uVar19;
    } while (-1 < lVar25);
  }
  sVar13 = sStack_108;
  uStack_fc = uVar19;
  sVar14 = (**(code **)(*param_1 + 0xd8))(param_1);
  plVar28 = (longlong *)0x0;
  sVar36 = sStack_fe;
  sVar16 = sStack_104;
  sVar17 = sStack_100;
  sVar32 = sStack_108;
  uVar10 = uStack_fc;
  if (((sVar14 == 0x25) && (2 < iVar18)) &&
     (lVar25 = (longlong)iVar18, plVar30 = plVar28, plVar47 = plVar28, uVar23 = uStack_fc,
     sVar32 = sVar13, uVar10 = uVar19, 0 < lVar25)) {
    do {
      plVar5 = (longlong *)alStack_58[(longlong)plVar47];
      sVar36 = (**(code **)*plVar5)(plVar5);
      if (sVar36 == 0) {
        uVar19 = (**(code **)(*plVar5 + 0x18))(plVar5);
        uVar15 = (**(code **)(*plVar5 + 0x10))(plVar5);
        lVar49 = FUN_1414cb500(0x1423fa350,uVar15,uVar19);
        sVar13 = sStack_108;
        if (((lVar49 != 0) && (0 < *(int *)(lVar49 + 0x298))) &&
           (((**(byte **)(lVar49 + 0x290) & 0x40) != 0 &&
            ((int)plVar28 < (int)*(uint *)(lVar49 + 0x248))))) {
          plVar28 = (longlong *)(ulonglong)*(uint *)(lVar49 + 0x248);
          sVar13 = (**(code **)(*plVar5 + 0x10))(plVar5);
          sStack_108 = sVar13;
          uVar23 = (**(code **)(*plVar5 + 0x18))(plVar5);
          plVar30 = plVar5;
        }
      }
      param_1 = plStack_e0;
      plVar47 = (longlong *)((longlong)plVar47 + 1);
    } while ((longlong)plVar47 < lVar25);
    lVar49 = 0;
    do {
      plVar28 = (longlong *)alStack_58[lVar49];
      if (plVar28 != plVar30) {
        sStack_108 = sVar13;
        uStack_fc = uVar23;
        sVar36 = (**(code **)*plVar28)(plVar28);
        sVar16 = (**(code **)(*plVar28 + 8))(plVar28);
        sVar17 = (**(code **)(*plVar28 + 0x10))(plVar28);
        sStack_100 = sVar17;
        uStack_f8 = (**(code **)(*plVar28 + 0x18))(plVar28);
        sVar32 = sStack_108;
        uVar10 = uStack_fc;
        break;
      }
      lVar49 = lVar49 + 1;
      sVar36 = sStack_fe;
      sVar16 = sStack_104;
      sVar17 = sStack_100;
      sVar32 = sVar13;
      uVar10 = uVar23;
    } while (lVar49 < lVar25);
  }
  uStack_fc = uVar10;
  sStack_108 = sVar32;
    /* …… 中间略 …… */
  case 1:
  case 0x25:
    uStack_128 = CONCAT22(uStack_128._2_2_,0x1eb);
    FUN_1405676f0(0x1423fa350,(short)param_1[2],*(short *)((longlong)param_1 + 0x1c),
                  (short)param_1[4]);
    /* …… 中间略 …… */
  *(short *)((longlong)plVar28 + 6) = sVar36;
  *(short *)(plVar28 + 1) = sVar16;
  *(short *)((longlong)plVar28 + 10) = sStack_100;
  *(undefined4 *)((longlong)plVar28 + 0xc) = uStack_f8;
  *(short *)((longlong)plVar28 + 0x12) = sVar44;
  plStack_e0 = plVar28;
  sVar13 = (**(code **)(*param_1 + 0xd8))(param_1);
  if (sVar13 == 0x25) {
    *(byte *)(plVar28 + 2) = *(byte *)(plVar28 + 2) | 4;
    *(short *)((longlong)plVar28 + 0x14) = sStack_108;
    *(undefined4 *)(plVar28 + 3) = uStack_fc;
  }

/* 5. 0x140a63620　墙名先判断加固标志，再比较主材与加固材的类型、索引。 */
  if ((*(byte *)(lVar5 + 0x10) & 4) != 0) {
    sVar1 = *(short *)(lVar5 + 0x14);
    if ((sVar1 != *(short *)(lVar5 + 10)) || (*(int *)(lVar5 + 0x18) != *(int *)(lVar5 + 0xc))) {
      uStack_68 = 0;
      uStack_58 = 0xf;
      iVar2 = *(int *)(lVar5 + 0x18);

/* 6. 0x141511390　冲车命中。bVar64 表示加固，bVar2 记录是否仍有建材未破损。循环结束后零存活进入 LAB_141518b32。 */
                    cVar6 = FUN_1414c96f0(0x1423fa350,uVar50 & 0xffff,uVar26 & 0xffff,uVar46);
                    if (cVar6 == '\0') goto LAB_141518da8;
                    if ((DAT_1423c2f18 & 0x20) != 0) break;
                    bVar3 = false;
                    bVar2 = false;
                    lVar34 = FUN_140a63010(0x1423fa350,uVar50 & 0xffff,uStack_b58,uVar46);
                    bVar64 = false;
                    if (lVar34 != 0) {
                      bVar64 = false;
                      if ((*(byte *)(lVar34 + 0x10) & 4) != 0) {
                        bVar64 = true;
                      }
                    }
                    iVar19 = func_0x000140070410(0x14240e2c8);
                    uVar57 = uStack_b58;
                    iVar19 = iVar19 + -1;
                    if (iVar19 < 0) {
LAB_141518b32:
                      uVar57 = uStack_b58;
                      puStack_b30[0xc] = puStack_b30[0xc] | 0x400;
                      puStack_b98 = (ushort *)CONCAT62(puStack_b98._2_6_,param_1[0x56]);
                      uStack_ba0 = (uint *)CONCAT62(uStack_ba0._2_6_,param_1[0x55]);
                      puStack_ba8 = (undefined4 *)CONCAT62(puStack_ba8._2_6_,param_1[0x54]);
                      uVar10 = (ushort)uStack_b48;
                      uVar53 = uStack_b48 & 0xffff;
                      uVar26 = (ulonglong)uStack_b58;
                      FUN_1414d2b80(0x1423fa350,uVar50 & 0xffff,uVar26,(ushort)uStack_b48);
    /* …… 中间略 …… */
                    else {
                      lVar34 = (longlong)iVar19;
                      do {
                        plVar32 = (longlong *)func_0x0001400707e0(0x14240e2c8,lVar34);
                        if ((*(uint *)(*plVar32 + 0x10) & 0x400) != 0) {
                          plVar32 = (longlong *)func_0x0001400707e0(0x14240e2c8,lVar34);
                          plVar32 = (longlong *)*plVar32;
                          if (((*(ushort *)(plVar32 + 1) == uVar63) &&
                              (*(ushort *)((longlong)plVar32 + 10) == uVar57)) &&
                             (*(short *)((longlong)plVar32 + 0xc) == (ushort)uStack_b48)) {
                            (**(code **)(*plVar32 + 0x1d8))(plVar32);
                            uVar36 = 200000;
                            if (!bVar64) {
                              uVar36 = 1000000;
                            }
                            cVar6 = (**(code **)(*plVar32 + 0x3d8))(plVar32,uVar36,0,0);
                            bVar2 = bVar3;
                            if (cVar6 == '\0') {
                              bVar3 = true;
                              bVar2 = true;
                            }
                          }
                        }
                        lVar34 = lVar34 + -1;
                        iVar19 = iVar19 + -1;
                      } while (-1 < iVar19);
                      param_1 = puStack_98;
                      if (!bVar2) goto LAB_141518b32;

/* 7. 0x141396a70　磨损入口。先调用虚表 +0x3E0，达到阈值后转入 +0x3E8。Ghidra 漏显了第一个调用的参数，见 wear.asm。 */
ulonglong FUN_141396a70(longlong *param_1,undefined8 param_2,undefined1 param_3,undefined1 param_4)

{
  ulonglong uVar1;

  uVar1 = (**(code **)(*param_1 + 0x3e0))();
  if ((char)uVar1 != '\0') {
                    /* WARNING: Could not recover jumptable at 0x000141396ab4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar1 = (**(code **)(*param_1 + 1000))(param_1,param_3,param_4);
    return uVar1;
  }
  return uVar1 & 0xffffffffffffff00;
}

/* 8. 0x141396860　磨损进级与破坏。每次扣除 0xC4E00，保留余量，已达 3 级时转入破坏路径。 */
  iVar3 = (int)param_1[0x15];
  while( true ) {
    if (iVar3 < 0xc4e00) {
      return 0;
    }
    if (2 < *(short *)((longlong)param_1 + 0xa4)) break;
    (**(code **)(*param_1 + 0x330))(param_1);
    *(int *)(param_1 + 0x15) = (int)param_1[0x15] + -0xc4e00;
    *(short *)((longlong)param_1 + 0xa4) = *(short *)((longlong)param_1 + 0xa4) + 1;
    (**(code **)(*param_1 + 0x328))(param_1);
    iVar3 = (int)param_1[0x15];
  }
    /* …… 中间略 …… */
code_r0x000141396a02:
    if (asStackX_8[0] != -30000) {
      FUN_140ad1aa0(param_1,0,asStackX_8[0],auStack_28[0],auStackX_20[0],param_2);
      return 1;
    }
  }
  FUN_140ad1aa0(param_1,1,0xffff8ad0,0xffff8ad0,0x8ad0,param_2);
  return 1;
}

/* 9. 0x141511390　生物直接破坏。按坐标收集埋入物，随机取一件，正磨损按加固位折半，破损后跳转到 LAB_14151c300。 */
            else if ((DAT_1423c2f18 & 0x20) == 0) {
              cStack_b50 = '\0';
              lStack_ae0 = CONCAT44(lStack_ae0._4_4_,0x40000000);
              lVar34 = FUN_140a63010(0x1423fa350,uVar63,uVar57,uVar10);
              if (lVar34 != 0) {
                lStack_ae0 = CONCAT44(lStack_ae0._4_4_,(uint)((*(byte *)(lVar34 + 0x10) & 4) != 0));
              }
              func_0x0001400670c0(auStack_770);
              iVar21 = func_0x000140070410(0x14240e2c8);
              iVar21 = iVar21 + -1;
              if (-1 < iVar21) {
                lVar34 = (longlong)iVar21;
                do {
                  plVar32 = (longlong *)func_0x0001400707e0(0x14240e2c8,lVar34);
                  if ((*(uint *)(*plVar32 + 0x10) & 0x400) != 0) {
                    plVar32 = (longlong *)func_0x0001400707e0(0x14240e2c8,lVar34);
                    lStack_7c8 = *plVar32;
                    if (((*(ushort *)(lStack_7c8 + 8) == uVar63) &&
                        (*(ushort *)(lStack_7c8 + 10) == uVar57)) &&
                       (*(ushort *)(lStack_7c8 + 0xc) == uVar10)) {
                      func_0x0001400baf40(auStack_770,&lStack_7c8);
                    }
                  }
                  lVar34 = lVar34 + -1;
                  iVar21 = iVar21 + -1;
                  param_1 = puStack_98;
                } while (-1 < iVar21);
              }
              cVar6 = '\0';
              lVar34 = func_0x000140070410(auStack_770);
              if (lVar34 == 0) {
                puVar42 = (undefined4 *)FUN_140662ee0(param_1);
                *puVar42 = 0xf;
                puVar42[2] = 10;
LAB_14151c300:
                puStack_b98 = (ushort *)CONCAT62(puStack_b98._2_6_,param_1[0x56]);
                uStack_ba0 = (uint *)CONCAT62(uStack_ba0._2_6_,param_1[0x55]);
                puStack_ba8 = (undefined4 *)CONCAT62(puStack_ba8._2_6_,param_1[0x54]);
                FUN_1414d2b80(0x1423fa350,uVar63,uVar57,uVar10);
    /* …… 中间略 …… */
              else {
                uVar36 = func_0x000140070410(auStack_770);
                iVar21 = FUN_1400734f0(uVar36);
                puVar30 = (undefined8 *)func_0x0001400707e0(auStack_770,(longlong)iVar21);
                plVar32 = (longlong *)*puVar30;
                uVar14 = (**(code **)(*plVar32 + 0x1d8))(plVar32);
                uStack_b54 = CONCAT22(uStack_b54._2_2_,uVar14);
                puStack_ba8 = (undefined4 *)CONCAT44(puStack_ba8._4_4_,_DAT_1423c2f1c);
                iVar21 = FUN_140ce5580(param_1,plVar32,0xffffffff);
                if (0 < iVar21) {
                  if (((char)lStack_ae0 != '\0') && (iVar21 = iVar21 / 2, iVar21 < 1)) {
                    iVar21 = 1;
                  }
                  cVar7 = (**(code **)(*plVar32 + 0x3d8))(plVar32,iVar21,0);
                  if (cVar7 == '\0') {
                    uVar15 = (**(code **)(*plVar32 + 0x1d8))(plVar32);
                    bVar64 = uVar15 != (ushort)uStack_b54;
                    cStack_b50 = bVar64;
                    lVar34 = FUN_1400bb380(*(int *)(param_1 + 0xa8),0x1423bc3b8);
                    if (lVar34 != 0) {
                      func_0x000140e8e470(lVar34,param_1[0x54],param_1[0x55]);
                      cStack_b50 = bVar64;
                    }
                  }
                  else {
                    cVar6 = '\x01';
                    cStack_b50 = '\x01';
                  }
                }
    /* …… 中间略 …… */
LAB_14151c2e0:
                if (cVar6 != '\0') goto LAB_14151c300;
              }
              func_0x000140068720(auStack_770);
              goto LAB_14151d797;

/* 10. 0x1400734f0　随机索引。候选数量小于 2 时返回 0。 */
ulonglong FUN_1400734f0(uint param_1)

{
  uint uVar1;

  if (param_1 < 2) {
    return 0;
  }
  uVar1 = FUN_140ed1c30();
  return (ulonglong)(uVar1 + (int)((longlong)((ulonglong)uVar1 * 0x100000003) >> 0x3f) * 0x7fffffff)
         / (ulonglong)((int)(0x7fffffff / (ulonglong)param_1) + 1);
}

/* 11. 0x140ce5580　持械分支。读取攻击属性和体积，得到入射动量，再取目标物品体积。LAB_140ce6305 为共用接触计算。 */
      iVar6 = FUN_14013e800(&lStack_2f0);
      lVar13 = lStack_330;
      lVar20 = (longlong)iVar6;
      uStack_378 = *(undefined4 *)(*(longlong *)(*plVar10 + lVar20 * 8) + 0xc);
      aiStack_2d8[0] = FUN_1413d8470(lStack_330,plVar9,uVar5,0);
      if (**(char **)(*plVar10 + lVar20 * 8) == '\0') {
        iStack_1a8 = 0;
      }
      else {
        iStack_1a8 = (**(code **)(*plVar9 + 0x538))(plVar9);
      }
      iStack_1a4 = *(int *)(*(longlong *)(*plVar10 + lVar20 * 8) + 4);
      iStack_1a0 = *(int *)(*(longlong *)(*plVar10 + lVar20 * 8) + 8);
      FUN_140070d10(&lStack_2f0);
    /* …… 中间略 …… */
    iVar6 = (**(code **)(*plStack_2a0 + 0x2c0))();
    lStack_158 = (longlong)iVar6;
    lStack_148 = lStack_158;
    iVar6 = (**(code **)(*plStack_2a0 + 0x168))();
    plVar9 = plStack_2a0;
    lStack_138 = (longlong)iVar6;
    if ((*(uint *)(plStack_2a0 + 2) & 0x20000000) == 0) {
      FUN_140c810b0(plStack_2a0);
    }
    plVar10 = plStack_2a0;
    lVar20 = plVar9[0xf];
    if ((*(uint *)(plStack_2a0 + 2) & 0x20000000) == 0) {
      FUN_140c810b0(plStack_2a0);
    }
    iVar6 = (int)lVar20 / 1000 + *(int *)((longlong)plVar10 + 0x74) * 1000;
    lStack_128 = (longlong)iVar6;
    if ((iVar6 < 1) && (0 < lStack_138)) {
      lStack_128 = 1;
    }
    lStack_168 = (longlong)iStack_1a8;
    lStack_f8 = (longlong)iStack_1a4;
    iStack_e4 = iStack_1a0;
    lStack_118 = (aiStack_2d8[0] * lStack_128) / 1000 + 1;
    lStack_2f8 = lStack_118 * 100;
LAB_140ce6076:
    uVar5 = uStack_31c;
    uVar4 = uStack_328;
    uStack_110 = 0;
    uStack_108 = 1;
    uStack_100 = 1;
    uStack_160 = 0;
    /* …… 中间略 …… */
LAB_140ce6305:
      uStack_140 = 5;
      uStack_e7 = 0;
      uStack_e5 = 0;
      if ((lStack_178 != 0) &&
         (FUN_140d82a80(&lStack_178), 0 < lStack_c8 + lStack_88 + lStack_98 + lStack_b8)) {
        if (0 < lStack_b8) {
          iVar6 = (int)lStack_b8 * 10000;
          if (0xc4e00 < iVar6) {
            iVar6 = 0xc4e00;
          }
          if (iVar16 < iVar6) {
            iVar16 = iVar6;
          }
        }
        if (0 < lStack_c8) {
          iVar6 = (int)lStack_c8 * 0x28;
          if (0xc4e00 < iVar6) {
            iVar6 = 0xc4e00;
          }
          if (iVar16 < iVar6) {
            iVar16 = iVar6;
          }
        }
        if (0 < lStack_88) {
          iVar6 = (int)lStack_88 * 10000;
          if (0xc4e00 < iVar6) {
            iVar6 = 0xc4e00;
          }
          if (iVar16 < iVar6) {
            iVar16 = iVar6;
          }
        }
        if (0 < lStack_98) {
          iVar6 = (int)lStack_98 * 0x28;
          if (0xc4e00 < iVar6) {
            iVar6 = 0xc4e00;
          }
          if (iVar16 < iVar6) {
            iVar16 = iVar6;
          }
        }
      }
      goto LAB_140ce5998;
    /* …… 中间略 …… */
    uVar5 = (**(code **)(*param_2 + 0x40))(param_2);
    uVar4 = (**(code **)(*param_2 + 0x38))(param_2);
    lStack_170 = FUN_1414cb500(0x1423fa350,uVar4,uVar5);
    if (lStack_170 != 0) {
      iVar6 = (**(code **)(*param_2 + 0x2c0))(param_2);
      lStack_f0 = (longlong)iVar6;
      iVar6 = (**(code **)(*param_2 + 0x2c0))(param_2);
      lStack_150 = (longlong)iVar6;
      lStack_130 = (longlong)*(int *)(lStack_170 + 0x90);
      lStack_120 = (lStack_150 * lStack_130) / 1000;
      if ((lStack_120 < 1) && (0 < lStack_150)) {
LAB_140ce62f7:
        if (0 < lStack_130) {
          lStack_120 = 1;
        }
      }
      goto LAB_140ce6305;
    }

/* 12. 0x140d82a80　接触计算。先算剪切，未完全贯穿时计算冲击，击打物较小时另算局部冲击。按函数中的索引保留整数运算顺序。 */
  lVar11 = *param_1;
  param_1[0x13] = 0;
  param_1[0x15] = 0;
  param_1[0x17] = 0;
  param_1[0x14] = 0;
  param_1[0x16] = 0;
  param_1[0x18] = 0;
  param_1[0x19] = 0;
  param_1[0x1b] = 0;
  param_1[0x1d] = 0;
  param_1[0x1a] = 0;
  param_1[0x1c] = 0;
  param_1[0x1e] = 0;
  if (lVar11 == 0) {
    return;
  }
  lVar12 = param_1[1];
  if (lVar12 == 0) {
    return;
  }
  lVar16 = param_1[0xc];
  if (lVar16 < 1) {
    return;
  }
  lVar1 = param_1[0xd] * 2 + 1000;
  lVar7 = 2000;
  if ((lVar1 < 2000) && (lVar7 = lVar1, lVar1 < 1)) {
    lVar7 = 1;
  }
  if (param_1[0xf] != 1) {
    lVar7 = lVar7 * param_1[0xf];
  }
  if (1 < (ulonglong)param_1[0xe]) {
    lVar7 = lVar7 / param_1[0xe];
  }
  lStack_60 = 100000;
  if (lVar7 < 100000) {
    if (lVar7 < 1) {
      lVar7 = 1;
    }
    lStack_60 = lVar7;
  }
  lVar1 = param_1[2];
  iVar2 = *(int *)((longlong)param_1 + 0x94);
  lStackX_10 = -1;
  if ((lVar1 < 1) || (iVar2 < 1)) goto code_r0x000140d82fce;
  iVar5 = *(int *)(lVar12 + 0x240);
  lVar7 = 0;
  iVar6 = *(int *)(lVar12 + 600);
  lVar9 = 0;
  if (*(char *)((longlong)param_1 + 0x93) != '\0') {
    if (19999 < iVar5) {
      iVar5 = 20000;
    }
    if (29999 < iVar6) {
      iVar6 = 30000;
    }
  }
  lVar12 = (longlong)*(int *)(lVar12 + 0x270);
  if ((*(char *)((longlong)param_1 + 0x91) != '\0') && (lVar12 < 50000)) {
    lVar12 = 50000;
  }
  iVar3 = *(int *)(lVar11 + 0x240);
  lVar13 = 1000;
  if (iVar5 < iVar3) {
    if (0 < iVar3) {
      lVar7 = 1000;
      if ((0 < iVar5) && (lVar7 = ((longlong)iVar5 * 1000) / (longlong)iVar3, lVar7 < 1)) {
        lVar7 = 1;
      }
      lVar7 = (lVar7 * 5) / lVar1;
      if (lVar7 < 1) {
        lVar7 = 1;
      }
      goto code_r0x000140d82cc1;
    }
  }
  else {
    lVar7 = (longlong)((iVar5 - iVar3) / 10) + 1000;
code_r0x000140d82cc1:
    lVar7 = (lVar7 * lStack_60) / 1000;
  }
  iVar3 = *(int *)(lVar11 + 600);
  lStackX_10 = 0;
  if (-1 < lVar7) {
    lStackX_10 = lVar7;
  }
  if (iVar6 < iVar3) {
    if (iVar3 < 1) {
      lVar11 = 0;
    }
    else {
      if ((0 < iVar6) && (lVar13 = ((longlong)iVar6 * 1000) / (longlong)iVar3, lVar13 < 1)) {
        lVar13 = 1;
      }
      lVar11 = (lVar13 * 5) / lVar1;
      if (lVar11 < 1) {
        lVar11 = 1;
      }
      lVar7 = (lVar11 * lStack_60) / 1000;
      lVar11 = 0;
      if (-1 < lVar7) {
        lVar11 = lVar7;
      }
      if (param_1[5] < 1) {
        lVar7 = 1;
      }
      else {
        lVar7 = param_1[5] * 1000;
      }
      if (0 < iVar6) {
        lVar7 = (iVar6 * lVar7) / (longlong)iVar3;
      }
      if (lVar7 < 1) {
        lVar7 = 1;
      }
      lVar7 = (lVar7 * 5) / lVar1;
      if (lVar7 < 1) {
        lVar7 = 1;
      }
      lVar9 = (lVar7 * lStack_60) / 1000;
    }
  }
  else {
    lVar7 = (((longlong)((iVar6 - iVar3) / 10) + 1000) * lStack_60) / 1000;
    lVar11 = 0;
    if (-1 < lVar7) {
      lVar11 = lVar7;
    }
    if (0 < param_1[5]) {
      lVar13 = param_1[5] * 1000;
    }
    lVar9 = (((iVar6 - iVar3) / 10 + lVar13) * lStack_60) / 1000;
  }
  lVar7 = 0;
  if (-1 < lVar9) {
    lVar7 = lVar9;
  }
  if (lVar16 < lStackX_10) {
    lVar11 = lStackX_10;
    if (lStackX_10 < 1) {
      lVar11 = 1;
    }
    lVar11 = (lVar16 * lVar12) / lVar11;
    param_1[0x14] = lVar11;
    if ((lVar11 < 1) && (0 < lVar12)) {
      param_1[0x14] = 1;
    }
code_r0x000140d82f58:
    param_1[2] = 0;
    lVar13 = 0;
  }
  else {
    lVar9 = (longlong)iVar5;
    lVar13 = lVar16 - lStackX_10;
    param_1[0xc] = lVar13;
    param_1[0x14] = lVar12;
    if (iVar5 < 1) {
      lVar9 = 1;
    }
    lVar9 = (iVar6 * lVar12) / lVar9;
    if (100000000 < lVar9) {
      lVar9 = 100000000;
    }
    if (lVar13 < lVar11) {
      if (lVar11 < 1) {
        lVar11 = 1;
      }
      lVar11 = (lVar13 * lVar9) / lVar11;
      param_1[0x16] = lVar11;
      if ((lVar11 < 1) && (0 < lVar9)) {
        param_1[0x16] = 1;
      }
      goto code_r0x000140d82f58;
    }
    lVar13 = lVar13 - lVar11;
    param_1[0xc] = lVar13;
    param_1[0x16] = (longlong)(int)lVar9;
    if (lVar13 < lVar7) {
      if (lVar7 < 1) {
        lVar7 = 1;
      }
      lVar7 = (lVar13 * 100) / lVar7;
      param_1[0x18] = lVar7;
      if (lVar7 < 1) {
        param_1[0x18] = 0;
      }
      goto code_r0x000140d82f58;
    }
    param_1[0x18] = 100;
    lVar13 = lVar13 - lVar7;
  }
  param_1[0xc] = lVar13;
  if ((param_1[0x18] < 1) || (lVar11 = param_1[7], lVar11 < 1)) {
    *(undefined4 *)((longlong)param_1 + 0x94) = 0;
  }
  else {
    iVar5 = *(int *)((longlong)param_1 + 0x94);
    if (iVar5 < lVar11) {
      uVar4 = (uint)(((longlong)iVar5 * 100) / lVar11);
      if ((int)uVar4 < 1) {
        uVar4 = 1;
      }
      if ((longlong)(ulonglong)uVar4 < param_1[0x18]) {
        param_1[0x18] = (ulonglong)uVar4;
      }
      iVar5 = 0;
    }
    else {
      iVar5 = iVar5 - (int)lVar11;
    }
    *(int *)((longlong)param_1 + 0x94) = iVar5;
  }
code_r0x000140d82fce:
  lVar11 = lStackX_10;
  if (param_1[0x18] < 100) {
    lStack_58 = param_1[0xb];
    iVar5 = 0;
    lStack_50 = lVar16;
    lVar12 = (longlong)alStack_140 - (longlong)param_1;
    plStack_68 = param_1 + 0x12;
    plVar10 = param_1 + 0x1d;
    do {
      lVar7 = plVar10[-0x1d];
      lVar9 = 0;
      if (-1 < *(int *)(lVar7 + 0x248)) {
        lVar9 = (longlong)*(int *)(lVar7 + 0x248);
      }
      lVar8 = *(int *)(lVar7 + 0x260) - lVar9;
      lVar13 = 0;
      if (-1 < lVar8) {
        lVar13 = lVar8;
      }
      if (iVar5 == 1) {
        lVar9 = (lVar9 * lStack_60) / 1000;
        lVar13 = (lVar13 * lStack_60) / 1000;
      }
      lVar8 = plVar10[-0x19];
      if (lVar8 < 1) {
        lVar9 = 0;
        lVar13 = 0;
      }
      else {
        lVar9 = (lVar8 * lVar9) / 50000;
        lVar13 = (lVar8 * lVar13) / 50000;
      }
      if ((iVar5 == 1) && ((lVar9 < lVar11 || (lVar11 == -1)))) {
        lVar11 = lVar9;
        lStackX_10 = lVar9;
      }
      lVar8 = (longlong)*(int *)(lVar7 + 0x278);
      if (((char)*plStack_68 != '\0') && (lVar8 < 50000)) {
        lVar8 = 50000;
      }
      lVar14 = *(longlong *)(lVar12 + (longlong)plVar10);
      if (lVar14 < lVar9) {
        if (lVar9 < 1) {
          lVar9 = 1;
        }
        lVar9 = (lVar14 * lVar8) / lVar9;
        plVar10[-4] = lVar9;
        if ((lVar9 < 1) && (0 < lVar8)) {
          plVar10[-4] = 1;
        }
        goto code_r0x000140d83246;
      }
      lVar14 = lVar14 - lVar9;
      plVar10[-4] = lVar8;
      *(longlong *)(lVar12 + (longlong)plVar10) = lVar14;
      if (lVar8 < 50000) {
        lVar9 = (longlong)*(int *)(lVar7 + 0x248);
        if (lVar9 < 1) {
          lVar9 = 1;
        }
        lVar9 = (*(int *)(lVar7 + 0x260) * lVar8) / lVar9;
        if (100000000 < lVar9) {
          lVar9 = 100000000;
        }
        if (lVar14 < lVar13) {
          if (lVar13 < 1) {
            lVar13 = 1;
          }
          lVar13 = (lVar14 * lVar9) / lVar13;
          plVar10[-2] = lVar13;
          if ((lVar13 < 1) && (0 < lVar9)) {
            plVar10[-2] = 1;
          }
code_r0x000140d83246:
          *(undefined8 *)(lVar12 + (longlong)plVar10) = 0;
          goto code_r0x000140d8324e;
        }
        lVar14 = lVar14 - lVar13;
        plVar10[-2] = (longlong)(int)lVar9;
        if (lVar14 < lVar13) {
          if (lVar13 < 1) {
            lVar13 = 1;
          }
          lVar13 = (lVar14 * 100) / lVar13;
          *plVar10 = lVar13;
          if (lVar13 < 1) {
            *plVar10 = 1;
          }
          goto code_r0x000140d83246;
        }
        *plVar10 = 100;
        *(longlong *)(lVar12 + (longlong)plVar10) = lVar14 - lVar13;
        if (iVar5 == 1) {
          if ((param_1[2] == 0) && (0 < lVar1)) {
            iVar6 = iVar2 - (int)param_1[7];
            *(int *)((longlong)param_1 + 0x94) = iVar6;
            param_1[2] = lVar1;
            if (iVar6 < 0) {
              *(undefined4 *)((longlong)param_1 + 0x94) = 0;
            }
          }
          goto code_r0x000140d83258;
        }
      }
      else {
code_r0x000140d8324e:
        if (iVar5 == 1) {
code_r0x000140d83258:
          lVar7 = *plVar10;
          if (lVar7 < 100) {
            lVar9 = param_1[4];
            lVar11 = lStackX_10;
            if (lVar9 < param_1[5]) {
              lVar13 = plVar10[-0x1d];
              lVar11 = 0;
              if (-1 < *(int *)(lVar13 + 0x248)) {
                lVar11 = (longlong)*(int *)(lVar13 + 0x248);
              }
              lVar15 = *(int *)(lVar13 + 0x260) - lVar11;
              lVar14 = 0;
              if (-1 < lVar15) {
                lVar14 = lVar15;
              }
              if (plVar10[-0x19] < 1) {
                lVar15 = 0;
                lVar14 = 0;
              }
              else {
                lVar15 = (lVar9 * ((lVar11 * lStack_60) / 1000)) / 50000;
                lVar14 = (lVar9 * ((lVar14 * lStack_60) / 1000)) / 50000;
              }
              if ((lVar15 < lStackX_10) || (lStackX_10 == -1)) {
                lStackX_10 = lVar15;
              }
              lVar9 = (*(int *)(lVar13 + 0x278) * lVar9) / param_1[5];
              if (((char)*plStack_68 != '\0') && (lVar9 < 50000)) {
                lVar9 = 50000;
              }
              lVar11 = lStackX_10;
              if (lVar16 < lVar15) {
                if (lVar15 < 1) {
                  lVar15 = 1;
                }
                lVar15 = (lVar9 * lVar16) / lVar15;
                plVar10[-4] = lVar15;
                if ((lVar15 < 1) && (0 < lVar9)) {
                  plVar10[-4] = 1;
                }
                *(undefined8 *)(lVar12 + (longlong)plVar10) = 0;
              }
              else {
                lVar15 = lVar16 - lVar15;
                *(longlong *)(lVar12 + (longlong)plVar10) = lVar15;
                if (plVar10[-4] < lVar9) {
                  plVar10[-4] = lVar9;
                }
                if (lVar8 < 50000) {
                  lVar8 = (longlong)*(int *)(lVar13 + 0x248);
                  if (lVar8 < 1) {
                    lVar8 = 1;
                  }
                  lVar9 = (((*(int *)(lVar13 + 0x260) * lVar9) / lVar8) * param_1[4]) / param_1[5];
                  if (100000000 < lVar9) {
                    lVar9 = 100000000;
                  }
                  if (lVar15 < lVar14) {
                    if (lVar14 < 1) {
                      lVar14 = 1;
                    }
                    lVar14 = (lVar15 * lVar9) / lVar14;
                    plVar10[-2] = lVar14;
                    if ((lVar14 < 1) && (0 < lVar9)) {
                      plVar10[-2] = 1;
                    }
                  }
                  else {
                    lVar15 = lVar15 - lVar14;
                    if (plVar10[-2] < lVar9) {
                      plVar10[-2] = (longlong)(int)lVar9;
                    }
                    lVar9 = (param_1[4] * 100) / param_1[5];
                    if (99 < lVar9) {
                      lVar9 = 99;
                    }
                    if (lVar14 <= lVar15) {
                      *(longlong *)(lVar12 + (longlong)plVar10) = lVar15 - lVar14;
                      if (lVar7 < lVar9) {
                        *plVar10 = lVar9;
                        lVar7 = lVar9;
                      }
                      if (lVar7 < 1) {
                        *plVar10 = 1;
                      }
                      goto code_r0x000140d8347d;
                    }
                    if (lVar14 < 1) {
                      lVar14 = 1;
                    }
                    lVar14 = (lVar9 * lVar15) / lVar14;
                    if (lVar7 < lVar14) {
                      *plVar10 = lVar14;
                      lVar7 = lVar14;
                    }
                    if (lVar7 < 1) {
                      *plVar10 = 1;
                    }
                  }
                  *(undefined8 *)(lVar12 + (longlong)plVar10) = 0;
                }
              }
            }
          }
        }
      }
code_r0x000140d8347d:
      plStack_68 = (longlong *)((longlong)plStack_68 + 1);
      iVar5 = iVar5 + 1;
      plVar10 = plVar10 + 1;
    } while (iVar5 < 2);
  }

/* 13. 0x140ce5580　附加应力与伤害结算。四个方向与接触磨损取最大，限幅后再处理伤害系数和倒地。函数的实际返回值见 wear.asm。 */
LAB_140ce6482:
  uVar19 = 0;
  lVar20 = FUN_1414cb500(0x1423fa350,uVar4,uVar5);
  if (lVar20 != 0) {
    lVar18 = (longlong)*(int *)(lVar13 + 0x6b4) * 100;
    if ((0 < lStack_2f8) && (lVar18 < lStack_2f8)) {
      lVar18 = lStack_2f8;
    }
    piVar17 = (int *)(lVar20 + 0x26c);
    do {
      if ((uVar19 - 1 & 0xfffffffd) == 0) {
LAB_140ce6572:
        lVar13 = (longlong)piVar17[-0xb];
        if (lVar13 <= lVar18) {
          lVar20 = (longlong)piVar17[-5];
          if ((lVar20 - lVar13 < 1) || (piVar17[-0xb] < 1)) {
            lVar12 = (longlong)piVar17[1];
          }
          else {
            lVar12 = (piVar17[1] * lVar20) / lVar13;
            lVar13 = ((lVar18 - lVar13) * lVar12 + (lVar20 - lVar18) * (longlong)piVar17[1]) /
                     (lVar20 - lVar13);
            if (lVar13 <= lVar12) {
              lVar12 = lVar13;
            }
          }
          if (100000000 < lVar12) {
            lVar12 = 100000000;
          }
          if ((lVar20 <= lVar18) && (iVar16 < 0xc4e00)) {
            iVar16 = 0xc4e00;
          }
          if (0 < (int)lVar12) {
            iVar6 = (int)lVar12 * 0x28;
            if (0xc4e00 < iVar6) {
              iVar6 = 0xc4e00;
            }
            if (iVar16 < iVar6) {
              iVar16 = iVar6;
            }
          }
        }
        if ((uVar19 + 1 & 0xfffffffd) != 0) goto LAB_140ce6609;
      }
      else {
        lVar13 = (longlong)piVar17[-0xc];
        if (lVar13 <= lVar18) {
          lVar20 = (longlong)piVar17[-6];
          if ((lVar20 - lVar13 < 1) || (piVar17[-0xc] < 1)) {
            lVar12 = (longlong)*piVar17;
          }
          else {
            lVar12 = (*piVar17 * lVar20) / lVar13;
            lVar13 = ((lVar18 - lVar13) * lVar12 + (lVar20 - lVar18) * (longlong)*piVar17) /
                     (lVar20 - lVar13);
            if (lVar13 <= lVar12) {
              lVar12 = lVar13;
            }
          }
          if (100000000 < lVar12) {
            lVar12 = 100000000;
          }
          if ((lVar20 <= lVar18) && (iVar16 < 0xc4e00)) {
            iVar16 = 0xc4e00;
          }
          if (0 < (int)lVar12) {
            iVar6 = (int)lVar12 * 0x28;
            if (0xc4e00 < iVar6) {
              iVar6 = 0xc4e00;
            }
            if (iVar16 < iVar6) {
              iVar16 = iVar6;
            }
          }
        }
        if ((uVar19 & 0xfffffffd) != 0) goto LAB_140ce6572;
LAB_140ce6609:
        lVar13 = (longlong)piVar17[-10];
        if (lVar13 <= lVar18) {
          lVar20 = (longlong)piVar17[-4];
          if ((lVar20 - lVar13 < 1) || (piVar17[-10] < 1)) {
            lVar12 = (longlong)piVar17[2];
          }
          else {
            lVar12 = (piVar17[2] * lVar20) / lVar13;
            lVar13 = ((lVar18 - lVar13) * lVar12 + (lVar20 - lVar18) * (longlong)piVar17[2]) /
                     (lVar20 - lVar13);
            if (lVar13 <= lVar12) {
              lVar12 = lVar13;
            }
          }
          if (100000000 < lVar12) {
            lVar12 = 100000000;
          }
          if ((lVar20 <= lVar18) && (iVar16 < 0xc4e00)) {
            iVar16 = 0xc4e00;
          }
          if (0 < (int)lVar12) {
            iVar6 = (int)lVar12 * 0x28;
            if (0xc4e00 < iVar6) {
              iVar6 = 0xc4e00;
            }
            if (iVar16 < iVar6) {
              iVar16 = iVar6;
            }
          }
        }
      }
      uVar19 = uVar19 + 3;
      piVar17 = piVar17 + 3;
      lVar13 = lStack_330;
    } while ((int)uVar19 < 6);
  }
  iVar6 = 100000;
  if ((iVar16 < 0x186a1) && (iVar6 = iVar16, iVar16 < 1000)) {
    iVar6 = 1000;
  }
  uVar14 = (longlong)(iVar6 * param_5) * 0x51eb851f;
  iVar16 = (iVar6 * param_5) / 100;
  if ((*(uint *)(lVar13 + 0x110) & 0x8000) != 0) {
    uVar14 = (longlong)iVar16 * 0x66666667;
    iVar16 = iVar16 / 10;
  }
  if (iVar16 < 1) {
    iVar16 = 1;
  }

/* 14. 0x1406d58c0　材料对象初始化。六组屈服与断裂初值均为 10,000，应变初值为 0，随后由模板和材料定义覆盖。 */
  *(undefined4 *)((longlong)param_1 + 0x23c) = 10000;
  *(undefined4 *)((longlong)param_1 + 0x254) = 10000;
  *(undefined8 *)((longlong)param_1 + 0x26c) = 0;
  *(undefined4 *)(param_1 + 0x48) = 10000;
  *(undefined4 *)(param_1 + 0x4b) = 10000;
  *(undefined4 *)((longlong)param_1 + 0x244) = 10000;
  *(undefined4 *)((longlong)param_1 + 0x25c) = 10000;
  *(undefined8 *)((longlong)param_1 + 0x274) = 0;
  *(undefined4 *)(param_1 + 0x49) = 10000;
  *(undefined4 *)(param_1 + 0x4c) = 10000;
  *(undefined4 *)((longlong)param_1 + 0x24c) = 10000;
  *(undefined4 *)((longlong)param_1 + 0x264) = 10000;
  *(undefined4 *)((longlong)param_1 + 0x27c) = 0;
  *(undefined4 *)(param_1 + 0x4a) = 10000;
  *(undefined4 *)(param_1 + 0x4d) = 10000;

/* 15. 0x140c817f0　物品基础价值。BAR、BLOCKS 对应 0、2，BOULDER、WOOD 对应 4、5。基础价乘材料倍率。 */
  uVar7 = (ulonglong)param_3;
  iVar6 = 1;
  iVar5 = 1;
  sVar3 = (short)param_4;
  uVar8 = uVar7;
  switch(param_1) {
  case 0:
  case 2:
  case 0x37:
  case 0x5a:
    goto LAB_140c81841;
    /* …… 中间略 …… */
  case 4:
  case 5:
    iVar5 = 3;
    break;
    /* …… 中间略 …… */
LAB_140c81841:
    iVar5 = 5;
    break;
    /* …… 中间略 …… */
  lVar2 = FUN_1414cb500(0x1423fa350,uVar8 & 0xffff,param_4);
  if (lVar2 != 0) {
    iVar6 = *(int *)(lVar2 + 0x288);
  }
  return iVar5 * iVar6;
}

/* 16. 0x1414ee400　人工建筑的材料查询读取 +0x0A 和 +0x0C，对应竣工写入的主材。 */
LAB_1414ee4a0:
  *(undefined2 *)CONCAT62(param_9._2_6_,(short)param_9) = uVar10;
  cVar4 = func_0x00014024af80(uVar5);
  if (cVar4 != '\0') {
    uVar17 = (undefined2)
             ((uint)((int)(*(longlong *)(param_1 + 0x158) - *(longlong *)(param_1 + 0x150) >> 3) +
                    -1) >> 0x10);
    uVar16 = 0;
    lVar8 = FUN_140a63490(param_1,param_2,param_3);
    if (lVar8 != 0) {
      *param_5 = *(short *)(lVar8 + 6);
      *param_6 = *(undefined2 *)(lVar8 + 8);
      *param_7 = *(undefined2 *)(lVar8 + 10);
      *param_8 = *(uint *)(lVar8 + 0xc);
      return;
    }
  }

/* 17. 0x1405755c0　房间中的墙格分支、倍率及偏好加分。符合条件的偏好使同一项额外计入一次。 */
LAB_14057587f:
                          if (((((!bVar30) && (uVar5 != 0x53)) &&
                               ((uVar5 != 0x4f && ((uVar5 != 0x50 && (uVar5 != 0x51)))))) &&
                              (uVar5 != 0x52)) &&
                             ((uVar5 != 0x1eb && (cVar3 = func_0x0001402c7330(uVar5), cVar3 == '\0')
                              ))) goto LAB_140575969;
                        }
                      }
                      else if (uVar5 != 0x1b0) {
                        bVar30 = uVar5 == 0x1ea;
                        goto LAB_14057587f;
                      }
                      sVar1 = (short)param_1[4];
    /* …… 中间略 …… */
                        uVar10 = *(undefined2 *)
                                  (lVar8 + (((longlong)(int)uVar6 + 5) * 0x10 + (longlong)(int)uVar7
                                           ) * 2);
                      }
                      bVar4 = func_0x0001400672f0(uVar10);
                      iVar12 = (bVar4 ^ 1) * 4 + 5;
                    }
                  }
                }
              }
              else if (uVar5 != 0x1b0) {
                bVar30 = uVar5 == 0x1ea;
                goto LAB_1405757ef;
              }
              FUN_1414ee400(0x1423fa350,uVar14 & 0xffff,uVar17 & 0xffff,sVar11,auStack_98,auStack_9c
                            ,asStackX_18,&iStack_a0,aiStackX_20);
              lVar8 = FUN_1414cb500(0x1423fa350,asStackX_18[0],iStack_a0);
              if (lVar8 == 0) {
                iVar18 = 1;
              }
              else {
                iVar18 = *(int *)(lVar8 + 0x288);
              }
              iVar24 = 0;
              if (((param_2 != 0) && (lVar8 = *(longlong *)(param_2 + 0xa98), lVar8 != 0)) &&
                 (*(longlong *)(lVar8 + 0x238) - *(longlong *)(lVar8 + 0x230) >> 3 != 0)) {
                lVar21 = 0;
                do {
                  psVar13 = *(short **)(lVar21 + *(longlong *)(lVar8 + 0x230));
                  if (*psVar13 == 0) {
                    if ((((psVar13[6] == asStackX_18[0]) || (psVar13[6] == -1)) ||
                        (asStackX_18[0] == -1)) &&
                       (((*(int *)(psVar13 + 8) == iStack_a0 || (*(int *)(psVar13 + 8) == -1)) ||
                        (iStack_a0 == -1)))) {
                      *(byte *)(psVar13 + 0xb) = *(byte *)(psVar13 + 0xb) | 1;
                      lVar8 = *(longlong *)(param_2 + 0xa98);
                      if ((*(byte *)(*(longlong *)(*(longlong *)(lVar8 + 0x230) + lVar21) + 0x16) &
                          1) != 0) {
                        iStack_a8 = iStack_a8 + iVar12 * iVar18;
                        break;
                      }
                    }
                  }
                  iVar24 = iVar24 + 1;
                  lVar21 = lVar21 + 8;
                } while ((ulonglong)(longlong)iVar24 <
                         (ulonglong)
                         (*(longlong *)(lVar8 + 0x238) - *(longlong *)(lVar8 + 0x230) >> 3));
              }
              iStack_a8 = iStack_a8 + iVar12 * iVar18;

/* 18. 0x14006c850　区域的墙格分支。取墙格系数乘主材倍率。 */
LAB_14006d253:
                            if (((!bVar36) && (uVar27 != 0x53)) &&
                               ((((uVar27 != 0x4f && ((uVar27 != 0x50 && (uVar27 != 0x51)))) &&
                                 (uVar27 != 0x52)) &&
                                ((uVar27 != 0x1eb &&
                                 (cVar8 = func_0x0001402c7330(uVar27), cVar8 == '\0'))))))
                            goto LAB_14006d326;
    /* …… 中间略 …… */
                        bVar9 = func_0x0001400672f0(uVar11);
                        iVar19 = (bVar9 ^ 1) * 4 + 5;
    /* …… 中间略 …… */
                FUN_1414ee400(0x1423fa350,sVar31,sVar25,sVar10,auStack_78,asStack_74,auStack_7c,
                              auStack_70,asStackX_18);
                lVar17 = FUN_1414cb500(0x1423fa350,auStack_7c[0],auStack_70[0]);
                if (lVar17 == 0) {
                  iVar12 = 1;
                }
                else {
                  iVar12 = *(int *)(lVar17 + 0x288);
                }
                param_1[0xe] = param_1[0xe] + iVar12 * iVar19;
