/* Fortress per-unit decision and action progression | VA [0x140dc26b0, 0x140dc2d9c) | Ghidra decompilation */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_140dc26b0(longlong param_1,undefined8 param_2)

{
  uint *puVar1;
  short sVar2;
  short sVar3;
  longlong lVar4;
  undefined8 *puVar5;
  code *pcVar6;
  char cVar7;
  int iVar8;
  undefined8 *puVar9;
  longlong *plVar10;
  undefined4 *puVar11;
  int iVar12;
  undefined8 *puVar13;
  short sVar14;
  short sVar15;
  undefined1 auStackX_8 [8];
  int aiStack_78 [16];
  undefined8 uStack_38;
  undefined8 uStack_30;
  undefined1 uStack_26;
  undefined4 uStack_24;
  undefined8 uStack_20;
  undefined8 uStack_18;
  undefined8 uStack_10;

  FUN_140287830(auStackX_8,4,param_1);
  FUN_141505c00(param_1,param_2);
  if (((*(short *)(param_1 + 0x800) < 1) && (*(short *)(param_1 + 0x804) < 10)) &&
     (*(int *)(param_1 + 0x978) < 100)) {
    puVar13 = (undefined8 *)0x0;
  }
  else {
    puVar13 = (undefined8 *)0x1;
  }
  aiStack_78[0] = -1;
  aiStack_78[6] = -1;
  aiStack_78[7] = -1;
  aiStack_78[8] = 0;
  aiStack_78[9] = 0;
  aiStack_78[10] = 0;
  aiStack_78[0xb] = 0;
  uStack_38 = 0;
  uStack_30 = 0;
  aiStack_78[2] = 0;
  aiStack_78[3] = 0;
  uStack_20 = 0;
  aiStack_78[4] = 0;
  aiStack_78[5] = 0;
  uStack_18 = 0;
  aiStack_78[1] = 0;
  uStack_24 = 0;
  uStack_26 = 0;
  uStack_10 = 0;
  if ((char)puVar13 == '\0') {
    FUN_14150bb60(param_1,aiStack_78,param_2);
    if (aiStack_78[0] == -1) {
      FUN_14150ce30(param_1);
      FUN_14150cf00(param_1,param_2);
      FUN_1402282e0(param_1,aiStack_78,param_2);
      if (aiStack_78[0] != -1) goto LAB_140dc27ba;
    }
    else {
LAB_140dc27ba:
      FUN_141511390(param_1,aiStack_78,param_2);
      if ((*(byte *)(param_1 + 0x110) & 2) != 0) goto LAB_140dc2cd7;
    }
    FUN_1406b14e0(param_1,param_2);
  }
  else {
    FUN_1413d48b0();
    if ((aiStack_78[0] != -1) &&
       (FUN_141511390(param_1,aiStack_78,param_2), (*(byte *)(param_1 + 0x110) & 2) != 0))
    goto LAB_140dc2cd7;
  }
  if (*(int *)(param_1 + 0xd98) != -1) goto LAB_140dc2cf4;
  if ((char)puVar13 != '\0') goto LAB_140dc2cf4;
  if ((*(uint *)(param_1 + 0x110) & 0x200) != 0) goto LAB_140dc2cf4;
  if ((*(uint *)(param_1 + 0x118) & 0x180000) != 0) goto LAB_140dc2cf4;
  if (*(int *)(param_1 + 0x3d8) != -1) goto LAB_140dc2cf4;
  puVar9 = *(undefined8 **)(param_1 + 2000);
  while (puVar9 < *(undefined8 **)(param_1 + 0x7d8)) {
    switch(*(undefined4 *)*puVar9) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 9:
    case 10:
    case 0xb:
    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x1b:
      goto LAB_140dc2cce;
    default:
      puVar9 = puVar9 + 1;
    }
  }
  lVar4 = *(longlong *)(param_1 + 0x4d8);
  if (lVar4 == 0) goto LAB_140dc2c18;
  sVar14 = *(short *)(lVar4 + 0x14);
  if (sVar14 == 10) {
    sVar2 = *(short *)(lVar4 + 0x1c);
    sVar14 = *(short *)(param_1 + 0xa8);
    iVar12 = (int)sVar14 - (int)sVar2;
    iVar8 = -iVar12;
    if (iVar8 < 0) {
      iVar8 = iVar12;
    }
    if (1 < iVar8) goto LAB_140dc2c18;
    sVar3 = *(short *)(lVar4 + 0x1e);
    sVar15 = *(short *)(param_1 + 0xaa);
    iVar12 = (int)sVar15 - (int)sVar3;
    iVar8 = -iVar12;
    if (iVar8 < 0) {
      iVar8 = iVar12;
    }
    if (1 < iVar8) goto LAB_140dc2c18;
    if (*(short *)(param_1 + 0xac) != *(short *)(lVar4 + 0x20)) goto LAB_140dc2c18;
    if (((*(short *)(param_1 + 0xc0) != -30000) && (sVar14 == sVar2)) &&
       ((sVar15 == sVar3 && (*(short *)(param_1 + 0xc4) == *(short *)(lVar4 + 0x20))))) {
      iVar12 = (int)*(short *)(param_1 + 0xc0) - (int)sVar2;
      iVar8 = -iVar12;
      if (iVar8 < 0) {
        iVar8 = iVar12;
      }
      if (iVar8 < 2) {
        iVar12 = (int)*(short *)(param_1 + 0xc2) - (int)sVar3;
        iVar8 = -iVar12;
        if (iVar8 < 0) {
          iVar8 = iVar12;
        }
        if (iVar8 < 2) goto LAB_140dc2c18;
      }
    }
    *(short *)(param_1 + 0xc4) = *(short *)(param_1 + 0xac);
  }
  else {
    if (sVar14 != 0xd) {
      if (sVar14 == 0x42) {
        if (((*(byte *)(lVar4 + 0x40) & 1) == 0) && ((*(byte *)(lVar4 + 0x2c) & 8) == 0)) {
          puVar13 = *(undefined8 **)(lVar4 + 0xb8);
          for (puVar9 = *(undefined8 **)(lVar4 + 0xb0); puVar9 < puVar13; puVar9 = puVar9 + 1) {
            iVar8 = (**(code **)(*(longlong *)*puVar9 + 0x10))();
            if (iVar8 == 0x24) {
              plVar10 = (longlong *)(**(code **)(*(longlong *)*puVar9 + 0x30))();
              if ((plVar10 != (longlong *)0x0) &&
                 (cVar7 = (**(code **)(*plVar10 + 0x200))(plVar10), cVar7 != '\0')) {
                iVar8 = (int)*(short *)(param_1 + 0xa8);
                if ((((int)plVar10[1] + -1 <= iVar8) &&
                    ((((iVar8 <= *(int *)((longlong)plVar10 + 0x14) + 1 &&
                       (iVar12 = (int)*(short *)(param_1 + 0xaa),
                       *(int *)((longlong)plVar10 + 0xc) + -1 <= iVar12)) &&
                      (iVar12 <= (int)plVar10[3] + 1)) &&
                     ((iVar8 != (int)plVar10[2] || (iVar12 != *(int *)((longlong)plVar10 + 0x1c)))))
                    )) && ((int)*(short *)(param_1 + 0xac) == (int)plVar10[4])) {
                  *(short *)(*(longlong *)(param_1 + 0x4d8) + 0x1c) = *(short *)(param_1 + 0xa8);
                  *(undefined2 *)(*(longlong *)(param_1 + 0x4d8) + 0x1e) =
                       *(undefined2 *)(param_1 + 0xaa);
                  *(undefined2 *)(*(longlong *)(param_1 + 0x4d8) + 0x20) =
                       *(undefined2 *)(param_1 + 0xac);
                  *(undefined2 *)(param_1 + 0xc0) = *(undefined2 *)(param_1 + 0xa8);
                  *(undefined2 *)(param_1 + 0xc2) = *(undefined2 *)(param_1 + 0xaa);
                  *(undefined2 *)(param_1 + 0xc4) = *(undefined2 *)(param_1 + 0xac);
                  puVar1 = (uint *)(*(longlong *)(param_1 + 0x4d8) + 0x40);
                  *puVar1 = *puVar1 | 1;
                }
              }
              break;
            }
          }
        }
      }
      else if (sVar14 == 0x58) {
        puVar13 = *(undefined8 **)(lVar4 + 0xb8);
        for (puVar9 = *(undefined8 **)(lVar4 + 0xb0); puVar9 < puVar13; puVar9 = puVar9 + 1) {
          iVar8 = (**(code **)(*(longlong *)*puVar9 + 0x10))();
          if (iVar8 == 0x24) {
            plVar10 = (longlong *)(**(code **)(*(longlong *)*puVar9 + 0x30))();
            if ((plVar10 != (longlong *)0x0) &&
               (cVar7 = (**(code **)(*plVar10 + 0x200))(plVar10), cVar7 != '\0')) {
              sVar14 = *(short *)(param_1 + 0xa8);
              if ((((int)plVar10[1] + -1 <= (int)sVar14) &&
                  ((((int)sVar14 <= *(int *)((longlong)plVar10 + 0x14) + 1 &&
                    (*(int *)((longlong)plVar10 + 0xc) + -1 <= (int)*(short *)(param_1 + 0xaa))) &&
                   ((int)*(short *)(param_1 + 0xaa) <= (int)plVar10[3] + 1)))) &&
                 ((int)*(short *)(param_1 + 0xac) == (int)plVar10[4])) {
                *(short *)(*(longlong *)(param_1 + 0x4d8) + 0x1c) = sVar14;
                *(undefined2 *)(*(longlong *)(param_1 + 0x4d8) + 0x1e) =
                     *(undefined2 *)(param_1 + 0xaa);
                *(undefined2 *)(*(longlong *)(param_1 + 0x4d8) + 0x20) =
                     *(undefined2 *)(param_1 + 0xac);
                if ((*(byte *)(*(longlong *)(param_1 + 0x4d8) + 0x2c) & 8) == 0) {
                  *(undefined2 *)(param_1 + 0xc0) = *(undefined2 *)(param_1 + 0xa8);
                  *(undefined2 *)(param_1 + 0xc2) = *(undefined2 *)(param_1 + 0xaa);
                  *(undefined2 *)(param_1 + 0xc4) = *(undefined2 *)(param_1 + 0xac);
                }
              }
            }
            break;
          }
        }
      }
      goto LAB_140dc2c18;
    }
    sVar14 = *(short *)(param_1 + 0xa8);
    iVar12 = (int)sVar14 - (int)*(short *)(lVar4 + 0x1c);
    iVar8 = -iVar12;
    if (iVar8 < 0) {
      iVar8 = iVar12;
    }
    if (1 < iVar8) goto LAB_140dc2c18;
    sVar15 = *(short *)(param_1 + 0xaa);
    iVar12 = (int)sVar15 - (int)*(short *)(lVar4 + 0x1e);
    iVar8 = -iVar12;
    if (iVar8 < 0) {
      iVar8 = iVar12;
    }
    if ((1 < iVar8) || (*(short *)(param_1 + 0xac) != *(short *)(lVar4 + 0x20))) goto LAB_140dc2c18;
    *(short *)(param_1 + 0xc4) = *(short *)(param_1 + 0xac);
  }
  *(short *)(param_1 + 0xc2) = sVar15;
  *(short *)(param_1 + 0xc0) = sVar14;
