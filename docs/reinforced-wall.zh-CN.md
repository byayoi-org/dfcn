# 加固城墙的选材、抗冲车能力与价值

**只防冲车时，用便宜的金属锭就能获得相同的加固效果。** 对全新、非神器、没有同时受到其他伤害的建材，冲车反复有效命中同一格，普通墙在第 4 次破坏，加固墙在第 17 次破坏。生物持械直接拆墙时，程序会随机击中一件建材，材质和物品体积都可能改变结果。

[下载加固城墙材料强度与价值计算表（Excel，约 20 MB）](../outputs/01a2a223-e7b0-78b3-a2dd-2e87d15eb92e/加固城墙材料强度与价值.xlsx?raw=true)

## 一格墙用哪些材料？

[建造需求](../data/extracted/reinforced-wall/reinforced-wall-ghidra.c#L11)分为两组，第一组取两件可用建材，第二组取一根金属锭。[多格建造](../data/extracted/reinforced-wall/reinforced-wall-ghidra.c#L40)按格数分别乘以 2 和 1。[分配物品的循环](../data/extracted/reinforced-wall/reinforced-wall-ghidra.c#L53)按勾选项计数，两件墙材可以不同。实际可用物品还受库存、经济石材设置和世界生成结果影响。

[竣工时](../data/extracted/reinforced-wall/reinforced-wall-ghidra.c#L131)，程序逆序遍历建材清单，三件物品都留在墙内。

1. 如果有多根金属锭，取**冲击屈服值最高**的一根作为加固锭。程序只在[严格大于现有最大值](../data/extracted/reinforced-wall/materials-and-value.asm#L6)时改选，并列取先读到的一根。金属砌块不参加锭的比较。
2. 跳过选出的加固锭，下一轮从头读到的第一件是主材。剩下的一件仍会受击。
3. [墙格记录](../data/extracted/reinforced-wall/materials-and-value.asm#L83)将主材写入 `+0x0A / +0x0C`，加固材写入 `+0x14 / +0x18`，并设置 `+0x10` 的 `0x04` 位。[显示墙名](../data/extracted/reinforced-wall/reinforced-wall-ghidra.c#L247)时会比较两组材料，名称无法完整反映三件用料。

计算表「选材计算」页中，A、B 是两件墙材，C 是额外的金属锭。默认读取顺序为 C、A、B。混搭时可切换顺序观察主材变化，界面点选顺序不能直接确定程序读取顺序。

## 能挨几次冲车？

[冲车命中分支](../data/extracted/reinforced-wall/wear.asm#L6)遍历同一格中标志为 `0x400` 的建材，每件分别增加固定磨损。只要仍有一件存活，本次就跳过拆墙。此处只判断加固位。

| 墙型 | 每件每次增加磨损 | 进入一级 | 进入二级 | 进入三级 | 触发破坏 |
| --- | ---: | ---: | ---: | ---: | ---: |
| 普通墙 | 1,000,000 | 1 | 2 | 3 | 4 |
| 加固墙 | 200,000 | 5 | 9 | 13 | 17 |

[磨损计数](../data/extracted/reinforced-wall/wear.asm#L229)每满 806,400 点扣除一级所需点数，余量保留。已到三级后再次跨过阈值便进入[破坏分支](../data/extracted/reinforced-wall/reinforced-wall-ghidra.c#L329)。从完好到破坏累计需要 `4 × 806,400 = 3,225,600` 点。除以每次增加的点数并向上取整，就得到表中最后一列。神器标志 `0x40000` 会跳过这条磨损路径。

## 生物直接拆墙怎么算？

直接拆墙会[收集同格埋入物并随机选一件](../data/extracted/reinforced-wall/reinforced-wall-ghidra.c#L353)。加固墙将算出的正磨损[整除 2，最低为 1](../data/extracted/reinforced-wall/wear.asm#L79)。被选中的那件破损后，程序便可[调用拆墙函数](../data/extracted/reinforced-wall/wear.asm#L181)。

| 材料 | 冲击屈服（kPa） | 剪切屈服（kPa） | 价值倍率 |
| --- | ---: | ---: | ---: |
| 橡木 | 10,000 | 40,000 | 1 |
| 花岗岩 | 120,000 | 15,000 | 1 |
| 黑曜石 | 1,000,000 | 35,000 | 3 |
| 铜 | 245,000 | 70,000 | 2 |
| 铁 | 542,500 | 155,000 | 10 |
| 青铜 | 602,000 | 172,000 | 5 |
| 钢 | 1,505,000 | 430,000 | 30 |
| 精金 | 5,000,000 | 5,000,000 | 300 |

三件物品的屈服值不能相加。「武器直击」页把普通持械攻击的入射动量、体积、有效刃口、穿透、攻击者当前体表面积、伤害系数和倒地状态作为输入。默认值仅用于演示。

- [接触计算](../data/extracted/reinforced-wall/reinforced-wall-ghidra.c#L556)先处理剪切，未完全贯穿时再处理冲击。武器体积小于受击物品时还会计算局部冲击。[单件体积](../data/extracted/reinforced-wall/materials-and-value.asm#L151)中，巨石为 10,000，原木为 5,000，锭和块均为 600。
- [接触磨损](../data/extracted/reinforced-wall/wear.asm#L268)取剪切和冲击的断裂变形量乘 40、破坏率点乘 10,000 后的最大值，单项上限为 806,400。
- [附加应力](../data/extracted/reinforced-wall/reinforced-wall-ghidra.c#L992)采用当前体表面积与入射动量中的较大者乘 100，分别与压缩、拉伸、扭转和弯曲的门槛比较。取这四项和接触磨损的最大值。
- [结算](../data/extracted/reinforced-wall/wear.asm#L347)先把结果限制在 1,000 到 100,000，再乘伤害百分数并整除 100。攻击者倒地时再整除 10，下限为 1。返回后才计算加固折半。

假设三件均为全新普通建材，每次攻击条件固定，始终只击中某一件需要的次数分别为 A、B、C。最早破墙需要 `min(A, B, C)` 次，最迟为 `A + B + C − 2` 次。后一种情形是三件都恰好差一击破损，下一击无论落到哪件都会破墙。实际战斗中目标和攻击动作都会变化。

## 建材总价和房间计分

[单件基础价值](../data/extracted/reinforced-wall/reinforced-wall-ghidra.c#L1137)等于物品基础价乘材料价值倍率。巨石和原木取 3，锭和各类块取 5。三件基础价值相加得到每格用料总价，不含交易、装饰和已有磨损的调整。

[房间计分](../data/extracted/reinforced-wall/reinforced-wall-ghidra.c#L1185)只读取[主材](../data/extracted/reinforced-wall/reinforced-wall-ghidra.c#L1166)。计入房间的完整、未雕刻人工墙格，基础贡献为 `9 × 主材价值倍率`。[墙形判断](../data/extracted/reinforced-wall/materials-and-value.asm#L200)返回 0，代入 `(返回值 XOR 1) × 4 + 5` 得到 9。若居住者材料偏好匹配，相关房间路径会再加一次该格贡献。[区域计分](../data/extracted/reinforced-wall/reinforced-wall-ghidra.c#L1251)也使用主材倍率。

| 每格用料 | 三件建材总价 | 房间基础分 | 加固墙冲车破坏命中数 |
| --- | ---: | ---: | ---: |
| 两块花岗岩石块和一根铜锭 | 5 + 5 + 10 = 20 | 9 | 17 |
| 两块花岗岩石块和一根钢锭 | 5 + 5 + 150 = 160 | 9 | 17 |
| 两块黑曜石石块和一根钢锭 | 15 + 15 + 150 = 180 | 27 | 17 |

## 计算表范围与资料来源

- 「材料参数」收录 26 种固定金属、83 种岩石和矿物、70 种木材、3 种陶瓷、2 族生成材料，另列 3 种没有相应建材形态的灰泥和釉料。六种受力方式各列屈服、断裂和原始应变。「生成材料」列出同族名称。
- 「建材形态」按锭、块、巨石、原木等拆成 365 项。「同材加固」有 10,220 种搭配，已包含在「全部组合」中。后者把允许重复的两件墙材按无序配对列成 66,795 行，N 列起是 28 种加固选项，共 1,870,260 个理论报价。交换两件墙材不会改变总价。基岩等不可常规取得的物品已标注。
- 参数来自游戏的 `data/vanilla/` 下的 `vanilla_materials/objects/`、`vanilla_plants/objects/`，以及 `vanilla_procedural/scripts/generators/` 下的 `divine.lua` 和 `materials.lua`。按材料模板继承后应用单项覆盖。标准银使用的 [BENDING_ELASTICITY 与 BENDING_STRAIN_AT_YIELD](../data/extracted/reinforced-wall/materials-and-value.asm#L101)写入同一字段。
- 分析对象为 Steam Windows x64 的 `Dwarf Fortress.exe`，映像基址为 `0x140000000`。[Ghidra 反编译摘录](../data/extracted/reinforced-wall/reinforced-wall-ghidra.c)中的类型和参数为工具推断，寄存器与返回值可查[材料和价值汇编](../data/extracted/reinforced-wall/materials-and-value.asm)及[磨损汇编](../data/extracted/reinforced-wall/wear.asm)。四类物品共用虚表槽 `+0x3D8`、`+0x3E0`、`+0x3E8`，分别指向 `0x141396A70`、`0x141396840`、`0x141396860`。

以上次数和价值由程序分支及原版数据推算。未读取具体世界存档，未在游戏内实测围攻。
