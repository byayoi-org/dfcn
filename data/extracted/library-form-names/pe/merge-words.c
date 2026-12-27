/* Actual Ghidra decompilation; Steam	merge-words	0x1403d06d0	0x1403d0825	0x1403d0825 */

void FUN_1403d06d0(longlong *param_1,undefined8 *param_2)

{
  int iVar1;
  byte *pbVar2;
  undefined4 *puVar3;
  longlong lVar4;
  longlong *plVar5;
  longlong lVar6;
  byte *pbVar7;
  undefined1 auStack_58 [16];
  undefined1 auStack_48 [8];
  longlong alStack_40 [2];
  longlong alStack_30 [3];
  ulonglong uStack_18;
  
  FUN_1400ed9e0(auStack_48);
  lVar4 = param_1[1];
  for (lVar6 = *param_1; lVar6 != lVar4; lVar6 = lVar6 + 4) {
    FUN_1403d8d80(auStack_48,auStack_58,lVar6);
  }
  pbVar2 = (byte *)param_2[1];
  pbVar7 = (byte *)*param_2;
  do {
    if (pbVar7 == pbVar2) {
      FUN_1400681a0(alStack_30);
      FUN_1400edb00(alStack_40);
      return;
    }
    plVar5 = (longlong *)
             (((((((ulonglong)*pbVar7 ^ 0xcbf29ce484222325) * 0x100000001b3 ^ (ulonglong)pbVar7[1])
                 * 0x100000001b3 ^ (ulonglong)pbVar7[2]) * 0x100000001b3 ^ (ulonglong)pbVar7[3]) *
               0x100000001b3 & uStack_18) * 0x10 + alStack_30[0]);
    lVar4 = plVar5[1];
    if (lVar4 == alStack_40[0]) {
LAB_1403d07b0:
      lVar4 = 0;
    }
    else {
      iVar1 = *(int *)(lVar4 + 0x10);
      while (*(int *)pbVar7 != iVar1) {
        if (lVar4 == *plVar5) goto LAB_1403d07b0;
        lVar4 = *(longlong *)(lVar4 + 8);
        iVar1 = *(int *)(lVar4 + 0x10);
      }
    }
    if (lVar4 == 0) {
      puVar3 = (undefined4 *)param_1[1];
      if (puVar3 == (undefined4 *)param_1[2]) {
        FUN_140072450(param_1,puVar3,pbVar7);
      }
      else {
        *puVar3 = *(undefined4 *)pbVar7;
        param_1[1] = param_1[1] + 4;
      }
      FUN_1403d8d80(auStack_48,auStack_58,pbVar7);
    }
    pbVar7 = pbVar7 + 4;
  } while( true );
}