LAB_140dc2c18:
  if (((*(short *)(param_1 + 0xc0) == *(short *)(param_1 + 0xa8)) &&
      (*(short *)(param_1 + 0xc2) == *(short *)(param_1 + 0xaa))) &&
     (*(short *)(param_1 + 0xc4) == *(short *)(param_1 + 0xac))) {
    if (*(longlong *)(param_1 + 0x4d8) == 0) {
      sub_140075020(param_1);
      FUN_1413c08b0(param_1,0);
      goto LAB_140dc2cd7;
    }
    puVar11 = (undefined4 *)FUN_140662ee0();
    *puVar11 = 6;
    *(undefined2 *)(puVar11 + 2) = *(undefined2 *)(param_1 + 0xa8);
    *(undefined2 *)((longlong)puVar11 + 10) = *(undefined2 *)(param_1 + 0xaa);
    *(undefined2 *)(puVar11 + 3) = *(undefined2 *)(param_1 + 0xac);
    if ((DAT_1418ffcdd != '\0') && (cVar7 = sub_1413ab2c0(param_1), cVar7 != '\0')) {
      puVar11[4] = 1;
      goto LAB_140dc2cd7;
    }
    puVar11[4] = 10;
    goto LAB_140dc2cd7;
  }
  FUN_141536190(param_1);
