/*
 * 《矮人要塞》要塞模式　笼养动物、放牧和送食
 * Steam Windows x64　映像基址 0x140000000　Ghidra 静态反编译摘录
 * 说明见 ../../../docs/caged-grazers.zh-CN.md
 *
 * 中文注释为分析者所加。将提取工具添加的函数前缀统一为 FUN_ 加静态虚拟地址。
 * 各段来自不同函数，省略处有标记。局部变量名、返回类型及参数由工具推断。
 * 输出仅供阅读。调用参数及条件跳转以同目录的两个 .asm 文件为准。
 */

/* 1. 0x140dc1390　行动调度摘录。lVar2 指向当前单位。
 *    caged 分支也调用 0x141370d90。Ghidra 在 else 内漏示该调用的 RCX 实参，
 *    可查 hunger-and-grazing.asm 中 0x140dc1a7d 的 mov rcx,rbx。
 */
    do {
      lVar2 = _DAT_14240df28[lVar20];
      if (((*(uint *)(lVar2 + 0x110) & 0x10002) == 0) && ((*(uint *)(lVar2 + 0x118) & 0x200) == 0))
      {
        if ((*(uint *)(lVar2 + 0x110) >> 0x19 & 1) == 0) {
          cVar6 = FUN_140dc1b20(lVar2);
          if (((cVar6 == '\0') && (cVar6 = FUN_14136b9f0(lVar2), cVar6 == '\0')) &&
             (cVar6 = FUN_141370d90(lVar2), cVar6 == '\0')) {
            FUN_140de0970(lVar2);
            uStack_6b8 = 0;
            uStack_6ac = 0;
            uStack_6a8 = 0;
            uStack_6a0 = 0;
            uStack_58 = 0;
            uStack_6b0 = 0xffffffff;
            uStack_50 = 0;
            uStack_48 = 0xffffffffffffffff;
            FUN_141502590(lVar2,&uStack_6b8);
            FUN_140dc26b0(lVar2,&uStack_6b8);
          }
        }
        else {
          FUN_141370d90();
        }
      }
      lVar20 = lVar20 + -1;
    } while (-1 < lVar20);

/* 2. 0x1413ab2c0　要塞归属与状态。调用方使用低字节 AL，tame 对应第 26 位。 */
ulonglong FUN_1413ab2c0(longlong param_1)

{
  uint *in_RAX;
  uint uVar1;

  if ((_DAT_1418c4238 != 0) || (*(short *)(param_1 + 0x360) == 7)) goto LAB_1413ab338;
  if ((*(int *)(param_1 + 0x1280) < 0x15) ||
     (in_RAX = *(uint **)(param_1 + 0x1278), (in_RAX[5] & 2) == 0)) {
    uVar1 = *(uint *)(param_1 + 0x82c);
    in_RAX = (uint *)(param_1 + 0x828);
    if (((uVar1 >> 0x1b & 1) == 0) && ((*in_RAX & 0x8000000) != 0)) goto LAB_1413ab338;
    if (1 < *(int *)(param_1 + 0x1280)) goto LAB_1413ab326;
LAB_1413ab33b:
    if (((uVar1 & 2) == 0) && ((*(byte *)(param_1 + 0x828) & 2) != 0)) goto LAB_1413ab338;
  }
  else {
    uVar1 = *(uint *)(param_1 + 0x82c);
    if ((uVar1 >> 0x1b & 1) == 0) goto LAB_1413ab338;
LAB_1413ab326:
    in_RAX = *(uint **)(param_1 + 0x1278);
    if ((*in_RAX & 0x800) == 0) goto LAB_1413ab33b;
    if ((uVar1 & 2) == 0) goto LAB_1413ab338;
  }
  if ((*(longlong *)(param_1 + 0xd80) == 0) && ((*(uint *)(param_1 + 0x118) & 0x1000) == 0)) {
    uVar1 = *(uint *)(param_1 + 0x110);
    in_RAX = (uint *)(ulonglong)uVar1;
    if (((uVar1 & 0xa0010) == 0) &&
       (((-1 < (char)uVar1 && ((uVar1 >> 0xb & 1) == 0)) && ((uVar1 & 0x40) == 0)))) {
      if ((uVar1 >> 0x1a & 1) != 0) {
        return CONCAT71((uint7)(uint3)(uVar1 >> 8),1);
      }
      uVar1 = *(uint *)(param_1 + 0x114);
      in_RAX = (uint *)(ulonglong)uVar1;
      if ((((uVar1 >> 0x12 & 1) == 0) && ((uVar1 >> 0x13 & 1) == 0)) &&
         (((uVar1 >> 0x16 & 1) == 0 &&
          (((*(uint *)(param_1 + 0x11c) & 0x1000) == 0 && ((uVar1 >> 0x17 & 1) == 0)))))) {
        uVar1 = *(uint *)(param_1 + 0x140);
        in_RAX = (uint *)(ulonglong)uVar1;
        if (uVar1 != 0xffffffff) {
          return (ulonglong)CONCAT31((int3)(uVar1 >> 8),uVar1 == _DAT_1423bc4d0);
        }
      }
    }
  }
LAB_1413ab338:
  return (ulonglong)in_RAX & 0xffffffffffffff00;
}

