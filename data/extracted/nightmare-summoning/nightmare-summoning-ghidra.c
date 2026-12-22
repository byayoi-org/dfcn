/*
 * 《矮人要塞》生死秘密与召唤梦魇
 * Steam Windows x64　映像基址 0x140000000　Ghidra 静态反编译摘录
 * 说明见 ../../../docs/nightmare-summoning.zh-CN.md
 *
 * 中文注释为分析者所加。将提取工具添加的函数前缀统一为 FUN_ 加静态虚拟地址。
 * 各节只保留相关分支，节内不连续的片段以省略号分隔。输出仅供阅读。
 * 类型、变量名和实参均由工具推断。寄存器传参及栈上的坐标见同目录的汇编摘录。
 */

/* 1. 0x140ee7690　向 Lua 提供夜魔、梦魇和秘密的种类数量，以及死灵法师召唤开关。 */
  plVar9 = *(longlong **)(param_2 + 0x10);
  *plVar9 = (longlong)*(int *)((longlong)param_1 + 0xac);
  *(undefined1 *)(plVar9 + 1) = 3;
  lVar20 = *(longlong *)(param_2 + 0x10);
  *(longlong *)(param_2 + 0x10) = lVar20 + 0x10;
  FUN_140b23ee0(param_2,lVar20 + -0x10,"night_creature_def_number_bogeyman");
  plVar9 = *(longlong **)(param_2 + 0x10);
  *plVar9 = (longlong)*(int *)(param_1 + 0x16);
  *(undefined1 *)(plVar9 + 1) = 3;
  lVar20 = *(longlong *)(param_2 + 0x10);
  *(longlong *)(param_2 + 0x10) = lVar20 + 0x10;
  FUN_140b23ee0(param_2,lVar20 + -0x10,"night_creature_def_number_nightmare");
    /* …… 中间略 …… */
  plVar9 = *(longlong **)(param_2 + 0x10);
  *plVar9 = (longlong)*(int *)(param_1 + 0x19);
  *(undefined1 *)(plVar9 + 1) = 3;
  lVar20 = *(longlong *)(param_2 + 0x10);
  *(longlong *)(param_2 + 0x10) = lVar20 + 0x10;
  FUN_140b23ee0(param_2,lVar20 + -0x10,"interaction_def_number_secret");
    /* …… 中间略 …… */
  uVar10 = 0x11;
  if (*(char *)(param_1 + 0x1f) == '\0') {
    uVar10 = 1;
  }
  *(undefined1 *)(*(longlong *)(param_2 + 0x10) + 8) = uVar10;
  lVar20 = *(longlong *)(param_2 + 0x10);
  *(longlong *)(param_2 + 0x10) = lVar20 + 0x10;
  FUN_140b23ee0(param_2,lVar20 + -0x10,"allow_necromancer_summons");

/* 2. 0x140c27d00　对来源为 SECRET 的交互调用虚表 +0x38。通过后登记秘密，再收集 CE_CAN_DO_INTERACTION（0x16）授予的能力。 */
    for (; plVar11 < plVar6; plVar11 = plVar11 + 1) {
      lVar1 = *plVar11;
      puVar2 = *(undefined8 **)(lVar1 + 0x58);
      for (puVar15 = *(undefined8 **)(lVar1 + 0x50); puVar15 < puVar2; puVar15 = puVar15 + 1) {
        plVar9 = (longlong *)*puVar15;
        sVar8 = (**(code **)*plVar9)(plVar9);
        if ((sVar8 == 1) &&
           (cVar7 = (**(code **)(*plVar9 + 0x38))(plVar9,**(undefined8 **)(param_1 + 0x130)),
           cVar7 != '\0')) {
          FUN_1400bbc90(lVar1,*(undefined8 *)(*(longlong *)(param_1 + 0x130) + 0x40));
          plVar3 = *(longlong **)(lVar1 + 0x88);
          for (plVar9 = *(longlong **)(lVar1 + 0x80); plVar9 < plVar3; plVar9 = plVar9 + 1) {
            sVar8 = (*(code *)**(undefined8 **)*plVar9)();
            if (sVar8 == 1) {
              plVar4 = *(longlong **)(*plVar9 + 0x98);
              for (plVar14 = *(longlong **)(*plVar9 + 0x90); plVar14 < plVar4; plVar14 = plVar14 + 1
                  ) {
                plVar5 = *(longlong **)(*plVar14 + 0x28);
                for (plVar13 = *(longlong **)(*plVar14 + 0x20); plVar13 < plVar5;
                    plVar13 = plVar13 + 1) {
                  sVar8 = (*(code *)**(undefined8 **)*plVar13)();
                  if ((sVar8 == 0x16) &&
                     (lVar12 = FUN_1406d4c40(&DAT_142520328,*plVar13 + 0x270), lVar12 != 0)) {
                    FUN_140bdb470(param_1);
                    FUN_1400bbc90(lVar12,*(longlong *)(*(longlong *)(param_1 + 0x130) + 0x48) + 0x60
                                 );
                  }
                }
              }
            }
          }
        }
      }
    }

