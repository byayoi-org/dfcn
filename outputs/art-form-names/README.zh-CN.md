# 诗歌形式、音乐形式、舞蹈形式的名字从哪里来

**三类形式共用一种拼法，但不固定使用同一批词。** 游戏先根据题材或关联人物确定领域（sphere），再由领域选词组（SYMBOL），最后从各组保留下来的词条（WORD）抽取有资格放在相应位置的词形。普通英文名的格式是 **The [A1] [A2] [H-]N [of Q]**。除了中心名词 N，还必须有形容词 A 或 of 补语 Q，或者两者都有。

[直接读默认词表](默认词表.md) · [默认词形和四语词根](default-slots.tsv) · [诗歌题材](poetic-subjects.tsv) · [130 个领域](spheres.tsv) · [按领域查词形](sphere-slots.tsv) · [全词典](words.tsv) · [截图十行](screenshot.tsv)

截图前 3 行是诗歌形式，接下来的 7 行是音乐形式，没有舞蹈形式。最后黄色标签「诗」指一件作品，**不属于这套命名规则**。本机知识列表在 [0x140170611](pe/entry.asm) 按种类分派，14、15、16 读取各自形式对象偏移 +0x08 的结构化名称，分别在 0x14017082d、0x1401708b6、0x14017093f 调用英文格式化；17 从作品对象复制标题字符串。两种数据虽都在 +0x08，类型不同。三种形式的生成过程都没有套用 `text_book_art.txt` 或 `text_book_instruction.txt`。

## 一、默认池有多大

| 形式 | 名称类型 | 默认领域 | 包含组 | 合并 → 剔除后 WORD | N | A | H | Q |
|---|---:|---|---|---:|---:|---:|---:|---:|
| 诗歌 | 44 | POETRY 85 | FLOWERY + THOUGHT | 162 → **139** | 144 | 72 | 76 | 146 |
| 音乐 | 45 | MUSIC 74 | FLOWERY + MUSIC | 136 → **107** | 109 | 59 | 56 | 110 |
| 舞蹈 | 46 | DANCE 17 | FLOWERY + DANCE | 127 → **104** | 97 | 63 | 54 | 100 |

右四列是抽签位置数，不是词条数。例如 BELL 一条可给 N 两张签（bell、bells），给 Q 一张签（bells）。**三类默认池合并去重 152 条，其中 96 条三者共有。** 按形式、槽位、WORD、词性分别展开有 1,086 行。A1、A2 共用同一份 A 表。

- 仅诗歌有 38 条，含 ORB、TOME、SCHOLAR、LEARN 等。原版没有名为 POETRY 的 SYMBOL；POETRY 是领域名。
- 仅音乐有 10 条：BELL、CHANT、DRUM、DRUM VERB、PHRASE、RHYME、RING_SOUND、TONE、TRUMPET、VERSE。DRUM 和 DRUM VERB 是两个不同的 WORD。
- 仅舞蹈有 DANCE、TROT 两条；TROT 在普通槽中只能以 **trotting** 作 Q。
- 仅诗歌和舞蹈共有 LACONIC、QUIESCENT、RETICENT、SATURNINE、TACITURN，五者都被音乐的 SILENCE 排除项挡住。仅音乐和舞蹈共有 RHYTHM。只在诗歌和音乐共有、舞蹈没有的为零。

这些「仅有」都只比较三个默认池。POEM、POET、POETRY 本身也在 FLOWERY 组，名字含 Poet 并不能证明它是诗歌形式。默认音乐也不一定出现乐器，默认舞蹈不一定出现动作词。

## 二、何时不用默认池

### 诗歌：从全诗、每节、每行共同收集

[题材反编译](pe/poetic-topics.c)和[原始指令](pe/poetic-topics.asm)显示：先看形式的 subject/target（+0xd4/+0xd8），再逐节看 section subject/target（+0x184/+0x188）及其行题材、对应目标两个向量（+0xf8/+0x110）。三层规则相同，**累加而非覆盖**。某层不添加领域时继续处理其他层；所有层都没得到任何领域，才在 0x1409ede51 加入 POETRY。题材有有效贡献时不自动再加 POETRY。