LAB_140dc2cce:
  while( true ) {
    FUN_141523150(param_1);
LAB_140dc2cd7:
    iVar8 = _Mtx_lock(0x1418c4aa0);
    if (iVar8 == 0) break;
    __Throw_Cpp_error_std__YAXH_Z(5);
LAB_140dc2cf4:
    sub_140075020(param_1);
    if ((char)puVar13 != '\0') {
      puVar5 = *(undefined8 **)(param_1 + 0x7d8);
      for (puVar9 = *(undefined8 **)(param_1 + 2000); puVar9 < puVar5; puVar9 = puVar9 + 1) {
        *(undefined4 *)*puVar9 = 0xffffffff;
      }
    }
  }
  if (_DAT_1418c4aec == 0x7fffffff) {
    _DAT_1418c4aec = 0x7ffffffe;
    __Throw_Cpp_error_std__YAXH_Z(6);
    pcVar6 = (code *)swi(3);
    (*pcVar6)();
    return;
  }
  _DAT_1426c49f8 = _DAT_1426c49f8 + -0x10;
  _Mtx_unlock(0x1418c4aa0);
  return;
}

/* Shared scoped-record append | VA [0x140287830, 0x1402878f6) | Ghidra decompilation */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 FUN_140287830(undefined8 param_1,undefined1 param_2,undefined8 param_3)

