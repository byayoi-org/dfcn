/* Actual Ghidra decompilation; Steam	language	0x1401fd210	0x1401fd2ab */

int FUN_1401fd210(longlong param_1,undefined8 *param_2)

{
  longlong *plVar1;
  ulonglong uVar2;
  longlong lVar3;
  int iVar4;
  longlong *plVar5;
  undefined8 *puVar6;
  int iVar7;
  ulonglong uVar8;
  undefined8 *puVar9;
  
  puVar9 = *(undefined8 **)(param_1 + 0x30);
  iVar7 = 0;
  uVar8 = *(longlong *)(param_1 + 0x38) - (longlong)puVar9 >> 3;
  if (uVar8 != 0) {
    uVar2 = param_2[3];
    lVar3 = param_2[2];
    do {
      plVar5 = (longlong *)*puVar9;
      puVar6 = param_2;
      if (0xf < uVar2) {
        puVar6 = (undefined8 *)*param_2;
      }
      plVar1 = plVar5 + 2;
      if (0xf < (ulonglong)plVar5[3]) {
        plVar5 = (longlong *)*plVar5;
      }
      if ((*plVar1 == lVar3) && (iVar4 = supplier_0x141558d84(plVar5,puVar6), iVar4 == 0)) {
        return iVar7;
      }
      iVar7 = iVar7 + 1;
      puVar9 = puVar9 + 1;
    } while ((ulonglong)(longlong)iVar7 < uVar8);
  }
  return -1;
}