| 题材 ID | 题材 | 加入的领域 | 仅这一题材贡献时的词数 |
|---|---|---|---:|
| −1、0–4 | 无、往事、时事、未来、新近去世的人、新近退休的人 | 不加 | — |
| 5 | 宗教 | WISDOM 127 | 41 |
| 6、7 | 特定地点、特定野外地区 | 不加 | — |
| 8 | 自然 | NATURE 75 | 165 |
| 9 | 恋人 | LOVE 60 | 117 |
| 10 | 家庭 | CHILDREN 11 + FAMILY 30 | 226 |
| 11 | 酒饮 | DANCE 17 + FESTIVALS 34 + GAMES 43 | 330 |
| 12 | 旅程 | TRAVELERS 113 | 17 |
| 13 | 战争 | WAR 122 | 258 |
| 14 | 狩猎 | HUNTING 48 | 202 |
| 15 | 采矿 | METALS 66 + MINERALS 67 | 30 |
| 16 | 死亡 | DEATH 21 | 18 |
| 17 | 不朽 | REBIRTH 89 + YOUTH 129 | 111 |
| 18 | 某人的性格 | 不加 | — |
| 19 | 指定历史人物 | 按目标 ID 找人物，加入其资料中的全部领域；无资料就不加 | 取决于人物 |
| 20 | 指定概念 | 目标不为 −1 时直接加入这个领域编号 | 取决于目标 |

三张分派表的起点分别为 0x1409ee23c、0x1409ee27c、0x1409ee2bc，输入为题材编号减 5，无符号结果大于 15 就跳过。见[每个题材的三处落点](poetic-subjects.tsv)与[单独使用固定题材时的全部词形](poetic-slots.tsv)。

**风格不是这里的取词开关。** 在创建阶段，诗歌的崇拜目标可以先影响题材。例如 0x1409e9556 起，如果已有崇拜目标，可选取其一个领域作为概念，也可将人物本身作为题材。风格则另行产生；0x1409ea674 写入风格 +0xd0，0x1409ea697 和 0x1409ea6a2 写入题材和目标。命名时不按 Ribald 等风格直接换组。宗教题材 5 也不能与人物题材 19 或概念题材 20 混同。

### 音乐：看用途和崇拜目标

[0x1409e2c43 起](pe/entry.asm)读取用途 +0x118。只有 **Devotion（2，奉献）** 且 +0x11c 的目标 ID 不是 −1 才查历史人物，再沿人物 +0x130 的指针及其首指针取领域资料。拿到资料时，使用其领域向量代替 MUSIC。否则走[默认分支](pe/music-name.c)，传入单个 MUSIC 74。娱乐、纪念、军乐不直接改用其他领域；军乐不会仅因用途就使用 WAR。关联诗体、音阶、乐器和节奏也不是此处直接抽词的依据。

### 舞蹈：先看故事人物，再看神圣舞蹈的伴奏

1. [0x1409dcffc 起](pe/entry.asm)先看舞蹈本身演绎的故事人物 +0xe0。不是 −1 就直接查此人。即便 ID 查找失败，也不再改查伴奏。
2. 只有这个 ID 为 −1、场合 +0x88 是 **Sacred（0，神圣）**、+0x80 指向有效的音乐形式，才看该音乐是否为 Devotion 且有崇拜目标。满足才改用该目标人物。这里取的是音乐形式的目标，不是乐曲作品的标题，也不复制音乐形式名。
3. 与音乐一样，拿到人物领域资料就用其向量；否则在[舞蹈默认分支](pe/dance-name.c)传入 DANCE 17。庆典、参与、社交、表演和战争场合本身均不直接指定别的领域。

**空向量和没有资料不同。** 诗歌最后看已收集的元素数；音乐、舞蹈在 0x1409e896c、0x1409e1d9b 检查的是指针。资料对象存在但领域向量为空，会传入空向量，而不是自动切回 MUSIC 或 DANCE。

## 三、从领域到可抽的词

以 [0x1414e7f20](pe/form-selector.asm) 为起点。三类名称类型经第一张跳表都跳到 0x1414e81d5，第四、第五实参同指向临时选择表。**N 和 A、H、Q 使用同一批 WORD**，不是从族群 MAIN 取修饰词、再从某个固定的中心词库补一个名词。

1. 逆序遍历领域向量。每个领域进入 [0x14076e250 的 130 项分派](pe/sphere-symbols.c)，得到包含和排除两组 SYMBOL 名，再由 [0x14076f540](pe/resolve-symbols.asm) 分别逆序解析成组编号，找不到的组跳过。分别合并去重。
2. 对所有输入领域，令 I 为包含组并集、X 为排除组并集。先取 **X − I** 作为有效排除组。即明确包含某组可解除对该组的排除。
3. [0x140d52010](pe/build-selector.c) 把 I 对应的 WORD 做并集；如果此时并集为空，改从全部 WORD 开始。再删除属于任一有效排除组的 WORD。这里只解除同名组的排除，**同一词条只要还命中另一个有效排除组，仍会删掉**。删除后不会再用全表补满。
4. [合并](pe/merge-words.c)按编号去重，[剔除](pe/cull-words.c)保留其余条目，随后[展开词形](pe/fill-slots.c)。某词同时位于多个包含组不会增加权重。同一词条可填某槽的不同词性则各占一个可抽位置。

