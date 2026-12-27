/* Actual Ghidra decompilation; Steam	resolve-symbols	0x14076ca80	0x14076cd10	0x14076cd10 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_14076ca80(undefined8 param_1,longlong param_2,longlong param_3)

{
  longlong *plVar1;
  int *piVar2;
  longlong *plVar3;
  ulonglong uVar4;
  int iVar5;
  int iVar6;
  longlong *plVar7;
  longlong *plVar8;
  longlong lVar9;
  undefined8 *puVar10;
  ulonglong uVar11;
  longlong *plVar12;
  int aiStackX_20 [2];
  longlong *plStack_60;
  longlong lStack_58;
  undefined8 uStack_50;
  longlong *plStack_48;
  longlong lStack_40;
  undefined8 uStack_38;
  
  plStack_48 = (longlong *)0x0;
  lStack_40 = 0;
  uStack_38 = 0;
  plStack_60 = (longlong *)0x0;
  lStack_58 = 0;
  uStack_50 = 0;
  FUN_14076b790(0,&plStack_48,&plStack_60);
  iVar5 = (int)(lStack_40 - (longlong)plStack_48 >> 3) + -1;
  lVar9 = (longlong)iVar5;
  if (-1 < iVar5) {
    do {
      aiStackX_20[0] = FUN_1406d36d0(&DAT_14250fbf0,plStack_48[lVar9]);
      if (aiStackX_20[0] != -1) {
        piVar2 = *(int **)(param_2 + 8);
        if (piVar2 == *(int **)(param_2 + 0x10)) {
          FUN_140072450(param_2,piVar2,aiStackX_20);
        }
        else {
          *piVar2 = aiStackX_20[0];
          *(longlong *)(param_2 + 8) = *(longlong *)(param_2 + 8) + 4;
        }
      }
      lVar9 = lVar9 + -1;
    } while (-1 < lVar9);
  }
  iVar5 = (int)(lStack_58 - (longlong)plStack_60 >> 3) + -1;
  lVar9 = (longlong)iVar5;
  plVar12 = plStack_60;
  if (-1 < iVar5) {
    do {
      plVar3 = (longlong *)plVar12[lVar9];
      iVar5 = 0;
      uVar11 = _DAT_14250fc10 - (longlong)_DAT_14250fc08 >> 3;
      if (uVar11 != 0) {
        uVar4 = plVar3[3];
        puVar10 = _DAT_14250fc08;
        do {
          plVar7 = (longlong *)*puVar10;
          plVar8 = plVar3;
          if (0xf < uVar4) {
            plVar8 = (longlong *)*plVar3;
          }
          plVar1 = plVar7 + 2;
          if (0xf < (ulonglong)plVar7[3]) {
            plVar7 = (longlong *)*plVar7;
          }
          if ((*plVar1 == plVar3[2]) && (iVar6 = supplier_0x141554864(plVar7,plVar8), iVar6 == 0)) {
            aiStackX_20[0] = iVar5;
            if (iVar5 != -1) {
              piVar2 = *(int **)(param_3 + 8);
              if (piVar2 == *(int **)(param_3 + 0x10)) {
                FUN_140072450(param_3,piVar2,aiStackX_20);
                plVar12 = plStack_60;
              }
              else {
                *piVar2 = iVar5;
                *(longlong *)(param_3 + 8) = *(longlong *)(param_3 + 8) + 4;
                plVar12 = plStack_60;
              }
            }
            goto LAB_14076cbec;
          }
          iVar5 = iVar5 + 1;
          puVar10 = puVar10 + 1;
        } while ((ulonglong)(longlong)iVar5 < uVar11);
      }
      aiStackX_20[0] = -1;
LAB_14076cbec:
      lVar9 = lVar9 + -1;
    } while (-1 < lVar9);
  }
  lVar9 = lStack_58 - (longlong)plVar12;
  while (lVar9 >> 3 != 0) {
    lVar9 = *plVar12;
    if (lVar9 != 0) {
      FUN_140070e80(lVar9);
      supplier_0x1415530d0(lVar9,0x20);
      plVar12 = plStack_60;
    }
    supplier_0x14155486a(plVar12,plVar12 + 1,lStack_58 - (longlong)(plVar12 + 1));
    lStack_58 = lStack_58 + -8;
    plVar12 = plStack_60;
    lVar9 = lStack_58 - (longlong)plStack_60;
  }
  FUN_1400681a0(&plStack_60);
  lVar9 = lStack_40 - (longlong)plStack_48;
  while (lVar9 >> 3 != 0) {
    lVar9 = *plStack_48;
    if (lVar9 != 0) {
      FUN_140070e80(lVar9);
      supplier_0x1415530d0(lVar9,0x20);
    }
    supplier_0x14155486a(plStack_48,plStack_48 + 1,lStack_40 - (longlong)(plStack_48 + 1));
    lStack_40 = lStack_40 + -8;
    lVar9 = lStack_40 - (longlong)plStack_48;
  }
  FUN_1400681a0(&plStack_48);
  return;
}
