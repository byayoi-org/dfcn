/* Actual Ghidra decompilation; Steam	music-name	0x1409e6028	0x1409e60e4	0x1409e68f8 */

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
    supplier_0x140067130(unaff_RBP + 0x24);
    in_stack_00000040._2_2_ = 0x4a;
    supplier_0x140071c60(unaff_RBP + 0x24,(longlong)&stack0x00000040 + 2);
    uVar3 = FUN_1401fd1c0(&DAT_14250fbf0,*(longlong *)(unaff_RBP[-0xb] + 8) + 0x3b0);
    FUN_1414e3a00(0x1423f3970,unaff_R14 + 2,0x2d,uVar3,unaff_RBP + 0x24);
    FUN_140070de0(unaff_RBP + 0x24);
  }
  else {
    uVar3 = FUN_1401fd1c0(&DAT_14250fbf0,*(longlong *)(unaff_RBP[-0xb] + 8) + 0x3b0);
    FUN_1414e3a00(0x1423f3970,unaff_R14 + 2,0x2d,uVar3,lVar1);
  }
  lVar1 = *unaff_RBP;
  if (lVar1 == 0) goto code_r0x0001409e6256;
  plVar5 = (longlong *)FUN_14090ecd0();
  *(undefined4 *)(plVar5 + 1) = uRam0000000142167754;
  *(undefined4 *)((longlong)plVar5 + 0xc) = uRam00000001423aa348;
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
  if (iRam00000001418be238 == 1) {
    lVar6 = func_0x000140076b10(0x1424075f8,*(undefined4 *)(lVar1 + 0xdc));
    if (lVar6 == 0) goto code_r0x0001409e6196;
    cVar2 = func_0x0001400735c0(lVar6 + 0x58,0);
    if (cVar2 == '\0') goto code_r0x0001409e6196;
    func_0x0001400fcf20(plVar5 + 2,0);
  }
  else {
code_r0x0001409e6196:
    lVar6 = unaff_RBP[0xd];
    if (lVar6 == 0) {
      iVar4 = FUN_140073560(5);
      if (iVar4 == 0) {
        cVar2 = func_0x000140073e80(0x14250eec8,*(undefined2 *)(lVar1 + 2),
                                    *(undefined2 *)(lVar1 + 4),0xf);
        if (cVar2 == '\0') {
          iVar4 = FUN_140073560();
          *(uint *)((longlong)plVar5 + 0x3c) = 0xd3 - (uint)(iVar4 != 0);
        }
      }
    }
    else {
      iVar4 = FUN_140073560(2);
      if (iVar4 == 0) {
        iVar4 = FUN_140073560(5);
        if (iVar4 == 0) {
          cVar2 = func_0x000140073e80(0x14250eec8,*(undefined2 *)(lVar1 + 2),
                                      *(undefined2 *)(lVar1 + 4),0xf);
          if (cVar2 == '\0') {
            *(undefined4 *)((longlong)plVar5 + 0x3c) = 0xd1;
            goto code_r0x0001409e61ea;
          }
        }
      }
      else {
        *(undefined4 *)((longlong)plVar5 + 0x3c) = 0xb5;
code_r0x0001409e61ea:
        *(undefined4 *)(plVar5 + 8) = *(undefined4 *)(lVar6 + 0xe0);
      }
      *(undefined4 *)((longlong)plVar5 + 0x44) = 0x33;
      *(undefined4 *)(plVar5 + 9) = *(undefined4 *)(lVar6 + 0xe0);
    }
  }
  (**(code **)(*plVar5 + 0x128))(plVar5);
code_r0x0001409e6256:
  FUN_14155311c(unaff_RBP + 0x4a,0x20,5,&UNK_140067150);
  FUN_140070d80(unaff_RBP + 6);
  FUN_14155311c(unaff_RBP + 0x2e,0x20,7,&UNK_140067150);
  FUN_1415530b0(unaff_RBP[0x74] ^ (ulonglong)&stack0x00000000);
  return;
}