通用排除组为 **DOMESTIC、SUBORDINATE、NEGATIVE、UGLY、NEGATOR、EVIL、DEATH、VIOLENT**。FOOD 领域少排 DOMESTIC；MUSIC 额外排 SILENCE；SILENCE 额外排 MUSIC。SONG 也包含 FLOWERY 和 MUSIC，但不额外排 SILENCE，故独用时是 112 个词条而非 107 个。

- MUSIC 的 19 个组内原词不全可用：HORN 命中 VIOLENT，HUM 命中 DOMESTIC，DIRGE 命中 DEATH 与 NEGATIVE。DANCE 组中 HOP_NOUN、HOP_VERB 都命中 DOMESTIC。[默认来源与剔除表](default-sources.tsv)列出三个原始并集的 180 个不同 WORD。
- WAR 显式包含 VIOLENT、LEADER、ASSERTIVE，因此可同时得到 eviscerator 和 rulers。ANGER 除 VIOLENT 外还属 NEGATIVE 等组，WAR 单独不能提供它，MISERY 单独也不行；WAR 和 MISERY 合用则可以。**不能先求每个领域的最终词表，再把它们合起来。**

### 「全部词表」的四个范围

| 范围 | WORD 数 | 如何取用 |
|---|---:|---|
| 三类默认池的并集 | 152 | [逐词](default-words.tsv) / [逐槽](default-slots.tsv) |
| 任一有效领域单独使用时，可入选词的并集 | 1,550 | [单领域逐槽表](sphere-slots.tsv)，按领域 ID 筛选。34,974 行含同一词在不同领域的重复出现。 |
| 允许任意非空有效领域组合的理论上限 | 1,677 | 比单领域多 [127 个需要组合的词](combined-only.tsv)，列有足以使其入选的一组领域，不表示世界里一定有这种人物。 |
| 无包含词时的全表及空槽退路 | 2,196 | [原版全部 WORD](words.tsv) 含九种英文词形和四语词根；[正常分槽表](slots.tsv) 共 7,177 个位置。 |

上限的依据：130 个有效领域总计可包含 53 个不同组，共 1,765 个不同源词。全部领域都排除 NEGATOR，且无领域明确包含它，所以其中 88 个词始终排除。其他可能的排除组均有领域能明确包含。余下 1,677 个 WORD 分别提供 N 1,933、A 653、H 1,053、Q 2,003 个位置。这是按选择器推导的范围，不是说会同时抽到所有领域。

若领域向量本身为空，既无包含也无排除，普通建表可使用 2,196 个 WORD 中的 2,195 个：BACK 只有本分支不用的前后复合资格。此时 N 2,442、A 849、H 1,228、Q 2,658。若传入越界领域号，领域分派不加包含组、仍进入通用排除分支；这不等同于没有领域。

## 四、拼名、重抽和显示

### 哪些位置可填哪些词形

| 记号 | 选择表池号 → 名称槽 | 可用条件 | 词性编号 |
|---|---|---|---|
| N 中心名词 | 2 → 5 | THE_NOUN_SING / THE_NOUN_PLUR | 0、1 |
| A1、A2 形容词 | 3 → 2、3 | ADJ 非空；不要求复合标记 | 2 |
| H 连字符前项 | 4 → 4 | THE_COMPOUND_NOUN_SING、THE_COMPOUND_NOUN_PLUR、THE_COMPOUND_ADJ、THE_COMPOUND_PREFIX | 0、1、2、3 |
| Q 的 of 补语 | 5 → 6 | OF_NOUN_SING / OF_NOUN_PLUR，或 VERB 的第五个词形非空 | 0、1、8 |

普通分支不用名称槽 0、1。一个英文名词有复数拼写不等于能在任意位置用复数。Q 的动名词不要求 STANDARD_VERB；后者给其他复合池添加动词词形，没有把所有分词放进这里的 A。默认 H 池没有前缀词，完整词典有 16 条 H 前缀资格。