/* 3. 0x140c777e0　sphere_match_all。逐一在第二个参数的列表里寻找本来源要求的领域，漏掉任一项即返回 0。 */
undefined8 FUN_140c777e0(longlong param_1,undefined8 *param_2)

{
  short *psVar1;
  short *psVar2;

  psVar2 = *(short **)(param_1 + 0xd8);
  while( true ) {
    if (*(short **)(param_1 + 0xe0) <= psVar2) {
      return 1;
    }
    psVar1 = (short *)*param_2;
    while( true ) {
      if ((short *)param_2[1] <= psVar1) {
        return 0;
      }
      if (*psVar1 == *psVar2) break;
      psVar1 = psVar1 + 1;
    }
    if ((int)((longlong)psVar1 - (longlong)*param_2 >> 1) == -1) break;
    psVar2 = psVar2 + 1;
  }
  return 0;
}

/* 4. 0x1400b53b0　学习时查询已知秘密，再登记新秘密、记录历史事件并处理立即效果。查找调用的第二个参数见 secrets.asm 中 0x1400b6f70 一段。 */
LAB_1400b6f70:
  for (; piVar36 < piVar35; piVar36 = piVar36 + 1) {
    uVar34 = *(ulonglong *)(_DAT_142520328 + (longlong)*piVar36 * 8);
    uStack_220 = uVar34;
    piVar24 = (int *)FUN_140b6de00(0x142522b18,*(undefined4 *)(lVar31 + 0xc30),lVar31 + 0x1274);
    piStack_1b0 = piVar24;
    if (piVar24 == (int *)0x0) break;
    puVar28 = *(uint **)(piVar24 + 0x4c);
    if (puVar28 != (uint *)0x0) {
      if ((*(longlong *)(puVar28 + 0x10) == 0) ||
         (iVar18 = FUN_1400bbbf0(*(undefined4 *)(uVar34 + 0x20)), iVar18 == -1)) goto LAB_1400b702c;
      goto LAB_1400b7426;
    }
    /* …… 中间略 …… */
    FUN_1400bbc90(uVar34,*(undefined8 *)(*(longlong *)(piVar24 + 0x4c) + 0x40));
    /* …… 中间略 …… */
    plVar26 = (longlong *)FUN_14007ec90();
    *(int *)(plVar26 + 5) = piVar24[0x38];
    *(undefined4 *)(plVar26 + 6) = uVar19;
    *(undefined4 *)((longlong)plVar26 + 0x34) = *(undefined4 *)(uVar34 + 0x20);
    *(undefined4 *)(plVar26 + 1) = _DAT_14216e154;
    *(undefined4 *)((longlong)plVar26 + 0xc) = _DAT_1423b0d58;
    (**(code **)(*plVar26 + 0x128))(plVar26);
    puVar29 = *(undefined8 **)(uVar34 + 0x80);
    puVar8 = *(undefined8 **)(uVar34 + 0x88);
LAB_1400b71d0:
    if (puVar29 < puVar8) {
      puStack_158 = (uint *)*puVar29;
      if ((puStack_158[0x18] & 1) != 0) {
        piVar11 = *(int **)(puStack_158 + 0xc);
        for (piVar24 = *(int **)(puStack_158 + 10); lVar31 = lStack_1b8, piVar24 < piVar11;
            piVar24 = piVar24 + 1) {
          plVar26 = *(longlong **)(*(longlong *)(uVar34 + 0x68) + (longlong)*piVar24 * 8);
          sVar17 = (**(code **)*plVar26)(plVar26);
          if (((sVar17 == 1) && ((int)plVar26[10] == 1)) &&
             (cVar16 = (**(code **)(*plVar26 + 0x40))(plVar26,piStack_1b0,uStack_220),
             uVar20 = uStack_134, lVar31 = lStack_1b8, cVar16 != '\0')) {
            piStack_130._0_5_ = (uint5)(uint)piStack_130;
            uStack_134 = uStack_134 & 0xffffff00;
            piStack_260 = piStack_130;
            uStack_268 = CONCAT44(uVar20,uStack_138) & 0xffffff00ffffffff;
            (**(code **)(*(longlong *)puStack_158 + 0x20))(puStack_158,lStack_1b8,0,0);
            puVar29 = puVar29 + 1;
            uVar34 = uStack_220;
            goto LAB_1400b71d0;
          }

/* 5. 0x1400bbbf0　按交互 ID（+0x20）查找。命中返回索引，未命中返回 -1。 */
int FUN_1400bbbf0(int param_1,longlong *param_2)

{
  longlong lVar1;
  longlong lVar2;
  int iVar3;
  longlong *plVar4;
  int iVar5;
  uint uVar6;
  ulonglong uVar7;

  lVar1 = *param_2;
  uVar7 = param_2[1] - lVar1 >> 3;
  uVar6 = (uint)uVar7;
  if (uVar6 != 0) {
    iVar5 = 0;
    while (0x40 < (int)uVar6) {
      uVar6 = (uint)(uVar7 >> 1) & 0x7fffffff;
      iVar3 = uVar6 + iVar5;
      if (param_1 < *(int *)(*(longlong *)(lVar1 + (longlong)iVar3 * 8) + 0x20)) {
        iVar3 = iVar5;
      }
      uVar6 = (int)uVar7 - uVar6;
      uVar7 = (ulonglong)uVar6;
      iVar5 = iVar3;
    }
    iVar3 = iVar5 + uVar6;
    if ((iVar3 != -1) && (iVar5 < iVar3)) {
      lVar2 = (longlong)iVar5;
      plVar4 = (longlong *)(lVar1 + lVar2 * 8);
      do {
        if (param_1 == *(int *)(*plVar4 + 0x20)) {
          return iVar5;
        }
        iVar5 = iVar5 + 1;
        lVar2 = lVar2 + 1;
        plVar4 = plVar4 + 1;
      } while (lVar2 < iVar3);
    }
  }
  return -1;
}

/* 6. 0x140865350　冒险者执行 SUMMON_UNIT（8）。位置目标（3）采用附近随机位置（6）时读取距离，再跳到 LAB_140867e99 共用召唤分支。 */
LAB_140867d89:
        sVar15 = (**(code **)*plVar24)(plVar24);
        if ((sVar15 == 8) && (plVar24[6] - plVar24[5] >> 2 != 0)) {
          uVar32 = 0;
          puVar29 = *(undefined8 **)
                     (*(longlong *)(lVar21 + 0x68) + (longlong)*(int *)plVar24[5] * 8);
          sVar15 = (**(code **)*puVar29)(puVar29);
          if (sVar15 == 1) {
            plVar19 = plStack_1b8;
            plVar39 = plStack_2e0;
            if (*(int *)(puVar29 + 10) == 1) {
              FUN_1413839e0(_DAT_14240df70,auStack_1e0,auStack_1e4,auStack_1e8);
LAB_140867e99:
    /* …… 中间略 …… */
                FUN_141402300(_DAT_14240df70,plVar19[0x1165],0);
                cStack_2e8 = '\x01';
                plVar38 = plStack_2e0;
              }
              puStack_48 = (undefined8 *)0x0;
              puStack_40 = (undefined8 *)CONCAT44(puStack_40._4_4_,0xffffffff);
              puStack_50 = (undefined8 *)CONCAT44(puStack_50._4_4_,2);
              pppppuStack_328 = (undefined8 *****)CONCAT62(pppppuStack_328._2_6_,auStack_1e8[0]);
              puStack_330 = (undefined2 *)CONCAT62(puStack_330._2_6_,auStack_1e4[0]);
              uStack_338 = CONCAT62(uStack_338._2_6_,auStack_1e0[0]);
              FUN_140633090(0x1423fa350,_DAT_14240df70,plVar24,&puStack_50);
              cStack_2e7 = '\x01';
              goto LAB_140868001;
            }
          }
          else {
            sVar15 = (**(code **)*puVar29)(puVar29);
            plVar19 = plStack_1b8;
            plVar39 = plStack_2e0;
            if (sVar15 == 3) {
              if (*(int *)(puVar29 + 10) == 6) {
                uVar32 = *(uint *)(puVar29 + 0xf);
              }
              else if (1 < *(int *)(puVar29 + 10) - 4U) goto LAB_140866c70;
              FUN_1413839e0(_DAT_14240df70,auStack_1e0,auStack_1e4,auStack_1e8);
              if ((0 < (int)uVar32) &&
                 (FUN_140a51720(_DAT_14240df70,uVar32 & 0xffff), 0 < _DAT_14215a880)) {
                iVar17 = FUN_1400734f0();
                lVar28 = (longlong)iVar17 * 0xc;
                auStack_1e0[0] = *(undefined2 *)(&DAT_141bdc480 + lVar28);
                auStack_1e4[0] = *(undefined2 *)(&DAT_141bdc482 + lVar28);
                auStack_1e8[0] = *(undefined2 *)(&DAT_141bdc484 + lVar28);
              }
              goto LAB_140867e99;
            }
          }
        }

/* 7. 0x1413839e0　普通未关笼单位从 +0xa8、+0xaa、+0xac 读取坐标。 */
  *param_2 = 0x8ad0;
  if ((*(uint *)(param_1 + 0x110) & 0x2000000) == 0) {
    *param_2 = *(undefined2 *)(param_1 + 0xa8);
    *param_3 = *(undefined2 *)(param_1 + 0xaa);
    *param_4 = *(undefined2 *)(param_1 + 0xac);
    return;
  }

/* 8. 0x140a51720　从单位位置开始逐层搜索。没有下一层或达到距离参数时停止，返回候选数和坐标表。 */
LAB_140a51808:
  iVar9 = _DAT_14266779c;
  sVar22 = 1;
  sVar24 = 0;
  uVar10 = FUN_141364610(param_1,1,0);
  iVar35 = iVar9;
  FUN_14025ac50(0x1423fa350,*(undefined2 *)(param_1 + 0xa8),*(undefined2 *)(param_1 + 0xaa),
                     *(undefined2 *)(param_1 + 0xac),iVar9);
  _DAT_141bdc480 = *(undefined2 *)(param_1 + 0xa8);
  uVar17 = 1;
  _DAT_141bdc482 = *(undefined2 *)(param_1 + 0xaa);
  _DAT_141bdc484 = *(undefined2 *)(param_1 + 0xac);
  uVar5 = *(undefined4 *)(param_1 + 0x110);
  uStack_bc = 1;
  sStack0000000000000030 = 0;
  do {
    iVar9 = iVar9 + 1;
    psVar16 = (short *)(&DAT_141bdc480 + (longlong)sVar24 * 0x15f900);
    /* …… 中间略 …… */
      uStack_98 = uStack_98 - 1;
      uVar32 = uVar17;
    } while (uStack_98 != 0);
    sStack0000000000000030 = sStack0000000000000030 + 1;
    uVar33 = (uint)uVar17;
    if ((uVar33 == 0) || (param_2 <= sStack0000000000000030)) {
      if ((sVar24 == 1) && (uVar17 = (ulonglong)uStack_bc, uStack_bc != 0)) {
        puVar20 = (undefined2 *)&DAT_141bdc480;
        do {
          *puVar20 = puVar20[720000];
          puVar20[1] = puVar20[0xafc81];
          puVar20[2] = puVar20[0xafc82];
          puVar20 = puVar20 + 6;
          uVar17 = uVar17 - 1;
        } while (uVar17 != 0);
      }
      _DAT_14215a880 = uStack_bc;
      return;
    }
    sVar24 = 1 - sVar24;
    sVar22 = 1 - sVar22;
    uStack_bc = uVar33;
    if ((int)uVar33 < 1) {
      return;
    }
  } while( true );
}

/* 9. 0x1413fb8a0　未指定 USAGE_HINT 时的场景筛选。通过本段仍须满足后续施法条件。 */
  puVar20 = *(uint **)(param_2 + 0x200);
  iVar13 = *param_3;
  if (*(longlong *)(param_2 + 0x208) - (longlong)puVar20 >> 2 == 0) {
    if ((((iVar13 != 0) && (iVar13 != 2)) && (iVar13 != 3)) && (iVar13 != 5)) {
      return 4;
    }
  }

/* 10. 0x141405480　自动施法分支要求当前等待值为零。执行成功后，写回该能力的等待值。 */
    iVar16 = (int)uVar27;
    do {
      lVar19 = (longlong)(int)uVar27 * 4;
      if ((*(int *)(lVar19 + *(longlong *)(param_1 + 0x910)) == *(int *)(param_1 + 0x940)) &&
         (*(int *)(lVar19 + *(longlong *)(param_1 + 0x928)) == 0)) {
        puVar22 = *(undefined8 **)
                   (_DAT_1425224c8 + (longlong)*(int *)(lVar19 + *(longlong *)(param_1 + 0x8f8)) * 8
                   );
        sVar15 = (**(code **)*puVar22)(puVar22);
        if ((sVar15 == 0x16) && (*(int *)(puVar22 + 0x52) != -1)) {
          uStack_1c8 = uStack_148;
          cVar14 = FUN_1413fda20(param_1,puVar22 + 0x13,uStack_1a4,param_2);
          if (cVar14 != '\0') {
            *(undefined4 *)(lVar19 + *(longlong *)(param_1 + 0x928)) =
                 *(undefined4 *)(puVar22 + 0x73);
            goto LAB_1414061c1;
          }
        }
      }
      uVar9 = (longlong)((int)uVar27 + 1) % (longlong)(int)uVar17;
      uVar27 = uVar9 & 0xffffffff;

/* 11. 0x1413fda20　单位自动施法时同样处理效果 8、位置目标 3 和位置模式 6。栈上三个坐标传给共用的召唤函数。 */
LAB_141400227:
            pcVar5 = *(code **)*plVar35;
            *(undefined8 *)((longlong)&uStack_48 + lVar18) = 0x141400230;
            sVar14 = (*pcVar5)(plVar35);
            lVar20 = lStack_1b18;
            if ((sVar14 == 8) && (plVar35[6] - plVar35[5] >> 2 != 0)) {
              uVar36 = 0;
              puVar26 = *(undefined8 **)
                         (*(longlong *)(lStack_1b18 + 0x68) + (longlong)*(int *)plVar35[5] * 8);
              pcVar5 = *(code **)*puVar26;
              *(undefined8 *)((longlong)&uStack_48 + lVar18) = 0x14140026c;
              sVar14 = (*pcVar5)(puVar26);
              if (sVar14 == 1) {
                if (*(int *)(puVar26 + 10) == 1) goto LAB_1414002a9;
              }
              else {
                pcVar5 = *(code **)*puVar26;
                *(undefined8 *)((longlong)&uStack_48 + lVar18) = 0x141400286;
                sVar14 = (*pcVar5)(puVar26);
                if (sVar14 == 3) {
                  if (*(int *)(puVar26 + 10) == 6) {
                    uVar36 = *(uint *)(puVar26 + 0xf);
                  }
                  else {
                    uVar36 = 0;
                    if (1 < *(int *)(puVar26 + 10) - 4U) goto LAB_141401e8e;
                  }
LAB_1414002a9:
                  auStack_1b04[0] = 0x8ad0;
                  if ((*(uint *)(plStack_1b88 + 0x22) & 0x2000000) == 0) {
                    auStack_1b04[0] = (undefined2)plStack_1b88[0x15];
                    auStack_1af0[0] = *(undefined2 *)((longlong)plStack_1b88 + 0xaa);
    /* …… 中间略 …… */
                  plVar34 = plStack_1b88;
                  if (0 < (int)uVar36) {
                    *(undefined8 *)((longlong)&uStack_48 + lVar18) = 0x141400341;
                    FUN_140a51720(plStack_1b88,uVar36 & 0xffff);
                    if (0 < _DAT_14215a880) {
                      *(undefined8 *)((longlong)&uStack_48 + lVar18) = 0x141400350;
                      iVar16 = FUN_1400734f0();
                      lVar20 = (longlong)iVar16 * 0xc;
                      auStack_1b04[0] = *(undefined2 *)(&DAT_141bdc480 + lVar20);
                      auStack_1af0[0] = *(undefined2 *)(&DAT_141bdc482 + lVar20);
                      auStack_1aec[0] = *(undefined2 *)(&DAT_141bdc484 + lVar20);
                    }
                  }
                  lVar20 = lStack_1b98;
    /* …… 中间略 …… */
                  *(undefined2 *)(&stack0xfffffffffffffff0 + lVar18) = auStack_1aec[0];
                  *(undefined2 *)(&stack0xffffffffffffffe8 + lVar18) = auStack_1af0[0];
                  *(undefined2 *)(&stack0xffffffffffffffe0 + lVar18) = auStack_1b04[0];
                  *(undefined8 *)((longlong)&uStack_48 + lVar18) = 0x1414003f6;
                  FUN_140633090(0x1423fa350,plVar34,plVar35,piStack_1a50);
                  (&stack0x00000031)[lVar18] = 1;
                  goto LAB_1414003fb;

/* 12. 0x140633090　按效果的标志列表筛选 caste，从候选中选一个，创建单位，写入坐标和持续计时。上下限之差加一，故包含上限。 */
      iStack_b8 = 0;
      plVar22 = *(longlong **)(lVar28 + 0x178);
      plVar8 = *(longlong **)(lVar28 + 0x180);
      puVar30 = puStack_88;
LAB_140633233:
      do {
        plVar14 = plStack_70;
        if (plVar8 <= plVar22) goto LAB_140633558;
        bVar9 = true;
        for (piVar12 = *(int **)(param_3 + 0x130); piVar12 < *(int **)(param_3 + 0x138);
            piVar12 = piVar12 + 1) {
          iVar6 = *piVar12;
          if (((iVar6 < 0) || (iVar25 = iVar6 >> 3, iVar25 < 0)) ||
             ((*(int *)(*plVar22 + 0x6b0) <= iVar25 ||
              ((*(byte *)((longlong)iVar25 + *(longlong *)(*plVar22 + 0x6a8)) &
               (byte)(1 << ((byte)iVar6 & 7))) == 0)))) goto LAB_14063351c;
        }
    /* …… 中间略 …… */
LAB_14063356c:
  lVar28 = lStack_b0;
  uVar29 = (longlong)piVar17 - lStack_b0 >> 2;
  if (uVar29 != 0) {
    if ((uint)uVar29 < 2) {
      uVar26 = 0;
    }
    else {
      uVar26 = FUN_140ed1c30();
      uVar26 = (uVar26 + (int)((longlong)((ulonglong)uVar26 * 0x100000003) >> 0x3f) * 0x7fffffff) /
               ((int)(0x7fffffff / (uVar29 & 0xffffffff)) + 1U);
    }
    uVar29 = 0;
    lVar20 = (longlong)(int)uVar26;
    psVar2 = (short *)(lVar28 + lVar20 * 4);
    sVar4 = *psVar2;
    /* …… 中间略 …… */
    plVar14 = (longlong *)FUN_1407a5480();
    *(int *)(plVar14 + 0x26) = _DAT_142395fe8;
    _DAT_142395fe8 = _DAT_142395fe8 + 1;
    FUN_1400bba20(plVar14,0x14240df10);
    FUN_14139ebd0(plVar14,*psVar2,*(undefined2 *)(lStack_90 + lVar20 * 2),0);
    FUN_14139ea40(plVar14);
    *(short *)(plVar14 + 0x15) = param_5;
    *(short *)((longlong)plVar14 + 0xaa) = param_6;
    *(short *)((longlong)plVar14 + 0xac) = param_7;
    uStack_d0 = 0xffffffff;
    uStack_d8 = 3;
    FUN_141394e10(plVar14);
    /* …… 中间略 …… */
    if (*(int *)(param_3 + 0x168) != -1) {
      uVar26 = (*(int *)(param_3 + 0x16c) - *(int *)(param_3 + 0x168)) + 1;
      if (1 < uVar26) {
        uVar24 = FUN_140ed1c30();
        uVar29 = (ulonglong)
                 (uVar24 + (int)((longlong)((ulonglong)uVar24 * 0x100000003) >> 0x3f) * 0x7fffffff)
                 / (ulonglong)((int)(0x7fffffff / (ulonglong)uVar26) + 1);
      }
      uVar29 = (ulonglong)(uint)((int)uVar29 + *(int *)(param_3 + 0x168));
    }
    *(int *)((longlong)plVar14 + 0x34c) = (int)uVar29;

/* 13. 0x140c61e30　RANDOM_NEARBY_LOCATION 解析为位置模式 6。距离存于 +0x78，限于 1 至 20。 */
  if ((uVar13 == 0x16) &&
     (iVar5 = FUN_141558d84(ppppuVar8,"RANDOM_NEARBY_LOCATION",0x16),
     puVar7 = puStack_f0, iVar5 == 0)) {
    uStack_c0 = 0;
    uStack_b8 = 0;
    uStack_b0 = 0xf;
    pppuStack_c8 = (undefined8 ****)0x0;
    cVar4 = FUN_140548ac0(&pppuStack_c8,puStack_f0,param_3,0x3a);
    if (cVar4 != '\0') {
      uStack_80 = 0;
      uStack_78 = _DAT_1417b0e20;
      uStack_70 = _UNK_1417b0e28;
      pppuStack_88 = (undefined8 ****)0x0;
      cVar4 = FUN_140548ac0(&pppuStack_88,puVar7,param_3,0x3a);
      lVar3 = lStack_118;
      if (cVar4 != '\0') {
        *(undefined4 *)(lStack_118 + 0x50) = 6;
        if ((undefined8 ****)(lStack_118 + 0x58) != &pppuStack_c8) {
          ppppuVar8 = &pppuStack_c8;
          if (0xf < uStack_b0) {
            ppppuVar8 = (undefined8 ****)pppuStack_c8;
          }
          FUN_140070e90((undefined8 ****)(lStack_118 + 0x58),ppppuVar8,uStack_b8
                       );
        }
        ppppuVar8 = &pppuStack_88;
        if (0xf < uStack_70) {
          ppppuVar8 = (undefined8 ****)pppuStack_88;
        }
        iVar5 = atoi(ppppuVar8);
        *(int *)(lVar3 + 0x78) = iVar5;
        if (iVar5 < 1) {
          *(undefined4 *)(lVar3 + 0x78) = 1;
        }
        else if (0x14 < iVar5) {
          *(undefined4 *)(lVar3 + 0x78) = 0x14;
        }
      }
