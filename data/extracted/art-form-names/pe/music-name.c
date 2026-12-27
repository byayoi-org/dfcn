/* Actual Ghidra decompilation; Steam	music-name	0x1409e8968	0x1409e8a21 */

void library_music_name(void)

{
  longlong lVar1;
  char cVar2;
  undefined4 uVar3;
  int iVar4;
  longlong *plVar5;
  longlong lVar6;
  longlong *unaff_RBP;
  undefined4 *unaff_R14;
  undefined8 in_stack_00000040;
  
  lVar1 = unaff_RBP[-10];
  if (lVar1 == 0) {
    supplier_0x1400670c0(unaff_RBP + 0x1f);
    in_stack_00000040._2_2_ = 0x4a;
    supplier_0x140071bf0(unaff_RBP + 0x1f,(longlong)&stack0x00000040 + 2);
    uVar3 = FUN_1401fd210(&DAT_1425165d0,*(longlong *)(unaff_RBP[-0xb] + 8) + 0x3b0);
    FUN_1414e7f20(0x1423fa350,unaff_R14 + 2,0x2d,uVar3,unaff_RBP + 0x1f);
    FUN_140070d70(unaff_RBP + 0x1f);
  }
  else {
    uVar3 = FUN_1401fd210(&DAT_1425165d0,*(longlong *)(unaff_RBP[-0xb] + 8) + 0x3b0);
    FUN_1414e7f20(0x1423fa350,unaff_R14 + 2,0x2d,uVar3,lVar1);
  }
  lVar1 = *unaff_RBP;
  if (lVar1 == 0) goto code_r0x0001409e8b93;
  plVar5 = (longlong *)FUN_140911640();
  *(undefined4 *)(plVar5 + 1) = uRam000000014216e154;
  *(undefined4 *)((longlong)plVar5 + 0xc) = uRam00000001423b0d58;
  *(undefined4 *)(plVar5 + 5) = *(undefined4 *)(lVar1 + 0xe0);
  *(undefined4 *)((longlong)plVar5 + 0x2c) = *unaff_R14;
  if ((*(longlong *)(lVar1 + 0x130) != 0) &&
     (lVar6 = *(longlong *)(*(longlong *)(lVar1 + 0x130) + 0x28), lVar6 != 0)) {
    *(undefined4 *)(plVar5 + 6) = *(undefined4 *)(lVar6 + 4);
    *(undefined4 *)((longlong)plVar5 + 0x34) =
         *(undefined4 *)(*(longlong *)(*(longlong *)(lVar1 + 0x130) + 0x28) + 8);
    *(undefined4 *)(plVar5 + 7) =
         *(undefined4 *)(*(longlong *)(*(longlong *)(lVar1 + 0x130) + 0x28) + 0xc);
  }
  if (iRam00000001418c4238 == 1) {
    lVar6 = func_0x000140076aa0(0x14240dfd8,*(undefined4 *)(lVar1 + 0xdc));
    if (lVar6 == 0) goto code_r0x0001409e8ad3;
    cVar2 = func_0x000140073550(lVar6 + 0x58,0);
    if (cVar2 == '\0') goto code_r0x0001409e8ad3;
    func_0x0001400fcfe0(plVar5 + 2,0);
  }
  else {
code_r0x0001409e8ad3:
    lVar6 = unaff_RBP[0xd];
    if (lVar6 == 0) {
      iVar4 = FUN_1400734f0(5);
      if (iVar4 == 0) {
        cVar2 = func_0x000140073e10(0x1425158a8,*(undefined2 *)(lVar1 + 2),
                                    *(undefined2 *)(lVar1 + 4),0xf);
        if (cVar2 == '\0') {
          iVar4 = FUN_1400734f0();
          *(uint *)((longlong)plVar5 + 0x3c) = 0xd3 - (uint)(iVar4 != 0);
        }
      }
    }
    else {
      iVar4 = FUN_1400734f0(2);
      if (iVar4 == 0) {
        iVar4 = FUN_1400734f0(5);
        if (iVar4 == 0) {
          cVar2 = func_0x000140073e10(0x1425158a8,*(undefined2 *)(lVar1 + 2),
                                      *(undefined2 *)(lVar1 + 4),0xf);
          if (cVar2 == '\0') {
            *(undefined4 *)((longlong)plVar5 + 0x3c) = 0xd1;
            goto code_r0x0001409e8b27;
          }
        }
      }
      else {
        *(undefined4 *)((longlong)plVar5 + 0x3c) = 0xb5;
code_r0x0001409e8b27:
        *(undefined4 *)(plVar5 + 8) = *(undefined4 *)(lVar6 + 0xe0);
      }
      *(undefined4 *)((longlong)plVar5 + 0x44) = 0x33;
      *(undefined4 *)(plVar5 + 9) = *(undefined4 *)(lVar6 + 0xe0);
    }
  }
  (**(code **)(*plVar5 + 0x128))(plVar5);
code_r0x0001409e8b93:
  FUN_14155763c(unaff_RBP + 0x4c,0x20,5,&UNK_1400670e0);
  FUN_140070d10(unaff_RBP + 6);
  FUN_14155763c(unaff_RBP + 0x30,0x20,7,&UNK_1400670e0);
  FUN_1415575d0(unaff_RBP[0x76] ^ (ulonglong)&stack0x00000000);
  return;
}