在 `language_name` 内部，槽 i 的 WORD 编号位于 +0x40 + 4i，词性编号位于 +0x5c + 2i；语言、名称类型、有名标记分别位于 +0x6c、+0x70、+0x72。不要用选择表池号作为名称槽下标。

### 生成顺序

[第二张跳表](pe/switches.tsv)在 0x140aaf383 将 44、45、46 都导向 [0x140aaff57](pe/name-generate.asm)。以下 rand(n) 取 0 到 n−1：

~~~text
最多 100 轮：
    清空名称，设置语言、名称类型和有名标记
    N = 抽取(池2)
    m = rand(3)
    若 rand(50) != 0：m = rand(2)
    若 m 为 0 或 2：Q = 抽取(池5)
    若 m 为 1 或 2：
        A1 = 抽取(池3)
        若 rand(100) == 0：A2 = 抽取(池3)
    若 rand(100) == 0：H = 抽取(池4)
    若有两个形容词且 A1.dist < A2.dist：交换 A1、A2 的 WORD 和词性
    若 N 和 Q 同为复数名词，或已填位置之间有相同的 WORD 编号：重抽整名
    否则返回
耗尽轮次：保留末轮，即使仍有冲突
~~~

**三种模式**：只有 Q、只有 A、两者都有的单轮初始概率约为 149/300、149/300、1/150。已选 A 时另有约 1% 选 A2，任一模式都另有约 1% 选 H。H 不能代替 A 或 Q。由此得到以下 [10 种结构](patterns.tsv)：

| 修饰 | 不带 H | 带 H |
|---|---|---|
| Q | The N of Q | The H-N of Q |
| A | The A1 N | The A1 H-N |
| A + A | The A1 A2 N | The A1 A2 H-N |
| A + Q | The A1 N of Q | The A1 H-N of Q |
| A + A + Q | The A1 A2 N of Q | The A1 A2 H-N of Q |

- **顺序与重抽**：0x140aaf73e 比较两词的 +0x140，0x140aaf744 在第一个值大于等于第二个时跳过交换，故 ADJ_DIST **大值在前，同值保留抽取次序**。0x140aaf76b 起检查双复数和重复词，0x140aaf8aa 起减轮次。双复数只涉及 N 和 Q，不含 H 或动名词。重复依据是 WORD 编号，不是英文拼法或中文释义。
- **随机抽取**：[抽词函数](pe/pick-word.c)按该池的词条与词性配对下标选择，池长为 1 时直接取零号。设 [随机函数](pe/rng.c) 返回无符号字 u，M = 2,147,483,647，则 n ≥ 2 的常规缩放为 floor((u mod M) / (floor(M/n) + 1))。近似等概率，整数取整有微小偏差。
- **空池的另一种退路**：已经决定要填某槽、但该池大小为零时，独立从全体 WORD 和 0–8 九种词性中各抽一次，不重新检查词性许可或是否有拼写。单独使用 BALANCE、GAMES 或 LUCK 时 H 都为空，抽到 H 才会遇到这个问题。词性 4–7 分别是动词原形、三单、过去式、过去分词。若 H 对应英文为空，[格式化](pe/english-format.c)不显示该项和连字符，但其 WORD 仍参与去重。它与建表时「包含并集为空」的处理不同。
- **英文与族语**：英文从 [WORD 的指定词性](pe/english-word.asm)取词，用空格、连字符和 of 拼接。注意 awe-inspiring 自带连字符，不能把所有横线都当作 H。[族语](pe/native-format.c)用语言表中的 T_WORD，按 A1、A2、H、N 拼接词根，若有 Q，再空一格接 Q，不保留英文冠词、of 和数的变化。例如按矮人语，The Orb of Poets 是 Vabôk Olnen，这并不证明截图来自矮人文明。
- **语言选择**：先按文明指定的语言名[查找编号](pe/language.c)。编号为 −1 时从未标 GENERATED 的语言中最多取前 20 个候选随机选一个；无候选用编号 0。重抽时沿用已选的语言。
- **不同形式可以同名**：同一名字内部的去重，不是全世界的唯一性约束。[已有传说导出节选](legends.tsv)中，同一导出的诗歌形式 11 与 426 同为 The South Merchants，音乐形式 208 与 433 同为 The Festive Lyrics，舞蹈形式 20 与 315 同为 The Embraced Blossom。

### 默认池的组合规模

