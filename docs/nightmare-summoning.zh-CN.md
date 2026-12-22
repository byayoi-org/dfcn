# 如何召唤梦魇？

**冒险模式下，读到带有「召唤梦魇」的生死秘密后，按 `Shift+X` 打开能力菜单，选择「召唤梦魇」（Summon nightmare）。** 施法者附近会短暂出现一只梦魇。这个动作不需要尸体、祭坛或夜晚。要塞模式由掌握该能力的单位自行决定何时施放。

**学会「活化尸体」不保证学会「召唤梦魇」。** 世界生成时，游戏会为每份生死秘密单独决定附带哪些能力。

## 冒险模式怎么学？

1. 创建冒险者时把[阅读技能](https://www.dwarffortresswiki.org/index.php/Reader)至少点到新手（Novice）。普通能学习、能说话的凡人符合原版生死秘密的目标要求。
2. 去死灵法师塔找刻有生死秘密的[石板](https://www.dwarffortresswiki.org/index.php/Slabs)，或找传授秘密的[书籍](https://www.dwarffortresswiki.org/index.php/Book)。描述中说作品讲述「生死秘密」才有用。只记述某人「学会生死秘密」的作品不会传授能力。冒险者可能要读完才能看到内容介绍。
3. 按 `g` 拾取，用 `Shift+I` 打开物品交互菜单，选择石板或书并阅读。再用 `Shift+X` 查看能力。这里采用游戏默认键位。
4. 如果只看到「召唤夜妖」（Summon bogeymen），继续寻找**另一份秘密**。两种召唤共用图标和施法描述，辨别时以[动作名称](../data/runtime/local-overrides.tsv#L471)为准。

**换书有用吗？** 取决于书里记录的是哪份秘密。[学习分支](../data/extracted/nightmare-summoning/secrets.asm#L135)按交互 ID 查询[已知秘密](../data/upstream/df-structures/df.history_figure.xml#L352)。[找到相同 ID](../data/extracted/nightmare-summoning/nightmare-summoning-ghidra.c#L151)就跳过该项。重读或换一本抄本都不会重新抽取能力。不同 ID 的秘密可以分别学习，即使它们显示的名称相同。可以在传说模式追查不同石板的来源，再到相关的塔寻找书籍。不同的塔也可能流传同一份秘密。

## 要塞模式能主动召唤吗？

要塞中可以接纳已掌握能力的死灵法师，也可以通过贸易或袭击死灵法师塔取得书籍，放到图书馆供居民阅读。[死灵法师条目](https://dwarffortresswiki.org/index.php/Necromancy)介绍了居民学习秘密的途径和战斗时复活死者的风险。让死灵法师参战时，附近的敌人尸体也可能被复活。

玩家不能指定某个矮人立即施放这一招。原版召唤没有设置使用场景提示，[自动施法的场景筛选](../data/extracted/nightmare-summoning/summoning.asm#L171)允许战斗、逃跑等情形继续，排除和平和社交情形。可对照[场景枚举](../data/upstream/df-structures/df.unit.xml#L1244)。单位还要通过[等待时间和能力选择](../data/extracted/nightmare-summoning/nightmare-summoning-ghidra.c#L314)等判断，遇敌不保证召唤。

若只想看本世界生成的梦魇，可以在竞技场直接放置。[梦魇条目](https://dwarffortresswiki.org/index.php/Nightmare)也提到它们存续时间很短，有时会与召唤者手下的亡灵交战。

## 新建世界时怎样提高机会？

| 高级世界生成选项 | 建议 | 作用 |
| --- | --- | --- |
| [允许死灵法师召唤物](../data/runtime/local-overrides.tsv#L4558) | 开启 | 允许生死秘密附带召唤能力。 |
| [梦魇种类数量](../data/runtime/local-overrides.tsv#L3977) | 大于 0 | 生成可供选择的梦魇种类。增加种类只会丰富候选，脚本在选择召唤能力时只判断是否大于 0。 |
| [秘密种类数量](../data/runtime/local-overrides.tsv#L4534) | 大于 0，可适当调高 | 增加生成不同秘密的机会。不能保证相应石板或书籍会流传下来。 |
| [夜魔种类数量](../data/runtime/local-overrides.tsv#L3976) | 可选设为 0 | 关闭夜魔（bogeyman）生成。只要还有梦魇，抽到召唤的生死秘密就会带梦魇。这个选择会影响整个世界的夜魔种类。 |

游戏把[世界参数](../data/upstream/df-structures/df.region.xml#L125)传给 [Lua 生成器](../data/extracted/nightmare-summoning/nightmare-summoning-ghidra.c#L11)。生成每份生死秘密时，实验、召唤和食尸鬼三个选项各自以 1/3 的概率开启。如果三项全落空，脚本再随机选一项。随后才应用各项世界开关和生物种类限制。

**在已经抽中并允许召唤，且夜魔和梦魇都存在的前提下**，脚本有 10% 的概率同时保留两种召唤，其余情况平分。结果为仅梦魇 45%、仅夜魔 45%、两者都有 10%。所以这类秘密中有 55% 包含梦魇。这个比例不能用来预测随手捡到一本书就学会召唤梦魇的概率。

还有一个容易误判的地方。生成器可以单独写出 `SECRET_SUMMON_N_<编号>` 的效果定义。只有该秘密通过 `CE_CAN_DO_INTERACTION` 引用了它，学习时才会得到「召唤梦魇」。

## 死亡神和恶魔有什么关系？

原版生死秘密要求 `DEATH`（死亡）领域，带召唤时追加 `NIGHTMARES`（噩梦）。[生成神祇时](../data/extracted/nightmare-summoning/secrets.asm#L6)，游戏按领域[登记秘密和能力](../data/extracted/nightmare-summoning/nightmare-summoning-ghidra.c#L41)。[领域匹配函数](../data/extracted/nightmare-summoning/nightmare-summoning-ghidra.c#L77)会遍历秘密要求的每个领域，缺少其中任何一个就失败。因此，追查神授来源时优先找同时掌管死亡和噩梦的神祇。**这项判断针对秘密的来源，读者无须信奉该神。**

[梦魇条目](https://dwarffortresswiki.org/index.php/Nightmare)把恶魔召唤标为待确认。程序中确实有[筛选特殊恶魔并登记秘密](../data/extracted/nightmare-summoning/secrets.asm#L19)的分支，会用到 [HAS_ANY_UNIQUE_DEMON](../data/upstream/df-structures/df.creature.xml#L1441)、学习能力和领域匹配。这里能确认的是符合条件的恶魔有途径获得能力，无法由此断定某个恶魔实际会在战斗中施放。

## 施法后游戏做了什么？

| 阶段 | 原版参数及程序行为 |
| --- | --- |
| 确定位置 | `RANDOM_NEARBY_LOCATION:A:5` 的[距离参数](../data/extracted/nightmare-summoning/nightmare-summoning-ghidra.c#L455)为 5。游戏从施法者位置[逐层搜索](../data/extracted/nightmare-summoning/nightmare-summoning-ghidra.c#L257)，无下一层时会提前结束，落点不保证恰好相隔五格。 |
| 执行召唤 | [冒险者](../data/extracted/nightmare-summoning/summoning.asm#L153)和[自动施法的单位](../data/extracted/nightmare-summoning/summoning.asm#L265)都把坐标传给 `0x140633090`，执行 [SUMMON_UNIT](../data/upstream/df-structures/df.interaction.xml#L234)。 |
| 选择生物 | [标志解析](../data/extracted/nightmare-summoning/summoning.asm#L35)将 [NIGHT_CREATURE_NIGHTMARE](../data/upstream/df-structures/df.creature.xml#L997) 解析为 176。共用函数[按标志筛选并创建一个单位](../data/extracted/nightmare-summoning/nightmare-summoning-ghidra.c#L394)。 |
| 存续时间 | `IE_TIME_RANGE:200:300` 使程序在 200 至 300 之间取随机值，包含两端，并[写入](../data/extracted/nightmare-summoning/summoning.asm#L308)新单位的[消失倒计时](../data/upstream/df-structures/df.unit.xml#L2697)。 |
| 再次施法 | 梦魇的 `WAIT_PERIOD` 为 12000，夜妖为 100。这是能力的等待参数，与召唤物的存续时间分开计算。[交互参数说明](https://dwarffortresswiki.org/index.php/Interaction_token)提示两种模式的计时有差异。 |

## 资料来源与读法

分析对象为 Steam Windows x64 的 `Dwarf Fortress.exe`，SHA-256 为 `c96dc70f29d7dbeca8956694c94a59cb82606cb651b33ed235b6145fe4141deb`。文中函数地址为静态虚拟地址。汇编分段标题用 RVA，加上基址 `0x140000000` 可得到指令左侧的地址。

- [Ghidra 反编译摘录](../data/extracted/nightmare-summoning/nightmare-summoning-ghidra.c)保留关键分支，变量、参数与类型由工具推断。部分调用未显示全部实参，可对照[秘密来源与学习汇编](../data/extracted/nightmare-summoning/secrets.asm)和[召唤执行汇编](../data/extracted/nightmare-summoning/summoning.asm)。
- `interaction_source_secretst` 的虚表位于 `0x1417138c8`。偏移 `+0x38` 的槽位指向 `0x140c777e0`，对应 [sphere_match_all](../data/upstream/df-structures/df.interaction.xml#L48)。对照字段包括[来源领域](../data/upstream/df-structures/df.interaction.xml#L78)、[可用交互](../data/upstream/df-structures/df.history_figure.xml#L404)和[召唤效果](../data/upstream/df-structures/df.interaction.xml#L337)。
- 游戏安装目录下的 `data/init/generators.lua` 第 497–500、654–664 行分别生成梦魇和秘密。`data/init/interface.txt` 第 1249–1250、1291–1292 行给出能力和物品交互的默认键位。
- 在游戏的 `data/vanilla/vanilla_procedural/scripts/generators/` 目录中，`interactions/secret.lua` 第 104–139 行决定能力组合、领域和学习条件，第 171–172、188–209 行授予召唤能力，第 241–269 行定义召唤效果。`creatures.lua` 第 958–982 行生成梦魇并写入对应标志。

以上依据是原版生成脚本、程序静态分析和 Wiki。未读取具体存档，也未在游戏中实测召唤。
