# 关在笼子里的动物需要放牧吗？

**驯服的牛、马、绵羊和山羊关进笼子后仍会饿。** 它们在笼中无法自行吃草。如果矮人能及时送食，就可以不放牧。长期饲养时，最稳妥的办法是让它们出笼，在有活草或洞穴苔藓的牧场里活动。

| 要塞模式下的情况 | 饲养建议 |
| --- | --- |
| 笼子陷阱捕获、仍属野生的普通食草动物 | 通常可以继续关笼。开始驯养后要重新考虑食物来源。 |
| 已驯服，界面显示「食草动物：需要牧场」 | 关笼或运输期间饥饿仍会累积。长期没有草吃也没人喂，最终会饿死。 |
| 放在建造好的笼子里 | 可由开启「动物护理」劳动的矮人送食。需要有合适的食物、可达的路线和能接活的矮人。 |
| 笼子作为物品存放在堆放区 | 不宜依赖自动送食。Wiki 对此有明确警告，程序中能确认的条件见下文。 |
| 狗、猫、猪等没有放牧需求的普通家畜 | 无须为了防止饥饿而安排放牧。 |

**只把笼子放在草地上，动物仍然吃不到草。** [牧场条目](https://www.dwarffortresswiki.org/index.php/Pasture) 还提到，若存放笼子的堆放区与目标牧场重叠，游戏可能判定动物已经在牧场内，因而不安排出笼。给这类动物分配不覆盖笼子所在格的牧场更稳妥。

## 关笼后，哪些行为还在继续？

在[单位调度分支](../data/extracted/caged-grazers/hunger-and-grazing.asm#L6)中，游戏读取 `unit.flags1` 的第 25 位 `caged`。置位时仍调用生理更新函数 `0x1370D90`，随后跳过普通行动选择。因此，关笼会让动物失去自行吃草的机会，饥饿计时仍可继续。

[生理更新](../data/extracted/caged-grazers/caged-grazers-ghidra.c#L119)先判断单位归属和状态。对通常没有 `CAN_LEARN` 的家畜，还会查询 `GRAZER`。普通野生动物既没有 `tame` 标记，又不属于要塞文明，通常会跳过饥饿累积。[归属判断](../data/extracted/caged-grazers/caged-grazers-ghidra.c#L43)和[进食能力判断](../data/extracted/caged-grazers/caged-grazers-ghidra.c#L93)还涉及阵营、`NO_EAT` 和其他状态。这些结论限于普通动物，不能直接套用到智慧囚犯或带特殊设定的生物。

| 饥饿计时器的值 | 相关行为 |
| ---: | --- |
| 10,000 | [自行吃草](../data/extracted/caged-grazers/hunger-and-grazing.asm#L74)的条件之一。成功时扣减地块草量和动物的饥饿值。 |
| 50,000 | 笼中动物在没有更优先的饮水需求时，可进入[请求食物](../data/extracted/caged-grazers/caged-grazers-ghidra.c#L331)分支。 |
| 75,000 | [宠物主人](../data/extracted/caged-grazers/feeding.asm#L263)可为自己的宠物选择送食行动。 |
| 100,000 | 要塞模式进入[额外消耗储脂的分支](../data/extracted/caged-grazers/hunger-and-grazing.asm#L285)。此时若已无储脂，就进入饥饿死亡处理。 |

这些数值是不同分支使用的门槛。游戏还会周期性调整饥饿值，食物的饱腹量和动物的储脂也会影响结果，因此不能据此给出固定的安全关笼天数。

## 矮人怎样给笼中动物送食？

1. 游戏遍历[关笼或拴系的单位](../data/extracted/caged-grazers/feeding.asm#L6)，通过 `CONTAINED_IN_ITEM` 找到笼子。取得有效位置后，才会继续处理饥渴、请求冷却和已有任务。
2. 普通送食任务 `GiveFood` 用 `UNIT_FOODRECEIVER` 保存接收者。[分配工作时](../data/extracted/caged-grazers/feeding.asm#L205)，游戏考虑路线、劳动权限和主人关系。普通动物对应 `ANIMALCARE`，即「动物护理」。
3. [普通送食和宠物送食](../data/extracted/caged-grazers/feeding.asm#L305)共用一段执行逻辑。矮人取到食物并靠近接收者后，调用[进食函数](../data/extracted/caged-grazers/caged-grazers-ghidra.c#L640)扣减饥饿值。任务排进队列时，动物仍可能挨饿。

### 仓库里的笼子能得到喂食吗？

[动物护理员条目](https://new.dwarffortresswiki.org/index.php/Animal_caretaker)写明，矮人会喂建造好的笼子里的动物，不会喂堆放区里尚未安装的笼子中的动物。[食草动物条目](https://www.dwarffortresswiki.org/index.php/Grazing)也将照料员和宠物主人列为食物来源。[捕获生物条目](https://www.dwarffortresswiki.org/index.php/Captured_creatures)则提醒，驯养的食草动物长期关笼有饿死的风险，野生动物通常可以一直关着。

本机程序的[位置查询](../data/extracted/caged-grazers/caged-grazers-ghidra.c#L526)会沿容器或携带者取坐标。在所追踪的请求、派工和执行分支中，未找到直接要求笼子设置 `item.flags.in_building` 的条件。创建任务前还有其他判断，无法仅凭这些代码确认堆放区内的动物一定能得到喂食。此次未在游戏中观察两种笼子的实际送食结果。

## 资料来源与读法

分析对象为本机 Steam 安装的 Windows x64 `Dwarf Fortress.exe`。文件 SHA-256 为 `c96dc70f29d7dbeca8956694c94a59cb82606cb651b33ed235b6145fe4141deb`。文中地址为 RVA，加上 PE 首选基址 `0x140000000` 可对应到汇编左侧的静态地址。

- [Ghidra 反编译摘录](../data/extracted/caged-grazers/caged-grazers-ghidra.c)保留关键分支，中文注释由分析者添加。参数和变量类型由工具推断，调用参数以汇编为准。
- [饥饿与放牧汇编](../data/extracted/caged-grazers/hunger-and-grazing.asm)和[送食汇编](../data/extracted/caged-grazers/feeding.asm)保留指令地址、调用目标及跳转表说明。
- [单位布局](../src/native_history_layouts.inc)中，`flags1`、`hunger_timer` 和 `stored_fat` 的字节偏移分别为 `0x110`、`0x988` 和 `0x9A0`。字段与枚举含义参照 [单位标记](../data/upstream/df-structures/df.unit.xml#L1355)、[物种标记](../data/upstream/df-structures/df.creature.xml#L918)、[任务](../data/upstream/df-structures/df.job.xml#L1058)、[劳动](../data/upstream/df-structures/df.d_basics.xml#L11227)和[对象引用](../data/upstream/df-structures/df.reference.xml#L96)。