| 默认领域 | 单轮接受率 | 接受后 The A1 N | 接受后 The N of Q | 合格的不同英文拼写 |
|---|---:|---:|---:|---:|
| POETRY | 91.7701% | 52.7521% | 45.1440% | 4,557,002,585 |
| MUSIC | 90.5687% | 53.3713% | 44.5371% | 1,247,570,225 |
| DANCE | 91.7728% | 52.6429% | 45.2651% | 1,149,307,274 |

[按结构拆分的组合数及占比](pattern-counts.tsv)是组合推导，不是世界频率。对每个 WORD 最多选一个位置，记录 N、Q 的数和形容词距离；初抽顺序计两种，显示时不同距离只留一个顺序，等距离保留两个。诗歌 Q 的 LEARN 名词和动名词都写 learning，初抽算两张签，拼写算一种。各结构初始权重乘以合格排列比例，再在接受结果中归一化。概率忽略整数缩放的微小偏差和第 100 轮仍有冲突的尾项。三类词池有重叠，拼写数不能直接相加。

## 五、怎样读这张截图

下表是根据本次截图和词形规则提出的候选，**没有读取这张截图对应的原始名称记录**。中文往往丢失单复数，能由某个领域生成也不等于实际就选了该领域。详见[逐行拆解](screenshot.tsv)。

| 截图 | 可生成的英文例子 | 说明 |
|---|---|---|
| 诗人之球体 | The Orb of Poets | POET 作 Q 只能是 poets，因此 N 通常只能用 orb。 |
| 缕之风格 | The Style of Wisps | WISP 作 Q 只能是 wisps，排除双复数后剩 style。 |
| 统治者之开膛者 | The Eviscerator of Rulers | 默认诗歌池没有这对词。单独 WAR 就有两者，不要求有具体统治者的名字。 |
| 藏红花黄的论铃 | The Saffron of Bells | SAFFRON 可作 N，BELL 可作复数 Q。「论」有可能出自汉化二次解析，见下。 |
| 闪耀之游戏 | The Play of Sparkles | 默认音乐池中 play 来自 PLAY PERFORM，不是 PLAY FUN；另有动名词候选。 |
| 巨石的奢侈 | The Cyclopean Luxury / Luxuries | cyclopean 是形容词；不是取了巨人或地点的专名。 |
| 焦灼的争斗 | The Singed Strife / The Singed Combat | 若用这些词，默认 MUSIC 不够。CHAOS、NIGHTMARES、REVENGE、VALOR、WAR 都可以提供两词。 |
| 芬香的奇迹 | The Fragrant Wonder / Wonders | FRAGRANCE 和 WONDER_NOUN 都在 FLOWERY。 |
| 丝的香 | The Silken Incense / The Silky Incense | 两个形容词都可译为「丝」，中心词也可用 incenses。 |
| 鲜红的草地 | The Cardinal Meadow | CARDINAL_COLOR 是颜色；MEADOW 作 N 只准单数。 |

**「论铃」的具体线索。** 生成器允许 N = saffron、Q = bells，也允许 A = saffron、N = bell(s)。前一种更能解释多出来的「论」。项目 `src/character_knowledge.inc:209–213` 把形式交给 `src/dfcn.cpp:16519` 的 translate_creative_title，存在先尝试书名解析的路径。`data/runtime/book-title-patterns.tsv:160` 的 `The [ADJ] [NO_ART_NAME]` 可把 saffron 当形容词，加「的」；若余下的 `of Bells` 又按第 57 行 `Of [NAME]` 处理，就会变成「论铃」。短串递归见 `src/book_title_translation.inc:316–321`。这是可能的汉化解释，不是原版有「论」槽，也不能据截图断定命中了这一分支。

## 六、与 Wiki 的对应关系