/* 3. 0x140e51380　是否需要进食。包括 NO_EAT 及状态修正。 */
undefined8 FUN_140e51380(longlong param_1)

{
  if ((((*(short *)(param_1 + 0x360) == 8) && ((*(uint *)(param_1 + 0x110) & 0x200) != 0)) &&
      (*(int *)(param_1 + 0x3dc) == *(int *)(param_1 + 0x3c4))) && (*(int *)(param_1 + 0x3dc) != -1)
     ) {
    return 0;
  }
  if ((*(longlong *)(param_1 + 0xd80) == 0) && ((*(uint *)(param_1 + 0x118) & 0x1000) == 0)) {
    if ((*(int *)(param_1 + 0x1280) < 2) ||
       ((*(byte *)(*(longlong *)(param_1 + 0x1278) + 1) & 0x20) == 0)) {
      if ((*(uint *)(param_1 + 0x82c) & 0x10000) != 0) {
        return 1;
      }
      if ((*(uint *)(param_1 + 0x828) & 0x10000) == 0) {
        return 1;
      }
    }
    else if ((*(uint *)(param_1 + 0x82c) & 0x10000) != 0) {
      return 1;
    }
  }
  return 0;
}

/* 4. 0x141370d90　生理更新摘录。param_1 被推断为 longlong *。
 *    下标 0x131 是字节偏移 0x988（hunger_timer），0x134 是 0x9a0（stored_fat）。
 *    bVar49 为真时跳过饥饿累积。0x3a 为 CAN_LEARN，0x6a 为 GRAZER。
 */
  bVar49 = false;
  bVar7 = false;
  cVar8 = (&stack0x00000054)[lVar23];
  if (cVar8 == '\0') {
    *(undefined8 *)((longlong)&uStack_30 + lVar23) = 0x141376561;
    cVar10 = FUN_1413ab2c0(param_1);
    if (cVar10 == '\0') {
      bVar7 = true;
      bVar49 = true;
    }
    else {
      *(undefined8 *)((longlong)&uStack_30 + lVar23) = 0x1413766e4;
      cVar10 = func_0x0001400747f0(param_1,0x3a);
      if (cVar10 == '\0') {
        bVar7 = true;
        uVar14 = *(undefined2 *)((longlong)param_1 + 300);
        uVar1 = *(undefined2 *)((longlong)param_1 + 0xa4);
        *(undefined8 *)((longlong)&uStack_30 + lVar23) = 0x14137670c;
        cVar10 = func_0x000140073e10(0x1425158a8,uVar1,uVar14,0x6a);
        bVar49 = false;
        if (cVar10 == '\0') {
          bVar49 = true;
        }
      }
    }
    sVar13 = (short)param_1[0x6c];
    if ((sVar13 == 6) || (((sVar13 - 5U & 0xfff9) == 0 && (sVar13 != 0xb)))) {
      bVar7 = false;
      bVar49 = false;
    }
  }
  else if (_DAT_14240df70 != param_1) {
    bVar7 = true;
    bVar49 = true;
  }
  sVar13 = (short)param_1[0x6c];
  if ((((sVar13 == 0) || (sVar13 == 1)) || (sVar13 == 2)) || ((sVar13 == 3 || (sVar13 == 4)))) {
    bVar7 = true;
    bVar49 = true;
  }
  if (*(short *)((longlong)param_1 + 0x814) == 0) {
    bVar7 = true;
    bVar49 = true;
  }
  /* ... */
  *(undefined8 *)((longlong)&uStack_30 + lVar23) = 0x14137703a;
  cVar10 = FUN_140e51380(param_1);
  if (cVar10 == '\0') {
    *(undefined4 *)(param_1 + 0x131) = 0;
  }
  /* ... */
  if (!bVar49) {
    /* ... 省略日常脂肪消耗 ... */
LAB_14137716f:
    if (DAT_1418ffd0e == '\0') {
      *(undefined8 *)((longlong)&uStack_30 + lVar23) = 0x141377184;
      cVar10 = FUN_140e51380(param_1);
      if (cVar10 != '\0') {
        iVar19 = (int)param_1[0x131];
        iVar18 = iVar19 + 1;
        *(int *)(param_1 + 0x131) = iVar18;
        if (_DAT_14215a8c0 == (_DAT_14215a8c0 / 0x5a0) * 0x5a0) {
          *(undefined8 *)((longlong)&uStack_30 + lVar23) = 0x1413771c8;
          iVar18 = func_0x000141396e80(param_1);
          iVar18 = (int)param_1[0x131] + iVar18;
          *(int *)(param_1 + 0x131) = iVar18;
        }
        /* ... 省略饥饿状态事件 ... */
      }
    }
  }
  if (bVar7) {
LAB_141377433:
    if (_DAT_1418c4238 != 0) {
      if (_DAT_1418c4238 == 1) goto LAB_141377453;
      goto LAB_141377479;
    }
    if (99999 < (int)param_1[0x131]) goto LAB_141377463;
    /* ... 省略其他生理更新与模式分支 ... */
LAB_141377463:
      if ((int)param_1[0x134] < 1) {
        *(undefined8 *)((longlong)&uStack_30 + lVar23) = 0x1413774a7;
        lVar29 = func_0x000140070410(&DAT_14240df28);
        uVar44 = uVar48;
        if (lVar29 != 0) {
          do {
            *(undefined8 *)((longlong)&uStack_30 + lVar23) = 0x1413774cf;
            plVar26 = (longlong *)func_0x0001400707e0(&DAT_14240df28,uVar48);
            iVar46 = (int)uVar44;
            if ((longlong *)*plVar26 == param_1) {
              if ((*(uint *)(param_1 + 0x22) >> 0x10 & 1) == 0) {
                *(undefined8 *)((longlong)&uStack_30 + lVar23) = 0x14137753b;
                puVar28 = (undefined8 *)func_0x0001400707e0(&DAT_14240df28,(longlong)iVar46);
                uVar32 = *puVar28;
                *(undefined8 *)((longlong)&uStack_30 + lVar23) = 0x14137754e;
                FUN_140aa7fe0(uVar32,0,1,0);
              }
              else if ((*(uint *)(param_1 + 0x22) & 2) == 0) {
                lVar29 = (longlong)iVar46;
                *(undefined8 *)((longlong)&uStack_30 + lVar23) = 0x141377518;
                plVar26 = (longlong *)func_0x0001400707e0(&DAT_14240df28,lVar29);
                *(undefined2 *)(*plVar26 + 0x7f4) = 1;
                goto LAB_141378be2;
              }
              break;
            }
            uVar48 = (ulonglong)(int)(iVar46 + 1U);
            *(undefined8 *)((longlong)&uStack_30 + lVar23) = 0x1413774e6;
            uVar40 = func_0x000140070410(&DAT_14240df28);
            uVar44 = (ulonglong)(iVar46 + 1U);
          } while (uVar48 < uVar40);
        }
        goto LAB_14137a9d7;
      }
      *(undefined8 *)((longlong)&uStack_30 + lVar23) = 0x141377479;
      func_0x0001413d6ce0(param_1,0xfffffff6);
      /* ... */

/* 5. 0x140a27ba0　自行吃草摘录。需要 GRAZER、饥饿值至少 10000 及可食用的植被。 */
  cVar5 = FUN_1413ab2c0(param_1);
  if ((((cVar5 != '\0') &&
       (cVar5 = func_0x000140073e10(0x1425158a8,*(undefined2 *)((longlong)param_1 + 0xa4),
                                    *(undefined2 *)((longlong)param_1 + 300),0x6a), cVar5 != '\0'))
      && ((lVar18 = func_0x000140070930(plVar28), lVar18 == 0 &&
          ((lVar18 = func_0x000140070930(param_1 + 0x5a), lVar18 == 0 &&
           (*(short *)((longlong)param_1 + 0x814) == -1)))))) &&
     (((short)param_1[0x6c] == -1 && (9999 < (int)param_1[0x131])))) {
    lVar18 = func_0x0001400bd050(0x1425158a8,*(undefined2 *)((longlong)param_1 + 0xa4),
                                 *(undefined2 *)((longlong)param_1 + 300));
    uVar21 = (ulonglong)plVar28 >> 8;
    plVar28 = (longlong *)((ulonglong)plVar28 & 0xffffffffffffff00);
    lStack_210 = lVar18;
    uVar7 = func_0x000140069540(0x1423fa350,(short)param_1[0x15],
                                *(undefined2 *)((longlong)param_1 + 0xaa),
                                *(undefined2 *)((longlong)param_1 + 0xac));
    cVar5 = func_0x000140a01950(uVar7);
    if (cVar5 != '\0') {
      lVar20 = FUN_1414eeac0(0x1423fa350,(short)param_1[0x15],
                             *(undefined2 *)((longlong)param_1 + 0xaa),
                             *(undefined2 *)((longlong)param_1 + 0xac));
      /* ... 省略 lVar20 为空时的处理 ... */
      else {
        uVar38 = (int)(short)param_1[0x15] & 0x8000000f;
        if ((int)uVar38 < 0) {
          uVar38 = (uVar38 - 1 | 0xfffffff0) + 1;
        }
        uVar39 = (int)*(short *)((longlong)param_1 + 0xaa) & 0x8000000f;
        if ((int)uVar39 < 0) {
          uVar39 = (uVar39 - 1 | 0xfffffff0) + 1;
        }
        lVar42 = (longlong)(short)uVar39 + (longlong)(short)uVar38 * 0x10 + lVar20;
        if ((*(char *)(lVar42 + 0xc) != '\0') &&
           (((lVar18 == 0 || (lVar26 = func_0x000140070930(lVar18 + 0x41c0), lVar26 == 0)) ||
            (iVar14 = FUN_1400bb530(*(undefined4 *)(lVar20 + 8),lVar18 + 0x41c0), iVar14 != -1)))) {
          *(char *)(lVar42 + 0xc) = *(char *)(lVar42 + 0xc) + -1;
          iVar14 = func_0x000140674480(0x1425158a8,*(undefined2 *)((longlong)param_1 + 0xa4),
                                       *(undefined2 *)((longlong)param_1 + 300),0x16);
          *(int *)(param_1 + 0x131) = (int)param_1[0x131] - iVar14;
          puStack_298 = auStack_240;
          func_0x0001401fd4a0(&DAT_142515758,*(undefined4 *)(lVar20 + 8),0,asStack_278);
          if (asStack_278[0] != -1) {
            FUN_1413facd0(param_1,asStack_278[0],auStack_240[0],100);
          }
          plVar28 = (longlong *)CONCAT71((int7)uVar21,1);
        }
        if ((int)param_1[0x131] < 0) {
          *(undefined4 *)(param_1 + 0x131) = 0;
        }
        if (*(char *)(lVar42 + 0xc) == '\0') goto LAB_140a2840e;
        /* ... */

/* 6. 0x14138b140　关笼或拴系时的处理摘录。普通笼子的 +0x440 虚函数返回假。 */
  puVar7 = *(undefined8 **)(param_1 + 0x1d8);
  puVar1 = *(undefined8 **)(param_1 + 0x1e0);
  asStackX_8[0] = -30000;
  for (; puVar7 < puVar1; puVar7 = puVar7 + 1) {
    iVar3 = (**(code **)(*(longlong *)*puVar7 + 0x10))();
    if (iVar3 == 0xb) {
      plVar5 = (longlong *)(**(code **)(*(longlong *)*puVar7 + 0x18))();
      if ((plVar5 != (longlong *)0x0) && ((*(uint *)(plVar5 + 2) & 0x10) == 0)) {
        if ((*(uint *)(plVar5 + 2) & 8) == 0) {
          asStackX_8[0] = (short)plVar5[1];
          asStackX_10[0] = *(short *)((longlong)plVar5 + 10);
          auStackX_18[0] = *(ushort *)((longlong)plVar5 + 0xc);
          goto LAB_14138b27e;
        }
        puVar7 = (undefined8 *)plVar5[7];
        puVar1 = (undefined8 *)plVar5[8];
        goto LAB_14138b1c0;
      }
      break;
    }
  }
  goto LAB_14138b2c6;
  /* ... 省略沿容器或携带者追踪位置的部分 ... */
LAB_14138b27e:
  if ((asStackX_8[0] != -30000) && (cVar2 = (**(code **)(*plVar5 + 0x440))(plVar5), cVar2 != '\0'))
  {
    FUN_141383070(param_1);
    plVar5 = (longlong *)
             FUN_141395fd0(param_1,(int)asStackX_8[0],(int)asStackX_10[0],(int)(short)auStackX_18[0]
                          );
    return plVar5;
  }
LAB_14138b2c6:
  plVar5 = (longlong *)FUN_14138b880(param_1);
  /* ... */

/* 7. 0x14138b880　请求食物和水。bVar5 对应食物，bVar4 对应水。保留冷却、查重和创建任务的分支。 */
void FUN_14138b880(longlong param_1)

{
  longlong lVar1;
  undefined8 *puVar2;
  longlong *plVar3;
  bool bVar4;
  bool bVar5;
  char cVar6;
  int iVar7;
  longlong lVar8;
  undefined8 *puVar9;
  short *psVar10;
  longlong *plVar12;
  short asStackX_8 [4];
  undefined2 auStackX_10 [4];
  undefined2 auStackX_18 [4];
  undefined2 *puStackX_20;
  int *piVar11;

  asStackX_8[0] = -30000;
  if ((*(uint *)(param_1 + 0x110) & 0x2000000) == 0) {
    asStackX_8[0] = *(short *)(param_1 + 0xa8);
    auStackX_10[0] = *(undefined2 *)(param_1 + 0xaa);
    auStackX_18[0] = *(undefined2 *)(param_1 + 0xac);
  }
  else {
    puVar2 = *(undefined8 **)(param_1 + 0x1e0);
    for (puVar9 = *(undefined8 **)(param_1 + 0x1d8); puVar9 < puVar2; puVar9 = puVar9 + 1) {
      iVar7 = (**(code **)(*(longlong *)*puVar9 + 0x10))();
      if ((iVar7 == 0xb) && (lVar8 = (**(code **)(*(longlong *)*puVar9 + 0x18))(), lVar8 != 0)) {
        FUN_140ca6c40(lVar8,asStackX_8,auStackX_10,auStackX_18);
        break;
      }
    }
  }
  if (asStackX_8[0] == -30000) {
    return;
  }
  bVar4 = false;
  bVar5 = false;
  if (*(int *)(param_1 + 0x98c) < 50000) {
    if (*(int *)(param_1 + 0x988) < 75000) {
      if (24999 < *(int *)(param_1 + 0x98c)) goto LAB_14138b956;
      if (*(int *)(param_1 + 0x988) < 50000) {
        return;
      }
    }
    bVar5 = true;
    for (puVar9 = *(undefined8 **)(param_1 + 0x9a8); puVar9 < *(undefined8 **)(param_1 + 0x9b0);
        puVar9 = puVar9 + 1) {
      psVar10 = (short *)*puVar9;
      if (*psVar10 == 1) goto LAB_14138b984;
    }
  }
  else {
LAB_14138b956:
    bVar4 = true;
    for (puVar9 = *(undefined8 **)(param_1 + 0x9a8); puVar9 < *(undefined8 **)(param_1 + 0x9b0);
        puVar9 = puVar9 + 1) {
      psVar10 = (short *)*puVar9;
      if (*psVar10 == 0) goto LAB_14138b984;
    }
  }
LAB_14138b9d4:
  plVar12 = (longlong *)(param_1 + 0x9b0);
  for (plVar3 = _DAT_14240f028; plVar3 != (longlong *)0x0; plVar3 = (longlong *)plVar3[2]) {
    lVar8 = *plVar3;
    if (((*(short *)(lVar8 + 0x14) == 0xb0) || (*(short *)(lVar8 + 0x14) == 0xb2)) && (bVar4)) {
      puVar2 = *(undefined8 **)(lVar8 + 0xb8);
      for (puVar9 = *(undefined8 **)(lVar8 + 0xb0); puVar9 < puVar2; puVar9 = puVar9 + 1) {
        iVar7 = (**(code **)(*(longlong *)*puVar9 + 0x10))();
        if (iVar7 == 0x16) {
          lVar8 = (**(code **)(*(longlong *)*puVar9 + 0x20))();
          goto LAB_14138ba4d;
        }
      }
      lVar8 = 0;
LAB_14138ba4d:
      if ((lVar8 == param_1) && (bVar4 = false, !bVar5)) {
        return;
      }
    }
    lVar8 = *plVar3;
    if (((*(short *)(lVar8 + 0x14) == 0xb1) || (*(short *)(lVar8 + 0x14) == 0xb3)) && (bVar5)) {
      puVar2 = *(undefined8 **)(lVar8 + 0xb8);
      for (puVar9 = *(undefined8 **)(lVar8 + 0xb0); puVar9 < puVar2; puVar9 = puVar9 + 1) {
        iVar7 = (**(code **)(*(longlong *)*puVar9 + 0x10))();
        if (iVar7 == 0x16) {
          lVar8 = (**(code **)(*(longlong *)*puVar9 + 0x20))();
          goto LAB_14138bab8;
        }
      }
      lVar8 = 0;
LAB_14138bab8:
      if ((lVar8 == param_1) && (bVar5 = false, !bVar4)) {
        return;
      }
    }
  }
  if (bVar4) {
    for (puVar9 = *(undefined8 **)(param_1 + 0x9a8); puVar9 < (undefined8 *)*plVar12;
        puVar9 = puVar9 + 1) {
      psVar10 = (short *)*puVar9;
      if (*psVar10 == 0) {
        psVar10[2] = 200;
        psVar10[3] = 0;
        goto LAB_14138bb75;
      }
    }
    puStackX_20 = (undefined2 *)FUN_141557600(8);
    *puStackX_20 = 0;
    *(undefined4 *)(puStackX_20 + 2) = 200;
    puVar9 = (undefined8 *)*plVar12;
    if (puVar9 == *(undefined8 **)(param_1 + 0x9b8)) {
      FUN_1400bc2f0((undefined8 *)(param_1 + 0x9a8),puVar9,&puStackX_20);
    }
    else {
      *puVar9 = puStackX_20;
      *plVar12 = *plVar12 + 8;
    }
  }
  else {
    if (!bVar5) {
      return;
    }
    FUN_140074da0(param_1,1,200);
  }
LAB_14138bb75:
  iVar7 = (int)((longlong)_DAT_1423bc3a0 - _DAT_1423bc398 >> 2) + -1;
  if (-1 < iVar7) {
    lVar8 = (longlong)iVar7;
    do {
      if (*(int *)(_DAT_1423bc398 + lVar8 * 4) == *(int *)(param_1 + 0x130)) {
        lVar1 = _DAT_1423bc398 + (longlong)iVar7 * 4;
        lVar8 = lVar1 + 4;
        func_0x000141558d8a(lVar1,lVar8,(longlong)_DAT_1423bc3a0 - lVar8);
        _DAT_1423bc3a0 = _DAT_1423bc3a0 + -1;
        break;
      }
      iVar7 = iVar7 + -1;
      lVar8 = lVar8 + -1;
    } while (-1 < lVar8);
  }
  iVar7 = (int)((longlong)_DAT_1423bc3a0 - _DAT_1423bc398 >> 2) + -1;
  piVar11 = (int *)(param_1 + 0x130);
  if (-1 < iVar7) {
    lVar8 = (longlong)iVar7;
    do {
      if (*(int *)(_DAT_1423bc398 + lVar8 * 4) == *piVar11) goto LAB_14138bc36;
      lVar8 = lVar8 + -1;
    } while (-1 < lVar8);
  }
  if (_DAT_1423bc3a0 == _DAT_1423bc3a8) {
    FUN_1400723e0(&DAT_1423bc398,_DAT_1423bc3a0,piVar11);
  }
  else {
    *_DAT_1423bc3a0 = *piVar11;
    _DAT_1423bc3a0 = _DAT_1423bc3a0 + 1;
  }
LAB_14138bc36:
  cVar6 = FUN_1413ce080(param_1,*(undefined2 *)(param_1 + 0xa8),*(undefined2 *)(param_1 + 0xaa),
                        *(undefined2 *)(param_1 + 0xac));
  if (cVar6 == '\0') {
    if (bVar4) {
      puStackX_20 = (undefined2 *)FUN_141557600(0x148);
      lVar8 = FUN_140d1d260(puStackX_20,0);
      *(undefined2 *)(lVar8 + 0x14) = 0xb0;
    }
    else {
      if (!bVar5) {
        return;
      }
      puStackX_20 = (undefined2 *)FUN_141557600(0x148);
      lVar8 = FUN_140d1d260(puStackX_20,0);
      *(undefined2 *)(lVar8 + 0x14) = 0xb1;
    }
    *(undefined4 *)(lVar8 + 0x1c) = 0x8ad08ad0;
    *(undefined2 *)(lVar8 + 0x20) = 0x8ad0;
    FUN_140d248f0(lVar8,0x16,*(undefined4 *)(param_1 + 0x130));
    *(uint *)(lVar8 + 0x2c) = *(uint *)(lVar8 + 0x2c) | 0x10;
    FUN_140d24d10(lVar8);
    FUN_140d285b0(0x14240f010,lVar8);
  }
  return;
LAB_14138b984:
  piVar11 = (int *)(psVar10 + 2);
  if ((piVar11 != (int *)0x0) && (0 < *piVar11)) {
    *piVar11 = *piVar11 + -1;
    return;
  }
  goto LAB_14138b9d4;
}

/* 8. 0x1413839e0　送食任务获取单位位置。关笼时查找 CONTAINED_IN_ITEM。 */
void FUN_1413839e0
               (longlong param_1,undefined2 *param_2,undefined2 *param_3,undefined2 *param_4)

{
  undefined8 *puVar1;
  int iVar2;
  longlong lVar3;
  undefined8 *puVar4;

  *param_2 = 0x8ad0;
  if ((*(uint *)(param_1 + 0x110) & 0x2000000) == 0) {
    *param_2 = *(undefined2 *)(param_1 + 0xa8);
    *param_3 = *(undefined2 *)(param_1 + 0xaa);
    *param_4 = *(undefined2 *)(param_1 + 0xac);
    return;
  }
  puVar4 = *(undefined8 **)(param_1 + 0x1d8);
  puVar1 = *(undefined8 **)(param_1 + 0x1e0);
  while( true ) {
    if (puVar1 <= puVar4) {
      return;
    }
    iVar2 = (**(code **)(*(longlong *)*puVar4 + 0x10))();
    if ((iVar2 == 0xb) && (lVar3 = (**(code **)(*(longlong *)*puVar4 + 0x18))(), lVar3 != 0)) break;
    puVar4 = puVar4 + 1;
  }
  FUN_140ca6c40(lVar3,param_2,param_3,param_4);
  return;
}

/* 9. 0x140ca6c40　从物品或其携带者取得位置。0x8ad0 是无效坐标 -30000。 */
void FUN_140ca6c40
               (longlong param_1,undefined2 *param_2,undefined2 *param_3,undefined2 *param_4)

{
  undefined8 *puVar1;
  undefined2 uVar2;
  int iVar3;
  longlong lVar4;
  undefined8 *puVar5;

  *param_2 = 0x8ad0;
  if ((*(byte *)(param_1 + 0x10) & 0x10) != 0) {
    return;
  }
LAB_140ca6c80:
  if ((*(byte *)(param_1 + 0x10) & 8) == 0) {
    *param_2 = *(undefined2 *)(param_1 + 8);
    *param_3 = *(undefined2 *)(param_1 + 10);
    uVar2 = *(undefined2 *)(param_1 + 0xc);
LAB_140ca6d37:
    *param_4 = uVar2;
    return;
  }
  puVar5 = *(undefined8 **)(param_1 + 0x38);
  puVar1 = *(undefined8 **)(param_1 + 0x40);
  do {
    if (puVar1 <= puVar5) {
      puVar5 = *(undefined8 **)(param_1 + 0x20);
      while( true ) {
        if (*(undefined8 **)(param_1 + 0x28) <= puVar5) {
          return;
        }
        if (*(int *)*puVar5 == 7) break;
        puVar5 = puVar5 + 1;
      }
      lVar4 = *(longlong *)((int *)*puVar5 + 2);
      *param_2 = *(undefined2 *)(lVar4 + 4);
      *param_3 = *(undefined2 *)(lVar4 + 6);
      uVar2 = *(undefined2 *)(lVar4 + 8);
      goto LAB_140ca6d37;
    }
    iVar3 = (**(code **)(*(longlong *)*puVar5 + 0x10))();
    if (iVar3 == 0xb) {
      lVar4 = (**(code **)(*(longlong *)*puVar5 + 0x18))();
      if (lVar4 != 0) break;
    }
    else if ((iVar3 == 0x12) && (lVar4 = (**(code **)(*(longlong *)*puVar5 + 0x20))(), lVar4 != 0))
    {
      FUN_1413839e0(lVar4,param_2,param_3,param_4);
      return;
    }
    puVar5 = puVar5 + 1;
  } while( true );
  *param_2 = 0x8ad0;
  param_1 = lVar4;
  if ((*(byte *)(lVar4 + 0x10) & 0x10) != 0) {
    return;
  }
  goto LAB_140ca6c80;
}

/* 10. 0x1413932f0　宠物主人选择行动的摘录。达到 75000 时可选择 0x27。 */
  plVar6 = _DAT_14240df30;
  plVar9 = _DAT_14240df28;
  if ((int)param_2[1] < 0x4b) {
    for (; plVar5 = _DAT_14240eb10, plVar11 = _DAT_14240eb08, plVar9 < plVar6; plVar9 = plVar9 + 1)
    {
      lVar3 = *plVar9;
      uVar1 = *(uint *)(lVar3 + 0x110);
      if (((uVar1 & 2) == 0) && (*(int *)(lVar3 + 0x3bc) == *(int *)(param_1 + 0x130))) {
        if (49999 < *(int *)(lVar3 + 0x98c)) {
          *param_2 = 0x26;
          param_2[0xe] = *(undefined4 *)(lVar3 + 0x130);
          goto LAB_1413934fb;
        }
        if (74999 < *(int *)(lVar3 + 0x988)) {
          *param_2 = 0x27;
          param_2[0xe] = *(undefined4 *)(lVar3 + 0x130);
          goto LAB_1413934fb;
        }
        /* ... */

/* 11. 0x14135dad0　实际进食摘录。param_1 为接收者，param_2 为食物。 */
  sVar6 = (**(code **)*param_2)(param_2);
  if (((sVar6 == 0) || (sVar6 = (**(code **)*param_2)(param_2), sVar6 == 0x4b)) ||
     (cVar5 = (**(code **)(*param_2 + 0x2a8))(param_2), iVar11 = 50000, cVar5 != '\0')) {
    iVar10 = (**(code **)(*param_2 + 0x70))(param_2);
    iVar11 = 1;
    if ((iVar10 != 1) && (iVar11 = 50000, iVar10 < 0x96)) {
      iVar11 = (iVar10 * 50000) / 0x96;
    }
  }
  *(int *)(param_1 + 0x988) = *(int *)(param_1 + 0x988) - iVar11;
  iVar10 = *(int *)(param_1 + 0x994) + iVar11;
  *(int *)(param_1 + 0x994) = iVar10;
  if (300000 < iVar10) {
    *(undefined4 *)(param_1 + 0x994) = 300000;
  }
  sVar6 = (**(code **)(*param_2 + 0x38))(param_2);
  if (sVar6 != 6) {
    *(int *)(param_1 + 0x998) = *(int *)(param_1 + 0x998) + iVar11;
  }
  if (*(int *)(param_1 + 0x988) < 0) {
    *(undefined4 *)(param_1 + 0x988) = 0;
  }
  FUN_1413fac20(param_1,param_2,100);
  lVar13 = 0;
  if ((*(uint *)(param_1 + 0x110) & 0x2000000) != 0) {
    puVar1 = *(undefined8 **)(param_1 + 0x1e0);
    for (puVar15 = *(undefined8 **)(param_1 + 0x1d8); puVar15 < puVar1; puVar15 = puVar15 + 1) {
      iVar11 = (**(code **)(*(longlong *)*puVar15 + 0x10))();
      if (iVar11 == 0xb) {
        lVar13 = (**(code **)(*(longlong *)*puVar15 + 0x18))();
        break;
      }
    }
  }
  /* ... */