{
  code *pcVar1;
  undefined4 *puVar2;
  int iVar3;
  undefined8 uVar4;
  undefined4 extraout_XMM0_Da;
  undefined4 uStack_28;
  undefined4 uStack_24;
  undefined8 uStack_20;
  undefined8 uStack_18;
  undefined1 uStack_10;

  uStack_18 = 0x1418c4aa0;
  uStack_10 = 0;
  iVar3 = _Mtx_lock(0x1418c4aa0);
  puVar2 = _DAT_1426c49f8;
  if (iVar3 != 0) {
    __Throw_Cpp_error_std__YAXH_Z(5);
    pcVar1 = (code *)swi(3);
    uVar4 = (*pcVar1)();
    return uVar4;
  }
  if (_DAT_1418c4aec == 0x7fffffff) {
    _DAT_1418c4aec = 0x7ffffffe;
    __Throw_Cpp_error_std__YAXH_Z(6);
    pcVar1 = (code *)swi(3);
    uVar4 = (*pcVar1)();
    return uVar4;
  }
  uStack_10 = 1;
  uStack_28 = CONCAT31(uStack_28._1_3_,param_2);
  uStack_20 = param_3;
  if (_DAT_1426c49f8 == _DAT_1426c4a00) {
    FUN_14028af20(extraout_XMM0_Da,_DAT_1426c49f8,&uStack_28);
  }
  else {
    uStack_20._0_4_ = (undefined4)param_3;
    uStack_20._4_4_ = (undefined4)((ulonglong)param_3 >> 0x20);
    *_DAT_1426c49f8 = uStack_28;
    puVar2[1] = uStack_24;
    puVar2[2] = (undefined4)uStack_20;
    puVar2[3] = uStack_20._4_4_;
    _DAT_1426c49f8 = _DAT_1426c49f8 + 4;
  }
  _Mtx_unlock(0x1418c4aa0);
  return param_1;
}

/* PERFORM_JOB with strength 85 | parent VA [0x1402282e0, 0x14022f520) | Ghidra excerpt (parent range) */

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1402282e0(longlong param_1,int *param_2,longlong *param_3)
/* ... */
if (*(longlong *)(param_1 + 0x4d8) != 0) {
  *param_2 = 0xc;
  param_2[1] = 0x55;
  goto LAB_14022f3f1;
}
/* ... */

/* PERFORM_JOB with strength 40 | parent VA [0x1402282e0, 0x14022f520) | Ghidra excerpt (parent range) */

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_1402282e0(longlong param_1,int *param_2,longlong *param_3)
/* ... */
if (*(longlong *)(param_1 + 0x4d8) != 0) {
  *param_2 = 0xc;
  param_2[1] = 0x28;
  goto LAB_14022f3f1;
}
/* ... */