- [Book](https://www.dwarffortresswiki.org/index.php/Codices) 区分作品题名文本和类似场所名的诗歌形式，提及 FLOWERY。当前程序进一步表明默认诗歌还包含 THOUGHT，且有题材时可完全不用 FLOWERY。
- [FLOWERY](https://www.dwarffortresswiki.org/index.php/Language_SYM.txt/Flowery) 提到粗俗诗体（Ribald）改用 DOMESTIC。此说不能当作必然规则。本机提取领域的代码只读题材及目标；[已有传说记录](legends.tsv)里编号 10 的 The Lyric of Satin 就是 Ribald，LYRIC、SATIN 都不在 DOMESTIC。家庭、酒饮等题材则确实能引入 DOMESTIC。
- [MUSIC](https://www.dwarffortresswiki.org/index.php/Language_SYM.txt/Music)列出组成员；[DANCE](https://new.dwarffortresswiki.org/index.php/Language_SYM.txt/Dance) 对舞蹈形式是否使用这组词仍留有疑问。本机从 0x1409e1de8 的领域 17 到 0x14076e51a 的分派，确认默认舞蹈会包含 FLOWERY 和 DANCE，再剔除不合格词。
- [Names and symbols](https://dwarffortresswiki.org/index.php/Names_and_symbols) 和 [Language token](https://dwarffortresswiki.org/index.php/Language_token) 说明一般名称结构与资格标记，不能据此把要塞的前后复合槽也加到形式名里。[language_words.txt](https://www.dwarffortresswiki.org/index.php/Language_words.txt) 对 ADJ_DIST 的先后描述与本机比较、交换指令不同，此处采用程序实际分支。
- [Performer](https://www.dwarffortresswiki.org/index.php/Performer) 说明舞蹈与音乐的关联；关联不意味着复制名称。[DFHack 的公开命名实现](https://github.com/DFHack/dfhack/blob/develop/library/modules/Translation.cpp#L407-L435)也把三类放在同一个抽槽分支。格式化细节以本机程序为准：例如原生描述 The Droplet-Embrace of Wonder 在已有 plus 导出里写作 The Droplet Embrace of Wonder。

## 七、资料来源与文件用法

- 实际程序：`D:/program/steam/steamapps/common/Dwarf Fortress/Dwarf Fortress.exe`，Windows x64 PE。地址均为本机映像 VA，基址 0x140000000。使用 Ghidra 静态反编译，按实际分派表、寄存器和栈实参解读。[入口指令](pe/entry.asm) 与 [跳表记录](pe/switches.tsv) 可定位以下代码：

| 类别 | 文明创建调用 | 带人物创建调用 | 创建函数 | 调用领域选择器 |
|---|---|---|---|---|
| 诗歌 | 0x1409f151a | 0x140bfbae5 | 0x1409e9260 | 0x1409edea1 |
| 音乐 | 0x1409f179a | 0x140bfb7a5 | 0x1409e2470 | 0x1409e89a5 / 0x1409e8a0f |
| 舞蹈 | 0x1409f195b | 0x140bfb4e0 | 0x1409dbd80 | 0x1409e1dd4 / 0x1409e1e3e |

- `pe/` 中的 .c 是反编译文本，不是原始源码。部分为函数中段，脚本添加的 library_ 名称不代表游戏调用图书馆逻辑。Ghidra 对部分实参或跳表标签有推断误差，例如 [form-selector.c](pe/form-selector.c) 末尾显示四个实参，实际第五参数在 0x1414e81dd 写入栈。[resolve-symbols.c](pe/resolve-symbols.c) 把领域实参误显示为 0；[实际指令](pe/resolve-symbols.asm)从入口到 0x14076f58a 一直保留调用者传入的 CX。分支地址和实参以 .asm 为准。
- 原版数据位于游戏目录 `data/vanilla/vanilla_languages/objects/`。词形与资格取自 language_words.txt，成员关系取自 language_SYM.txt，四语 T_WORD 按 CP437 读入。组定义行：FLOWERY 5、THOUGHT 2515、DANCE 2914、MUSIC 3169、SILENCE 3203。[完整组成员表](symbol-words.tsv)含 84 个 SYMBOL、3,198 条关系；不代表所有组都被艺术形式使用。四大文明在 `vanilla_entities/objects/entity_default.txt` 的 970–972、1276–1278、1702–1704、2011–2013 行启用三类生成。
- 字段释义参照项目 `data/upstream/df-structures/` 下的 df.language、df.poetic_form、df.musical_form、df.dance_form、df.history_figure 和 df.g_src.graphics XML；中文词义取自项目 `data/runtime/procedural-word-senses.tsv`，不代表汉化运行时一定采用这个义项。少量已有世界记录摘自项目 `data/extracted/library-form-names/legends-forms.tsv`，与本次截图的英文反推分开。
- TSV 均为 UTF-8，第一行为列名，竖线分隔同格多值；WORD 内空格、下划线须保留。单领域表按词典顺序便于查找，行号不是运行时随机下标。遇到组合领域，先合并 [领域表](spheres.tsv) 的「包含组」「原始排除组」再相减，然后用 [组成员](symbol-words.tsv) 和 [槽位资格](slots.tsv) 计算，不要拼接多个单领域的成品。
- 范围限于当前程序的自动命名和原版静态 RAW；具体世界的人物、领域组合、模组词典和运行中新增的词不由截图确定。没有操作游戏或读取实时对象。
