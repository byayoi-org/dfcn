/* Actual Ghidra decompilation; Steam	cull-words	0x140d56e60	0x140d56f5a */

void FUN_140d56e60(undefined8 *param_1,longlong *param_2)

{
  longlong lVar1;
  char cVar2;
  longlong lVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  undefined1 auStack_58 [16];
  undefined1 auStack_48 [8];
  undefined1 auStack_40 [16];
  undefined1 auStack_30 [40];
  
  FUN_1400ed970(auStack_48);
  lVar1 = param_2[1];
  for (lVar3 = *param_2; lVar3 != lVar1; lVar3 = lVar3 + 4) {
    FUN_1403da420(auStack_48,auStack_58,lVar3);
  }
  puVar4 = (undefined4 *)*param_1;
  puVar6 = (undefined4 *)param_1[1];
  if (puVar4 != puVar6) {
    do {
      cVar2 = supplier_0x1403d5990(auStack_48,puVar4);
      if (cVar2 != '\0') break;
      puVar4 = puVar4 + 1;
    } while (puVar4 != puVar6);
    if (puVar4 != puVar6) {
      puVar5 = puVar4 + 1;
      if (puVar5 != puVar6) {
        do {
          cVar2 = supplier_0x1403d5990(auStack_48,puVar5);
          if (cVar2 == '\0') {
            *puVar4 = *puVar5;
            puVar4 = puVar4 + 1;
          }
          puVar5 = puVar5 + 1;
        } while (puVar5 != puVar6);
      }
      if (puVar4 != puVar6) {
        lVar1 = param_1[1];
        supplier_0x141558d8a(puVar4,puVar6,lVar1 - (longlong)puVar6);
        param_1[1] = (lVar1 - (longlong)puVar6) + (longlong)puVar4;
      }
    }
  }
  FUN_140068130(auStack_30);
  FUN_1400eda90(auStack_40);
  return;
}