/* Conflict action dispatch | parent VA [0x141511390, 0x14151da58) | Ghidra excerpt (parent range) */

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141511390(ushort *param_1,int *param_2,uint *param_3)
/* ... */
switch(*param_2) {
case 0:
case 1:
case 2:
  if ((*(uint *)(param_1 + 0x8c) >> 0x16 & 1) != 0) {
    *(uint *)(param_1 + 0x8c) = *(uint *)(param_1 + 0x8c) & 0xffbfffff;
    FUN_14065fcd0();
  }
  FUN_14151ff10(param_1,param_2,param_3);
  break;
/* ... */

/* PERFORM_JOB dispatch | parent VA [0x141511390, 0x14151da58) | Ghidra excerpt (parent range) */

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141511390(ushort *param_1,int *param_2,uint *param_3)
/* ... */
case 0xc:
  cVar6 = sub_140074780(param_1,0xf);
  if (cVar6 == '\0') {
    if (*(short *)(*(longlong *)(param_1 + 0x26c) + 0x14) != 0x33) {
      FUN_1413e89a0(param_1);
      FUN_1413e88c0(param_1);
    }
    FUN_140a07fa0(param_1,param_3);
    if (((*(longlong *)(param_1 + 0x26c) != 0) &&
        (*(short *)(*(longlong *)(param_1 + 0x26c) + 0x14) == 0xdc)) &&
       (iVar18 = FUN_1400734f0(10), iVar18 == 0)) {
      func_0x000140074740(auStack_5d8);
      auStack_5d8[0] = 0;
      FUN_141405480(param_1,auStack_5d8,param_3);
    }
  }
  break;
/* ... */

/* Queued action traversal and dispatch | parent VA [0x141523150, 0x141527c18) | Ghidra excerpt (parent range) */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_141523150(longlong *param_1)
/* ... */
  uStack_38 = _DAT_1418c4040 ^ (ulonglong)auStack_578;
  FUN_140287770(auStack_51c,0x1c);
  iVar13 = (int)(param_1[0xfb] - param_1[0xfa] >> 3);
  if (iVar13 < 1) {
LAB_141527af7:
    iVar13 = _Mtx_lock(0x1418c4aa0);
    if (iVar13 != 0) {
      __Throw_Cpp_error_std__YAXH_Z(5);
      pcVar6 = (code *)swi(3);
      (*pcVar6)();
      return;
    }
    if (_DAT_1418c4aec == 0x7fffffff) {
      _DAT_1418c4aec = 0x7ffffffe;
      __Throw_Cpp_error_std__YAXH_Z(6);
      pcVar6 = (code *)swi(3);
      (*pcVar6)();
      return;
    }
    _DAT_1426c49f8 = _DAT_1426c49f8 + -0x10;
    _Mtx_unlock(0x1418c4aa0);
    FUN_1415575d0(uStack_38 ^ (ulonglong)auStack_578);
    return;
  }
  lStack_528 = 0;
  lStack_338 = (longlong)iVar13;
LAB_1415231d6:
  plVar20 = (longlong *)0x0;
  uVar36 = 0xffff;
  plVar4 = *(longlong **)(param_1[0xfa] + lStack_528 * 8);
  iVar13 = 0;
  plStack_510 = plVar4;
  switch((int)*plVar4) {
  case 0:
    if ((((short)param_1[0x15] != (short)plVar4[1]) ||
        (*(short *)((longlong)param_1 + 0xaa) != *(short *)((longlong)plVar4 + 10))) ||
       ((*(short *)((longlong)param_1 + 0xac) != *(short *)((longlong)plVar4 + 0xc) ||
        ((int)param_1[0x7b] != -1)))) goto code_r0x00014152383b;
    if ((((short)param_1[0x15] == (short)param_1[0x18]) &&
        (*(short *)((longlong)param_1 + 0xaa) == *(short *)((longlong)param_1 + 0xc2))) &&
       (*(short *)((longlong)param_1 + 0xac) == *(short *)((longlong)param_1 + 0xc4))) {
      *(undefined4 *)plVar4 = 0xffffffff;
    }
/* ... */
