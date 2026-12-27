/* Actual Ghidra decompilation; Steam	title-expand	0x140efb4d0	0x140efc6dc	0x140efc74c */

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140efb4d0(undefined8 *param_1,undefined8 *param_2,undefined8 *param_3)

{
  ulonglong uVar1;
  undefined2 *puVar2;
  longlong lVar3;
  code *pcVar4;
  bool bVar5;
  undefined8 ***pppuVar6;
  undefined6 uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  longlong lVar11;
  undefined8 ****ppppuVar12;
  longlong lVar13;
  undefined8 ****ppppuVar14;
  undefined8 *puVar15;
  ulonglong uVar16;
  char *pcVar17;
  int iVar18;
  ulonglong uVar19;
  ulonglong uVar20;
  ulonglong uVar21;
  undefined8 uVar22;
  undefined4 extraout_XMM0_Da;
  undefined4 uVar23;
  undefined1 auStack_f8 [32];
  ulonglong uStack_d8;
  ulonglong uStack_c8;
  undefined8 ***pppuStack_c0;
  undefined8 uStack_b8;
  ulonglong uStack_b0;
  ulonglong uStack_a8;
  undefined8 ***pppuStack_a0;
  undefined8 uStack_98;
  ulonglong uStack_90;
  ulonglong uStack_88;
  undefined8 ***pppuStack_80;
  undefined8 uStack_78;
  ulonglong uStack_70;
  ulonglong uStack_68;
  undefined8 ***pppuStack_60;
  undefined8 uStack_58;
  undefined8 uStack_50;
  ulonglong uStack_48;
  ulonglong uStack_40;
  
  uStack_40 = _DAT_1418be040 ^ (ulonglong)auStack_f8;
  uStack_98 = 0;
  uStack_90 = 6;
  uStack_88 = 0xf;
  pppuStack_a0 = (undefined8 ****)0x5d454d414e5b;
  while( true ) {
    uVar20 = uStack_88;
    uVar16 = uStack_90;
    pppuVar6 = pppuStack_a0;
    ppppuVar12 = &pppuStack_a0;
    if (0xf < uStack_88) {
      ppppuVar12 = (undefined8 ****)pppuStack_a0;
    }
    puVar15 = param_1;
    if (0xf < (ulonglong)param_1[3]) {
      puVar15 = (undefined8 *)*param_1;
    }
    uStack_d8 = uStack_90;
    lVar11 = FUN_1400e2fc0(puVar15,param_1[2],0,ppppuVar12);
    if (lVar11 == -1) break;
    uStack_d8 = param_2[2];
    puVar15 = param_2;
    if (0xf < (ulonglong)param_2[3]) {
      puVar15 = (undefined8 *)*param_2;
    }
    FUN_1405485e0(param_1,lVar11,uVar16,puVar15);
  }
  if (uVar20 < 0xd) {
    if (0x7fffffffffffffff - (uVar20 >> 1) < uVar20) {
      uVar19 = 0x7fffffffffffffff;
    }
    else {
      uVar16 = uVar20 + (uVar20 >> 1);
      uVar19 = 0xf;
      if (0xf < uVar16) {
        uVar19 = uVar16;
      }
    }
    ppppuVar12 = (undefined8 ****)FUN_140071e00(uVar19 + 1);
    uStack_90 = 0xd;
    *ppppuVar12 = (undefined8 ***)0x5f5452415f4f4e5b;
    *(undefined4 *)(ppppuVar12 + 1) = 0x454d414e;
    *(undefined1 *)((longlong)ppppuVar12 + 0xc) = 0x5d;
    *(undefined1 *)((longlong)ppppuVar12 + 0xd) = 0;
    uStack_88 = uVar19;
    if (0xf < uVar20) {
      uVar16 = uVar20 + 1;
      if (0xfff < uVar16) {
        uVar16 = uVar20 + 0x28;
        ppppuVar14 = (undefined8 ****)pppuStack_a0[-1];
        if (0x1f < (ulonglong)((longlong)pppuStack_a0 + (-8 - (longlong)ppppuVar14)))
        goto LAB_140efbfae;
      }
      supplier_0x1415530d0(0x5f4f4e5b,uVar16);
    }
  }
  else {
    ppppuVar12 = &pppuStack_a0;
    if (0xf < uVar20) {
      ppppuVar12 = (undefined8 ****)pppuVar6;
    }
    uStack_90 = 0xd;
    supplier_0x14155486a(ppppuVar12,"[NO_ART_NAME]",0xd);
    *(undefined1 *)((longlong)ppppuVar12 + 0xd) = 0;
    ppppuVar12 = (undefined8 ****)pppuStack_a0;
  }
  while( true ) {
    pppuStack_a0 = ppppuVar12;
    uVar20 = uStack_88;
    uVar16 = uStack_90;
    pppuVar6 = pppuStack_a0;
    ppppuVar12 = &pppuStack_a0;
    if (0xf < uStack_88) {
      ppppuVar12 = (undefined8 ****)pppuStack_a0;
    }
    puVar15 = param_1;
    if (0xf < (ulonglong)param_1[3]) {
      puVar15 = (undefined8 *)*param_1;
    }
    uStack_d8 = uStack_90;
    lVar11 = FUN_1400e2fc0(puVar15,param_1[2],0,ppppuVar12);
    if (lVar11 == -1) break;
    uStack_d8 = param_3[2];
    puVar15 = param_3;
    if (0xf < (ulonglong)param_3[3]) {
      puVar15 = (undefined8 *)*param_3;
    }
    FUN_1405485e0(param_1,lVar11,uVar16,puVar15);
    ppppuVar12 = (undefined8 ****)pppuStack_a0;
  }
  if (uVar20 < 0xd) {
    if (0x7fffffffffffffff - (uVar20 >> 1) < uVar20) {
      uVar19 = 0x7fffffffffffffff;
    }
    else {
      uVar16 = uVar20 + (uVar20 >> 1);
      uVar19 = 0xf;
      if (0xf < uVar16) {
        uVar19 = uVar16;
      }
    }
    ppppuVar12 = (undefined8 ****)FUN_140071e00(uVar19 + 1);
    uStack_90 = 0xd;
    *ppppuVar12 = (undefined8 ***)0x4f52505f594e415b;
    *(undefined4 *)(ppppuVar12 + 1) = 0x4e554f4e;
    *(undefined1 *)((longlong)ppppuVar12 + 0xc) = 0x5d;
    *(undefined1 *)((longlong)ppppuVar12 + 0xd) = 0;
    uStack_88 = uVar19;
    if (0xf < uVar20) {
      uVar16 = uVar20 + 1;
      if (0xfff < uVar16) {
        uVar16 = uVar20 + 0x28;
        ppppuVar14 = (undefined8 ****)pppuStack_a0[-1];
        if (0x1f < (ulonglong)((longlong)pppuStack_a0 + (-8 - (longlong)ppppuVar14)))
        goto LAB_140efbfae;
      }
      supplier_0x1415530d0(0x594e415b,uVar16);
    }
  }
  else {
    ppppuVar12 = &pppuStack_a0;
    if (0xf < uVar20) {
      ppppuVar12 = (undefined8 ****)pppuVar6;
    }
    uStack_90 = 0xd;
    supplier_0x14155486a(ppppuVar12,"[ANY_PRONOUN]",0xd);
    *(undefined1 *)((longlong)ppppuVar12 + 0xd) = 0;
    ppppuVar12 = (undefined8 ****)pppuStack_a0;
  }
  while( true ) {
    pppuStack_a0 = ppppuVar12;
    uVar20 = uStack_88;
    ppppuVar12 = &pppuStack_a0;
    if (0xf < uStack_88) {
      ppppuVar12 = (undefined8 ****)pppuStack_a0;
    }
    puVar15 = param_1;
    if (0xf < (ulonglong)param_1[3]) {
      puVar15 = (undefined8 *)*param_1;
    }
    uStack_d8 = uStack_90;
    lVar11 = FUN_1400e2fc0(puVar15,param_1[2],0,ppppuVar12);
    if (lVar11 == -1) break;
    uStack_b8 = 0;
    uVar16 = 0;
    uStack_b0 = 0;
    uStack_a8 = 0xf;
    pppuStack_c0 = (undefined8 ****)0x0;
    uVar8 = FUN_140ece790();
    uVar8 = uVar8 + (int)((longlong)((ulonglong)uVar8 * 0x100000003) >> 0x3f) * 0x7fffffff;
    if (0x80000004 < uVar8) goto LAB_140efb909;
    uVar7 = pppuStack_c0._2_6_;
                    /* WARNING: Switch is manually overridden */
    switch((ulonglong)uVar8 / 0x12492493) {
    case 0:
      pppuStack_c0 = (undefined8 ***)CONCAT62(uVar7,0x6548);
      goto LAB_140efb8fc;
    case 1:
      uVar16 = 3;
      pppuStack_c0 = (undefined8 ***)CONCAT44(pppuStack_c0._4_4_,0x656853);
      uStack_b0 = uVar16;
      break;
    case 2:
      uVar16 = 1;
      pppuStack_c0 = (undefined8 ***)CONCAT62(uVar7,0x49);
      uStack_b0 = uVar16;
      break;
    case 3:
      uVar16 = 3;
      pppuStack_c0 = (undefined8 ***)CONCAT44(pppuStack_c0._4_4_,0x756f59);
      uStack_b0 = uVar16;
      break;
    case 4:
      pppuStack_c0 = (undefined8 ***)CONCAT62(uVar7,0x6557);
      goto LAB_140efb8fc;
    case 5:
      uVar16 = 4;
      pppuStack_c0 = (undefined8 ***)CONCAT35(pppuStack_c0._5_3_,0x79656854);
      uStack_b0 = uVar16;
      break;
    case 6:
      pppuStack_c0 = (undefined8 ***)CONCAT62(uVar7,0x7449);
LAB_140efb8fc:
      pppuStack_c0._0_3_ = (uint3)(ushort)pppuStack_c0;
      uVar16 = 2;
      uStack_b0 = uVar16;
    }
LAB_140efb909:
    uStack_d8 = uVar16;
    FUN_1405485e0(param_1,lVar11,uStack_90,&pppuStack_c0);
    ppppuVar12 = (undefined8 ****)pppuStack_a0;
    if (0xf < uStack_a8) {
      if (0xfff < uStack_a8 + 1) {
        uVar16 = uStack_a8 + 0x28;
        ppppuVar14 = (undefined8 ****)pppuStack_c0[-1];
        if (0x1f < (ulonglong)((longlong)pppuStack_c0 + (-8 - (longlong)ppppuVar14)))
        goto LAB_140efbfae;
      }
      supplier_0x1415530d0();
      ppppuVar12 = (undefined8 ****)pppuStack_a0;
    }
  }
  if (8 < uVar20) {
    ppppuVar12 = &pppuStack_a0;
    if (0xf < uVar20) {
      ppppuVar12 = (undefined8 ****)pppuStack_a0;
    }
    uStack_90 = 9;
    supplier_0x14155486a(ppppuVar12,"[ANY_AGE]",9);
    *(undefined1 *)((longlong)ppppuVar12 + 9) = 0;
    ppppuVar12 = (undefined8 ****)pppuStack_a0;
    goto LAB_140efba50;
  }
  if (0x7fffffffffffffff - (uVar20 >> 1) < uVar20) {
    uVar19 = 0x7fffffffffffffff;
  }
  else {
    uVar16 = uVar20 + (uVar20 >> 1);
    uVar19 = 0xf;
    if (0xf < uVar16) {
      uVar19 = uVar16;
    }
  }
  ppppuVar12 = (undefined8 ****)FUN_140071e00(uVar19 + 1);
  uStack_90 = 9;
  *ppppuVar12 = (undefined8 ***)0x4547415f594e415b;
  *(undefined1 *)(ppppuVar12 + 1) = 0x5d;
  *(undefined1 *)((longlong)ppppuVar12 + 9) = 0;
  uStack_88 = uVar19;
  if (uVar20 < 0x10) goto LAB_140efba50;
  uVar16 = uVar20 + 1;
  if (0xfff < uVar16) {
    uVar16 = uVar20 + 0x28;
    ppppuVar14 = (undefined8 ****)pppuStack_a0[-1];
    if (0x1f < (ulonglong)((longlong)pppuStack_a0 + (-8 - (longlong)ppppuVar14))) {
LAB_140efbfae:
      _invalid_parameter_noinfo_noreturn(ppppuVar14,uVar16);
      pcVar4 = (code *)swi(3);
      (*pcVar4)();
      return;
    }
  }
  supplier_0x1415530d0(0x594e415b,uVar16);
LAB_140efba50:
  while( true ) {
    pppuStack_a0 = ppppuVar12;
    uVar16 = uStack_90;
    ppppuVar12 = &pppuStack_a0;
    if (0xf < uStack_88) {
      ppppuVar12 = (undefined8 ****)pppuStack_a0;
    }
    puVar15 = param_1;
    if (0xf < (ulonglong)param_1[3]) {
      puVar15 = (undefined8 *)*param_1;
    }
    uStack_d8 = uStack_90;
    lVar11 = FUN_1400e2fc0(puVar15,param_1[2],0,ppppuVar12);
    uVar8 = 0;
    if (lVar11 == -1) break;
    uStack_b8 = 0;
    uStack_b0 = 0;
    uStack_a8 = 0xf;
    pppuStack_c0 = (undefined8 ****)0x0;
    uVar20 = _DAT_14251c380 - _DAT_14251c378 >> 3;
    if (uVar20 == 0) {
      uStack_b0 = 7;
      pppuStack_c0 = (undefined8 ****)0x65674120656874;
    }
    else {
      if (1 < (uint)uVar20) {
        uVar8 = FUN_140ece790();
        uVar8 = (uVar8 + (int)((longlong)((ulonglong)uVar8 * 0x100000003) >> 0x3f) * 0x7fffffff) /
                ((int)(0x7fffffff / (uVar20 & 0xffffffff)) + 1U);
      }
      FUN_140bd0ad0(*(undefined8 *)(_DAT_14251c378 + (longlong)(int)uVar8 * 8),&pppuStack_c0);
      uVar16 = uStack_90;
    }
    ppppuVar12 = &pppuStack_c0;
    if (0xf < uStack_a8) {
      ppppuVar12 = (undefined8 ****)pppuStack_c0;
    }
    uStack_d8 = uStack_b0;
    FUN_1405485e0(param_1,lVar11,uVar16,ppppuVar12);
    ppppuVar12 = (undefined8 ****)pppuStack_a0;
    if (0xf < uStack_a8) {
      if (0xfff < uStack_a8 + 1) {
        if (0x1f < (ulonglong)((longlong)pppuStack_c0 + (-8 - (longlong)pppuStack_c0[-1]))) {
          _invalid_parameter_noinfo_noreturn(pppuStack_c0[-1],uStack_a8 + 0x28);
          pcVar4 = (code *)swi(3);
          (*pcVar4)();
          return;
        }
      }
      supplier_0x1415530d0();
      ppppuVar12 = (undefined8 ****)pppuStack_a0;
    }
  }
  FUN_140070f00(&pppuStack_a0,"[ADJ]",5);
LAB_140efbbd0:
  ppppuVar12 = &pppuStack_a0;
  if (0xf < uStack_88) {
    ppppuVar12 = (undefined8 ****)pppuStack_a0;
  }
  puVar15 = param_1;
  if (0xf < (ulonglong)param_1[3]) {
    puVar15 = (undefined8 *)*param_1;
  }
  uStack_d8 = uStack_90;
  lVar11 = FUN_1400e2fc0(puVar15,param_1[2],0,ppppuVar12);
  if (lVar11 != -1) goto code_r0x000140efbc0d;
  FUN_140070f00(&pppuStack_a0,"[NOUN]",6);
  while( true ) {
    uVar20 = uStack_88;
    pppuVar6 = pppuStack_a0;
    ppppuVar12 = &pppuStack_a0;
    if (0xf < uStack_88) {
      ppppuVar12 = (undefined8 ****)pppuStack_a0;
    }
    puVar15 = param_1;
    if (0xf < (ulonglong)param_1[3]) {
      puVar15 = (undefined8 *)*param_1;
    }
    uStack_d8 = uStack_90;
    lVar11 = FUN_1400e2fc0(puVar15,param_1[2],0,ppppuVar12);
    if (lVar11 == -1) break;
    uStack_58 = 0;
    uStack_50 = 4;
    uStack_48 = 0xf;
    pppuStack_60 = (undefined8 ****)0x6b636f72;
    uVar16 = _DAT_14250fbf8 - _DAT_14250fbf0 >> 3;
    uVar8 = (uint)uVar16;
    if (0 < (int)uVar8) {
      iVar18 = 100;
      lVar13 = _DAT_14250fbf0;
      do {
        if (uVar8 < 2) {
          uVar10 = 0;
        }
        else {
          uVar10 = FUN_140ece790();
          uVar10 = (uVar10 + (int)((longlong)((ulonglong)uVar10 * 0x100000003) >> 0x3f) * 0x7fffffff
                   ) / ((int)(0x7fffffff / (uVar16 & 0xffffffff)) + 1U);
          lVar13 = _DAT_14250fbf0;
        }
        lVar3 = *(longlong *)(lVar13 + (longlong)(int)uVar10 * 8);
        if (*(longlong *)(lVar3 + 0x30) != 0) {
          uVar8 = FUN_140ece790();
          if ((uVar8 + (int)((longlong)((ulonglong)uVar8 * 0x100000003) >> 0x3f) * 0x7fffffff <
               0x40000000) && (*(longlong *)(lVar3 + 0x50) != 0)) goto LAB_140efbe90;
          ppppuVar12 = (undefined8 ****)(lVar3 + 0x20);
LAB_140efbe9a:
          if (&pppuStack_60 != ppppuVar12) {
            ppppuVar14 = ppppuVar12 + 2;
            if ((undefined8 ***)0xf < ppppuVar12[3]) {
              ppppuVar12 = (undefined8 ****)*ppppuVar12;
            }
            FUN_140070f00(&pppuStack_60,ppppuVar12,*ppppuVar14);
          }
          break;
        }
        if (*(longlong *)(lVar3 + 0x50) != 0) {
LAB_140efbe90:
          ppppuVar12 = (undefined8 ****)(lVar3 + 0x40);
          goto LAB_140efbe9a;
        }
        iVar18 = iVar18 + -1;
      } while (0 < iVar18);
    }
    FUN_1405468a0(&pppuStack_60);
    ppppuVar12 = &pppuStack_60;
    if (0xf < uStack_48) {
      ppppuVar12 = (undefined8 ****)pppuStack_60;
    }
    uStack_d8 = uStack_50;
    FUN_1405485e0(param_1,lVar11,uStack_90,ppppuVar12);
    FUN_140070e80(&pppuStack_60);
  }
  if (uVar20 < 8) {
    if (0x7fffffffffffffff - (uVar20 >> 1) < uVar20) {
      uVar19 = 0x7fffffffffffffff;
    }
    else {
      uVar16 = uVar20 + (uVar20 >> 1);
      uVar19 = 0xf;
      if (0xf < uVar16) {
        uVar19 = uVar16;
      }
    }
    ppppuVar12 = (undefined8 ****)FUN_140071e00(uVar19 + 1);
    uStack_90 = 8;
    *ppppuVar12 = (undefined8 ***)0x5d4553415248505b;
    *(undefined1 *)(ppppuVar12 + 1) = 0;
    uStack_88 = uVar19;
    if (0xf < uVar20) {
      uVar16 = uVar20 + 1;
      ppppuVar14 = (undefined8 ****)pppuStack_a0;
      if (0xfff < uVar16) {
        uVar16 = uVar20 + 0x28;
        ppppuVar14 = (undefined8 ****)pppuStack_a0[-1];
        if (0x1f < (ulonglong)((longlong)pppuStack_a0 + (-8 - (longlong)ppppuVar14)))
        goto LAB_140efbfae;
      }
      supplier_0x1415530d0(ppppuVar14,uVar16);
    }
  }
  else {
    ppppuVar12 = &pppuStack_a0;
    if (0xf < uVar20) {
      ppppuVar12 = (undefined8 ****)pppuVar6;
    }
    uStack_90 = 8;
    *ppppuVar12 = (undefined8 ***)0x5d4553415248505b;
    *(undefined1 *)(ppppuVar12 + 1) = 0;
    ppppuVar12 = (undefined8 ****)pppuStack_a0;
  }
  do {
    pppuStack_a0 = ppppuVar12;
    ppppuVar12 = &pppuStack_a0;
    if (0xf < uStack_88) {
      ppppuVar12 = (undefined8 ****)pppuStack_a0;
    }
    puVar15 = param_1;
    if (0xf < (ulonglong)param_1[3]) {
      puVar15 = (undefined8 *)*param_1;
    }
    uStack_d8 = uStack_90;
    lVar11 = FUN_1400e2fc0(puVar15,param_1[2],0,ppppuVar12);
    if (lVar11 == -1) {
      FUN_140546b30(param_1);
      if (0xf < uStack_88) {
        uVar16 = uStack_88 + 1;
        ppppuVar12 = (undefined8 ****)pppuStack_a0;
        if (0xfff < uVar16) {
          uVar16 = uStack_88 + 0x28;
          ppppuVar12 = (undefined8 ****)pppuStack_a0[-1];
          if (0x1f < (ulonglong)((longlong)pppuStack_a0 + (-8 - (longlong)ppppuVar12))) {
            _invalid_parameter_noinfo_noreturn();
            pcVar4 = (code *)swi(3);
            (*pcVar4)();
            return;
          }
        }
        supplier_0x1415530d0(ppppuVar12,uVar16);
      }
      FUN_1415530b0(uStack_40 ^ (ulonglong)auStack_f8);
      return;
    }
    uStack_b8 = 0;
    uStack_b0 = 0;
    uStack_a8 = 0xf;
    pppuStack_c0 = (undefined8 ****)0x0;
    uVar8 = FUN_140ece790();
    if (uVar8 + (int)((longlong)((ulonglong)uVar8 * 0x100000003) >> 0x3f) * 0x7fffffff < 0x2aaaaaab)
    {
      uVar8 = FUN_140ece790();
      uVar8 = (uVar8 + (int)((longlong)((ulonglong)uVar8 * 0x100000003) >> 0x3f) * 0x7fffffff) /
              0x1999999a;
      if (uVar8 == 0) {
        pcVar17 = "Only";
LAB_140efc0cb:
        uVar22 = 4;
LAB_140efc0d1:
        FUN_140071040(&pppuStack_c0,pcVar17,uVar22);
      }
      else {
        if (uVar8 == 1) {
          uVar22 = 8;
          pcVar17 = "Suddenly";
          goto LAB_140efc0d1;
        }
        if (uVar8 == 2) {
          uVar22 = 6;
          pcVar17 = "Surely";
          goto LAB_140efc0d1;
        }
        if (uVar8 == 3) {
          pcVar17 = "Then";
          goto LAB_140efc0cb;
        }
        if (uVar8 == 4) {
          uVar22 = 6;
          pcVar17 = "Slowly";
          goto LAB_140efc0d1;
        }
      }
      FUN_140071040(&pppuStack_c0," ",1);
    }
    bVar5 = false;
    uVar8 = FUN_140ece790();
    uVar8 = uVar8 + (int)((longlong)((ulonglong)uVar8 * 0x100000003) >> 0x3f) * 0x7fffffff;
    if (0x8000000b < uVar8) goto LAB_140efc23b;
                    /* WARNING: Switch is manually overridden */
    switch(uVar8 / 0x924924a) {
    case 0:
      uVar22 = 4;
      pcVar17 = "Time";
      break;
    case 1:
      uVar22 = 2;
      pcVar17 = "It";
      break;
    case 2:
      uVar22 = 7;
      pcVar17 = "The Day";
      break;
    case 3:
      uVar22 = 9;
      pcVar17 = "The Night";
      break;
    case 4:
      pcVar17 = "The Wind";
      goto LAB_140efc22c;
    case 5:
      uVar22 = 7;
      pcVar17 = "The Sea";
      break;
    case 6:
      FUN_140071040(&pppuStack_c0,"The Sands",9);
      bVar5 = true;
      goto LAB_140efc23b;
    case 7:
      FUN_140071040(&pppuStack_c0,"The Wise",8);
      bVar5 = true;
      goto LAB_140efc23b;
    case 8:
      pcVar17 = "The Dirt";
      goto LAB_140efc22c;
    case 9:
      pcVar17 = "The Fool";
      goto LAB_140efc22c;
    case 10:
      uVar22 = 7;
      pcVar17 = "Nothing";
      break;
    case 0xb:
      uVar22 = 6;
      pcVar17 = "Nobody";
      break;
    case 0xc:
      uVar22 = 10;
      pcVar17 = "The Future";
      break;
    case 0xd:
      pcVar17 = "The Past";
LAB_140efc22c:
      uVar22 = 8;
    }
    FUN_140071040(&pppuStack_c0,pcVar17,uVar22);
LAB_140efc23b:
    FUN_140071040(&pppuStack_c0," ",1);
    uVar8 = FUN_140ece790();
    uVar8 = uVar8 + (int)((longlong)((ulonglong)uVar8 * 0x100000003) >> 0x3f) * 0x7fffffff;
    if (0x80000004 < uVar8) goto LAB_140efc51b;
                    /* WARNING: Switch is manually overridden */
    switch((ulonglong)uVar8 / 0x12492493) {
    case 0:
      FUN_140071040(&pppuStack_c0,"Will Tell",9);
      break;
    case 1:
      FUN_140071040(&pppuStack_c0,"Foretell",8);
      uVar20 = uStack_a8;
      uVar16 = uStack_b0;
      if (!bVar5) {
        if (uStack_b0 < uStack_a8) {
          ppppuVar12 = &pppuStack_c0;
          if (0xf < uStack_a8) {
            ppppuVar12 = (undefined8 ****)pppuStack_c0;
          }
          puVar2 = (undefined2 *)((longlong)ppppuVar12 + uStack_b0);
          uStack_b0 = uStack_b0 + 1;
          *puVar2 = 0x73;
        }
        else {
          if (uStack_b0 == 0x7fffffffffffffff) goto LAB_140efc6d3;
          uVar19 = uStack_b0 + 1;
          uStack_c8 = supplier_0x140071ef0(&pppuStack_c0,uVar19);
          ppppuVar12 = (undefined8 ****)FUN_1400715e0(extraout_XMM0_Da,&uStack_c8);
          pppuVar6 = pppuStack_c0;
          uStack_a8 = uStack_c8;
          uStack_d8 = CONCAT71(uStack_d8._1_7_,0x73);
          uStack_b0 = uVar19;
          if (uVar20 < 0x10) {
            FUN_1400bb300(uStack_c8,ppppuVar12,&pppuStack_c0,uVar16);
            pppuStack_c0 = ppppuVar12;
          }
          else {
            uVar23 = FUN_1400bb300(uStack_c8,ppppuVar12,pppuStack_c0,uVar16);
            FUN_1400712f0(uVar23,pppuVar6,uVar20);
            pppuStack_c0 = ppppuVar12;
          }
        }
      }
      break;
    case 2:
      FUN_140071040(&pppuStack_c0,"Can Say",7);
      break;
    case 3:
      uVar22 = 4;
      pcVar17 = "Know";
      goto LAB_140efc3ae;
    case 4:
      uVar22 = 5;
      pcVar17 = "Mourn";
LAB_140efc3ae:
      FUN_140071040(&pppuStack_c0,pcVar17,uVar22);
      if (!bVar5) {
        if (uStack_b0 < uStack_a8) {
LAB_140efc4e7:
          ppppuVar12 = &pppuStack_c0;
          if (0xf < uStack_a8) {
            ppppuVar12 = (undefined8 ****)pppuStack_c0;
          }
          puVar2 = (undefined2 *)((longlong)ppppuVar12 + uStack_b0);
          uStack_b0 = uStack_b0 + 1;
          *puVar2 = 0x73;
        }
        else {
LAB_140efc3d0:
          uVar20 = uStack_a8;
          uVar16 = uStack_b0;
          if (uStack_b0 == 0x7fffffffffffffff) {
LAB_140efc6d3:
            FUN_140066ec0();
                    /* WARNING: Bad instruction - Truncating control flow here */
            halt_baddata();
          }
          uVar19 = uStack_b0 + 1;
          uVar21 = uVar19 | 0xf;
          if (uVar21 < 0x8000000000000000) {
            if (0x7fffffffffffffff - (uStack_a8 >> 1) < uStack_a8) {
              uVar21 = 0x7fffffffffffffff;
            }
            else {
              uVar1 = (uStack_a8 >> 1) + uStack_a8;
              if (uVar21 < uVar1) {
                uVar21 = uVar1;
              }
            }
          }
          else {
            uVar21 = 0x7fffffffffffffff;
          }
          ppppuVar12 = (undefined8 ****)FUN_140071e00(uVar21 + 1);
          pppuVar6 = pppuStack_c0;
          uStack_b0 = uVar19;
          uStack_a8 = uVar21;
          if (uVar20 < 0x10) {
            supplier_0x14155454e(ppppuVar12,&pppuStack_c0,uVar16);
            *(undefined2 *)((longlong)ppppuVar12 + uVar16) = 0x73;
            pppuStack_c0 = ppppuVar12;
          }
          else {
            supplier_0x14155454e(ppppuVar12,pppuStack_c0,uVar16);
            *(undefined2 *)((longlong)ppppuVar12 + uVar16) = 0x73;
            ppppuVar14 = (undefined8 ****)pppuVar6;
            if (0xfff < uVar20 + 1) {
              ppppuVar14 = (undefined8 ****)pppuVar6[-1];
              if (0x1f < (ulonglong)((longlong)pppuVar6 + (-8 - (longlong)ppppuVar14))) {
                _invalid_parameter_noinfo_noreturn(ppppuVar14,uVar20 + 0x28);
                goto LAB_140efc65e;
              }
            }
            supplier_0x1415530d0(ppppuVar14);
            pppuStack_c0 = ppppuVar12;
          }
        }
      }
      break;
    case 5:
      FUN_140071040(&pppuStack_c0,"Weep",4);
      if (!bVar5) {
        FUN_1400bb1b0(&pppuStack_c0,0x73);
      }
      break;
    case 6:
      FUN_140071040(&pppuStack_c0,"Laugh",5);
      if (bVar5) break;
      if (uStack_b0 < uStack_a8) goto LAB_140efc4e7;
      goto LAB_140efc3d0;
    }
LAB_140efc51b:
    uVar8 = FUN_140ece790();
    if (uVar8 + (int)((longlong)((ulonglong)uVar8 * 0x100000003) >> 0x3f) * 0x7fffffff < 0x2aaaaaab)
    {
      FUN_140071040(&pppuStack_c0," ",1);
      uVar8 = FUN_140ece790();
      uVar8 = uVar8 + (int)((longlong)((ulonglong)uVar8 * 0x100000003) >> 0x3f) * 0x7fffffff;
      uVar10 = uVar8 >> 0x1d;
      if (uVar8 >> 0x1d == 0) {
        uVar22 = 10;
        pcVar17 = "In The End";
      }
      else if (uVar10 == 1) {
        uVar22 = 9;
        pcVar17 = "Afterward";
      }
      else if (uVar10 == 2) {
        uVar22 = 0x10;
        pcVar17 = "In The Beginning";
      }
      else {
        if (uVar10 != 3) goto LAB_140efc5e6;
        uVar22 = 5;
        pcVar17 = "There";
      }
      FUN_140071040(&pppuStack_c0,pcVar17,uVar22);
    }
LAB_140efc5e6:
    ppppuVar12 = &pppuStack_c0;
    if (0xf < uStack_a8) {
      ppppuVar12 = (undefined8 ****)pppuStack_c0;
    }
    uStack_d8 = uStack_b0;
    FUN_1405485e0(param_1,lVar11,uStack_90,ppppuVar12);
    ppppuVar12 = (undefined8 ****)pppuStack_a0;
    if (0xf < uStack_a8) {
      uVar16 = uStack_a8 + 1;
      ppppuVar12 = (undefined8 ****)pppuStack_c0;
      if (0xfff < uVar16) {
        uVar16 = uStack_a8 + 0x28;
        ppppuVar12 = (undefined8 ****)pppuStack_c0[-1];
        if (0x1f < (ulonglong)((longlong)pppuStack_c0 + (-8 - (longlong)ppppuVar12))) {
LAB_140efc65e:
          _invalid_parameter_noinfo_noreturn();
          pcVar4 = (code *)swi(3);
          (*pcVar4)();
          return;
        }
      }
      supplier_0x1415530d0(ppppuVar12,uVar16);
      ppppuVar12 = (undefined8 ****)pppuStack_a0;
    }
  } while( true );
code_r0x000140efbc0d:
  uStack_78 = 0;
  uStack_70 = 5;
  uStack_68 = 0xf;
  pppuStack_80 = (undefined8 ****)0x656772616c;
  uVar16 = _DAT_14250fbf8 - _DAT_14250fbf0 >> 3;
  uVar10 = (uint)uVar16;
  if (0 < (int)uVar10) {
    iVar18 = 100;
    lVar13 = _DAT_14250fbf0;
    do {
      uVar9 = uVar8;
      if (1 < uVar10) {
        uVar9 = FUN_140ece790();
        lVar13 = _DAT_14250fbf0;
        uVar9 = (uVar9 + (int)((longlong)((ulonglong)uVar9 * 0x100000003) >> 0x3f) * 0x7fffffff) /
                ((int)(0x7fffffff / (uVar16 & 0xffffffff)) + 1U);
      }
      lVar3 = *(longlong *)(lVar13 + (longlong)(int)uVar9 * 8);
      if (*(longlong *)(lVar3 + 0x70) != 0) {
        ppppuVar12 = (undefined8 ****)(lVar3 + 0x60);
        if (&pppuStack_80 != ppppuVar12) {
          if (0xf < *(ulonglong *)(lVar3 + 0x78)) {
            ppppuVar12 = (undefined8 ****)*ppppuVar12;
          }
          FUN_140070f00(&pppuStack_80,ppppuVar12,*(undefined8 *)(lVar3 + 0x70));
        }
        break;
      }
      iVar18 = iVar18 + -1;
    } while (0 < iVar18);
  }
  FUN_1405468a0(&pppuStack_80);
  ppppuVar12 = &pppuStack_80;
  if (0xf < uStack_68) {
    ppppuVar12 = (undefined8 ****)pppuStack_80;
  }
  uStack_d8 = uStack_70;
  FUN_1405485e0(param_1,lVar11,uStack_90,ppppuVar12);
  if (0xf < uStack_68) {
    uVar16 = uStack_68 + 1;
    ppppuVar14 = (undefined8 ****)pppuStack_80;
    if (0xfff < uVar16) {
      uVar16 = uStack_68 + 0x28;
      ppppuVar14 = (undefined8 ****)pppuStack_80[-1];
      if (0x1f < (ulonglong)((longlong)pppuStack_80 + (-8 - (longlong)ppppuVar14)))
      goto LAB_140efbfae;
    }
    supplier_0x1415530d0(ppppuVar14,uVar16);
  }
  goto LAB_140efbbd0;
}
